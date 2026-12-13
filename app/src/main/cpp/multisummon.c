/*
 * Multi summon on gem gates: a "Multi Summon" button next to the summon button of a gate paid in
 * gems, for 10 summons in one request at 10 times the gate's gem price. The single summon stays
 * as it is. A private-server feature: the server takes up to 10 summons per GachaAction when its
 * FeatureCheck says "multisummon": 1 (its default).
 *
 * What the game already has (SummonsDetailScene, the window between a gate and its summon,
 * libgame.so 2.19.6.0):
 *  - setGachaInfo() counts the summons the player can pay (this+0x33c): gems / gem price on a gem
 *    gate, Honor / Honor price otherwise. Then, at 0x16a5940 (offset 0x3f9c), it takes one of two
 *    ways. getNeedBraveCoin() == 0 (Honor gate): the summon button in the left quarter of the
 *    frame, the "Multi Summon" button (gacha_multi_summons_btn1.png) in the right quarter, tag 3
 *    when it is active, with min(this+0x33c, 10) in this+0x338 and a red badge with that count. A
 *    gem gate: the summon button in the middle of "summons_btn", never the multi button; when the
 *    player has summon tickets and the gate takes them (type < 3), the button moves left by half
 *    its width and the "Use Summon Tickets" box (50 pixels) and its text ("summon_chk_box" wide)
 *    follow it on its right.
 *  - touchBegan() on tag 3 (offset 0x2a0) is already written for both currencies: it sets the
 *    request count from this+0x338 (UserState::setNumberOfGachaRequest), pays with the gate's
 *    currency (setUsingGachaTicket(0)), opens the summon (scene 222, or GachaActionScene in the
 *    Arena), and even tracks "Premium Gacha" for gate types 2 and 10004 to 10006 (gem gates).
 *    GachaActionRequest::createBody sends that count (key a329kbl8). Like the single summon of a
 *    gem gate, it asks nothing more: this window is the confirmation.
 *
 * So only the button is missing. SummonsDetailScene::setGachaInfo() is intercepted (ShadowHook).
 * On a gem gate that takes a plain multi summon, the x of the "summons_btn" layout is moved for
 * the time of the original call, so that the game draws its summon button where the Honor way
 * does (left quarter), or, with the ticket box, against the left of the frame. After the
 * original, the multi button is drawn the way the Honor way draws it: right quarter (narrower
 * next to the ticket box), tag 3 when the player has 10 summons' worth of gems (this+0x338 = 10),
 * greyed out and without a tag otherwise; the total price ("30 Gems") above it. Nothing is
 * written into libgame.so's code.
 *
 * Left alone (the original window, without the button): Honor gates (the game's own button), the
 * tutorial gate, unit selector gates (isUnitSelectorGachaTicket: the server refuses to sell them),
 * resummon gates, gem gates of other types, and every gate when the server turns multi summons off
 * (FUNC_MULTISUMMON, from FeatureCheck) or forces summon tickets (FUNC_FORCE_USE_SUMMON_TIX).
 *
 * The multi summon is always paid in gems (the game's tag 3 sends payment 0, the gate's
 * currency), even with "Use Summon Tickets" ticked or on a gate that takes its own tickets
 * (isSummonTicketV2: SummonTicketV2Mst rows whose target_gacha is the gate, for example "Rare
 * Summon: All Star" and its "Brave Summon Ticket"; the window then reads "Summon once for 1 Brave
 * Summon Ticket"). The server takes gems for a gate with its own tickets. The price label says so.
 */
#include <dlfcn.h>
#include <jni.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "bfmod.h"
#include "shadowhook.h"

#define MULTI_COUNT 10 /* summons of one multi summon: the server's KMaxSummonsPerRequest */

/* SummonsDetailScene members (offsets read in setGachaInfo and touchBegan). */
#define SCENE_LAYOUTS 0x208      /* LayoutCacheList* */
#define SCENE_MULTI_COUNT 0x338  /* int: count sent by the tag 3 button */
#define SCENE_GACHA 0x340        /* GachaInfo* */
#define LAYOUT_X 0x30            /* LayoutCache: float x (its CCPoint at 0x18), what getX() reads */

#define LAYER 4            /* GameLayer layer of the window's buttons */
#define TAG_MULTI 3        /* touchBegan: the multi summon */
#define TAG_NONE (-1)      /* cocos2d's kCCNodeTagInvalid: no touch handler */
#define BADGE 48.0f        /* size of the red count badge, as the Honor way */
/* Next to the ticket box, in pixels of the button images (188 wide), converted to the window's
 * units by the multi button's width: the layouts and the sprites are in half pixels there. */
#define BUTTON_PX 188.0f   /* gacha_multi_summons_btn1.png */
#define BOX_PX 50.0f       /* check_box.png, drawn right against the summon button */
#define TEXT_GAP_PX 10.0f  /* between the box and its text ("summon_chk_box" wide) */
#define MARGIN_PX 16.0f    /* from the frame's sides */
#define GAP_PX 8.0f        /* between the box's text and the multi button */
#define MIN_SCALE 0.6f     /* below, the window is left as it is */
#define PRICE_FONT 14      /* the price label, between the count line and the buttons */
#define PRICE_GAP 9.0f     /* from the button's top to the label's middle */

/* Gate types (GachaInfo::getGachaType) that touchBegan tracks as "Premium Gacha": gem gates. */
static bool premium_type(int type) {
    return type == 2 || type == 10004 || type == 10005 || type == 10006;
}

static const char SYM_SET_GACHA_INFO[] = "_ZN18SummonsDetailScene12setGachaInfoEv";
/* "str d12, [sp, #-0x90]! ; stp d11, d10, [sp, #0x10] ; stp d9, d8, [sp, #0x20] ; stp x28, x27, [sp, #0x30]" */
static const uint8_t START_SET_GACHA_INFO[16] = {0xec, 0x0f, 0x17, 0xfc, 0xeb, 0x2b, 0x01, 0x6d,
                                                 0xe9, 0x23, 0x02, 0x6d, 0xfc, 0x6f, 0x03, 0xa9};

/* Game functions. A std::string passed by value is passed by the address of a temporary, which
 * the caller destroys (Itanium ABI): ours are short (22 characters at most), without heap. */
typedef struct {
    uint8_t r, g, b;
} color3b;

static void (*g_set_gacha_info)(void *);
static int (*p_need_gems)(void *);
static int (*p_gacha_type)(void *);
static int (*p_resummon)(void *);
static bool (*p_ticket_v2)(void *);
static bool (*p_selector_ticket)(void *);
static void *(*p_team)(void);
static int (*p_gems)(void *);
static int (*p_tickets)(void *);
static void *(*p_layout)(void *, cxx_string *);
static float (*p_layout_x)(void *);
static float (*p_layout_y)(void *);
static float (*p_layout_width)(void *);
static float (*p_layout_height)(void *);
static void *(*p_texture)(const cxx_string *);
static void *(*p_sprite)(void *);
static void (*p_set_position)(void *, float, float);
static void (*p_set_scale)(void *, float);
static int (*p_sprite_width)(void *);
static int (*p_sprite_height)(void *);
static void (*p_point)(void *, float, float);
static void (*p_object_end)(void *);
static void (*p_mask)(void *);
static void (*p_clear_mask)(void *);
static void *(*p_game_layer)(void);
static void (*p_add_child)(void *, int, void *);
static void (*p_badge)(int, int, float, float, float, float);
static void (*p_draw_text)(int, cxx_string *, float, float, color3b, int, int);
static const uint8_t *g_multisummon;  /* FUNC_MULTISUMMON: FeatureCheck "multisummon" == 1 */
static const uint8_t *g_force_tickets; /* FUNC_FORCE_USE_SUMMON_TIX */
static const uint8_t *g_resummon_on;  /* FUNC_RESUMMON_GACHA */

static uint8_t *member(void *object, size_t offset) { return (uint8_t *)object + offset; }

/* A std::string that only lives for a call taking it by const reference: long form pointing at
 * text, which the callee neither frees nor keeps. */
static void borrowed_string(cxx_string *c, const char *text) {
    size_t n = strlen(text);
    if (n <= 22) {
        short_string(c, text);
        return;
    }
    c->words[0] = ((n + 16) & ~(uint64_t)15) | 1; /* capacity + 1, long flag */
    c->words[1] = n;
    c->words[2] = (uint64_t)(uintptr_t)text;
}

static void *layout(void *scene, const char *name) {
    void *list = *(void **)member(scene, SCENE_LAYOUTS);
    if (!list) return NULL;
    cxx_string tmp;
    short_string(&tmp, name);
    return p_layout(list, &tmp);
}

/* CCNode virtual functions, by slot (vtable + 0x10 + slot): setAnchorPoint and setTag. */
static void set_anchor(void *node, float x, float y) {
    uint64_t point[4]; /* cocos2d::CCPoint: 0x20 bytes (CCObject, then x and y) */
    p_point(point, x, y);
    void (*f)(void *, const void *) = *(void (**)(void *, const void *))(*(uint8_t **)node + 0xd8);
    f(node, point);
    p_object_end(point);
}

static void set_tag(void *node, int tag) {
    void (*f)(void *, int) = *(void (**)(void *, int))(*(uint8_t **)node + 0x110);
    f(node, tag);
}

static unsigned g_logged;

/* The first windows that get no button, and why: the log of a gate that should have one. */
static void *skip(void *gacha, const char *why) {
    if (g_logged < 20) {
        g_logged++;
        LOGI("multisummon: no button on gate type %d (%s)", p_gacha_type(gacha), why);
    }
    return NULL;
}

/* The gate this window shows, if it takes a plain multi summon in gems; otherwise NULL. */
static void *gem_gate(void *scene) {
    void *gacha = *(void **)member(scene, SCENE_GACHA);
    if (!gacha) return NULL;
    if (p_need_gems(gacha) <= 0) return NULL; /* Honor gate: the game's own button */
    if (!*g_multisummon) return skip(gacha, "multi summons off in FeatureCheck");
    if (*g_force_tickets) return skip(gacha, "summon tickets forced");
    if (!premium_type(p_gacha_type(gacha))) return skip(gacha, "not a gem gate type");
    if (p_selector_ticket(scene)) return skip(gacha, "unit selector gate");
    if (*g_resummon_on && p_resummon(gacha)) return skip(gacha, "resummon gate");
    return gacha;
}

/* Whether setGachaInfo draws "Use Summon Tickets" for this gem gate (offsets 0x45d8 to 0x47ec):
 * the player has plain summon tickets (low 16 bits, as the game tests them), the gate's type is
 * below 3 and it has no tickets of its own. The other conditions are gem_gate()'s. */
static bool ticket_box(void *scene, void *gacha) {
    return (p_tickets(p_team()) & 0xffff) != 0 && p_gacha_type(gacha) < 3 && !p_ticket_v2(scene);
}

typedef struct {
    void *gacha;
    void *button_area; /* LayoutCache "summons_btn" */
    void *button;      /* the multi button, not yet added */
    float shift;       /* added to the x of "summons_btn" during the original */
    float x, y;        /* the multi button's middle */
    float scale;
} plan;

/* Before the original: the multi button and where both buttons go. False: leave the window. */
static bool prepare(void *scene, plan *p) {
    p->gacha = gem_gate(scene);
    if (!p->gacha) return false;
    p->button_area = layout(scene, "summons_btn");
    void *frame = layout(scene, "frame_area");
    if (!p->button_area || !frame) return false;
    float bx = p_layout_x(p->button_area);
    if (*(float *)member(p->button_area, LAYOUT_X) != bx) {
        skip(p->gacha, "unexpected LayoutCache");
        return false;
    }

    cxx_string name;
    borrowed_string(&name, "gacha_multi_summons_btn1.png");
    void *texture = p_texture(&name);
    if (!texture) return false;
    p->button = p_sprite(texture);
    if (!p->button) return false;
    /* The gate's own button has the same size: every gacha_*_summons_btn1.png is 188 x 80. */
    float width = (float)p_sprite_width(p->button);

    float fx = p_layout_x(frame), fw = p_layout_width(frame);
    float middle = bx + 0.5f * p_layout_width(p->button_area); /* where the game puts its button */
    p->y = p_layout_y(p->button_area) + 0.5f * p_layout_height(p->button_area);
    if (ticket_box(scene, p->gacha)) {
        /* Summon button against the frame's left, then the box and its text, then the multi
         * button as wide as what is left. The game puts its button at middle - width / 2. */
        float k = width / BUTTON_PX, margin = MARGIN_PX * k;
        void *box_text = layout(scene, "summon_chk_box");
        float text = box_text ? p_layout_width(box_text) : 140.0f * k;
        float group = width + (BOX_PX + TEXT_GAP_PX) * k + text;
        float room = fw - 2.0f * margin - group - GAP_PX * k;
        p->scale = room >= width ? 1.0f : room / width;
        if (p->scale < MIN_SCALE) {
            skip(p->gacha, "no room next to the ticket box");
            return false;
        }
        p->shift = fx + margin + width - middle;
        p->x = fx + fw - margin - 0.5f * p->scale * width;
    } else {
        /* The Honor way's places: summon button in the left quarter, multi in the right one. */
        p->scale = 1.0f;
        p->shift = fx + 0.25f * fw - middle;
        p->x = fx + 0.75f * fw;
    }
    return true;
}

static unsigned g_shown;

/* After the original: the multi button, its badge and its price. */
static void add_button(void *scene, plan *p) {
    /* The server takes the gate's gem price per summon (GachaMst need_gems, this GachaInfo's). Active
     * with ten summons' worth of gems. */
    int price = p_need_gems(p->gacha);
    int gems = p_gems(p_team());
    bool active = gems / price >= MULTI_COUNT;

    void *button = p->button;
    if (p->scale != 1.0f) p_set_scale(button, p->scale);
    p_set_position(button, p->x, p->y);
    set_anchor(button, 0.5f, 0.5f);
    set_tag(button, TAG_NONE);
    p_add_child(p_game_layer(), LAYER, button);

    float half = 0.5f * (float)p_sprite_width(button);       /* getWidth() is scaled */
    float half_height = 0.5f * (float)p_sprite_height(button);
    if (active) {
        p_clear_mask(button);
        set_tag(button, TAG_MULTI);
        *(int *)member(scene, SCENE_MULTI_COUNT) = MULTI_COUNT;
        /* In the button's top right corner, as the Honor way; on the smaller button, it would hide
         * "Multi": it straddles the button's right edge instead. */
        float badge = BADGE * p->scale;
        float left = p->scale < 1.0f ? p->x + half - 0.5f * badge : p->x + half - badge;
        p_badge(LAYER, MULTI_COUNT, left, p->y - half_height, badge, badge);
    } else {
        p_mask(button);
    }

    char text[23];
    snprintf(text, sizeof(text), "%d Gems", MULTI_COUNT * price);
    cxx_string label;
    short_string(&label, text);
    color3b yellow = {255, 255, 0}, grey = {160, 160, 160};
    p_draw_text(LAYER, &label, p->x, p->y - half_height - PRICE_GAP, active ? yellow : grey, 5,
                PRICE_FONT);

    if (g_shown < 20) {
        g_shown++;
        LOGI("multisummon: button on gate type %d (%d gems a summon, %d gems, %s, x %.0f, scale %.2f, "
             "summon button moved by %.0f)",
             p_gacha_type(p->gacha), price, gems, active ? "active" : "greyed out", p->x, p->scale,
             p->shift);
    }
}

static void set_gacha_info(void *scene) {
    plan p;
    bool ours = prepare(scene, &p);
    float *x = ours ? (float *)member(p.button_area, LAYOUT_X) : NULL;
    float saved = x ? *x : 0.0f;
    if (x) *x = saved + p.shift;
    g_set_gacha_info(scene);
    if (x) *x = saved;
    if (ours) add_button(scene, &p);
}

static char g_reason[96];

static const char *install(void) {
    if (!identify_game()) return "unexpected libgame.so";
    void *target = dlsym(g_game, SYM_SET_GACHA_INFO);
    if (!target) return "symbol not found: SummonsDetailScene::setGachaInfo";
    RESOLVE(p_need_gems, "_ZN9GachaInfo16getNeedBraveCoinEv");
    RESOLVE(p_gacha_type, "_ZN9GachaInfo12getGachaTypeEv");
    RESOLVE(p_resummon, "_ZN9GachaInfo20getResummonGachaFlagEv");
    RESOLVE(p_ticket_v2, "_ZN18SummonsDetailScene16isSummonTicketV2Ev");
    RESOLVE(p_selector_ticket, "_ZN18SummonsDetailScene25isUnitSelectorGachaTicketEv");
    RESOLVE(p_team, "_ZN12UserTeamInfo6sharedEv");
    RESOLVE(p_gems, "_ZN12UserTeamInfo12getBraveCoinEv");
    RESOLVE(p_tickets, "_ZN12UserTeamInfo15getSummonTicketEv");
    RESOLVE(p_layout, "_ZN15LayoutCacheList9getObjectENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE");
    RESOLVE(p_layout_x, "_ZN11LayoutCache4getXEv");
    RESOLVE(p_layout_y, "_ZN11LayoutCache4getYEv");
    RESOLVE(p_layout_width, "_ZN11LayoutCache8getWidthEv");
    RESOLVE(p_layout_height, "_ZN11LayoutCache9getHeightEv");
    RESOLVE(p_texture, "_ZN11CommonUtils21getTextureForResourceERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE");
    RESOLVE(p_sprite, "_ZN10GameSprite4initEPN7cocos2d11CCTexture2DE");
    RESOLVE(p_set_position, "_ZN10GameSprite11setPositionEff");
    RESOLVE(p_set_scale, "_ZN7cocos2d8CCSprite8setScaleEf");
    RESOLVE(p_sprite_width, "_ZN10GameSprite8getWidthEv");
    RESOLVE(p_sprite_height, "_ZN10GameSprite9getHeightEv");
    RESOLVE(p_point, "_ZN7cocos2d7CCPointC1Eff");
    RESOLVE(p_object_end, "_ZN7cocos2d8CCObjectD2Ev");
    RESOLVE(p_mask, "_ZN10GameSprite7setMaskEv");
    RESOLVE(p_clear_mask, "_ZN10GameSprite9clearMaskEv");
    RESOLVE(p_game_layer, "_ZN9GameLayer6sharedEv");
    RESOLVE(p_add_child, "_ZN9GameLayer8addChildEiPN7cocos2d6CCNodeE");
    RESOLVE(p_badge, "_ZN9GameUtils14setCntBadgeRedEiiffff");
    RESOLVE(p_draw_text, "_ZN12GraphicUtils32drawStringSingleLineFixLineSpaceEiNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEffN7cocos2d10_ccColor3BEii");
    RESOLVE(g_multisummon, "FUNC_MULTISUMMON");
    RESOLVE(g_force_tickets, "FUNC_FORCE_USE_SUMMON_TIX");
    RESOLVE(g_resummon_on, "FUNC_RESUMMON_GACHA");
    if (memcmp(target, START_SET_GACHA_INFO, sizeof(START_SET_GACHA_INFO)) != 0)
        return "unexpected start of SummonsDetailScene::setGachaInfo";
    if (!shadowhook_hook_sym_addr(target, (void *)set_gacha_info, (void **)&g_set_gacha_info)) {
        snprintf(g_reason, sizeof(g_reason), "setGachaInfo: %s", shadowhook_to_errmsg(shadowhook_get_errno()));
        return g_reason;
    }
    return NULL;
}

/* Mod.multiSummon(): null if in place, otherwise the reason (nothing is changed). */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_multiSummon(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}
