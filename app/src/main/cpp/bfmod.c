/*
 * bfmod: the client's mod loader. Loaded by the Java before libgame.so (bfclient.mod.Mod),
 * it points the game at the server chosen on first launch, without a binary patch of the APK:
 *
 *  - discovery host: SERVICE_PHP_URL() is intercepted (ShadowHook, by its name) and returns
 *    the chosen address, with no length limit;
 *  - file host (fallback of RES_URL, which /dls replaces with its "resource" host): the
 *    global std::string filled by a static constructor of libgame is reassigned after
 *    loading;
 *  - API scheme: the shared literal "https://" and the two prefixes built in
 *    registers (GumiLiveManager::init, ServiceRequestManager::reinitEndPoints) are set to
 *    http or https;
 *  - file scheme: CommonUtils::getResourceUrl puts "http://" (another literal) in front of
 *    RES_URL(). With files over HTTPS, it takes the API literal, then "https://", and the curl
 *    handle of cocos2d::extension::processFileTask, which does not go through configureCURL, gets the
 *    API's TLS settings just before its curl_easy_perform;
 *  - TLS: the CURLOPT_SSL_CTX_FUNCTION callback of BFCertificateProvider is wrapped. After the
 *    pinned CA, it adds the system certificate authorities and, if needed, a CA
 *    supplied by the player.
 *
 * Operations that depend on an address are done only if libgame.so is indeed the expected
 * binary (Build ID), and each slot is checked before writing.
 */
#include <dirent.h>
#include <dlfcn.h>
#include <jni.h>
#include <link.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/mman.h>
#include <unistd.h>

#include "bfmod.h"
#include "shadowhook.h"

/* GNU Build ID of arm64 libgame.so, Global 2.19.6.0 (unchanged by the bfpatch.py patches). */
static const uint8_t BUILD_ID[20] = {0xd0, 0xc5, 0xb7, 0x0a, 0x68, 0x33, 0x16, 0x0c, 0x9a, 0xc3,
                                     0xa3, 0x46, 0xbe, 0x68, 0xad, 0xbc, 0xfc, 0x4c, 0x8d, 0x06};

/* Slots in libgame.so (addresses relative to the start of the library). */
#define HTTPS_LITERAL 0x2369CE3u   /* "https://\0", 9 bytes, shared by getPhpUrl & co */
#define REDL_GLOBAL 0x28C2250u     /* std::string of the MST re-download host */

/* "https://" prefixes built in registers: same bytes as bfpatch.py (HTTP_PATCHES). */
struct word {
    uint32_t address;
    uint8_t https[4];
    uint8_t http[4];
};
static const struct word SCHEME_WORDS[] = {
    {0xF5FBECu, {0x69, 0x4e, 0xc7, 0xf2}, {0x49, 0xe7, 0xc5, 0xf2}},  /* GumiLiveManager::init */
    {0xF5FBF0u, {0x08, 0x02, 0x80, 0x52}, {0xc8, 0x01, 0x80, 0x52}},
    {0xF5FBF4u, {0xe9, 0xe5, 0xe5, 0xf2}, {0xe9, 0x05, 0xe0, 0xf2}},
    {0x1C7A5C8u, {0x08, 0x02, 0x80, 0x52}, {0xc8, 0x01, 0x80, 0x52}}, /* reinitEndPoints */
    {0x1C7A5DCu, {0x68, 0x4e, 0xc7, 0xf2}, {0x48, 0xe7, 0xc5, 0xf2}},
    {0x1C7A5E0u, {0xe8, 0xe5, 0xe5, 0xf2}, {0xe8, 0x05, 0xe0, 0xf2}},
};

/* CommonUtils::getResourceUrl: assign("http://", 7) (literal at 0x23270B0, shared with
 * HTTP_URL, get_PhpReid and getPurchasePhpUrl, so left as is). https column: the API
 * literal (HTTPS_LITERAL) and 8 characters; http column: the original. */
static const struct word FILES_WORDS[] = {
    {0x1CE9658u, {0x01, 0x34, 0x00, 0x90}, {0xe1, 0x31, 0x00, 0xd0}}, /* adrp x1, 0x2369000 | 0x2327000 */
    {0x1CE9660u, {0x21, 0x8c, 0x33, 0x91}, {0x21, 0xc0, 0x02, 0x91}}, /* add x1, x1, #0xce3 | #0xb0 */
    {0x1CE9664u, {0x02, 0x01, 0x80, 0x52}, {0xe2, 0x00, 0x80, 0x52}}, /* mov w2, #8 | #7 */
};

/* curl_easy_perform of libcurl (statically linked), and its call in processFileTask. */
#define CURL_EASY_SETOPT 0x1F7BBE8u
#define CURL_EASY_PERFORM 0x1F7BC7Cu
#define BL_PERFORM_FILE 0x102E54Cu
static const uint8_t START_PERFORM[8] = {0xfd, 0x7b, 0xb5, 0xa9, 0xfd, 0x03, 0x00, 0x91};

/* The TLS settings of configureCURL (API requests). */
#define CURLOPT_SSL_VERIFYPEER 64
#define CURLOPT_SSL_VERIFYHOST 81
#define CURLOPT_CAINFO 10065
#define CURLOPT_CAPATH 10097
#define CURLOPT_SSL_CTX_FUNCTION 20108

/* A cxx_string (bfmod.h) is returned by value through x8 (AAPCS64, like any structure larger than
 * 16 bytes). Built by the constructor of the game's libc++_shared.so. */

static char g_host[256];
static char g_files[256]; /* host[:port] of the files, without scheme */
static int g_files_https;
static char *g_ca_pem;
void *g_game;
uintptr_t g_base;
static void (*g_construct)(cxx_string *, const char *);
static void (*g_assign)(cxx_string *, const char *);

/* OpenSSL of libgame.so (1.1.0c, statically linked and exported). */
static void *(*p_SSL_CTX_get_cert_store)(void *);
static int (*p_X509_STORE_add_cert)(void *, void *);
static void *(*p_BIO_new_mem_buf)(const void *, int);
static void *(*p_PEM_read_bio_X509)(void *, void **, void *, void *);
static int (*p_BIO_free)(void *);
static void (*p_ERR_clear_error)(void);

typedef int (*ssl_callback_t)(void *, void *, void *);
static ssl_callback_t g_original_callback;

/* ---------- Identifying libgame.so ---------- */

struct search {
    uintptr_t base;
    int found;
};

/* GNU_RELRO segment of libgame.so (absolute addresses), to make read-only again what was read-only. */
static uintptr_t g_relro_start, g_relro_end;

static int check_build_id(struct dl_phdr_info *info, size_t size, void *arg) {
    (void)size;
    struct search *r = arg;
    if (info->dlpi_addr != r->base) return 0;
    for (int i = 0; i < info->dlpi_phnum; i++) {
        const ElfW(Phdr) *ph = &info->dlpi_phdr[i];
        if (ph->p_type == PT_GNU_RELRO) {
            g_relro_start = info->dlpi_addr + ph->p_vaddr;
            g_relro_end = g_relro_start + ph->p_memsz;
        }
        if (ph->p_type != PT_NOTE) continue;
        const uint8_t *p = (const uint8_t *)(info->dlpi_addr + ph->p_vaddr);
        const uint8_t *end = p + ph->p_memsz;
        while (p + sizeof(ElfW(Nhdr)) <= end) {
            const ElfW(Nhdr) *n = (const ElfW(Nhdr) *)p;
            const uint8_t *name = p + sizeof(*n);
            const uint8_t *desc = name + ((n->n_namesz + 3) & ~3u);
            if (n->n_type == NT_GNU_BUILD_ID && n->n_namesz == 4 && memcmp(name, "GNU", 4) == 0 &&
                n->n_descsz == sizeof(BUILD_ID) && memcmp(desc, BUILD_ID, sizeof(BUILD_ID)) == 0) {
                r->found = 1;
            }
            p = desc + ((n->n_descsz + 3) & ~3u);
        }
    }
    return 0;
}

int identify_game(void) {
    if (g_base) return 1;
    g_game = dlopen(LIBGAME, RTLD_NOW | RTLD_NOLOAD);
    if (!g_game) return 0;
    void *anchor = dlsym(g_game, "_Z15SERVICE_PHP_URLv");
    Dl_info info;
    if (!anchor || !dladdr(anchor, &info)) return 0;
    struct search r = {(uintptr_t)info.dli_fbase, 0};
    dl_iterate_phdr(check_build_id, &r);
    if (r.found) g_base = r.base;
    return r.found;
}

/* ---------- Writing into read-only code or data ---------- */

int write_code(uintptr_t address, const void *bytes, size_t n) {
    long page = sysconf(_SC_PAGESIZE);
    uintptr_t start = address & ~(uintptr_t)(page - 1);
    size_t length = (address + n) - start;
    if (mprotect((void *)start, length, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) return 0;
    memcpy((void *)address, bytes, n);
    __builtin___clear_cache((char *)address, (char *)address + n);
    /* R+X is the protection of libgame's first PT_LOAD, which holds both the code and the literals. */
    if (mprotect((void *)start, length, PROT_READ | PROT_EXEC) != 0)
        LOGW("mprotect: pages at %p left writable", (void *)start);
    return 1;
}

/* A pointer in the data segment (vtable): read-only restored if it is in GNU_RELRO. */
int write_pointer(uintptr_t address, uint64_t value) {
    long page = sysconf(_SC_PAGESIZE);
    uintptr_t start = address & ~(uintptr_t)(page - 1);
    if (mprotect((void *)start, (size_t)page, PROT_READ | PROT_WRITE) != 0) return 0;
    memcpy((void *)address, &value, sizeof(value));
    uintptr_t relro_start = g_relro_start & ~(uintptr_t)(page - 1);
    uintptr_t relro_end = (g_relro_end + (uintptr_t)page - 1) & ~(uintptr_t)(page - 1);
    if (start >= relro_start && start < relro_end) mprotect((void *)start, (size_t)page, PROT_READ);
    return 1;
}

void short_string(cxx_string *c, const char *text) {
    size_t n = strlen(text); /* 22 at most */
    memset(c, 0, sizeof(*c));
    ((uint8_t *)c)[0] = (uint8_t)(n << 1);
    memcpy((uint8_t *)c + 1, text, n);
}

/* Each instruction must be one of the two forms; all are checked before the first write. */
static int words_expected(const struct word *words, size_t n) {
    for (size_t i = 0; i < n; i++) {
        const uint8_t *here = (const uint8_t *)(g_base + words[i].address);
        if (memcmp(here, words[i].https, 4) != 0 && memcmp(here, words[i].http, 4) != 0) return 0;
    }
    return 1;
}

static int write_words(const struct word *words, size_t n, int https) {
    for (size_t i = 0; i < n; i++)
        if (!write_code(g_base + words[i].address, https ? words[i].https : words[i].http, 4)) return 0;
    return 1;
}

#define COUNT_OF(t) (sizeof(t) / sizeof((t)[0]))

/* After a failed write: the API back to "https://" (literal and instructions) and getResourceUrl
 * back to its original form, best effort, so that they agree and the API does not go out over plain
 * HTTP by mistake. */
static void https_scheme(void) {
    static const uint8_t HTTPS[9] = "https://";
    write_code(g_base + HTTPS_LITERAL, HTTPS, 9);
    write_words(SCHEME_WORDS, COUNT_OF(SCHEME_WORDS), 1);
    write_words(FILES_WORDS, COUNT_OF(FILES_WORDS), 0);
}

static const char *set_scheme(int https, int files_https) {
    static const uint8_t HTTPS[9] = "https://";
    static const uint8_t HTTP[9] = "http://\0";
    uint8_t *literal = (uint8_t *)(g_base + HTTPS_LITERAL);
    if (memcmp(literal, HTTPS, 9) != 0 && memcmp(literal, HTTP, 9) != 0) return "unexpected literal";
    if (!words_expected(SCHEME_WORDS, COUNT_OF(SCHEME_WORDS))) return "unexpected instruction";
    if (!words_expected(FILES_WORDS, COUNT_OF(FILES_WORDS))) return "unexpected instruction in getResourceUrl";
    /* The API literal is "https://" only with the API over HTTPS. */
    if (!write_code((uintptr_t)literal, https ? HTTPS : HTTP, 9) || !write_words(SCHEME_WORDS, COUNT_OF(SCHEME_WORDS), https) ||
        !write_words(FILES_WORDS, COUNT_OF(FILES_WORDS), https && files_https)) {
        https_scheme();
        return "mprotect rejected";
    }
    return NULL;
}

/* ---------- Discovery host ---------- */

static cxx_string service_php_url(void) {
    cxx_string r;
    g_construct(&r, g_host);
    return r;
}

/* ---------- TLS: system authorities and the player's CA ---------- */

#define MAX_CA 512
static void *g_ca[MAX_CA];
static int g_nca;
static pthread_once_t g_ca_once = PTHREAD_ONCE_INIT;

static void read_pem(const char *text, size_t n) {
    void *bio = p_BIO_new_mem_buf(text, (int)n);
    if (!bio) return;
    void *x;
    while (g_nca < MAX_CA && (x = p_PEM_read_bio_X509(bio, NULL, NULL, NULL)) != NULL) g_ca[g_nca++] = x;
    p_BIO_free(bio);
}

static void read_folder(const char *folder) {
    DIR *d = opendir(folder);
    if (!d) return;
    struct dirent *e;
    char path[512];
    char buffer[16384];
    while ((e = readdir(d)) != NULL && g_nca < MAX_CA) {
        if (e->d_name[0] == '.') continue;
        snprintf(path, sizeof(path), "%s/%s", folder, e->d_name);
        FILE *f = fopen(path, "rb");
        if (!f) continue;
        size_t n = fread(buffer, 1, sizeof(buffer), f);
        fclose(f);
        if (n > 0) read_pem(buffer, n);
    }
    closedir(d);
}

static void load_ca(void) {
    /* Android 14 and later: store updated by the Conscrypt module; before: /system. */
    read_folder("/apex/com.android.conscrypt/cacerts");
    if (g_nca == 0) read_folder("/system/etc/security/cacerts");
    int system = g_nca;
    if (g_ca_pem) read_pem(g_ca_pem, strlen(g_ca_pem));
    LOGI("TLS: %d system authorities, %d player CA", system, g_nca - system);
    p_ERR_clear_error();
}

static int ssl_callback(void *curl, void *ssl_ctx, void *parm) {
    int r = g_original_callback(curl, ssl_ctx, parm);
    pthread_once(&g_ca_once, load_ca);
    void *store = p_SSL_CTX_get_cert_store(ssl_ctx);
    if (store) {
        /* A CA already present returns a harmless error: the error stack is cleared. */
        for (int i = 0; i < g_nca; i++) p_X509_STORE_add_cert(store, g_ca[i]);
        p_ERR_clear_error();
    }
    return r;
}

/* ---------- Files over HTTPS: the processFileTask handle ---------- */

static int (*g_perform)(void *);
static int (*p_setopt)(void *, int, ...);

/* ShadowHook unique mode: x30 is still the caller's return address. Only
 * the download of a file (processFileTask) gets the settings; an http:// URL ignores them. */
static int perform(void *curl) {
    if ((uintptr_t)__builtin_return_address(0) == g_base + BL_PERFORM_FILE + 4) {
        p_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
        p_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
        p_setopt(curl, CURLOPT_CAINFO, (char *)NULL);
        p_setopt(curl, CURLOPT_CAPATH, (char *)NULL);
        p_setopt(curl, CURLOPT_SSL_CTX_FUNCTION, ssl_callback);
    }
    return g_perform(curl);
}

static const char *install_files_tls(void) {
    uint32_t bl;
    memcpy(&bl, (const void *)(g_base + BL_PERFORM_FILE), 4);
    if (bl != (0x94000000u | (((CURL_EASY_PERFORM - BL_PERFORM_FILE) >> 2) & 0x3ffffffu)))
        return "unexpected curl_easy_perform call in processFileTask";
    if (memcmp((const void *)(g_base + CURL_EASY_PERFORM), START_PERFORM, sizeof(START_PERFORM)) != 0)
        return "unexpected start of curl_easy_perform";
    *(void **)&p_setopt = (void *)(g_base + CURL_EASY_SETOPT);
    if (!shadowhook_hook_func_addr((void *)(g_base + CURL_EASY_PERFORM), (void *)perform, (void **)&g_perform))
        return shadowhook_to_errmsg(shadowhook_get_errno());
    return NULL;
}

/* ---------- Applying ---------- */

static const char *apply(int https) {
    if (!identify_game()) return "libgame.so missing or of another version";
    RESOLVE(g_construct, "_ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEC2IDnEEPKc");
    RESOLVE(g_assign, "_ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKc");
    RESOLVE(p_SSL_CTX_get_cert_store, "SSL_CTX_get_cert_store");
    RESOLVE(p_X509_STORE_add_cert, "X509_STORE_add_cert");
    RESOLVE(p_BIO_new_mem_buf, "BIO_new_mem_buf");
    RESOLVE(p_PEM_read_bio_X509, "PEM_read_bio_X509");
    RESOLVE(p_BIO_free, "BIO_free");
    RESOLVE(p_ERR_clear_error, "ERR_clear_error");
    ssl_callback_t (*ssl_function)(void);
    RESOLVE(ssl_function, "_ZN21BFCertificateProvider17getSSLCTXFunctionEv");

    if (g_files_https && !https) {
        LOGW("files over HTTPS requested without the API over HTTPS: files over HTTP");
        g_files_https = 0;
    }
    /* The hooks first: if one fails (ShadowHook not initialised, for example), no byte of the
     * game has been written yet, and the game keeps its own host and scheme. */
    void *host = shadowhook_hook_sym_name(LIBGAME, "_Z15SERVICE_PHP_URLv", (void *)service_php_url, NULL);
    if (!host) return shadowhook_to_errmsg(shadowhook_get_errno());
    if (!shadowhook_hook_func_addr((void *)ssl_function(), (void *)ssl_callback, (void **)&g_original_callback)) {
        const char *reason = shadowhook_to_errmsg(shadowhook_get_errno());
        shadowhook_unhook(host);
        return reason;
    }

    const char *error = set_scheme(https, g_files_https);
    if (error) return error;

    g_assign((cxx_string *)(g_base + REDL_GLOBAL), g_files);

    if (g_files_https) {
        /* Without the TLS settings, a file over https:// would fail: fall back to HTTP. */
        error = install_files_tls();
        if (error) {
            LOGW("files over HTTPS impossible (%s): files over HTTP", error);
            g_files_https = 0;
            if (!write_words(FILES_WORDS, COUNT_OF(FILES_WORDS), 0)) return "mprotect rejected";
        }
    }
    return NULL;
}

/* ---------- GameScene::getText, shared by accounts.c and language.c ---------- */

#define NUM_TABLES 4
/* Start of GameScene::getText, which ShadowHook rewrites. */
static const uint8_t TEXT_START[16] = {0xf3, 0x0f, 0x1e, 0xf8, 0xfd, 0x7b, 0x01, 0xa9,
                                        0xfd, 0x43, 0x00, 0x91, 0xf3, 0x03, 0x01, 0xaa};
static const struct text_replacement *g_tables[NUM_TABLES];
static size_t g_sizes[NUM_TABLES];
/* A slot is used once per process: a reader still holding a removed table never sees another size. */
static int g_taken[NUM_TABLES];
static const void *(*g_text)(void *, const char *);
static void *g_text_stub;

/* ShadowHook unique mode: it is entered through a jump, x30 is still the caller's return address.
 * A table is read through its pointer, published after its size (set up from the Java thread). */
static const void *text(void *scene, const char *key) {
    uintptr_t ret_addr = (uintptr_t)__builtin_return_address(0) - g_base;
    for (int i = 0; i < NUM_TABLES; i++) {
        const struct text_replacement *t = __atomic_load_n(&g_tables[i], __ATOMIC_ACQUIRE);
        for (size_t j = 0; t && j < g_sizes[i]; j++)
            if (t[j].ret_addr == ret_addr && strcmp(key, t[j].key) == 0) return g_text(scene, t[j].replacement);
    }
    return g_text(scene, key);
}

const char *texts_add(const struct text_replacement *table, size_t n) {
    int free_slot = -1, active = 0;
    for (int i = 0; i < NUM_TABLES; i++) {
        if (g_tables[i]) active++;
        else if (free_slot < 0 && !g_taken[i]) free_slot = i;
    }
    if (free_slot < 0) return "too many text tables";
    if (!active) {
        void *f = dlsym(g_game, "_ZN9GameScene7getTextEPKc");
        if (!f) return "symbol not found: _ZN9GameScene7getTextEPKc";
        if (memcmp(f, TEXT_START, sizeof(TEXT_START)) != 0) return "unexpected start of GameScene::getText";
        g_text_stub = shadowhook_hook_sym_addr(f, (void *)text, (void **)&g_text);
        if (!g_text_stub) return shadowhook_to_errmsg(shadowhook_get_errno());
    }
    g_taken[free_slot] = 1;
    g_sizes[free_slot] = n;
    __atomic_store_n(&g_tables[free_slot], table, __ATOMIC_RELEASE);
    return NULL;
}

void texts_remove(const struct text_replacement *table) {
    int active = 0;
    for (int i = 0; i < NUM_TABLES; i++) {
        if (g_tables[i] == table) __atomic_store_n(&g_tables[i], NULL, __ATOMIC_RELEASE);
        else if (g_tables[i]) active++;
    }
    if (!active && g_text_stub) {
        shadowhook_unhook(g_text_stub);
        g_text_stub = NULL;
    }
}

/* ---------- Accounts: accounts.c; language: language.c; shop: shop.c ---------- */

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    (void)vm;
    (void)reserved;
    int r = shadowhook_init(SHADOWHOOK_MODE_UNIQUE, false);
    if (r != SHADOWHOOK_ERRNO_OK) LOGW("ShadowHook: %s", shadowhook_to_errmsg(r));
    return JNI_VERSION_1_6;
}

static int copy_jstring(JNIEnv *env, jstring source, char *dest, size_t size) {
    if (!source) return 0;
    const char *s = (*env)->GetStringUTFChars(env, source, NULL);
    if (!s) return 0;
    snprintf(dest, size, "%s", s);
    (*env)->ReleaseStringUTFChars(env, source, s);
    return dest[0] != '\0';
}

/* Mod.apply(host, https, PEM CA or null, files): null if everything is in place, otherwise the
 * reason. Files: "https://host[:port]", "http://host[:port]" or "host[:port]" (HTTP);
 * null: the API address, in its scheme. */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_apply(JNIEnv *env, jclass cls, jstring host,
                                                         jboolean https, jstring ca, jstring files) {
    (void)cls;
    if (!copy_jstring(env, host, g_host, sizeof(g_host))) return (*env)->NewStringUTF(env, "missing host");
    char input[256];
    if (!copy_jstring(env, files, input, sizeof(input))) {
        snprintf(g_files, sizeof(g_files), "%s", g_host);
        g_files_https = https;
    } else if (strncasecmp(input, "https://", 8) == 0) {
        snprintf(g_files, sizeof(g_files), "%s", input + 8);
        g_files_https = 1;
    } else {
        snprintf(g_files, sizeof(g_files), "%s", strncasecmp(input, "http://", 7) == 0 ? input + 7 : input);
        g_files_https = 0;
    }
    if (ca) {
        const char *c = (*env)->GetStringUTFChars(env, ca, NULL);
        if (c && *c) g_ca_pem = strdup(c);
        if (c) (*env)->ReleaseStringUTFChars(env, ca, c);
    }
    const char *error = apply(https);
    if (error) {
        LOGW("mod not applied: %s", error);
        return (*env)->NewStringUTF(env, error);
    }
    LOGI("server %s://%s, files %s://%s", https ? "https" : "http", g_host, g_files_https ? "https" : "http",
         g_files);
    return NULL;
}
