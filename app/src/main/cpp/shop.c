/*
 * Shop: the Gems button of the Shop menu (ShopTopScene, scene 700) opens the server's shop page
 * in the game's WebView, instead of the Google Play gem shop (ShopBuyCoinScene,
 * scene 705), empty on a private server. It is scripts/shop/shop.s of the server repository
 * (docs/accounts-client.md § 9) rewritten in C, with the same behaviour, without code added to libgame.so:
 *
 *  - Gems: ShopTopScene::touchBegan plays playOkSe, then calls changeSceneWithSceneID(705) at
 *    0x1ad6894, a call shared by all its buttons. GameScene::changeSceneWithSceneID(int) is
 *    intercepted (ShadowHook); that call, and only that one (return address 0x1ad6898, scene 705),
 *    becomes shop_open. touchBegan stays intact and returns 1 as before.
 *    ShadowHook 2.x instruction interception would not allow it: the intercepted
 *    instruction always runs afterwards (pc cannot be changed), and so does the call to scene 705.
 *  - Response: the checkConnectResult entry of ShopTopScene's vtable (originally
 *    GameScene::checkConnectResult, shared by all scenes) points to shop_response.
 *
 * Requires accounts (accounts.c): shop_response calls account_handle, in C, or its code as bytes
 * in a libgame.so patched by bfpatch.py --accounts.
 *
 * The password the button sends: "#shop" to a server of contract 2 or later, "#boutique" otherwise
 * (docs/push-notifications.md § 3.4 of the server repository). A server of contract 2 accepts both
 * words for good; an older one only knows "#boutique". The client learns the contract from
 * GET /bf/push/config (bfclient.push.Push), which it reads only when push notifications are on; the
 * Java side passes it here (Mod.serverContract), with the value seen at the previous launch first,
 * then the fresh one as soon as the server answers. Until a contract of 2 or more has been seen, the
 * button sends "#boutique", which every server with a shop accepts.
 */
#include <dlfcn.h>
#include <jni.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "bfmod.h"
#include "shadowhook.h"

/* Locations in libgame.so (addresses relative to the start of the library). */
#define SITE_GEMS 0x1AD6738u       /* touchBegan, Gems button: "mov w1, #705 ; b 0x1ad6890" */
#define SCENE_CALL 0x1AD6890u     /* "mov x0, x19 ; bl changeSceneWithSceneID(int)" */
#define RET_SCENE_CALL 0x1AD6898u
#define VTABLE_RESPONSE 0x27CFBF0u  /* _ZTV12ShopTopScene + 0x10 + 0x310 : checkConnectResult */
#define BFPATCH_RESPONSE 0x1360130u /* shop_response as bytes (APK patched by bfpatch.py --shop) */

#define SCENE_GEM_PURCHASE 705

/* GameScene: flags at +0x170 (bit 5: request in progress; bit 12: "connection" window).
 * MARKER of --accounts in ShopTopScene's padding (0x350 bytes, members up to +0x348):
 * "a shop request is waiting for its response". */
#define FLAGS 0x170
#define FLAG_REQUEST (1u << 5)
#define FLAG_CONNECTION (1u << 12)
#define MARKER_OFFSET 0x34C
#define MARKER 0x41434354u

/* Expected bytes, original or written by bfpatch.py --shop ("bl 0x1360090 ; b 0x1ad6898"). */
static const uint8_t SITE_ORIGINAL[8] = {0x21, 0x58, 0x80, 0x52, 0x55, 0x00, 0x00, 0x14};
static const uint8_t SITE_BFPATCH[8] = {0x56, 0x26, 0xe2, 0x97, 0x57, 0x00, 0x00, 0x14};
static const uint8_t ORIGINAL_CALL[8] = {0xe0, 0x03, 0x13, 0xaa, 0x4b, 0x1e, 0xc5, 0x97};
/* Start of GameScene::changeSceneWithSceneID(int), which ShadowHook rewrites. */
static const uint8_t ORIGINAL_CHANGE[16] = {0xf3, 0x0f, 0x1e, 0xf8, 0xfd, 0x7b, 0x01, 0xa9,
                                            0xfd, 0x43, 0x00, 0x91, 0xf3, 0x03, 0x00, 0xaa};

/* Game functions. A std::string passed by value is passed by the address of a temporary, which
 * the caller destroys (Itanium ABI): ours are short, without heap, nothing to free. */
static void *(*p_userinfo)(void);
static void (*p_set_password)(void *, cxx_string *);
static void (*p_set_code_expire)(void *, cxx_string *);
static void *(*p_operator_new)(size_t);
static void (*p_tci_request)(void *);
static void (*p_access_php)(void *, void *);
static bool (*p_check_connect)(void *);
static uint64_t (*g_change_scene_original)(void *, int);

static uint32_t *word(void *scene, size_t offset) {
    return (uint32_t *)((uint8_t *)scene + offset);
}

/* The server's contract (Mod.serverContract); 1 until the Java side has seen another one. */
static int g_contract = 1;

/* Gems button: account_request of --accounts, with the password "#shop" or "#boutique" (the client
 * cannot type "#"). The Go server answers with the page's address in the expiry date; a
 * server that does not know the word rejects it as an invalid password. */
static void shop_open(void *scene) {
    if (*word(scene, FLAGS) & FLAG_REQUEST) return;
    void *ui = p_userinfo();
    cxx_string tmp;
    short_string(&tmp, __atomic_load_n(&g_contract, __ATOMIC_RELAXED) >= 2 ? "#shop" : "#boutique");
    p_set_password(ui, &tmp);
    short_string(&tmp, "");
    p_set_code_expire(ui, &tmp);
    *word(scene, MARKER_OFFSET) = MARKER;
    *word(scene, FLAGS) |= FLAG_CONNECTION;
    void *request = p_operator_new(0x20); /* sizeof(TransferCodeIssueRequest) */
    p_tci_request(request);
    p_access_php(scene, request); /* the request now belongs to the HTTP connector */
}

/* checkConnectResult entry of ShopTopScene's vtable. Without MARKER: the original (other requests
 * of the menu). With it: account_handle (MARKER and bit 12 cleared, error shown, or page opened),
 * then the password removed from UserInfo, success or error. */
static bool shop_response(void *scene) {
    if (*word(scene, MARKER_OFFSET) != MARKER) return p_check_connect(scene);
    bool result = account_handle(scene, MARKER_OFFSET);
    cxx_string empty;
    short_string(&empty, "");
    p_set_password(p_userinfo(), &empty);
    return result;
}

/* GameScene::changeSceneWithSceneID(int). ShadowHook unique mode (JNI_OnLoad): it is entered through
 * a jump, x30 is still the caller's return address. */
static uint64_t change_scene(void *scene, int id) {
    if (id == SCENE_GEM_PURCHASE && (uintptr_t)__builtin_return_address(0) == g_base + RET_SCENE_CALL) {
        shop_open(scene);
        return 0;
    }
    return g_change_scene_original(scene, id);
}

static int g_in_place;

static const char *install(void) {
    if (g_in_place) return NULL;
    if (!identify_game()) return "libgame.so missing or of another version";
    if (!SHADOWHOOK_IS_UNIQUE_MODE) return "ShadowHook not in unique mode";
    RESOLVE(p_userinfo, "_ZN8UserInfo6sharedEv");
    RESOLVE(p_set_password, "_ZN8UserInfo11setPasswordENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE");
    RESOLVE(p_set_code_expire, "_ZN8UserInfo17setCodeExpireDateENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE");
    /* the one from the game's libc++_shared.so, which will free the request */
    RESOLVE(p_operator_new, "_Znwm");
    RESOLVE(p_tci_request, "_ZN24TransferCodeIssueRequestC1Ev");
    RESOLVE(p_access_php, "_ZN9GameScene9accessPhpEP11RequestData");
    RESOLVE(p_check_connect, "_ZN9GameScene18checkConnectResultEv");
    void *change;
    RESOLVE(change, "_ZN9GameScene22changeSceneWithSceneIDEi");

    /* Everything is checked before writing. With an APK already patched by bfpatch.py, the button goes through
     * the code added as bytes and the interception has no effect. */
    const uint8_t *site = (const uint8_t *)(g_base + SITE_GEMS);
    if (memcmp(site, SITE_ORIGINAL, sizeof(SITE_ORIGINAL)) != 0 && memcmp(site, SITE_BFPATCH, sizeof(SITE_BFPATCH)) != 0)
        return "unexpected bytes at 0x1ad6738 (Gems button)";
    if (memcmp((const void *)(g_base + SCENE_CALL), ORIGINAL_CALL, sizeof(ORIGINAL_CALL)) != 0)
        return "unexpected bytes at 0x1ad6890 (call to changeSceneWithSceneID)";
    if (memcmp(change, ORIGINAL_CHANGE, sizeof(ORIGINAL_CHANGE)) != 0)
        return "unexpected GameScene::changeSceneWithSceneID";
    if (!accounts_in_place()) return "account_handle missing (accounts not applied)";
    uintptr_t slot = g_base + VTABLE_RESPONSE;
    uint64_t before;
    memcpy(&before, (const void *)slot, sizeof(before));
    if (before != (uint64_t)(uintptr_t)p_check_connect && before != g_base + BFPATCH_RESPONSE)
        return "unexpected ShopTopScene vtable at 0x27cfbf0";

    /* The response first: on its own, it has no effect (no MARKER without the button). */
    if (!write_pointer(slot, (uint64_t)(uintptr_t)shop_response))
        return "mprotect rejected at 0x27cfbf0";
    if (!shadowhook_hook_sym_addr(change, (void *)change_scene, (void **)&g_change_scene_original)) {
        write_pointer(slot, before);
        return shadowhook_to_errmsg(shadowhook_get_errno());
    }
    g_in_place = 1;
    return NULL;
}

/* Mod.shop(): null if the shop is in place, otherwise the reason; nothing is changed in case
 * of a mismatch. To be called after Mod.accounts(). */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_shop(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}

/* Mod.serverContract(int): the server's contract, read from GET /bf/push/config (1 when it does not
 * say). Called from any thread; read by shop_open on the game's thread. */
JNIEXPORT void JNICALL Java_bfclient_mod_Mod_serverContract(JNIEnv *env, jclass cls, jint contract) {
    (void)env;
    (void)cls;
    __atomic_store_n(&g_contract, (int)contract, __ATOMIC_RELAXED);
}
