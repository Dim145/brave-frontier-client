/*
 * Server time in the server's time zone.
 *
 * The game asks the server for the time (/bf/gme/action/getServerTime.php), reads it with
 * CommonUtils::StrToInt (a stringstream >> int), subtracts a fixed 8 h from it (libgame+0x1cd72b0,
 * mov w8, #-0x7080) and displays it with gmtime and the fixed format "%b %d, %R PST"
 * (ServerTimeInfo::getPacificStandardTime); its midnight (getTimeLeftToMidnight) and the timers
 * of the native bundles start from this clock.
 *
 * The game requires a response made of digits only (otherwise it ignores the time): the time zone therefore comes
 * from another route, /bf/gme/action/getServerTimeZone.php ("<offset in seconds east
 * of UTC> <abbreviation>", for example "3600 CET"), which the Java (bfclient.mod.Mod) reads at
 * launch and passes to Mod.timeZone. Then:
 *  - StrToInt, only from this call, returns time + offset + 8 h: after its 8 h subtraction,
 *    the game's clock equals the server's wall-clock time;
 *  - getPacificStandardTime replaces the final "PST" with the received abbreviation.
 * Without this route (C++ server, older Go server), nothing changes.
 */
#include <dlfcn.h>
#include <jni.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bfmod.h"
#include "shadowhook.h"

#define READ_CALL 0x1cd72b0u /* return of bl StrToInt in onNetworkRequestComplete */
#define GAME_SUBTRACTION 28800        /* the 8 h the game subtracts */

static const uint8_t SUBTRACTION[8] = {0xe8, 0x0f, 0x8e, 0x12, 0x08, 0x00, 0x08, 0x0b}; /* mov w8,#-0x7080 ; add w8,w0,w8 */

static const char SYM_READ[] =
    "_ZN11CommonUtils8StrToIntERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE";
static const uint8_t START_READ[8] = {0xff, 0x83, 0x06, 0xd1, 0xfc, 0x6f, 0x14, 0xa9};
static const char SYM_PST[] = "_ZN14ServerTimeInfo22getPacificStandardTimeEv";
static const uint8_t START_PST[8] = {0xff, 0x03, 0x02, 0xd1, 0xf8, 0x5f, 0x04, 0xa9};
static const char SYM_ASSIGN[] = "_ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm";

static int (*p_read)(const cxx_string *);
static cxx_string (*p_pst)(void *);
static void *(*p_assign)(cxx_string *, const char *, size_t);

static char g_time_zone[16];    /* abbreviation received from the server */
static int g_ready;           /* 1 once g_time_zone and g_offset are written (Java thread) */
/* Decided once for the whole process, at the first read of the game's time: 1, the time zone
 * was there (offset applied, abbreviation displayed); 2, it was not (the game's "PST" time
 * until the next launch); 0, not decided yet. A time zone that arrives after the first read
 * is ignored: the clock does not jump mid-game, and the banner strip does not say "CET" on a
 * clock left at UTC−8. */
static int g_state;
static char g_reason[96];

/* Content of a libc++ std::string (short form: byte 0 even = size × 2, then the
 * characters; long form: capacity | 1, size, pointer). */
static const char *content(const cxx_string *c, size_t *size) {
    const uint8_t *o = (const uint8_t *)c;
    if (o[0] & 1) {
        *size = (size_t)c->words[1];
        return (const char *)(uintptr_t)c->words[2];
    }
    *size = o[0] >> 1;
    return (const char *)o + 1;
}

static int g_offset; /* seconds east of UTC, received from the server */

static int ready(void) {
    return __atomic_load_n(&g_ready, __ATOMIC_ACQUIRE);
}

static int active(void) {
    return __atomic_load_n(&g_state, __ATOMIC_ACQUIRE) == 1;
}

static int read_time(const cxx_string *text) {
    int value = p_read(text);
    if ((uintptr_t)__builtin_return_address(0) - g_base != READ_CALL) return value;
    int expected = 0;
    int state = ready() ? 1 : 2;
    if (__atomic_compare_exchange_n(&g_state, &expected, state, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        if (state == 2) LOGI("time: no time zone at the first read of the time, \"PST\" time kept");
    }
    if (!active()) return value;
    return (int)((long long)value + g_offset + GAME_SUBTRACTION);
}

static cxx_string pst(void *info) {
    cxx_string r = p_pst(info);
    if (!active()) return r;
    size_t n;
    const char *s = content(&r, &n);
    if (n < 4 || memcmp(s + n - 4, " PST", 4) != 0 || n + sizeof(g_time_zone) >= 256) return r;
    char buffer[256];
    memcpy(buffer, s, n - 3);
    size_t m = n - 3;
    size_t lf = strlen(g_time_zone);
    memcpy(buffer + m, g_time_zone, lf);
    m += lf;
    buffer[m] = 0;
    p_assign(&r, buffer, m);
    static int told;
    if (!told) {
        told = 1;
        LOGI("time: banner strip \"%s\"", buffer);
    }
    return r;
}

static const char *install(void) {
    if (!identify_game()) return "unexpected libgame.so";
    if (memcmp((const void *)(g_base + READ_CALL), SUBTRACTION, sizeof(SUBTRACTION)) != 0) {
        return "unexpected bytes at the 8 h subtraction";
    }
    void *read_game = dlsym(g_game, SYM_READ);
    void *pst_game = dlsym(g_game, SYM_PST);
    *(void **)&p_assign = dlsym(g_game, SYM_ASSIGN);
    if (!read_game || !pst_game || !p_assign) return "symbol not found";
    if (memcmp(read_game, START_READ, 8) != 0 || memcmp(pst_game, START_PST, 8) != 0) {
        return "unexpected start of a hooked function";
    }
    void *a = shadowhook_hook_sym_addr(read_game, (void *)read_time, (void **)&p_read);
    if (!a) {
        snprintf(g_reason, sizeof(g_reason), "StrToInt: %s", shadowhook_to_errmsg(shadowhook_get_errno()));
        return g_reason;
    }
    if (!shadowhook_hook_sym_addr(pst_game, (void *)pst, (void **)&p_pst)) {
        snprintf(g_reason, sizeof(g_reason), "getPacificStandardTime: %s",
                 shadowhook_to_errmsg(shadowhook_get_errno()));
        shadowhook_unhook(a);
        return g_reason;
    }
    return NULL;
}

/* Mod.timeZone(offset, abbreviation): the server's time zone, read by the Java (getServerTimeZone.php). */
JNIEXPORT void JNICALL Java_bfclient_mod_Mod_timeZone(JNIEnv *env, jclass cls, jint offset, jstring abbreviation) {
    (void)cls;
    const char *a = (*env)->GetStringUTFChars(env, abbreviation, NULL);
    if (!a) return;
    if (ready()) {
        /* already received */
    } else if (__atomic_load_n(&g_state, __ATOMIC_ACQUIRE) != 0) {
        LOGW("time: server time zone %s received after the first read of the time, ignored until the next launch", a);
    } else if (offset >= -14 * 3600 && offset <= 14 * 3600 && a[0] && strlen(a) < sizeof(g_time_zone)) {
        g_offset = offset;
        strncpy(g_time_zone, a, sizeof(g_time_zone) - 1);
        __atomic_store_n(&g_ready, 1, __ATOMIC_RELEASE);
        LOGI("time: server time zone %s (%+d s)", g_time_zone, offset);
    } else {
        LOGW("time: server time zone rejected (%+d s, \"%.20s\"), \"PST\" time kept", offset, a);
    }
    (*env)->ReleaseStringUTFChars(env, abbreviation, a);
}

/* Mod.time(): null if in place, otherwise the reason (nothing is changed). */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_time(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}
