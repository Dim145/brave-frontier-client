/*
 * Push notifications (bfclient.push, private server: docs/push-notifications.md): the phone's
 * UnifiedPush registration goes to the server in the Initialize request (MfZyu1q9), the first
 * encrypted request of each session, under the player's session token.
 *
 * InitializeRequest::createBody adds the device id to the login block
 * (JsonNode::addParam(node, "Ma5GnU0H", const char*), call at 0x13a52e8, return at 0x13a52ec).
 * JsonNode::addParam(const char*, const char*) is intercepted; for this call only, after
 * the original, the module adds to the same node the key dzhBs92A (the push token of the original protocol,
 * which the original puts only in CreateUser and Transfer) with the string set by the Java
 * (Mod.setPushToken: "upN|address|p256dh|auth|mask" or "upN|-", N the contract). With no string set,
 * Initialize does not change. No byte of code is written.
 */
#include <dlfcn.h>
#include <jni.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bfmod.h"
#include "shadowhook.h"

#define RET_ADDR() ((uintptr_t)__builtin_return_address(0) - g_base)

/* InitializeRequest::createBody: addParam(node, "Ma5GnU0H", getDeviceID). */
#define RET_INITIALIZE 0x13A52ECu
#define ADD_PARAM "_ZN8JsonNode8addParamEPKcS1_"
#define PUSH_KEY "dzhBs92A"
/* A registration: address (1000 bytes at most), keys and mask. */
#define TOKEN_MAX 1400

/* The expected start of JsonNode::addParam(const char*, const char*) (0xfdb75c). */
static const uint8_t START[16] = {0xff, 0x83, 0x01, 0xd1, 0xf8, 0x5f, 0x02, 0xa9,
                                  0xf6, 0x57, 0x03, 0xa9, 0xf4, 0x4f, 0x04, 0xa9};

typedef void *(*add_param_t)(void *node, const char *key, const char *value);
static add_param_t p_add_param;
static void *g_stub;
static char g_reason[96];

static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static char g_token[TOKEN_MAX + 1];

static void *add_param(void *node, const char *key, const char *value) {
    uintptr_t ret_addr = RET_ADDR();
    void *result = p_add_param(node, key, value);
    if (ret_addr == RET_INITIALIZE) {
        char copy[TOKEN_MAX + 1];
        pthread_mutex_lock(&g_lock);
        memcpy(copy, g_token, sizeof(copy));
        pthread_mutex_unlock(&g_lock);
        if (copy[0]) {
            p_add_param(node, PUSH_KEY, copy);
            LOGI("push: registration added to Initialize");
        }
    }
    return result;
}

static const char *install(void) {
    if (g_stub) return NULL;
    if (!identify_game()) return "libgame.so missing or of another version";
    void *function = dlsym(g_game, ADD_PARAM);
    if (!function) return "symbol not found: " ADD_PARAM;
    if (memcmp(function, START, sizeof(START)) != 0) return "unexpected start of JsonNode::addParam";
    g_stub = shadowhook_hook_sym_addr(function, (void *)add_param, (void **)&p_add_param);
    if (!g_stub) {
        snprintf(g_reason, sizeof(g_reason), "addParam: %s", shadowhook_to_errmsg(shadowhook_get_errno()));
        return g_reason;
    }
    return NULL;
}

/* Mod.push(): null if the module is in place, otherwise the reason. */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_push(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}

/* Mod.pushToken(String): the string added to the following Initialize requests. A string too long, or with
 * a character outside printable ASCII, is rejected (the previous token stays). */
JNIEXPORT void JNICALL Java_bfclient_mod_Mod_pushToken(JNIEnv *env, jclass cls, jstring token) {
    (void)cls;
    if (!token) return;
    const char *text = (*env)->GetStringUTFChars(env, token, NULL);
    if (!text) return;
    size_t n = strlen(text);
    int valid = n > 0 && n <= TOKEN_MAX;
    for (size_t i = 0; valid && i < n; i++) {
        if (text[i] < 0x21 || text[i] > 0x7e || text[i] == '"' || text[i] == '\\') valid = 0;
    }
    if (valid) {
        pthread_mutex_lock(&g_lock);
        memcpy(g_token, text, n + 1);
        pthread_mutex_unlock(&g_lock);
    } else {
        LOGW("push: token rejected (%zu bytes)", n);
    }
    (*env)->ReleaseStringUTFChars(env, token, text);
}
