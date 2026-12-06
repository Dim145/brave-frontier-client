/*
 * Faster API requests: two independent modules on the network thread of CCHttpClient
 * (unnamed function at libgame+0x102ea50), which drives libcurl 7.52.1 (statically linked, without
 * symbols) like libcurl's multi-app.c example.
 *
 * Study and measurements: docs/notes/connexion-persistante-etude.md in the server repository (§ 2.1, § 8).
 *
 * "wait": the loop calls curl_multi_timeout, then select(). When curl gives no
 * timeout (-1), it sleeps 1 s by default; this happens right after a TLS handshake, hence one second
 * lost per request over HTTPS. curl_multi_timeout, from this loop only, returns at most
 * 10 ms: select() returns early, and curl_multi_perform makes progress. Nothing else changes.
 *
 * "connection": for each batch of requests, the loop creates a "multi" handle (curl_multi_init),
 * adds the requests to it, then destroys it (curl_multi_cleanup); curl's connection cache,
 * which belongs to it, goes with it: every request reopens TCP, and TLS over HTTPS. The module keeps
 * this handle between two batches (HTTP/1.1 keep-alive) as long as it was used less than the reuse
 * window ago; beyond that, it destroys it and creates a new one. Window: the timeout the server announces
 * (X-BF-Keep-Alive from getServerTimeZone.php, read by ServerTimeZone.java) minus 10 s, and at most half of it
 * for a short timeout; without an announcement, 50 s,
 * below drogon's 60 s. It also sets TCP keepalive on each request (30 s, then 10 s
 * between two probes). A connection closed by the server in the meantime is seen by curl, which
 * opens another one.
 *
 * curl_multi_init is only 12 bytes (two mov, then a jump to Curl_multi_handle): we
 * hook Curl_multi_handle, whose return address is still the network thread's.
 */
#include <jni.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "bfmod.h"
#include "shadowhook.h"

/* libcurl functions (addresses relative to libgame.so) and their first bytes. */
#define CURL_MULTI_HANDLE 0x1f81888u  /* Curl_multi_handle(911, 97), called by curl_multi_init */
#define CURL_MULTI_INIT 0x1f819f4u
#define CURL_MULTI_ADD 0x1f82d00u     /* curl_multi_add_handle */
#define CURL_MULTI_CLEANUP 0x1f8224cu /* curl_multi_cleanup */
#define CURL_MULTI_TIMEOUT 0x1f82860u /* curl_multi_timeout */
#define CURL_EASY_SETOPT 0x1f7bbe8u   /* curl_easy_setopt */

static const uint8_t START_HANDLE[8] = {0x02, 0x48, 0x00, 0xf0, 0xfd, 0x7b, 0xbc, 0xa9};
static const uint8_t START_INIT[8] = {0xe0, 0x71, 0x80, 0x52, 0x21, 0x0c, 0x80, 0x52}; /* mov w0,#911 ; mov w1,#97 */
static const uint8_t START_ADD[8] = {0xa0, 0x02, 0x00, 0xb4, 0x04, 0x00, 0x40, 0xf9};
static const uint8_t START_CLEANUP[8] = {0xfd, 0x7b, 0xb7, 0xa9, 0xfd, 0x03, 0x00, 0x91};
static const uint8_t START_TIMEOUT[8] = {0xfd, 0x7b, 0xbd, 0xa9, 0xe2, 0x03, 0x00, 0xaa};

/* Calls from the network thread: address of the bl and function called. The return address is bl + 4. */
#define BL_INIT 0x102f168u
#define BL_ADD 0x102f178u
#define BL_CLEANUP 0x102f5d4u
#define BL_TIMEOUT 0x102f364u

#define WAIT_MAX_MS 10       /* select() wait when curl asks for nothing shorter */
#define REUSE_DEFAULT_MS 50000 /* maximum age of the reused cache, without a server announcement (60 s in drogon) */
#define MARGIN_MS 10000          /* margin below the timeout announced by the server */
#define REUSE_MIN_MS 1000
#define REUSE_MAX_MS 600000

#define CURLOPT_TCP_KEEPALIVE 213
#define CURLOPT_TCP_KEEPIDLE 214
#define CURLOPT_TCP_KEEPINTVL 215

static void *(*p_handle)(int, int);
static int (*p_add)(void *, void *);
static int (*p_cleanup)(void *);
static int (*p_delay)(void *, long *);
static int (*p_setopt)(void *, int, ...);

static char g_reason[96];

static uintptr_t ret_addr(void *lr) {
    return (uintptr_t)lr - g_base;
}

/* True if the instruction at libgame+site is "bl libgame+target". */
static int calls(uint32_t site, uint32_t target) {
    uint32_t word;
    memcpy(&word, (const void *)(g_base + site), 4);
    return word == (0x94000000u | (((target - site) >> 2) & 0x3ffffffu));
}

static int start(uint32_t address, const uint8_t expected[8]) {
    return memcmp((const void *)(g_base + address), expected, 8) == 0;
}

/* ---------- wait ---------- */

static int g_delays_told;

static int delay(void *multi, long *ms) {
    int r = p_delay(multi, ms);
    if (ret_addr(__builtin_return_address(0)) == BL_TIMEOUT + 4 && r == 0 && ms &&
        (*ms < 0 || *ms > WAIT_MAX_MS)) {
        if (g_delays_told < 3) {
            g_delays_told++;
            LOGI("wait: curl timeout %ld ms reduced to %d ms", *ms, WAIT_MAX_MS);
        }
        *ms = WAIT_MAX_MS;
    }
    return r;
}

/* ---------- connection ---------- */

static int g_reuse_ms = REUSE_DEFAULT_MS; /* reuse window (Java thread, then network thread) */
static void *g_multi;      /* kept "multi" handle, with its connection cache */
static int g_ready;        /* 1 between its curl_multi_init and its curl_multi_cleanup */
static int64_t g_released_ms; /* monotonic clock at its last curl_multi_cleanup */
static int g_told;

/* CLOCK_BOOTTIME and not CLOCK_MONOTONIC: the phone's sleep time counts. After 20 min
 * with the screen locked, the connection is 20 min old (TCP keepalive did not run, the NAT
 * may have forgotten it): we open a new one. */
static int64_t now_ms(void) {
    struct timespec t;
    if (clock_gettime(CLOCK_BOOTTIME, &t) != 0) return -1;
    return (int64_t)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

static void *create_multi(int sockets, int connections) {
    if (ret_addr(__builtin_return_address(0)) != BL_INIT + 4) return p_handle(sockets, connections);
    int64_t t = now_ms();
    if (g_multi && !g_ready && t >= 0 && g_released_ms >= 0 &&
        t - g_released_ms < __atomic_load_n(&g_reuse_ms, __ATOMIC_RELAXED)) {
        g_ready = 1;
        if (g_told < 20) {
            g_told++;
            LOGI("connection: cache reused (idle %lld ms)", (long long)(t - g_released_ms));
        }
        return g_multi;
    }
    if (g_multi && !g_ready) {
        p_cleanup(g_multi); /* too old: its connections may already be closed by the server */
    }
    /* Lent and never returned: the game skipped its curl_multi_cleanup (first curl_multi_perform in
     * error, libgame+0x102f2a0). We leave it to the game (the game's original leak) and create a new one. */
    void *m = p_handle(sockets, connections);
    g_multi = m;
    g_ready = m != NULL;
    if (g_told < 20) {
        g_told++;
        LOGI("connection: new cache");
    }
    return m;
}

static int add(void *multi, void *request) {
    if (ret_addr(__builtin_return_address(0)) == BL_ADD + 4 && request) {
        p_setopt(request, CURLOPT_TCP_KEEPALIVE, 1L);
        p_setopt(request, CURLOPT_TCP_KEEPIDLE, 30L);
        p_setopt(request, CURLOPT_TCP_KEEPINTVL, 10L);
    }
    return p_add(multi, request);
}

static int cleanup(void *multi) {
    if (ret_addr(__builtin_return_address(0)) == BL_CLEANUP + 4 && multi && multi == g_multi && g_ready) {
        g_ready = 0;
        g_released_ms = now_ms();
        return 0; /* CURLM_OK: kept for the next batch */
    }
    return p_cleanup(multi);
}

/* ---------- setup ---------- */

static void *hook(uint32_t address, void *replacement, void **original, const char *name) {
    void *s = shadowhook_hook_func_addr((void *)(g_base + address), replacement, original);
    if (!s) {
        snprintf(g_reason, sizeof(g_reason), "%s: %s", name, shadowhook_to_errmsg(shadowhook_get_errno()));
    }
    return s;
}

static const char *install_wait(void) {
    if (!identify_game()) return "unexpected libgame.so";
    if (!calls(BL_TIMEOUT, CURL_MULTI_TIMEOUT)) return "unexpected call to curl_multi_timeout";
    if (!start(CURL_MULTI_TIMEOUT, START_TIMEOUT)) return "unexpected start of curl_multi_timeout";
    if (!hook(CURL_MULTI_TIMEOUT, (void *)delay, (void **)&p_delay, "curl_multi_timeout")) return g_reason;
    return NULL;
}

static const char *install_connection(void) {
    if (!identify_game()) return "unexpected libgame.so";
    if (!calls(BL_INIT, CURL_MULTI_INIT) || !calls(BL_ADD, CURL_MULTI_ADD) ||
        !calls(BL_CLEANUP, CURL_MULTI_CLEANUP)) {
        return "unexpected curl calls in the network thread";
    }
    if (!start(CURL_MULTI_INIT, START_INIT) || !start(CURL_MULTI_HANDLE, START_HANDLE) ||
        !start(CURL_MULTI_ADD, START_ADD) || !start(CURL_MULTI_CLEANUP, START_CLEANUP)) {
        return "unexpected start of a curl function";
    }
    *(void **)&p_setopt = (void *)(g_base + CURL_EASY_SETOPT);
    void *a = hook(CURL_MULTI_HANDLE, (void *)create_multi, (void **)&p_handle, "Curl_multi_handle");
    if (!a) return g_reason;
    void *b = hook(CURL_MULTI_ADD, (void *)add, (void **)&p_add, "curl_multi_add_handle");
    if (!b) {
        shadowhook_unhook(a);
        return g_reason;
    }
    if (!hook(CURL_MULTI_CLEANUP, (void *)cleanup, (void **)&p_cleanup, "curl_multi_cleanup")) {
        shadowhook_unhook(b);
        shadowhook_unhook(a);
        return g_reason;
    }
    return NULL;
}

/* Mod.networkWait(): null if in place, otherwise the reason (nothing is changed). */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_networkWait(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install_wait();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}

/* Mod.keepAlive(seconds): the idle timeout announced by the server (X-BF-Keep-Alive). */
JNIEXPORT void JNICALL Java_bfclient_mod_Mod_keepAlive(JNIEnv *env, jclass cls, jint seconds) {
    (void)env;
    (void)cls;
    long long announced = (long long)seconds * 1000;
    long long ms = announced - MARGIN_MS;
    if (ms < announced / 2) ms = announced / 2; /* never right at the server's timeout */
    if (ms < REUSE_MIN_MS) ms = REUSE_MIN_MS;
    if (ms > REUSE_MAX_MS) ms = REUSE_MAX_MS;
    __atomic_store_n(&g_reuse_ms, (int)ms, __ATOMIC_RELAXED);
    LOGI("connection: the server keeps %d s, reuse up to %lld s", (int)seconds, ms / 1000);
}

/* Mod.connection(): null if in place, otherwise the reason (nothing is changed). */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_connection(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install_connection();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}
