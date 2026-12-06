/*
 * Functions of libgame.so replaced by their matching decompiled version (decomp/: the C++
 * gives back the game's instructions). They come from libbfdecomp.so, optional, loaded after
 * libgame.so; its table bfdecomp_table gives, for each function, the mangled symbol of the original
 * and the function that replaces it. Each original is intercepted by its name (ShadowHook), without
 * keeping access to it: the decompiled version does all the work.
 */
#include <dlfcn.h>
#include <jni.h>
#include <stdio.h>

#include "bfmod.h"
#include "shadowhook.h"

struct replacement {
    const char *symbol;
    void *function;
};

JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_replace(JNIEnv *env, jclass cls) {
    (void)cls;
    char summary[96];
    if (!identify_game()) return (*env)->NewStringUTF(env, "unexpected libgame.so, nothing replaced");
    void *lib = dlopen("libbfdecomp.so", RTLD_NOW | RTLD_NOLOAD);
    if (!lib) return (*env)->NewStringUTF(env, "libbfdecomp.so not loaded");
    const struct replacement *t = dlsym(lib, "bfdecomp_table");
    if (!t) return (*env)->NewStringUTF(env, "bfdecomp_table not found");
    int installed = 0, failures = 0;
    for (; t->symbol; t++) {
        if (shadowhook_hook_sym_name(LIBGAME, t->symbol, t->function, NULL)) {
            installed++;
            LOGI("decompiled: %s", t->symbol);
        } else {
            failures++;
            LOGW("decompiled: %s not replaced (%s)", t->symbol, shadowhook_to_errmsg(shadowhook_get_errno()));
        }
    }
    snprintf(summary, sizeof summary, "%d functions replaced, %d failures", installed, failures);
    return (*env)->NewStringUTF(env, summary);
}
