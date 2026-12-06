/*
 * Reloading, from the first launch on, of the files that F_RELOAD_FILE_MST has deleted.
 *
 * At login (LoginScene::updateEvent), the game deletes each file named by a new row
 * of F_RELOAD_FILE_MST: CommonUtils::deleteLocalFile, which only calls remove() on the file.
 * The table of downloaded files of FileLoader (std::map<std::string, char>, FileLoader+0xb0,
 * the one that getDLCompleteList returns and that isFileAlreadyDownloaded reads) still keeps the name.
 * Until the process ends, the game therefore believes it has the file: it does not request it again, does not take
 * the APK's copy either, and the texture stays empty (black background, invisible footer).
 * At the next startup, the table is rebuilt from the disk and the file is downloaded again.
 * Seen on the emulator on 2026-11-21 (docs/notes/themes-saisonniers-etude.md, § 7).
 *
 * The fix: after deleteLocalFile, the name is removed from this table, as if it had never
 * been downloaded. This is the state the game finds at the next launch, and that it already knows how to handle:
 * the login file check and the scenes download it again right away.
 *
 * The removal follows libc++'s std::map::erase: successor for __begin_node_, size, then
 * std::__tree_remove (exported by libgame.so) and freeing of the node (key, then node).
 */
#include <dlfcn.h>
#include <jni.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "bfmod.h"
#include "shadowhook.h"

static const char SYM_ERASE[] =
    "_ZN11CommonUtils15deleteLocalFileERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE";
static const uint8_t START_ERASE[8] = {0xff, 0x03, 0x02, 0xd1, 0xf8, 0x5f, 0x04, 0xa9};
static const char SYM_LOADER[] = "_ZN10FileLoader6sharedEv";
static const char SYM_LIST[] = "_ZN10FileLoader17getDLCompleteListEv";
static const uint8_t CODE_LIST[8] = {0x00, 0xc0, 0x02, 0x91, 0xc0, 0x03, 0x5f, 0xd6}; /* add x0, x0, #0xb0 ; ret */
static const char SYM_FIND[] =
    "_ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEcEENS_19"
    "__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE4findIS7_EENS_15__tree_iteratorIS8_PNS_11__tree_"
    "nodeIS8_PvEElEERKT_";
static const char SYM_REMOVE[] = "_ZNSt6__ndk113__tree_removeIPNS_16__tree_node_baseIPvEEEEvT_S5_";
static const char SYM_FREE[] = "_ZdlPv";

/* libc++: std::__tree, and its nodes for std::map<std::string, char>. */
struct node {
    struct node *left;
    struct node *right;
    struct node *parent;
    uint64_t black;    /* bool __is_black_, then padding */
    cxx_string key;   /* +0x20 */
    uint8_t value;   /* +0x38: 1 if downloaded */
};
struct tree {
    struct node *start;  /* __begin_node_ */
    struct node end;     /* __end_node_: only its left field (the root) exists */
};
/* The size follows __end_node_ (8 bytes): tree + 0x10. */
#define TREE_SIZE(a) ((uint64_t *)((uint8_t *)(a) + 0x10))

static void (*p_erase)(const cxx_string *);
static void *(*p_loader)(void);
static struct tree *(*p_list)(void *);
static struct node *(*p_find)(struct tree *, const cxx_string *);
static void (*p_remove)(struct node *root, struct node *z);
static void (*p_free)(void *);

static char g_reason[96];
static unsigned g_removed;

static const char *content(const cxx_string *c, size_t *size) {
    const uint8_t *o = (const uint8_t *)c;
    if (o[0] & 1) {
        *size = (size_t)c->words[1];
        return (const char *)(uintptr_t)c->words[2];
    }
    *size = o[0] >> 1;
    return (const char *)o + 1;
}

/* Successor in the tree (std::__tree_next_iter). */
static struct node *next(struct node *x) {
    if (x->right) {
        x = x->right;
        while (x->left) x = x->left;
        return x;
    }
    while (x != x->parent->left) x = x->parent;
    return x->parent;
}

/* std::map::erase(iterator), on the table of downloaded files. */
static void remove_node(struct tree *a, struct node *n) {
    if (a->start == n) a->start = next(n);
    --*TREE_SIZE(a);
    p_remove(a->end.left, n);
    if (((const uint8_t *)&n->key)[0] & 1) p_free((void *)(uintptr_t)n->key.words[2]);
    p_free(n);
}

static void erase(const cxx_string *name) {
    p_erase(name);
    size_t n;
    const char *s = content(name, &n);
    if (n == 15 && strncasecmp(s, "userdefault.xml", 15) == 0) return; /* deleteLocalFile spares it */
    void *loader = p_loader();
    if (!loader) return;
    struct tree *a = p_list(loader);
    struct node *found = p_find(a, name);
    if (found == &a->end) return;
    /* also for the old parts of the tables, which the game deletes when it takes a new version;
     * logged before the removal: name could one day be the key of the freed node */
    if (++g_removed <= 20) LOGI("reload: %.*s deleted, removed from the downloaded files", (int)n, s);
    remove_node(a, found);
}

static const char *install(void) {
    if (!identify_game()) return "unexpected libgame.so";
    void *erase_game = dlsym(g_game, SYM_ERASE);
    *(void **)&p_loader = dlsym(g_game, SYM_LOADER);
    *(void **)&p_list = dlsym(g_game, SYM_LIST);
    *(void **)&p_find = dlsym(g_game, SYM_FIND);
    *(void **)&p_remove = dlsym(g_game, SYM_REMOVE);
    *(void **)&p_free = dlsym(g_game, SYM_FREE);
    if (!erase_game || !p_loader || !p_list || !p_find || !p_remove || !p_free) {
        return "symbol not found";
    }
    if (memcmp(erase_game, START_ERASE, sizeof(START_ERASE)) != 0) {
        return "unexpected start of deleteLocalFile";
    }
    /* the table at FileLoader+0xb0: getDLCompleteList must return exactly this address */
    if (memcmp((const void *)p_list, CODE_LIST, sizeof(CODE_LIST)) != 0) {
        return "unexpected getDLCompleteList";
    }
    if (!shadowhook_hook_sym_addr(erase_game, (void *)erase, (void **)&p_erase)) {
        snprintf(g_reason, sizeof(g_reason), "deleteLocalFile: %s", shadowhook_to_errmsg(shadowhook_get_errno()));
        return g_reason;
    }
    return NULL;
}

/* Mod.reload(): null if in place, otherwise the reason (nothing is changed). */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_reload(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}
