/*
 * Vortex plates without a time limit (server deviation E57, docs/intended-deviations.md).
 *
 * The bottom right of a Vortex banner is a gold, silver or red frame painted into the art. The
 * game writes the time left in it ("Remaining: 3 Days") when the PermitPlace row of the dungeon
 * carries one (qY49LBjw), and leaves the frame empty otherwise. The server now marks the rows of
 * the dungeons that never close and whose banner has an empty frame: their period text
 * (s2gM3deu, which the game draws only for Frontier Hunter and Frontier Gate dungeons) starts
 * with "∞". This mod writes that text in the frame instead of leaving it empty.
 *
 * Two places draw the frame, each in the same way:
 *   - DungeonSPSelectScene2::setDungeonList, a dungeon banner;
 *   - AreaSPSelectScene::setDetailList, the tile of an area with a single dungeon.
 * Each calls PermitPlaceInfo::getRemainingTime, draws nothing below one second, and otherwise
 * builds the text and hands it to StringLabel::changeString (label in the cache) or to
 * StringLabel::init. The mod hooks the three functions and acts only at these call sites,
 * recognised by their return address in libgame 2.19.6.0 (identify_game):
 *   - getRemainingTime: when the time is below one second and the period text starts with
 *     "∞", it keeps the text for this thread and answers two days, so that the game goes on
 *     and builds the label;
 *   - changeString and init: the label of that call site gets the kept text.
 * A client without the mod, or a server without the deviation, leaves the frame empty as before.
 */

#include <dlfcn.h>
#include <jni.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "bfmod.h"
#include "shadowhook.h"

static const char SYM_REMAINING[] = "_ZN15PermitPlaceInfo16getRemainingTimeEv";
static const char SYM_PERIOD[] = "_ZN15PermitPlaceInfo13getPeriodTextEv";
static const char SYM_CHANGE[] = "_ZN11StringLabel12changeStringEPKc";
static const char SYM_INIT[] = "_ZN11StringLabel4initEPKcffN7cocos2d10_ccColor3BEii";

/* getPeriodText: add x1, x0, #0x60; mov x0, x8; b <string copy>: the text is at +0x60. */
static const uint8_t CODE_PERIOD[8] = {0x01, 0x80, 0x01, 0x91, 0xe0, 0x03, 0x08, 0xaa};
#define PERIOD_OFFSET 0x60

/* Return addresses (libgame offsets) of the calls, one place after the other. */
struct place {
    uint32_t remaining; /* bl PermitPlaceInfo::getRemainingTime + 4 */
    uint32_t change;    /* bl StringLabel::changeString + 4 */
    uint32_t init;      /* bl StringLabel::init + 4 */
};
static const struct place PLACES[] = {
    {0x1846160, 0x1846a50, 0x1846a9c}, /* DungeonSPSelectScene2::setDungeonList */
    {0x1839b04, 0x1839d88, 0x1839dd4}, /* AreaSPSelectScene::setDetailList */
};
#define NPLACES (sizeof(PLACES) / sizeof(PLACES[0]))

/* What the game takes for "two days": the label branch that it builds for any time >= 1 day. */
#define NO_LIMIT_SECONDS (2 * 86400)

typedef struct {
    uint8_t r, g, b;
} color3b;

static int (*p_remaining)(void *);
static void (*p_change)(void *, const char *);
static uint64_t (*p_init)(void *, const char *, float, float, color3b, int, int);

/* The place whose label gets t_text (index + 1), 0: none. */
static __thread unsigned t_place;
static __thread char t_text[48];

static char g_reason[96];
static unsigned g_told;

static uintptr_t ret_addr(void *lr) {
    return (uintptr_t)lr - g_base;
}

/* The bytes of a libc++ std::string (short or long form). */
static const char *string_bytes(const cxx_string *s, size_t *n) {
    const uint8_t *o = (const uint8_t *)s;
    if (o[0] & 1) {
        *n = (size_t)s->words[1];
        return (const char *)(uintptr_t)s->words[2];
    }
    *n = o[0] >> 1;
    return (const char *)o + 1;
}

static int remaining(void *info) {
    int left = p_remaining(info);
    uintptr_t ret = ret_addr(__builtin_return_address(0));
    for (unsigned i = 0; i < NPLACES; i++) {
        if (ret != PLACES[i].remaining) continue;
        t_place = 0;
        if (left >= 1 || !info) break;
        size_t n;
        const char *text = string_bytes((const cxx_string *)((uint8_t *)info + PERIOD_OFFSET), &n);
        if (n < 3 || n >= sizeof(t_text) || memcmp(text, "\xe2\x88\x9e", 3) != 0) break;
        memcpy(t_text, text, n);
        t_text[n] = 0;
        t_place = i + 1;
        if (g_told < 3) {
            g_told++;
            LOGI("plate: \"%s\" written in a frame without a time limit", t_text);
        }
        return NO_LIMIT_SECONDS;
    }
    return left;
}

/* The kept text if this call is the label of the kept place, otherwise text. */
static const char *label_text(uintptr_t ret, const char *text, int init) {
    if (!t_place) return text;
    const struct place *p = &PLACES[t_place - 1];
    if (ret != (init ? p->init : p->change)) return text;
    t_place = 0;
    return t_text;
}

static void change(void *label, const char *text) {
    p_change(label, label_text(ret_addr(__builtin_return_address(0)), text, 0));
}

static uint64_t init(void *label, const char *text, float w, float h, color3b c, int a, int b) {
    return p_init(label, label_text(ret_addr(__builtin_return_address(0)), text, 1), w, h, c, a, b);
}

/* True if the instruction before libgame+ret is a "bl". */
static int after_bl(uint32_t ret) {
    uint32_t word;
    memcpy(&word, (const void *)(g_base + ret - 4), 4);
    return (word & 0xfc000000u) == 0x94000000u;
}

static const char *hook(const char *sym, void *proxy, void **orig) {
    if (!shadowhook_hook_sym_name(LIBGAME, sym, proxy, orig)) {
        snprintf(g_reason, sizeof(g_reason), "%s: %s", sym, shadowhook_to_errmsg(shadowhook_get_errno()));
        return g_reason;
    }
    return NULL;
}

static const char *install(void) {
    if (!identify_game()) return "unexpected libgame.so";
    void *period = dlsym(g_game, SYM_PERIOD);
    if (!period || !dlsym(g_game, SYM_REMAINING) || !dlsym(g_game, SYM_CHANGE) || !dlsym(g_game, SYM_INIT)) {
        return "symbol not found";
    }
    if (memcmp(period, CODE_PERIOD, sizeof(CODE_PERIOD)) != 0) return "unexpected getPeriodText";
    for (unsigned i = 0; i < NPLACES; i++) {
        if (!after_bl(PLACES[i].remaining) || !after_bl(PLACES[i].change) || !after_bl(PLACES[i].init)) {
            return "unexpected call site";
        }
    }
    /* the labels first: without getRemainingTime, they never change a text */
    const char *error = hook(SYM_CHANGE, (void *)change, (void **)&p_change);
    if (!error) error = hook(SYM_INIT, (void *)init, (void **)&p_init);
    if (!error) error = hook(SYM_REMAINING, (void *)remaining, (void **)&p_remaining);
    return error;
}

/* Mod.plate(): null if in place, otherwise the reason. */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_plate(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}
