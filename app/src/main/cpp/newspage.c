/*
 * The News page on tall screens.
 *
 * WebViewScene::createWebView (the News, the event pages) places its page at y = 44 on a
 * screen up to 1.9 times as tall as it is wide, and at y = 84 above that, in units of 1/320 of
 * the screen width from the top of the screen. The game draws a 320 × 568 picture centred on
 * the screen, and the page belongs 44 below that picture's top (-GameLayer::getOffsetY, the top
 * of its 320 × 480 core): (height - 568) / 2 + 44. 44 is exact on a 16:9 screen and 84 nearly
 * so on a 2:1 one (80); on a 904 × 2316 screen it is 170, and the page came out about 240 px
 * too high, covering the popup's title and leaving a grey band at its bottom.
 *
 * The mod hooks LayerWebView::setView, which sends the page's rectangle to Java
 * (Cocos2dxActivity.showWebView), and acts only when createWebView calls it (return address in
 * libgame 2.19.6.0, identify_game) with the y of 84: that y becomes the formula above, with the
 * size of the OpenGL view as createWebView reads it (CCDirector, view at +0x50, getFrameSize in
 * its method table at +0x38, width and height at +0x18 of the CCSize). Below 1.9 (y = 44), nothing changes.
 */

#include <dlfcn.h>
#include <jni.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "bfmod.h"
#include "shadowhook.h"

static const char SYM_SET_VIEW[] = "_ZN12LayerWebView7setViewEv";
static const char SYM_OFFSET_Y[] = "_ZN9GameLayer10getOffsetYEv";
static const char SYM_DIRECTOR[] = "_ZN7cocos2d10CCDirector14sharedDirectorEv";
static const char SYM_SET_POSITION[] = "_ZN12LayerWebView14setWinPositionEff";

/* bl LayerWebView::setView + 4, in WebViewScene::createWebView */
#define RET_CREATE_WEB_VIEW 0x1b632a8u
/* LayerWebView::setWinPosition: str s0, [x0, #0x188]; str s1, [x0, #0x18c]: y at +0x18c */
static const uint8_t CODE_SET_POSITION[8] = {0x00, 0x88, 0x01, 0xbd, 0x01, 0x8c, 0x01, 0xbd};
#define Y_OFFSET 0x18c
#define TALL_SCREEN_Y 84.0f

static void (*p_set_view)(void *);
static float (*p_offset_y)(void);
static void *(*p_director)(void);

/* Height of the screen in units of 1/320 of its width, 0 if unknown. */
static float screen_units(void) {
    void *director = p_director();
    if (!director) return 0;
    void *view = *(void **)((uint8_t *)director + 0x50);
    if (!view) return 0;
    const uint8_t *(*frame_size)(void *) = (*(const uint8_t *(***)(void *))view)[0x38 / 8];
    const uint8_t *object = frame_size(view);
    if (!object) return 0;
    /* this CCSize is a CCObject: width and height follow it, at +0x18 and +0x1c */
    const float *size = (const float *)(object + 0x18);
    if (size[0] <= 0) return 0;
    return size[1] * 320.0f / size[0];
}

static char g_reason[96];
static unsigned g_told;

static void set_view(void *layer) {
    uintptr_t ret = (uintptr_t)__builtin_return_address(0) - g_base;
    if (ret == RET_CREATE_WEB_VIEW && layer) {
        float *y = (float *)((uint8_t *)layer + Y_OFFSET);
        float units = screen_units();
        float top = (units > 568.0f ? (units - 568.0f) / 2.0f : 0.0f) - p_offset_y();
        if (*y == TALL_SCREEN_Y && units > 0 && top > 0) {
            if (g_told < 3) {
                g_told++;
                LOGI("newspage: page moved from y %.0f to y %.0f (screen %.0f units high)", *y, top, units);
            }
            *y = top;
        }
    }
    p_set_view(layer);
}

static const char *install(void) {
    if (!identify_game()) return "unexpected libgame.so";
    void *set_position = dlsym(g_game, SYM_SET_POSITION);
    *(void **)&p_offset_y = dlsym(g_game, SYM_OFFSET_Y);
    *(void **)&p_director = dlsym(g_game, SYM_DIRECTOR);
    if (!set_position || !p_offset_y || !p_director || !dlsym(g_game, SYM_SET_VIEW)) return "symbol not found";
    if (memcmp(set_position, CODE_SET_POSITION, sizeof(CODE_SET_POSITION)) != 0) {
        return "unexpected setWinPosition";
    }
    uint32_t word;
    memcpy(&word, (const void *)(g_base + RET_CREATE_WEB_VIEW - 4), 4);
    if ((word & 0xfc000000u) != 0x94000000u) return "unexpected call site";
    if (!shadowhook_hook_sym_name(LIBGAME, SYM_SET_VIEW, (void *)set_view, (void **)&p_set_view)) {
        snprintf(g_reason, sizeof(g_reason), "setView: %s", shadowhook_to_errmsg(shadowhook_get_errno()));
        return g_reason;
    }
    return NULL;
}

/* Mod.newsPage(): null if in place, otherwise the reason. */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_newsPage(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}
