/*
 * What bfmod.c shares with the mod loader's modules (shop.c, accounts.c, language.c):
 * identification of libgame.so, writing into its code or its vtables, libc++ short strings,
 * shared interception of GameScene::getText; and what accounts.c offers to shop.c. None of
 * it is exported (-fvisibility=hidden).
 */
#ifndef BFMOD_H
#define BFMOD_H

#include <android/log.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define TAG "bfmod"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, TAG, __VA_ARGS__)

#define LIBGAME "libgame.so"

/* std::__ndk1::string: 24 bytes. Short form (even byte 0 = size × 2, then the characters and
 * the final zero) up to 22 characters, without heap. */
typedef struct {
    uint64_t words[3];
} cxx_string;

/* libgame.so: dlopen handle and load address, set by identify_game(). */
extern void *g_game;
extern uintptr_t g_base;

/* Function pointer read from libgame.so (or its dependencies); otherwise, the calling function
 * returns the reason. */
#define RESOLVE(var, name)                                       \
    do {                                                         \
        *(void **)&(var) = dlsym(g_game, name);                    \
        if (!(var)) return "symbol not found: " name;         \
    } while (0)

/* True if libgame.so is loaded and carries the expected Build ID (Global 2.19.6.0). */
int identify_game(void);
/* Writes n bytes into the code (mprotect, then instruction cache flushed). */
int write_code(uintptr_t address, const void *bytes, size_t n);
/* Writes a vtable pointer; the page goes back to read-only if it is in GNU_RELRO. */
int write_pointer(uintptr_t address, uint64_t value);
/* Short std::string (22 characters at most): without heap, nothing to free. */
void short_string(cxx_string *c, const char *text);

/* GameScene::getText(char const*), intercepted only once for all modules (ShadowHook unique
 * mode). For a call (return address, relative to libgame.so) and its key, another key, or
 * a text that getText returns as is (the table does not know it). The table stays with the caller. */
struct text_replacement {
    uint32_t ret_addr;
    const char *key;
    const char *replacement;
};
/* NULL if the table is in place (the interception is set up with the first one), otherwise the reason. */
const char *texts_add(const struct text_replacement *table, size_t n);
/* Removes the table (and the interception with the last one): to undo a setup. */
void texts_remove(const struct text_replacement *table);

/* Accounts (accounts.c), which the shop depends on. True if they are in place: in C, or as bytes in
 * a libgame.so patched by bfpatch.py --accounts. */
int accounts_in_place(void);
/* The response to an Account page request sent from scene, the MARKER at the given offset
 * (docs/accounts-client.md § 3.3): marker and bit 12 cleared, error shown, or address opened in
 * the WebView. Returns the result of GameScene::checkConnectResult. */
bool account_handle(void *scene, uint32_t offset);

#endif
