/*
 * Accounts: steps 2 and 3 of player accounts (docs/accounts-client.md § 1 to 7 of the server repository).
 * This is scripts/accounts/accounts.s rewritten in C, with the same behaviour, without code added to
 * libgame.so. Its 34 patches become fourteen hooks (ShadowHook, unique mode), a text table
 * for GameScene::getText (hook shared with language.c, bfmod.c) and four vtable
 * entries:
 *
 *  - title, support button (object 11); input, Back (object 0x67): the object test
 *    (BaseScene::isTouchObject, filtered by its return address) takes the touch and answers no,
 *    like the following tests of the same touchBegan, which have no other effect; the touchBegan
 *    wrapper then plays the sound and changes scene (input 31, title 30), then returns 1;
 *  - input: CCEditBox::setMaxLength (16 and 32 instead of 12), setReturnType(0) replaced by
 *    setInputFlag (1: no suggestions; 0: masked), setInputMode (6 instead of 2), for both
 *    creations of the fields; TextInputUtils::filterText (16 and 32); StringLabelList::
 *    changeString receives "*" for the password;
 *  - texts of the three screens: through the getText table;
 *  - TitleTransferCodeRequestScene::noticeOK: replaced, back to the title's input (31, not 866);
 *  - TransferRequest::createBody: CommonUtils::getDeviceID returns altvid (Utils::getDeviceAltVid)
 *    for the Ma5GnU0H call (fix for the fresh install, 2026-11-09);
 *  - menu: GCHandler::isUserAuthenticated is no longer called by setLayoutControl;
 *    getTextureForResource receives menu_bf_account_btn1/2.png; button 0x2717 calls
 *    account_request instead of GCHandler::setDelegate, and openGameCenterUI is no longer called;
 *  - responses and home window: MenuTopScene::checkConnectResult, HomeScene2::updateEvent,
 *    confirmAnswerYes and checkConnectResult (vtables) become account_response, reminder_update,
 *    reminder_yes and reminder_response.
 *
 * Everything is checked before hooking, and nothing stays in place on failure. A libgame.so already
 * patched by bfpatch.py --accounts is accepted as is: its byte code does the work, nothing
 * is hooked, and account_handle (shop.c) then calls that code.
 */
#include <dlfcn.h>
#include <jni.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "bfmod.h"
#include "shadowhook.h"

/* Return address of the hooked function, relative to libgame.so. ShadowHook unique mode:
 * the hook is entered by a jump, x30 is still the caller's. */
#define RET_ADDR() ((uintptr_t)__builtin_return_address(0) - g_base)

/* Return addresses (relative to the start of libgame.so) of the hooked calls. */
#define RET_SUPPORT 0x1B87C54u      /* TitleScene::touchBegan : isTouchObject(11) */
#define RET_BACK 0x1B8CAF8u         /* TitleTransferCodeInputScene::touchBegan : isTouchObject(0x67) */
#define RET_MASK_TYPING 0x1B8C50Cu /* editBoxTextChanged : changeString (password) */
#define RET_MASK_END 0x1B8C724u   /* editBoxReturn : changeString (password) */
#define RET_ALTVID 0x13ADCA4u       /* TransferRequest::createBody : getDeviceID (Ma5GnU0H) */
#define RET_AUTHENTICATED 0x17505A0u  /* MenuTopScene::setLayoutControl : isUserAuthenticated */
#define RET_DELEGATE 0x1751450u      /* MenuTopScene::touchBegan, button 0x2717 : setDelegate */
#define RET_GAME_CENTER 0x1751454u   /* same: openGameCenterUI */

#define OBJECT_SUPPORT 11
#define OBJECT_BACK 0x67
#define SCENE_TITLE 30
#define SCENE_INPUT 31
#define NOTICE_350 350
#define NOTICE_REJECTED (-4000) /* Transfer rejection */

/* GameScene: flags at +0x170 (bit 1: scene change; 2: removal; 5: request in progress;
 * 12: "connection" window), next scene at +0x1b0, isTouchEnable at +0x2f0 of the vtable. */
#define FLAGS 0x170
#define FLAG_REQUEST (1u << 5)
#define FLAG_CONNECTION (1u << 12)
#define HOME_BUSY ((1u << 1) | (1u << 2) | FLAG_REQUEST | FLAG_CONNECTION)
#define NEXT_SCENE 0x1B0
#define VTABLE_CAN_TOUCH 0x2F0

/* MARKER "an Account request of this scene is waiting for its response", in the scene's alignment
 * padding: MenuTopScene (0x350 bytes) at +0x34c, HomeScene2 (0x610) at +0x52c.
 * MenuTopScene passes its GCHandlerDelegate sub-object, at +0x338, to GCHandler::setDelegate. */
#define MARKER 0x41434354u
#define MENU_MARKER 0x34C
#define HOME_MARKER 0x52C
#define MENU_DELEGATE 0x338

/* UserInfo (0x2e0 bytes, one per process): m_codeExpireDate at +0x138; SEEN "the home window
 * was shown during this session" at +0x2dc, in the trailing padding. */
#define EXPIRY_DATE 0x138
#define SEEN_OFFSET 0x2DC
#define SEEN 0x56555052u

#define REMINDER_WINDOW 0x4153 /* id of the home Yes/No window */
#define REQUEST_SIZE 0x20   /* sizeof(TransferCodeIssueRequest) */
#define CODE_ACCOUNT_HANDLE 0x14EB228u /* account_handle in bytes (APK patched by bfpatch.py) */

static const char REMINDER_TEXT[] = "<center>Secure your account?</center><br><br>Choose a username and "
                                   "password so you can get it back on a new phone later.";

/* ---------- Game functions ---------- */

static void *(*p_userinfo)(void);
/* std::string by value: the address of a temporary of the caller (Itanium ABI). */
static void (*p_password)(void *, cxx_string *);
static void (*p_expiry_date)(void *, cxx_string *);
static void *(*p_operator_new)(size_t);
static void (*p_page_request)(void *);
static void (*p_access_php)(void *, void *);
static uint32_t (*p_check_response)(void *);
static void (*p_push_page)(void *, const cxx_string *, float, float, const cxx_string *, const cxx_string *,
                              const cxx_string *, const cxx_string *, bool, bool, bool, bool, bool);
static void (*p_confirm)(void *, int, const cxx_string *);
static uint32_t (*p_tutorial)(void *);
static void (*p_home_update)(void *);
static uint64_t (*p_home_yes)(void *, int);
static uint32_t (*p_home_response)(void *);
static uint64_t (*p_change_scene)(void *, int, bool);
static void (*p_play_ok)(void *);
static void (*p_play_cancel)(void *);
static uint64_t (*p_notice_ok)(void *, int);
static void (*p_input_flag)(void *, int);
static cxx_string (*p_altvid)(void);
static uint32_t (*p_account_handle_bytes)(void *, uint32_t);

/* Hooked functions, original (ShadowHook trampolines). */
static uint32_t (*g_object_touched)(void *, int, void *);
static uint64_t (*g_touch_title)(void *, void *, void *);
static uint64_t (*g_touch_input)(void *, void *, void *);
static void (*g_max_length)(void *, int);
static void (*g_return_type)(void *, int);
static void (*g_input_mode)(void *, int);
static cxx_string (*g_filter)(cxx_string *, int, int);
static uint64_t (*g_change_text)(void *, cxx_string *, bool);
static cxx_string (*g_identifier)(void);
static uint32_t (*g_authenticated)(void);
static void (*g_delegate)(void *);
static void (*g_game_center)(void);
static void *(*g_texture)(const cxx_string *);

static uint32_t *word(void *object, size_t offset) {
    return (uint32_t *)((uint8_t *)object + offset);
}

/* Content of a libc++ std::string: short form (byte 0 even = size × 2, characters at +1)
 * or long (size at +8, address at +0x10). */
static char *data(cxx_string *c, size_t *size) {
    uint8_t *o = (uint8_t *)c;
    if (o[0] & 1) {
        *size = (size_t)c->words[1];
        return (char *)(uintptr_t)c->words[2];
    }
    *size = o[0] >> 1;
    return (char *)o + 1;
}

/* Long std::string that points to a constant text (capacity rounded to 16 with bit 0, size,
 * address, as libc++ writes them). Only for a function that takes it by const reference
 * and copies it: it is neither modified nor freed. */
static void long_string(cxx_string *c, const char *text) {
    size_t n = strlen(text);
    c->words[0] = ((uint64_t)(n + 16) & ~(uint64_t)15) | 1;
    c->words[1] = n;
    c->words[2] = (uint64_t)(uintptr_t)text;
}

/* ---------- The Account page (menu and home) ---------- */

/* Clears the password and the expiration date of UserInfo, then sends a TransferCodeIssueRequest:
 * without a password, the server answers with the address of the Account page in the expiration date
 * (docs/accounts.md § 2.1). Nothing if a request is already in progress. */
static void account_request(void *scene, size_t offset) {
    if (*word(scene, FLAGS) & FLAG_REQUEST) return;
    void *ui = p_userinfo();
    cxx_string empty;
    short_string(&empty, "");
    p_password(ui, &empty);
    short_string(&empty, "");
    p_expiry_date(ui, &empty);
    *word(scene, offset) = MARKER;
    *word(scene, FLAGS) |= FLAG_CONNECTION; /* like OptionTransferCodeIssueRequestScene::initConnect */
    void *request = p_operator_new(REQUEST_SIZE);
    p_page_request(request);
    p_access_php(scene, request); /* the request now belongs to the HTTP connector */
}

/* The response to account_request. Error: the usual message (GameScene::checkConnectResult).
 * Success: an expiration date in http:// or https:// opens in the game's WebView (320 × 464,
 * like the Credits), with no caption or added parameter, then it is cleared (it carries the token). */
static bool handle(void *scene, uint32_t offset) {
    *word(scene, offset) = 0;
    *word(scene, FLAGS) &= ~FLAG_CONNECTION;
    if (!(p_check_response(scene) & 1)) return false;
    cxx_string *date = (cxx_string *)((uint8_t *)p_userinfo() + EXPIRY_DATE);
    size_t n;
    const char *url = data(date, &n);
    if ((n >= 7 && memcmp(url, "http://", 7) == 0) || (n >= 8 && memcmp(url, "https://", 8) == 0)) {
        /* Empty caption: an image would go through BaseScene::requestFile, which does not look at the
         * APK's assets. Booleans: setCaptionImgName(…, false), neither friendId nor os added, opaque
         * background, WebViewScene, setUrl(url, true). */
        cxx_string caption, frohun_id, frohun_info, gacha_info;
        short_string(&caption, "");
        short_string(&frohun_id, "");
        short_string(&frohun_info, "");
        short_string(&gacha_info, "");
        p_push_page(scene, date, 320.0f, 464.0f, &caption, &frohun_id, &frohun_info, &gacha_info, false,
                       false, false, false, true);
        cxx_string empty;
        short_string(&empty, "");
        p_expiry_date(p_userinfo(), &empty);
    }
    return true;
}

/* checkConnectResult entry of the MenuTopScene vtable. Without MARKER: the original (other requests
 * of the menu, for example the energy refill). */
static bool account_response(void *menu) {
    if (*word(menu, MENU_MARKER) == MARKER) return handle(menu, MENU_MARKER);
    return p_check_response(menu) & 1;
}

/* ---------- The home "Secure your account?" window ---------- */

/* updateEvent entry of the HomeScene2 vtable. The original first: the game's windows come
 * first. Then the window, once per session, if the server asked for it (expiration date "1"),
 * outside the tutorial, with the home screen idle (no scene change, no request, isTouchEnable). Otherwise,
 * the attempt resumes on the next frame. */
static void reminder_update(void *home) {
    p_home_update(home);
    uint8_t *ui = p_userinfo();
    if (*word(ui, SEEN_OFFSET) == SEEN) return;
    const uint8_t *date = ui + EXPIRY_DATE;
    if (date[0] != 2 || date[1] != '1') return; /* short string "1" */
    if (*word(home, FLAGS) & HOME_BUSY) return;
    if (*(void **)((uint8_t *)home + NEXT_SCENE)) return;
    if (p_tutorial(ui) & 1) return;
    uint32_t (*can_touch)(void *) = (*(uint32_t (***)(void *))home)[VTABLE_CAN_TOUCH / 8];
    if (!(can_touch(home) & 1)) return;
    *word(ui, SEEN_OFFSET) = SEEN; /* set before opening */
    cxx_string text;
    long_string(&text, REMINDER_TEXT);
    p_confirm(home, REMINDER_WINDOW, &text); /* ConfirmScene pushed onto the home screen */
}

/* confirmAnswerYes entry of the HomeScene2 vtable: Yes in our window opens the Account page,
 * like the menu button. No goes through HomeScene2::confirmAnswerNo, unchanged, which ignores our
 * id. */
static uint64_t reminder_yes(void *home, int window) {
    if (window != REMINDER_WINDOW) return p_home_yes(home, window);
    account_request(home, HOME_MARKER);
    return 0;
}

/* checkConnectResult entry of the HomeScene2 vtable. The original one does not show the errors of the
 * requests it does not know: handle goes through GameScene::checkConnectResult. */
static bool reminder_response(void *home) {
    if (*word(home, HOME_MARKER) == MARKER) return handle(home, HOME_MARKER);
    return p_home_response(home) & 1;
}

/* ---------- Transfer title and input: buttons ---------- */

/* Touch taken by a button: the scene whose touchBegan is in progress, and whether the button was touched.
 * Once taken, it answers no to all the following object tests of the same touchBegan, without running them. */
static void *g_touched_scene;
static int g_touch_taken;

static uint32_t object_touched(void *scene, int object, void *touch) {
    uintptr_t ret_addr = RET_ADDR();
    if (scene == g_touched_scene) {
        if (g_touch_taken) return 0;
        if ((ret_addr == RET_SUPPORT && object == OBJECT_SUPPORT) || (ret_addr == RET_BACK && object == OBJECT_BACK)) {
            if (g_object_touched(scene, object, touch) & 1) g_touch_taken = 1;
            return 0;
        }
    }
    return g_object_touched(scene, object, touch);
}

static uint64_t on_touch(uint64_t (*original)(void *, void *, void *), void *scene, void *touch, void *event,
                        void (*handler)(void *), int to_scene) {
    g_touched_scene = scene;
    g_touch_taken = 0;
    uint64_t r = original(scene, touch, event);
    int taken = g_touch_taken;
    g_touched_scene = NULL;
    g_touch_taken = 0;
    if (taken) {
        handler(scene);
        p_change_scene(scene, to_scene, false);
    }
    return r;
}

/* Title: the support button opens the transfer input (scene 31), unreachable in the original,
 * instead of gumi's help page. */
static uint64_t touch_title(void *scene, void *touch, void *event) {
    return on_touch(g_touch_title, scene, touch, event, p_play_ok, SCENE_INPUT);
}

/* Input: Back returns to the title screen (scene 30), instead of opening TitleInfoScene. */
static uint64_t touch_input(void *scene, void *touch, void *event) {
    return on_touch(g_touch_input, scene, touch, event, p_play_cancel, SCENE_TITLE);
}

/* TitleTransferCodeRequestScene::noticeOK, as in 2.19.6.0, except the scene: after a rejection of
 * Transfer or notice 350, the title input (31) instead of 866 (OptionTransferCodeInputScene,
 * the menu's input screen, outside a game). The original goes there through a tail call: hence the
 * whole replacement. */
static uint64_t notice_request(void *scene, int notice) {
    uint64_t r = p_notice_ok(scene, notice);
    if (notice == NOTICE_350 || notice == NOTICE_REJECTED) return p_change_scene(scene, SCENE_INPUT, false);
    return r;
}

/* ---------- Transfer input: fields ---------- */

/* For a call (return address) and its original value, the new one. Both fields are created
 * twice: setLayoutControl, then onSceneVisible. */
struct setting {
    uint32_t ret_addr;
    int before;
    int after;
};
/* Transfer ID: username of 3 to 16 characters or 10-digit code; password: 32. */
static const struct setting LENGTHS[] = {
    {0x1B8B204u, 12, 16}, {0x1B8B678u, 12, 32}, {0x1B8C840u, 12, 16}, {0x1B8C8E8u, 12, 32}};
/* setReturnType(0) becomes setInputFlag: 1 (Sensitive, no suggestions) for the Transfer ID, 0
 * (Password, masked) for the password. The default return type is already 0. */
static const struct setting INPUT_FLAGS[] = {
    {0x1B8B210u, 0, 1}, {0x1B8B684u, 0, 0}, {0x1B8C84Cu, 0, 1}, {0x1B8C8F4u, 0, 0}};
/* Transfer ID: single-line text keyboard (6) instead of the numeric one (2). */
static const struct setting MODES[] = {{0x1B8B21Cu, 2, 6}, {0x1B8C858u, 2, 6}};
/* editBoxTextChanged: filter on each keystroke, mode 4 (without " # ' * , < > \), truncated to the length. */
static const struct setting FILTERS[] = {{0x1B8C190u, 12, 16}, {0x1B8C3C4u, 12, 32}};
#define FILTER_MODE 4

static const struct setting *setting(const struct setting *t, size_t n, uintptr_t ret_addr, int before) {
    for (size_t i = 0; i < n; i++)
        if (t[i].ret_addr == ret_addr && t[i].before == before) return &t[i];
    return NULL;
}
#define SETTING(t, ret_addr, before) setting(t, sizeof(t) / sizeof(t[0]), ret_addr, before)

static void max_length(void *box, int length) {
    const struct setting *r = SETTING(LENGTHS, RET_ADDR(), length);
    g_max_length(box, r ? r->after : length);
}

static void return_type(void *box, int type) {
    const struct setting *r = SETTING(INPUT_FLAGS, RET_ADDR(), type);
    if (r) p_input_flag(box, r->after);
    else g_return_type(box, type);
}

static void input_mode(void *box, int mode) {
    const struct setting *r = SETTING(MODES, RET_ADDR(), mode);
    g_input_mode(box, r ? r->after : mode);
}

static cxx_string filter(cxx_string *text, int length, int mode) {
    const struct setting *r = SETTING(FILTERS, RET_ADDR(), length);
    if (r && mode == FILTER_MODE) length = r->after;
    return g_filter(text, length, mode);
}

/* StringLabelList::changeString: the label under the password field shows one star per
 * character. The text received is a temporary copy, destroyed by the caller: the password read
 * afterwards from the field is not touched. */
static uint64_t change_text(void *list, cxx_string *text, bool b) {
    uintptr_t ret_addr = RET_ADDR();
    if (ret_addr == RET_MASK_TYPING || ret_addr == RET_MASK_END) {
        size_t n;
        char *c = data(text, &n);
        memset(c, '*', n);
    }
    return g_change_text(list, text, b);
}

/* Texts: the TRANSFER_CODE_INPUT_* keys are in no table that TextManager loads.
 * getText returns as is a text it does not know; the keys stay (TRANSFER_CODE_INPUT_CODE and
 * _PASSWORD are also used by OptionTransferCodeInputScene). <br> and <center>: the game's tags. */
static const struct text_replacement TEXTS[] = {
    {0x1B8B05Cu, "TRANSFER_CODE_INPUT_CODE", "Username or Transfer ID"},
    {0x1B8B4D8u, "TRANSFER_CODE_INPUT_PASSWORD", "Password"},
    {0x1B8CC84u, "TRANSFER_CODE_INPUT_ERROR_EMPTY_CODE", "<center>Enter your username or Transfer ID."},
    {0x1B8CCF8u, "TRANSFER_CODE_INPUT_ERROR_EMPTY_PASSWORD", "<center>Enter your password."},
    {0x1B89EF8u, "TRANSFER_CODE_INPUT_CONFIRM_TEXT",
     "Transfer the account below to this device?<br>Do not play on your previous device during the transfer."},
    {0x1B8A034u, "TRANSFER_CODE_INPUT_CONFIRM_DATA", "Account to transfer"},
    {0x1B8D3D4u, "TRANSFER_CODE_INPUT_DONE_TEXT",
     "Transfer complete.<br><br>Please restart the app to play this account on this device."},
};

/* ---------- Transfer request ---------- */

/* Ma5GnU0H: the original puts CommonUtils::getDeviceID there, i.e. the advertising id that 6K7LToCD
 * already carries (all zeros if it is deleted). altvid, the installation id that the next login
 * also sends, lets the server reserve the device (docs/accounts.md § 2.6). */
static cxx_string identifier(void) {
    if (RET_ADDR() == RET_ALTVID) return p_altvid();
    return g_identifier();
}

/* ---------- Menu: Google Play becomes Account ---------- */

/* MenuTopScene::setLayoutControl: the result of isUserAuthenticated (Google Play Games, through JNI)
 * was not used. */
static uint32_t authenticated(void) {
    if (RET_ADDR() == RET_AUTHENTICATED) return 0;
    return g_authenticated();
}

/* Button 0x2717, after playOkSe: the Account page instead of setDelegate(this + 0x338), then nothing
 * instead of openGameCenterUI. */
static void delegate(void *game_delegate) {
    if (RET_ADDR() == RET_DELEGATE) {
        account_request((uint8_t *)game_delegate - MENU_DELEGATE, MENU_MARKER);
        return;
    }
    g_delegate(game_delegate);
}

static void game_center(void) {
    if (RET_ADDR() == RET_GAME_CENTER) return;
    g_game_center();
}

/* Button textures (APK assets, scripts/accounts/textures.py in the server repository). */
struct texture {
    uint32_t ret_addr;
    const char *before;
    const char *after;
};
static const struct texture TEXTURES[] = {
    {0x1750614u, "menu_googleplay_btn1.png", "menu_bf_account_btn1.png"},
    {0x175067Cu, "menu_googleplay_btn2.png", "menu_bf_account_btn2.png"},
};

static void *texture(const cxx_string *name) {
    uintptr_t ret_addr = RET_ADDR();
    for (size_t i = 0; i < sizeof(TEXTURES) / sizeof(TEXTURES[0]); i++) {
        if (ret_addr != TEXTURES[i].ret_addr) continue;
        size_t n;
        const char *c = data((cxx_string *)name, &n);
        if (n != strlen(TEXTURES[i].before) || memcmp(c, TEXTURES[i].before, n) != 0) break;
        cxx_string fresh; /* getTextureForResource takes it by const reference */
        long_string(&fresh, TEXTURES[i].after);
        return g_texture(&fresh);
    }
    return g_texture(name);
}

/* ---------- For the shop ---------- */

enum { ABSENT, IN_C, IN_BYTES };
static int g_state;

int accounts_in_place(void) {
    return g_state != ABSENT;
}

bool account_handle(void *scene, uint32_t offset) {
    if (g_state == IN_BYTES) return p_account_handle_bytes(scene, offset) & 1;
    return handle(scene, offset);
}

/* ---------- Check and setup ---------- */

/* Sites of the patches of scripts/accounts/patches.json: original bytes, or bytes written by bfpatch.py
 * --accounts (for the added code, the start of account_open and of account_handle). */
struct site {
    uint32_t address;
    uint8_t size;
    uint8_t original[32];
    uint8_t bfpatch[32];
};
static const struct site SITES[] = {
    {0x1B87C60u, 20, /* TitleScene::touchBegan: support button */
     {0x04, 0x59, 0xc2, 0x97, 0xa8, 0xc3, 0x01, 0xd1, 0xc2, 0xda, 0xc2, 0x97, 0xa8, 0x03, 0x59, 0x38, 0xa9, 0x83, 0x59, 0xf8},
     {0xe0, 0x03, 0x13, 0xaa, 0xe1, 0x03, 0x80, 0x52, 0xe2, 0x03, 0x1f, 0x2a, 0xfd, 0x2a, 0xc3, 0x97, 0x6d, 0xff, 0xff, 0x17}},
    {0x1B8CB04u, 20, /* TitleTransferCodeInputScene::touchBegan: Back */
     {0x00, 0x68, 0x80, 0x52, 0x2a, 0x04, 0xc3, 0x97, 0xf4, 0x03, 0x00, 0xaa, 0x1c, 0x77, 0xc2, 0x97, 0x21, 0x00, 0x80, 0x52},
     {0xe0, 0x03, 0x13, 0xaa, 0xc1, 0x03, 0x80, 0x52, 0xe2, 0x03, 0x1f, 0x2a, 0x54, 0x17, 0xc3, 0x97, 0x36, 0x00, 0x00, 0x14}},
    {0x1B8B1FCu, 4, {0x81, 0x01, 0x80, 0x52}, {0x01, 0x02, 0x80, 0x52}}, /* setMaxLength(12), Transfer ID */
    {0x1B8B208u, 8, {0xe1, 0x03, 0x1f, 0x2a, 0x8d, 0x90, 0xc2, 0x97}, {0x21, 0x00, 0x80, 0x52, 0x39, 0x67, 0xc3, 0x97}},
    {0x1B8B214u, 4, {0x41, 0x00, 0x80, 0x52}, {0xc1, 0x00, 0x80, 0x52}}, /* setInputMode(2) */
    {0x1B8B670u, 4, {0x81, 0x01, 0x80, 0x52}, {0x01, 0x04, 0x80, 0x52}}, /* setMaxLength(12), password */
    {0x1B8B680u, 4, {0x70, 0x8f, 0xc2, 0x97}, {0x1c, 0x66, 0xc3, 0x97}}, /* bl setReturnType */
    {0x1B8C838u, 4, {0x81, 0x01, 0x80, 0x52}, {0x01, 0x02, 0x80, 0x52}}, /* onSceneVisible: same */
    {0x1B8C844u, 8, {0xe1, 0x03, 0x1f, 0x2a, 0xfe, 0x8a, 0xc2, 0x97}, {0x21, 0x00, 0x80, 0x52, 0xaa, 0x61, 0xc3, 0x97}},
    {0x1B8C850u, 4, {0x41, 0x00, 0x80, 0x52}, {0xc1, 0x00, 0x80, 0x52}},
    {0x1B8C8E0u, 4, {0x81, 0x01, 0x80, 0x52}, {0x01, 0x04, 0x80, 0x52}},
    {0x1B8C8F0u, 4, {0xd4, 0x8a, 0xc2, 0x97}, {0x80, 0x61, 0xc3, 0x97}},
    {0x1B8C184u, 4, {0x81, 0x01, 0x80, 0x52}, {0x01, 0x02, 0x80, 0x52}}, /* filterText(…, 12, 4) */
    {0x1B8C3B8u, 4, {0x81, 0x01, 0x80, 0x52}, {0x01, 0x04, 0x80, 0x52}},
    {0x1B8C508u, 4, {0x2a, 0x78, 0xc2, 0x97}, {0x8c, 0x7b, 0xe5, 0x97}}, /* bl changeString */
    {0x1B8C720u, 4, {0xa4, 0x77, 0xc2, 0x97}, {0x06, 0x7b, 0xe5, 0x97}},
    {0x1B8B04Cu, 8, {0x41, 0x3e, 0x00, 0xd0, 0x21, 0xf0, 0x39, 0x91}, {0x01, 0xcb, 0xff, 0x90, 0x21, 0xb0, 0x0d, 0x91}}, /* keys */
    {0x1B8B4C8u, 8, {0x41, 0x3e, 0x00, 0xd0, 0x21, 0x4c, 0x3b, 0x91}, {0x01, 0xcb, 0xff, 0x90, 0x21, 0x10, 0x0e, 0x91}},
    {0x1B8CC6Cu, 12, {0x41, 0x3e, 0x00, 0xb0, 0x28, 0x00, 0x80, 0x52, 0x21, 0xe4, 0x3c, 0x91},
     {0xe1, 0xca, 0xff, 0xf0, 0x28, 0x00, 0x80, 0x52, 0x21, 0x34, 0x0e, 0x91}},
    {0x1B8CCE0u, 12, {0x41, 0x3e, 0x00, 0xb0, 0x28, 0x00, 0x80, 0x52, 0x21, 0x78, 0x3d, 0x91},
     {0xe1, 0xca, 0xff, 0xf0, 0x28, 0x00, 0x80, 0x52, 0x21, 0xe4, 0x0e, 0x91}},
    {0x1B89EE8u, 8, {0x61, 0x3e, 0x00, 0x90, 0x21, 0x6c, 0x34, 0x91}, {0x01, 0xcb, 0xff, 0xd0, 0x21, 0x58, 0x0f, 0x91}},
    {0x1B8A024u, 8, {0x41, 0x3e, 0x00, 0xf0, 0x21, 0x40, 0x35, 0x91}, {0x01, 0xcb, 0xff, 0xb0, 0x21, 0xf4, 0x10, 0x91}},
    {0x1B8D3C4u, 8, {0x41, 0x3e, 0x00, 0xb0, 0x21, 0x24, 0x10, 0x91}, {0xe1, 0xca, 0xff, 0xd0, 0x21, 0x44, 0x11, 0x91}},
    {0x1B8D83Cu, 4, {0x41, 0x6c, 0x80, 0x52}, {0xe1, 0x03, 0x80, 0x52}}, /* noticeOK: scene 866 */
    {0x13ADCA0u, 4, {0xd8, 0x15, 0xe2, 0x97}, {0xbe, 0x04, 0xee, 0x97}}, /* createBody: bl getDeviceID */
    {0x175059Cu, 4, {0x39, 0xab, 0xd4, 0x97}, {0x1f, 0x20, 0x03, 0xd5}}, /* bl isUserAuthenticated */
    {0x1751448u, 12, /* button 0x2717: add x0, x19, #0x338 ; bl setDelegate ; bl openGameCenterUI */
     {0x60, 0xe2, 0x0c, 0x91, 0x79, 0x46, 0xd4, 0x97, 0x5c, 0x21, 0xd4, 0x97},
     {0xe0, 0x03, 0x13, 0xaa, 0x0d, 0x67, 0xf6, 0x97, 0x1f, 0x20, 0x03, 0xd5}},
    {0x14EB080u, 16, {0}, /* free area of the added code: account_open */
     {0x81, 0x69, 0x80, 0x52, 0xfd, 0x7b, 0xbc, 0xa9, 0xfd, 0x03, 0x00, 0x91, 0xf3, 0x53, 0x01, 0xa9}},
    {CODE_ACCOUNT_HANDLE, 32, {0}, /* account_handle */
     {0xff, 0x43, 0x02, 0xd1, 0xfd, 0x7b, 0x05, 0xa9, 0xfd, 0x43, 0x01, 0x91, 0xf3, 0x53, 0x06, 0xa9,
      0xf5, 0x5b, 0x07, 0xa9, 0xf7, 0x63, 0x08, 0xa9, 0xf3, 0x03, 0x00, 0xaa, 0xe8, 0x03, 0x01, 0x2a}},
    {0x23533D7u, 25, "menu_googleplay_btn1.png", "menu_bf_account_btn1.png"}, /* textures */
    {0x23533F0u, 25, "menu_googleplay_btn2.png", "menu_bf_account_btn2.png"},
};
#define NUM_SITES (sizeof(SITES) / sizeof(SITES[0]))

/* What the filters depend on, outside the sites: calls whose return address is filtered, and
 * their constant arguments. */
struct expected {
    uint32_t address;
    uint8_t bytes[4];
};
static const struct expected EXPECTED[] = {
    {0x1B87C44u, {0x61, 0x01, 0x80, 0x52}}, /* mov w1, #11 (support) */
    {0x1B87C50u, {0xfc, 0xda, 0xc3, 0x97}}, /* bl isTouchObject */
    {0x1B8CAE8u, {0xe1, 0x0c, 0x80, 0x52}}, /* mov w1, #0x67 (Back) */
    {0x1B8CAF4u, {0x53, 0xc7, 0xc3, 0x97}}, /* bl isTouchObject */
    {0x1B8B200u, {0x2c, 0x8e, 0xc3, 0x97}}, /* bl setMaxLength */
    {0x1B8B674u, {0x0f, 0x8d, 0xc3, 0x97}},
    {0x1B8C83Cu, {0x9d, 0x88, 0xc3, 0x97}},
    {0x1B8C8E4u, {0x73, 0x88, 0xc3, 0x97}},
    {0x1B8B67Cu, {0xe1, 0x03, 0x1f, 0x2a}}, /* mov w1, wzr (setReturnType) */
    {0x1B8C8ECu, {0xe1, 0x03, 0x1f, 0x2a}},
    {0x1B8B218u, {0x56, 0x35, 0xc2, 0x97}}, /* bl setInputMode */
    {0x1B8C854u, {0xc7, 0x2f, 0xc2, 0x97}},
    {0x1B8C188u, {0x82, 0x00, 0x80, 0x52}}, /* mov w2, #4 ; bl filterText */
    {0x1B8C18Cu, {0x19, 0x52, 0xc3, 0x97}},
    {0x1B8C3BCu, {0x82, 0x00, 0x80, 0x52}},
    {0x1B8C3C0u, {0x8c, 0x51, 0xc3, 0x97}},
    {0x1B8B058u, {0x36, 0x4d, 0xc2, 0x97}}, /* bl getText */
    {0x1B8B4D4u, {0x17, 0x4c, 0xc2, 0x97}},
    {0x1B8CC80u, {0x2c, 0x46, 0xc2, 0x97}},
    {0x1B8CCF4u, {0x0f, 0x46, 0xc2, 0x97}},
    {0x1B89EF4u, {0x8f, 0x51, 0xc2, 0x97}},
    {0x1B8A030u, {0x40, 0x51, 0xc2, 0x97}},
    {0x1B8D3D0u, {0x58, 0x44, 0xc2, 0x97}},
    {0x1B8D824u, {0x33, 0x0d, 0xc2, 0x97}}, /* noticeOK: bl GameScene::noticeOK */
    {0x1B8D828u, {0x9f, 0x7a, 0x05, 0x71}}, /* cmp w20, #350 */
    {0x1B8D830u, {0x9f, 0x82, 0x3e, 0x31}}, /* cmn w20, #4000 */
    {0x1B8D844u, {0xe2, 0x03, 0x1f, 0x2a}}, /* mov w2, wzr */
    {0x1B8D84Cu, {0x05, 0x14, 0xc3, 0x17}}, /* b changeSceneWithSceneID(int, bool) */
    {0x1750610u, {0x28, 0x91, 0xd4, 0x97}}, /* bl getTextureForResource */
    {0x1750678u, {0x0e, 0x91, 0xd4, 0x97}},
};

/* Vtable entries: the original function (R_AARCH64_ABS64), or the byte code from bfpatch.py. */
struct entry {
    uint32_t address;
    const char *symbol;
    void *replacement;
    uint32_t bfpatch;
};
static const struct entry ENTRIES[] = {
    {0x278C380u, "_ZN9GameScene18checkConnectResultEv", (void *)account_response, 0x14EB1ECu}, /* MenuTopScene */
    {0x2783500u, "_ZN10HomeScene211updateEventEv", (void *)reminder_update, 0x14EB110u},          /* HomeScene2 */
    {0x27834A8u, "_ZN10HomeScene216confirmAnswerYesEi", (void *)reminder_yes, 0x14EB1D4u},
    {0x2783468u, "_ZN10HomeScene218checkConnectResultEv", (void *)reminder_response, 0x14EB20Cu},
};
#define NUM_ENTRIES (sizeof(ENTRIES) / sizeof(ENTRIES[0]))

/* Hooked functions and their original start, which ShadowHook rewrites. The 4-byte ones (a branch
 * or a ret) only get a 4-byte branch (symbol size respected). */
struct interception {
    const char *symbol;
    void *replacement;
    void **original;
    uint8_t size;
    uint8_t start[16];
};
static const struct interception INTERCEPTIONS[] = {
    {"_ZN9BaseScene13isTouchObjectEiPN7cocos2d7CCTouchE", (void *)object_touched, (void **)&g_object_touched, 16,
     {0xe3, 0x03, 0x1f, 0x2a, 0xe4, 0x03, 0x1f, 0x2a, 0xe5, 0x03, 0x1f, 0x2a, 0xe6, 0x03, 0x1f, 0x2a}},
    {"_ZN10TitleScene10touchBeganEPN7cocos2d7CCTouchEPNS0_7CCEventE", (void *)touch_title,
     (void **)&g_touch_title, 16,
     {0xfc, 0x0f, 0x1a, 0xf8, 0xfa, 0x67, 0x01, 0xa9, 0xf8, 0x5f, 0x02, 0xa9, 0xf6, 0x57, 0x03, 0xa9}},
    {"_ZN27TitleTransferCodeInputScene10touchBeganEPN7cocos2d7CCTouchEPNS0_7CCEventE", (void *)touch_input,
     (void **)&g_touch_input, 16,
     {0xff, 0x03, 0x04, 0xd1, 0xe9, 0x23, 0x0a, 0x6d, 0xf9, 0x5b, 0x00, 0xf9, 0xf8, 0x5f, 0x0c, 0xa9}},
    {"_ZN29TitleTransferCodeRequestScene8noticeOKEi", (void *)notice_request, NULL, 16,
     {0xf4, 0x4f, 0xbe, 0xa9, 0xfd, 0x7b, 0x01, 0xa9, 0xfd, 0x43, 0x00, 0x91, 0xf4, 0x03, 0x01, 0x2a}},
    {"_ZN7cocos2d9extension9CCEditBox12setMaxLengthEi", (void *)max_length, (void **)&g_max_length, 16,
     {0xe8, 0x03, 0x00, 0xaa, 0x00, 0x28, 0x41, 0xf9, 0x01, 0xa9, 0x02, 0xb9, 0x80, 0x00, 0x00, 0xb4}},
    {"_ZN7cocos2d9extension9CCEditBox13setReturnTypeENS0_18KeyboardReturnTypeE", (void *)return_type,
     (void **)&g_return_type, 16,
     {0x00, 0x28, 0x41, 0xf9, 0x80, 0x00, 0x00, 0xb4, 0x08, 0x00, 0x40, 0xf9, 0x02, 0x25, 0x40, 0xf9}},
    {"_ZN7cocos2d9extension9CCEditBox12setInputModeENS0_16EditBoxInputModeE", (void *)input_mode,
     (void **)&g_input_mode, 16,
     {0xe8, 0x03, 0x00, 0xaa, 0x00, 0x28, 0x41, 0xf9, 0x01, 0x61, 0x02, 0xb9, 0x80, 0x00, 0x00, 0xb4}},
    {"_ZN14TextInputUtils10filterTextENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEiNS_9TEXT_MODEE",
     (void *)filter, (void **)&g_filter, 16,
     {0xff, 0x83, 0x02, 0xd1, 0xfc, 0x6f, 0x04, 0xa9, 0xfa, 0x67, 0x05, 0xa9, 0xf8, 0x5f, 0x06, 0xa9}},
    {"_ZN15StringLabelList12changeStringENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb",
     (void *)change_text, (void **)&g_change_text, 16,
     {0xff, 0x43, 0x03, 0xd1, 0xfa, 0x67, 0x08, 0xa9, 0xf8, 0x5f, 0x09, 0xa9, 0xf6, 0x57, 0x0a, 0xa9}},
    {"_ZN11CommonUtils11getDeviceIDEv", (void *)identifier, (void **)&g_identifier, 4,
     {0x07, 0x10, 0xf2, 0x17}}, /* b getDeviceAdvertisingID */
    {"_ZN9GCHandler19isUserAuthenticatedEv", (void *)authenticated, (void **)&g_authenticated, 16,
     {0xff, 0x03, 0x02, 0xd1, 0xf4, 0x4f, 0x06, 0xa9, 0xfd, 0x7b, 0x07, 0xa9, 0xfd, 0xc3, 0x01, 0x91}},
    {"_ZN9GCHandler11setDelegateEP17GCHandlerDelegate", (void *)delegate, (void **)&g_delegate, 4,
     {0xc0, 0x03, 0x5f, 0xd6}}, /* ret */
    {"_ZN9GCHandler16openGameCenterUIEv", (void *)game_center, (void **)&g_game_center, 4,
     {0x5d, 0xac, 0xf8, 0x17}}, /* b openGameCenterAchievements */
    {"_ZN9BaseScene21getTextureForResourceERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE",
     (void *)texture, (void **)&g_texture, 4, {0xbd, 0xa4, 0xf0, 0x17}}, /* b CommonUtils::getTextureForResource */
};
#define NUM_INTERCEPTIONS (sizeof(INTERCEPTIONS) / sizeof(INTERCEPTIONS[0]))

static char g_reason[128];

static const char *resolve(void) {
    RESOLVE(p_userinfo, "_ZN8UserInfo6sharedEv");
    RESOLVE(p_password, "_ZN8UserInfo11setPasswordENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE");
    RESOLVE(p_expiry_date, "_ZN8UserInfo17setCodeExpireDateENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE");
    /* the one from the game's libc++_shared.so, which will free the request */
    RESOLVE(p_operator_new, "_Znwm");
    RESOLVE(p_page_request, "_ZN24TransferCodeIssueRequestC1Ev");
    RESOLVE(p_access_php, "_ZN9GameScene9accessPhpEP11RequestData");
    RESOLVE(p_check_response, "_ZN9GameScene18checkConnectResultEv");
    RESOLVE(p_push_page, "_ZN9GameScene16pushWebViewSceneERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEffS8_S8_S8_S8_bbbbb");
    RESOLVE(p_confirm, "_ZN9GameScene18changeConfirmSceneEiRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE");
    RESOLVE(p_tutorial, "_ZN8UserInfo13isTutoPlayingEv");
    RESOLVE(p_home_update, "_ZN10HomeScene211updateEventEv");
    RESOLVE(p_home_yes, "_ZN10HomeScene216confirmAnswerYesEi");
    RESOLVE(p_home_response, "_ZN10HomeScene218checkConnectResultEv");
    RESOLVE(p_change_scene, "_ZN9GameScene22changeSceneWithSceneIDEib");
    RESOLVE(p_play_ok, "_ZN9GameScene8playOkSeEv");
    RESOLVE(p_play_cancel, "_ZN9GameScene12playCancelSeEv");
    RESOLVE(p_notice_ok, "_ZN9GameScene8noticeOKEi");
    RESOLVE(p_input_flag, "_ZN7cocos2d9extension9CCEditBox12setInputFlagENS0_16EditBoxInputFlagE");
    RESOLVE(p_altvid, "_ZN5Utils15getDeviceAltVidEv");
    return NULL;
}

/* Returns 1 if the slot holds the bfpatch.py bytes, 0 if it holds the original ones, -1 otherwise. */
static int site_state(const struct site *s) {
    const uint8_t *here = (const uint8_t *)(g_base + s->address);
    if (memcmp(here, s->bfpatch, s->size) == 0) return 1;
    if (memcmp(here, s->original, s->size) == 0) return 0;
    return -1;
}

static int entry_state(const struct entry *e, uint64_t *original) {
    uint64_t current;
    memcpy(&current, (const void *)(g_base + e->address), sizeof(current));
    *original = (uint64_t)(uintptr_t)dlsym(g_game, e->symbol);
    if (current == g_base + e->bfpatch) return 1;
    if (*original && current == *original) return 0;
    return -1;
}

static const char *install(void) {
    if (g_state != ABSENT) return NULL;
    if (!identify_game()) return "libgame.so missing or of another version";
    if (!SHADOWHOOK_IS_UNIQUE_MODE) return "ShadowHook not in unique mode";

    size_t bfpatch = 0;
    for (size_t i = 0; i < NUM_SITES; i++) {
        int e = site_state(&SITES[i]);
        if (e < 0) {
            snprintf(g_reason, sizeof(g_reason), "unexpected bytes at %#x", SITES[i].address);
            return g_reason;
        }
        bfpatch += (size_t)e;
    }
    uint64_t originals[NUM_ENTRIES];
    for (size_t i = 0; i < NUM_ENTRIES; i++) {
        int e = entry_state(&ENTRIES[i], &originals[i]);
        if (e < 0) {
            snprintf(g_reason, sizeof(g_reason), "unexpected vtable at %#x", ENTRIES[i].address);
            return g_reason;
        }
        bfpatch += (size_t)e;
    }
    if (bfpatch == NUM_SITES + NUM_ENTRIES) {
        *(void **)&p_account_handle_bytes = (void *)(g_base + CODE_ACCOUNT_HANDLE);
        g_state = IN_BYTES;
        LOGI("accounts: bfpatch.py patches already in libgame.so, nothing to hook");
        return NULL;
    }
    if (bfpatch) return "bfpatch.py --accounts patches incomplete";
    for (size_t i = 0; i < sizeof(EXPECTED) / sizeof(EXPECTED[0]); i++) {
        if (memcmp((const void *)(g_base + EXPECTED[i].address), EXPECTED[i].bytes, 4) != 0) {
            snprintf(g_reason, sizeof(g_reason), "unexpected bytes at %#x", EXPECTED[i].address);
            return g_reason;
        }
    }
    const char *error = resolve();
    if (error) return error;
    void *functions[NUM_INTERCEPTIONS];
    for (size_t i = 0; i < NUM_INTERCEPTIONS; i++) {
        functions[i] = dlsym(g_game, INTERCEPTIONS[i].symbol);
        if (!functions[i]) return "symbol not found (hooked function)";
        if (memcmp(functions[i], INTERCEPTIONS[i].start, INTERCEPTIONS[i].size) != 0) {
            snprintf(g_reason, sizeof(g_reason), "unexpected start of the function at %#lx",
                     (unsigned long)((uintptr_t)functions[i] - g_base));
            return g_reason;
        }
    }

    /* All or nothing: a failure removes what is already in place. */
    error = texts_add(TEXTS, sizeof(TEXTS) / sizeof(TEXTS[0]));
    if (error) return error;
    void *stubs[NUM_INTERCEPTIONS];
    size_t installed = 0;
    for (; installed < NUM_INTERCEPTIONS; installed++) {
        stubs[installed] = shadowhook_hook_sym_addr(functions[installed], INTERCEPTIONS[installed].replacement,
                                                INTERCEPTIONS[installed].original);
        if (!stubs[installed]) {
            snprintf(g_reason, sizeof(g_reason), "%#lx: %s", (unsigned long)((uintptr_t)functions[installed] - g_base),
                     shadowhook_to_errmsg(shadowhook_get_errno()));
            break;
        }
    }
    size_t written = 0;
    if (installed == NUM_INTERCEPTIONS) {
        for (; written < NUM_ENTRIES; written++) {
            if (!write_pointer(g_base + ENTRIES[written].address, (uint64_t)(uintptr_t)ENTRIES[written].replacement)) {
                snprintf(g_reason, sizeof(g_reason), "mprotect rejected at %#x", ENTRIES[written].address);
                break;
            }
        }
        if (written == NUM_ENTRIES) {
            g_state = IN_C;
            return NULL;
        }
    }
    while (written > 0) {
        written--;
        write_pointer(g_base + ENTRIES[written].address, originals[written]);
    }
    while (installed > 0) shadowhook_unhook(stubs[--installed]);
    texts_remove(TEXTS);
    return g_reason;
}

/* Mod.accounts(): null if the accounts are in place, otherwise the reason; nothing is changed on
 * a mismatch. */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_accounts(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}
