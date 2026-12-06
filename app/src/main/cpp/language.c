/*
 * Language: batches B1 and B3 of multi-language support (docs/accounts-client.md § 8 of the server repository). It is
 * scripts/language/language.s rewritten in C, with the same behaviour, without code added into libgame.so. Its
 * 15 patches become eight interceptions (ShadowHook, unique mode; the one on GameScene::getText is
 * shared with accounts.c, bfmod.c):
 *
 *  - phone language on first launch: LocalisationManager::loadFromDevice is replaced
 *    by load_language, the same function where "en" becomes the phone language, filtered
 *    (device_language);
 *  - language block of the options, in place of "Video Recording" (OptionTopScene::setOptionInfo):
 *    GameScene::getText returns MENU_OPTION_LANG_TITLE and _DESC for the two calls of the block;
 *    SpriteSwitchButton::init first creates button 0x7561 for the call of the recording
 *    switch, which it then sends off screen;
 *  - language screen (OptionLangScene): onCheckLanguageAvailResult always greys out Russian,
 *    Italian and German; getCurrentLanguageEnum and getCurrentLanguageSuffix return the target
 *    language for the two calls of setLayoutControl;
 *  - French column: getTextLangIndex returns 6 for French instead of calling abort;
 *  - current language: isLanguageChanged becomes languageChangeComplete for the call from
 *    LoginScene::updateEvent that follows Initialize; getCurrentLanguageEnum returns the target language for
 *    TagString::parse.
 *
 * An interception that only applies to one call is filtered by its return address (and its
 * arguments when they allow it). Everything is checked before intercepting, and nothing stays in place
 * on failure. A libgame.so already patched by bfpatch.py --language is accepted as is: its code
 * in bytes does the work, nothing is intercepted.
 */
#include <dlfcn.h>
#include <jni.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "bfmod.h"
#include "shadowhook.h"

/* Return addresses (relative to the start of libgame.so) of the intercepted calls. */
#define RET_TITLE 0x177CDF0u         /* setOptionInfo: getText("MENU_OPTION_RECORD_TITLE") */
#define RET_DESC 0x177D03Cu          /* setOptionInfo: getText("MENU_OPTION_RECORD_DESC") */
#define RET_SWITCH 0x177D514u  /* setOptionInfo: SpriteSwitchButton::init (recording) */
#define RET_SCREEN_NUMBER 0x1770C28u  /* setLayoutControl: getCurrentLanguageEnum */
#define RET_SCREEN_SUFFIX 0x1770C3Cu /* setLayoutControl: getCurrentLanguageSuffix */
#define RET_TAGSTRING 0x1ED16E8u     /* TagString::parse: getCurrentLanguageEnum */
#define RET_LOGIN 0x1748230u     /* LoginScene::updateEvent, after Initialize: isLanguageChanged */

/* LocalisationManager. At +0: map<string, lanEnumToSuffixMap> (code "es" -> language, at +0x38 of the
 * node). At +0x18: map<Language, string> of the known languages (key at +0x20 of the node). At +0x1a0:
 * map<int, int> language -> text column (key at +0x1c). */
#define LM_LANGUAGES 0x20  /* root of the map at +0x18 */
#define LM_CURRENT 0x30
#define LM_TARGET 0x34
#define LM_COLUMNS 0x1A8 /* root of the map at +0x1a0 */
#define NODE_LANGUAGES_KEY 0x20
#define NODE_COLUMNS_KEY 0x1C
#define NODE_LANGUAGE_CODE 0x38

#define LANGUAGE_FR 6
#define FR_COLUMN 6 /* seventh value of the text files (batch B3) */
/* Languages that have a text column: en 3, fr 6, es 9, br 10 (Portuguese), th 11, id 12, vi 13. */
#define LANGUAGES_WITH_COLUMN 0x3E48u
#define LANGUAGE_MAX 13

/* OptionTopScene: button 0x7561 already opens the language screen (touchBegan, scene 90005). */
#define LANGUAGE_BUTTON 0x7561
#define SWITCH_ON 0x7568
#define OFF_SCREEN 32768.0f

/* OptionLangScene: buttons for Russian, Italian and German (SpriteButton*). */
#define BUTTON_RU 0x360
#define BUTTON_IT 0x368
#define BUTTON_DE 0x370

/* Return address of the intercepted function, relative to libgame.so. ShadowHook unique mode:
 * the interception is entered through a jump, x30 is still the caller's. */
#define RET_ADDR() ((uintptr_t)__builtin_return_address(0) - g_base)

static int *int_at(void *object, size_t offset) {
    return (int *)((uint8_t *)object + offset);
}

/* Node with key key of a libc++ std::map<int, …> (left at +0, right at +8), or NULL. */
static const uint8_t *node(const void *root, int key, size_t key_offset) {
    const uint8_t *n = root;
    while (n) {
        int k = *(const int *)(n + key_offset);
        if (key < k) n = *(const uint8_t *const *)n;
        else if (k < key) n = *(const uint8_t *const *)(n + 8);
        else return n;
    }
    return NULL;
}

/* ---------- Game functions ---------- */

static void *(*p_savedata)(void);
static int (*p_read_current)(void *);
static int (*p_read_target)(void *);
static void (*p_keep_current)(void *, int);
static void (*p_keep_target)(void *, int);
/* std::string by value: the address of a temporary of the caller (Itanium ABI). */
static int (*p_language_enum)(void *, cxx_string *);
static cxx_string (*p_device_code)(void *);
static void **(*p_find)(void *, void **, const cxx_string *);
static void (*p_free)(void *);
static void *(*p_texture)(const cxx_string *);
static void *(*p_button)(int, float, float, int, void *, void *, void *, void *);
static void (*p_enable)(void *, bool);
static int (*p_target_enum)(void *);
static cxx_string (*p_target_suffix)(void *);
static bool (*p_change_done)(void *);

/* Intercepted functions, originals (ShadowHook trampolines). */
typedef uint64_t (*init_switch_t)(void *, int, int, float, float, int, void *, void *, void *,
                                        void *, float, float, int, void *, void *, void *, void *);
static init_switch_t g_init_switch;
static void (*g_offered_languages)(void *, void *);
static int (*g_current_language)(void *);
static cxx_string (*g_current_suffix)(void *);
static int (*g_column_index)(void *);
static bool (*g_language_changed)(void *);

/* ---------- Lock 1: the phone language ---------- */

/* The phone language if the locale table knows it and if it has a text column, "en"
 * otherwise; always as a short string. getDeviceLanugageCode (sic, no caller in the original) returns
 * Locale.getLanguage(): "es", "fr"…; Java may return the old code "in" for Indonesian,
 * "id" in the table. The column table (+0x1a0) is not filled yet at this call (done by
 * the constructor, just before): hence LANGUAGES_WITH_COLUMN. */
static void device_language(void *lm, cxx_string *output) {
    cxx_string code = p_device_code(lm);
    uint8_t *c = (uint8_t *)&code;
    if (c[0] & 1) {
        p_free((void *)(uintptr_t)code.words[2]); /* long form: never a key */
    } else if (c[0] != 0) {
        if (c[0] == 2 * 2 && c[1] == 'i' && c[2] == 'n') c[2] = 'd';
        void *parent;
        void **link = p_find(lm, &parent, &code);
        if (*link) {
            uint32_t language = *(const uint32_t *)((const uint8_t *)*link + NODE_LANGUAGE_CODE);
            if (language <= LANGUAGE_MAX && ((LANGUAGES_WITH_COLUMN >> language) & 1)) {
                *output = code;
                return;
            }
        }
    }
    short_string(output, "en");
}

/* getLanugageEnum on a copy, which it may change ("en" if the code is unknown); short, it has
 * nothing to free. */
static int language_enum(void *lm, const cxx_string *code) {
    cxx_string copy = *code;
    return p_language_enum(lm, &copy);
}

/* LocalisationManager::loadFromDevice, as in 2.19.6.0, plus the phone language. */
static void load_language(void *lm) {
    int *current = int_at(lm, LM_CURRENT), *target = int_at(lm, LM_TARGET);
    *current = p_read_current(p_savedata());
    *target = p_read_target(p_savedata());
    const void *known = *(void *const *)((uint8_t *)lm + LM_LANGUAGES);
    if (!node(known, *current, NODE_LANGUAGES_KEY) || !node(known, *target, NODE_LANGUAGES_KEY))
        *current = *target = -1;
    if ((*current & *target) >= 0) return; /* setting kept */
    cxx_string code; /* "en" in the original */
    device_language(lm, &code);
    *current = language_enum(lm, &code);
    *target = *current;
    void *sd = p_savedata();
    p_keep_current(sd, language_enum(lm, &code));
    sd = p_savedata();
    p_keep_target(sd, language_enum(lm, &code));
}

/* ---------- Lock 2: the language block of the options ---------- */

/* GameScene::getText(char const*) (shared interception, bfmod.c): title and description of the
 * video recording block (dead feature) replaced by those of the language block (original texts of the
 * dictionary, translated). */
static const struct text_replacement TEXTS[] = {
    {RET_TITLE, "MENU_OPTION_RECORD_TITLE", "MENU_OPTION_LANG_TITLE"},
    {RET_DESC, "MENU_OPTION_RECORD_DESC", "MENU_OPTION_LANG_DESC"},
};

/* Button 0x7561, like the reload buttons: background sub_m_option_btn1/2.png, label
 * change_btn_label1/2.png ("Change", downloaded with the options). */
static void language_button(int layer, float x, float y) {
    static const char *const NAMES[4] = {"sub_m_option_btn1.png", "change_btn_label1.png",
                                        "sub_m_option_btn2.png", "change_btn_label2.png"};
    void *textures[4];
    for (int i = 0; i < 4; i++) {
        cxx_string name;
        short_string(&name, NAMES[i]);
        textures[i] = p_texture(&name);
    }
    p_button(layer, x, y, LANGUAGE_BUTTON, textures[0], textures[1], textures[2], textures[3]);
}

/* SpriteSwitchButton::init(int, int, float, float, int, string ×4, float, float, int, string ×4).
 * The recording switch is always created, because the scene uses it afterwards (touchInvalid,
 * getState, setVideoReplayMode): the language button takes the middle of ON and OFF, and both
 * halves of the switch go off screen. */
static uint64_t init_switch(void *sw, int layer, int a, float x_on, float y_on, int id_on,
                                  void *on1, void *on2, void *on3, void *on4, float x_off, float y_off,
                                  int id_off, void *off1, void *off2, void *off3, void *off4) {
    if (RET_ADDR() == RET_SWITCH && id_on == SWITCH_ON) {
        language_button(layer, (x_on + x_off) * 0.5f, y_on);
        x_on = x_off = OFF_SCREEN;
    }
    return g_init_switch(sw, layer, a, x_on, y_on, id_on, on1, on2, on3, on4, x_off, y_off,
                               id_off, off1, off2, off3, off4);
}

/* ---------- The language screen ---------- */

/* OptionLangScene::onCheckLanguageAvailResult: the buttons follow languageCheck.php, then Russian,
 * Italian and German, without a text column (getTextLangIndex would call abort at every
 * launch), are greyed out whatever the server says. setIsEnable only sets a state. */
static void offered_languages(void *scene, void *response) {
    g_offered_languages(scene, response);
    if (!response) return; /* the original then touches no button */
    static const size_t BUTTONS[3] = {BUTTON_RU, BUTTON_IT, BUTTON_DE};
    for (int i = 0; i < 3; i++) {
        void *button = *(void **)((uint8_t *)scene + BUTTONS[i]);
        if (button) p_enable(button, false);
    }
}

/* The current language only joins the target at the login that follows a change: the language screen
 * (button replaced by "English") and TagString::parse (Thai word breaking) take the target,
 * the displayed language. */
static int current_language(void *lm) {
    uintptr_t ret_addr = RET_ADDR();
    if (ret_addr == RET_SCREEN_NUMBER || ret_addr == RET_TAGSTRING) return p_target_enum(lm);
    return g_current_language(lm);
}

static cxx_string current_suffix(void *lm) {
    if (RET_ADDR() == RET_SCREEN_SUFFIX) return p_target_suffix(lm);
    return g_current_suffix(lm);
}

/* ---------- Lock 3: the French column ---------- */

/* LocalisationManager::getTextLangIndex: a target language missing from the column table calls
 * abort. French takes the seventh value; a line that has only six gives English
 * (TextManager::loadCsv starts again from the beginning of the line). Any other missing language keeps abort. */
static int column_index(void *lm) {
    int target = *int_at(lm, LM_TARGET);
    if (target == LANGUAGE_FR && !node(*(void *const *)((uint8_t *)lm + LM_COLUMNS), target, NODE_COLUMNS_KEY))
        return FR_COLUMN;
    return g_column_index(lm);
}

/* ---------- The current language joins the target ---------- */

/* LoginScene::updateEvent, just after the Initialize response, asks isLanguageChanged to clear
 * the image cache. languageChangeComplete returns the same answer and aligns the current language with
 * the target, kept in the preferences: without it (our server does not re-download the tables through
 * FileLoader), the current language would stay frozen after a change. */
static bool language_changed(void *lm) {
    if (RET_ADDR() == RET_LOGIN) return p_change_done(lm);
    return g_language_changed(lm);
}

/* ---------- Check and setup ---------- */

/* Sites of the 15 patches of scripts/language/patches.json: original bytes, or written by bfpatch.py
 * --language (for the added code, its first 16 bytes). */
struct site {
    uint32_t address;
    uint8_t size;
    uint8_t original[24];
    uint8_t bfpatch[24];
};
static const struct site SITES[] = {
    {0x11BE4B4u, 24, /* loadFromDevice: "en" */
     {0x88, 0x00, 0x80, 0x52, 0xa9, 0xcc, 0x8d, 0x52, 0xff, 0xff, 0x00, 0xa9,
      0xe8, 0x23, 0x00, 0x39, 0xe9, 0x93, 0x00, 0x78, 0xff, 0x2f, 0x00, 0x39},
     {0xe0, 0x03, 0x13, 0xaa, 0xe1, 0x23, 0x00, 0x91, 0xe1, 0x62, 0x00, 0x94,
      0x1f, 0x20, 0x03, 0xd5, 0x1f, 0x20, 0x03, 0xd5, 0x1f, 0x20, 0x03, 0xd5}},
    {0x177CDDCu, 4, {0xc1, 0x5e, 0x00, 0xb0}, {0xc1, 0xd2, 0xff, 0xf0}}, /* setOptionInfo: title */
    {0x177CDE4u, 4, {0x21, 0x5c, 0x00, 0x91}, {0x21, 0x50, 0x09, 0x91}},
    {0x177D028u, 4, {0xc1, 0x5e, 0x00, 0x90}, {0xc1, 0xd2, 0xff, 0xd0}}, /* setOptionInfo: description */
    {0x177D030u, 4, {0x21, 0x00, 0x01, 0x91}, {0x21, 0xac, 0x09, 0x91}},
    {0x177D510u, 4, {0x30, 0x14, 0xd4, 0x97}, {0x01, 0x67, 0xe9, 0x97}}, /* bl SpriteSwitchButton::init */
    {0x1772304u, 4, {0xe1, 0x17, 0x9f, 0x1a}, {0xe1, 0x03, 0x1f, 0x2a}}, /* Russian: cset w1, eq */
    {0x1772348u, 4, {0xe1, 0x17, 0x9f, 0x1a}, {0xe1, 0x03, 0x1f, 0x2a}}, /* Italian */
    {0x177238Cu, 4, {0xe1, 0x17, 0x9f, 0x1a}, {0xe1, 0x03, 0x1f, 0x2a}}, /* German */
    {0x1770C24u, 4, {0xb7, 0x04, 0xd3, 0x97}, {0x72, 0x37, 0xe9, 0x97}}, /* bl getCurrentLanguageEnum */
    {0x1770C38u, 4, {0x02, 0xb3, 0xd2, 0x97}, {0xfe, 0x32, 0xd4, 0x97}}, /* bl getCurrentLanguageSuffix */
    {0x11BEF34u, 4, {0x37, 0xb9, 0xea, 0x97}, {0xb8, 0x60, 0x00, 0x14}}, /* getTextLangIndex: bl abort */
    {0x174822Cu, 4, {0x55, 0xb0, 0xd4, 0x97}, {0xa1, 0xd0, 0xd3, 0x97}}, /* bl isLanguageChanged */
    {0x1ED16E4u, 4, {0x07, 0x82, 0xb5, 0x97}, {0xc2, 0xb4, 0xcb, 0x97}}, /* bl getCurrentLanguageEnum */
    {0x11D7040u, 16, /* free area of the added code */
     {0},
     {0xff, 0x43, 0x01, 0xd1, 0xfd, 0x7b, 0x04, 0xa9, 0xfd, 0x03, 0x01, 0x91, 0xf3, 0x53, 0x03, 0xa9}},
};

/* What the filters depend on, outside the sites: the two getText calls (the keys are at the
 * sites), and the fields of the ru, it, de buttons in OptionLangScene. */
struct expected {
    uint32_t address;
    uint8_t bytes[4];
};
static const struct expected EXPECTED[] = {
    {0x177CDECu, {0xd1, 0x85, 0xd2, 0x97}}, /* bl GameScene::getText (title) */
    {0x177D038u, {0x3e, 0x85, 0xd2, 0x97}}, /* bl GameScene::getText (description) */
    {0x17722D4u, {0x75, 0xb2, 0x41, 0xf9}}, /* ldr x21, [x19, #0x360] (ru) */
    {0x1772318u, {0x75, 0xb6, 0x41, 0xf9}}, /* ldr x21, [x19, #0x368] (it) */
    {0x177235Cu, {0x75, 0xba, 0x41, 0xf9}}, /* ldr x21, [x19, #0x370] (de) */
};

/* Intercepted functions and their original start, which ShadowHook rewrites. getCurrentLanguageEnum is
 * only 8 bytes long: ShadowHook places only a 4-byte jump there (symbol size respected). */
struct interception {
    const char *symbol;
    void *replacement;
    void **original;
    uint8_t size;
    uint8_t start[16];
};
static const struct interception INTERCEPTIONS[] = {
    {"_ZN19LocalisationManager14loadFromDeviceEv", (void *)load_language, NULL, 16,
     {0xff, 0x03, 0x03, 0xd1, 0xf5, 0x4b, 0x00, 0xf9, 0xf4, 0x4f, 0x0a, 0xa9, 0xfd, 0x7b, 0x0b, 0xa9}},
    {"_ZN18SpriteSwitchButton4initEiiffiNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_S6_S6_ffiS6_S6_S6_S6_",
     (void *)init_switch, (void **)&g_init_switch, 16,
     {0xff, 0x43, 0x07, 0xd1, 0xeb, 0x2b, 0x15, 0x6d, 0xe9, 0x23, 0x16, 0x6d, 0xfc, 0x6f, 0x17, 0xa9}},
    {"_ZN15OptionLangScene26onCheckLanguageAvailResultEPN7cocos2d8CCObjectE", (void *)offered_languages,
     (void **)&g_offered_languages, 16,
     {0xff, 0x83, 0x01, 0xd1, 0xf7, 0x13, 0x00, 0xf9, 0xf6, 0x57, 0x03, 0xa9, 0xf4, 0x4f, 0x04, 0xa9}},
    {"_ZN19LocalisationManager22getCurrentLanguageEnumEv", (void *)current_language,
     (void **)&g_current_language, 8, {0x00, 0x30, 0x40, 0xb9, 0xc0, 0x03, 0x5f, 0xd6}},
    {"_ZN19LocalisationManager24getCurrentLanguageSuffixEv", (void *)current_suffix,
     (void **)&g_current_suffix, 16,
     {0xfd, 0x7b, 0xbf, 0xa9, 0xfd, 0x03, 0x00, 0x91, 0x09, 0x10, 0x40, 0xf9, 0xe9, 0x02, 0x00, 0xb4}},
    {"_ZN19LocalisationManager16getTextLangIndexEv", (void *)column_index, (void **)&g_column_index, 16,
     {0xfd, 0x7b, 0xbf, 0xa9, 0xfd, 0x03, 0x00, 0x91, 0x08, 0xd4, 0x40, 0xf9, 0x28, 0x02, 0x00, 0xb4}},
    {"_ZN19LocalisationManager17isLanguageChangedEv", (void *)language_changed, (void **)&g_language_changed, 16,
     {0x08, 0x24, 0x46, 0x29, 0x1f, 0x01, 0x09, 0x6b, 0xe0, 0x07, 0x9f, 0x1a, 0xc0, 0x03, 0x5f, 0xd6}},
};
#define NUM_INTERCEPTIONS (sizeof(INTERCEPTIONS) / sizeof(INTERCEPTIONS[0]))

static int g_in_place;
static char g_reason[128];

static const char *resolve(void) {
    RESOLVE(p_savedata, "_ZN8SaveData6sharedEv");
    RESOLVE(p_read_current, "_ZN8SaveData26loadCurrentLanguageSettingEv");
    RESOLVE(p_read_target, "_ZN8SaveData25loadTargetLanguageSettingEv");
    RESOLVE(p_keep_current, "_ZN8SaveData26saveCurrentLanguageSettingEi");
    RESOLVE(p_keep_target, "_ZN8SaveData25saveTargetLanguageSettingEi");
    RESOLVE(p_language_enum, "_ZN19LocalisationManager15getLanugageEnumENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE");
    RESOLVE(p_device_code, "_ZN19LocalisationManager21getDeviceLanugageCodeEv");
    RESOLVE(p_find, "_ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN19LocalisationManager18lanEnumToSuffixMapEEENS_19__map_value_compareIS7_SA_NS_4lessIS7_EELb1EEENS5_ISA_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISL_EERKT_");
    /* the one from the game's libc++_shared.so, which allocated the string */
    RESOLVE(p_free, "_ZdlPv");
    RESOLVE(p_texture, "_ZN9BaseScene21getTextureForResourceERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE");
    RESOLVE(p_button, "_ZN12SpriteButton19initForChangeSpriteEiffiPN7cocos2d11CCTexture2DES2_S2_S2_");
    RESOLVE(p_enable, "_ZN12SpriteButton11setIsEnableEb");
    RESOLVE(p_target_enum, "_ZN19LocalisationManager21getTargetLanguageEnumEv");
    RESOLVE(p_target_suffix, "_ZN19LocalisationManager23getTargetLanguageSuffixEv");
    RESOLVE(p_change_done, "_ZN19LocalisationManager22languageChangeCompleteEv");
    return NULL;
}

static const char *install(void) {
    if (g_in_place) return NULL;
    if (!identify_game()) return "libgame.so missing or of another version";
    if (!SHADOWHOOK_IS_UNIQUE_MODE) return "ShadowHook not in unique mode";

    size_t nsites = sizeof(SITES) / sizeof(SITES[0]), bfpatch = 0;
    for (size_t i = 0; i < nsites; i++) {
        const uint8_t *here = (const uint8_t *)(g_base + SITES[i].address);
        if (memcmp(here, SITES[i].bfpatch, SITES[i].size) == 0) {
            bfpatch++;
        } else if (memcmp(here, SITES[i].original, SITES[i].size) != 0) {
            snprintf(g_reason, sizeof(g_reason), "unexpected bytes at %#x", SITES[i].address);
            return g_reason;
        }
    }
    if (bfpatch == nsites) {
        g_in_place = 1;
        LOGI("language: bfpatch.py patches already in libgame.so, nothing to intercept");
        return NULL;
    }
    if (bfpatch) return "bfpatch.py --language patches incomplete";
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
        if (!functions[i]) return "symbol not found (intercepted function)";
        if (memcmp(functions[i], INTERCEPTIONS[i].start, INTERCEPTIONS[i].size) != 0) {
            snprintf(g_reason, sizeof(g_reason), "unexpected start of the function at %#lx",
                     (unsigned long)((uintptr_t)functions[i] - g_base));
            return g_reason;
        }
    }

    /* All or nothing: a failure removes the interceptions already placed. */
    error = texts_add(TEXTS, sizeof(TEXTS) / sizeof(TEXTS[0]));
    if (error) return error;
    void *stubs[NUM_INTERCEPTIONS];
    for (size_t i = 0; i < NUM_INTERCEPTIONS; i++) {
        stubs[i] = shadowhook_hook_sym_addr(functions[i], INTERCEPTIONS[i].replacement, INTERCEPTIONS[i].original);
        if (!stubs[i]) {
            snprintf(g_reason, sizeof(g_reason), "%#lx: %s", (unsigned long)((uintptr_t)functions[i] - g_base),
                     shadowhook_to_errmsg(shadowhook_get_errno()));
            while (i > 0) shadowhook_unhook(stubs[--i]);
            texts_remove(TEXTS);
            return g_reason;
        }
    }
    g_in_place = 1;
    return NULL;
}

/* Mod.language(): null if the language is in place, otherwise the reason; nothing is changed on a mismatch. */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_language(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}
