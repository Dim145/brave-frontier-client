// UnitSortScene: functions in the order of the library
#include "UnitSortScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "ScrlLayer.hpp"
#include "SpriteButton.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include <string.h>
#include <time.h>
using namespace cocos2d;

UnitSortScene::UnitSortScene() : GameScene(nullptr) {
    m_34c = 0;
    bool tab = UserSortInfo::shared()->getSelectTab();
    m_350 = false;
    m_354 = 0;
    m_359 = false;
    m_374 = false;
    m_365 = false;
    m_364 = tab;
    m_388 = false;
    m_389 = false;
    m_38a = false;
    m_38b = false;
    m_38c = false;
    m_38d = false;
    m_38e = false;
    m_38f = false;
}
UnitSortScene::~UnitSortScene() {
}
void UnitSortScene::initConnect() { m_170 &= 4294963199; }
void UnitSortScene::downloadFiles() { m_170 &= 4294959103; }
void UnitSortScene::loadFiles() { m_170 &= 4294950911; }
void UnitSortScene::initialize() {
    loadLayout("layout_unit_sort.csv");
    loadLayout("layout_unit_filter.csv");
    clock();
    headerDraw();
    clock();
    bool sel = m_364;
    clock();
    if (sel) {
        setFilterBtn();
        setTickerMessage("UNIT_FILTER");
    } else {
        setSortBtn();
        setTickerMessage("UNIT_SORT");
    }
    clock();
    setScrol();
    bool menu = getHeaderMenu();
    m_365 = menu;
    setHeaderMenu(false);
    updateEvent();
    if (m_364) {
        GameLayer::shared()->setActive(m_344, true);
        GameLayer::shared()->setVisible(m_344, true);
        GameLayer::shared()->setActive(m_348, true);
        GameLayer::shared()->setVisible(m_348, true);
        GameLayer::shared()->setActive(m_340, false);
        GameLayer::shared()->setVisible(m_340, false);
    } else {
        GameLayer::shared()->setActive(m_344, false);
        GameLayer::shared()->setVisible(m_344, false);
        GameLayer::shared()->setActive(m_348, false);
        GameLayer::shared()->setVisible(m_348, false);
        GameLayer::shared()->setActive(m_340, true);
        GameLayer::shared()->setVisible(m_340, true);
    }
}
void UnitSortScene::headerDraw()
{
    LayoutCache* base = m_208->getObject("sub_header");
    float x = base->getX();
    float y = base->getY();
    GameSprite* tabBase = GameSprite::init(CommonUtils::getTextureForResource("sort_header_tab_base.png"));
    tabBase->setPosition(x, y);
    GameLayer::shared()->addChild(m_33c, tabBase);

    LayoutCache* back = m_208->getObject("back_btn");
    float bx = back->getX();
    float by = back->getY();
    SpriteButton::initForChangeSprite(m_33c, bx, by, 0x270f, BaseScene::getTextureForResource("sort_header_back_btn1.png"), BaseScene::getTextureForResource("sort_header_back_btn2.png"));

    LayoutCache* sort = m_208->getObject("sort_btn");
    float sx = sort->getX();
    float sy = sort->getY();
    setTabBtn((int)sx, (int)sy, m_33c, 10000, !m_364, "sort_header_tab1_1.png", "sort_header_tab1_2.png");

    LayoutCache* filter = m_208->getObject("filter_btn");
    float fx = filter->getX();
    float fy = filter->getY();
    setTabBtn((int)fx, (int)fy, m_33c, 10001, m_364, "sort_header_tab2_1.png", "sort_header_tab2_2.png");

    LayoutCache* footer = m_208->getObject("footer");
    float fox = footer->getX();
    float foy = footer->getY();
    GameSprite* foot = GameSprite::init(CommonUtils::getTextureForResource("raid_unit_footer.png"));
    foot->setPosition(fox, foy);
    GameLayer::shared()->addChild(m_33c, foot);
}
void UnitSortScene::setSortBtn() {
    updateSortBtn();
    LayoutCache* lc = m_208->getObject("decide_btn");
    float x = lc->getX();
    float y = lc->getY();
    int id = m_340;
    std::string a1 = "sub_m_btn1.png";
    cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(a1);
    std::string l1 = "sub_m_btn_decide_label1.png";
    cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
    std::string a2 = "sub_m_btn2.png";
    cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(a2);
    std::string l2 = "sub_m_btn_decide_label2.png";
    cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource(l2);
    SpriteButton::initForChangeSprite(id, x, y, 60001, t1, t2, t3, t4);
}
void UnitSortScene::setFilterBtn()
{
    updateFilterBtn(0);

    LayoutCache* all = m_208->getObject("select_all_btn");
    float ax = all->getX();
    float ay = all->getY();
    SpriteButton::initForChangeSprite(m_348, ax, ay, 0xac04, BaseScene::getTextureForResource("sub_s_r_btn1.png"), BaseScene::getTextureForResource("sub_s_r_btn_select_label1.png"), BaseScene::getTextureForResource("sub_s_r_btn2.png"), BaseScene::getTextureForResource("sub_s_r_btn_select_label2.png"));

    LayoutCache* clear = m_208->getObject("select_clear_btn");
    float cx = clear->getX();
    float cy = clear->getY();
    SpriteButton::initForChangeSprite(m_348, cx, cy, 0xac03, BaseScene::getTextureForResource("sub_s_r_btn1.png"), BaseScene::getTextureForResource("selection_clear_btn_label1.png"), BaseScene::getTextureForResource("sub_s_r_btn2.png"), BaseScene::getTextureForResource("selection_clear_btn_label2.png"));

    LayoutCache* decide = m_208->getObject("decide_btn");
    float dx = decide->getX();
    float dy = decide->getY();
    SpriteButton::initForChangeSprite(m_348, dx, dy, 0xea62, BaseScene::getTextureForResource("sub_m_btn1.png"), BaseScene::getTextureForResource("sub_m_btn_decide_label1.png"), BaseScene::getTextureForResource("sub_m_btn2.png"), BaseScene::getTextureForResource("sub_m_btn_decide_label2.png"));
}
void UnitSortScene::setScrol() {
    ScrlLayer* sl = GameLayer::shared()->getLayer(m_344);
    LayoutCache* btnArea = m_208->getObject("button_area");
    LayoutCache* scrollBar = m_208->getObject("scroll_bar");
    LayoutCache* scrollArea = m_208->getObject("scroll_area");
    LayoutCache* clip = m_208->getObject("clip_area");
    int a = (int)btnArea->getHeight();
    if (m_388) a = a - 42;
    if (m_389) a = a - 42;
    int c;
    if (m_38a) {
        c = a - 84;
    } else {
        c = a;
        if (m_38d) c = a - 42;
    }
    int sh = (int)scrollArea->getHeight();
    int id1 = m_344;
    int id2 = m_348;
    float bx = scrollBar->getX();
    float by = scrollBar->getY();
    float bw = scrollBar->getWidth();
    float bhh = scrollBar->getHeight();
    setScrollBar(id1, id2, bx, by, bw, bhh, (float)(c - sh + 10));
    float cx = clip->getX();
    float cy = clip->getY();
    float cw = clip->getWidth();
    float ch = clip->getHeight();
    sl->setClip(cx, cy, cw, ch);
    float ax = scrollArea->getX();
    float ay = scrollArea->getY();
    float aw = scrollArea->getWidth();
    sl->setScrlArea(ax, ay, aw, (float)sh);
}
void UnitSortScene::initSubHeader() {  }
void UnitSortScene::setLayoutControl(LayoutControl* a0) { m_208->addObject(a0); }
void UnitSortScene::setParam(int a, int b, int c)
{
    m_34c = c;
    if (c == 0x61 || c == 0x57e || c == 0x710)
        m_388 = true;
    if (c == 0x61 || c == 0x13d || c == 0x283 || c == 0x57e || c == 0x710)
        m_38a = true;
    if (c == 0x82) {
        m_38b = true;
        m_38c = true;
    } else if (c == 0x548)
        m_38c = true;
    switch (c) {
    case 0x84:
    case 0x13c:
    case 0x282:
    case 0x548:
        break;
    default:
        m_38d = true;
    }
    switch (c) {
    case 0x82:
    case 0x282:
        break;
    default:
        m_38e = true;
    }
    if (c == 0x1ec30)
        m_38b = true;
    UserSortInfo::shared()->getFlgWithSceneID(m_34c);
    m_378 = (long long)UserSortInfo::shared()->getFilterState1();
    m_380 = (decltype(m_380))UserSortInfo::shared()->getFilterState2();
    m_368 = UserSortInfo::shared()->getSelectState1();
    m_36c = UserSortInfo::shared()->getSelectState2();
    m_370 = UserSortInfo::shared()->getOrderFlg();
    m_35c = a;
    m_360 = b;
    setLayerID();
}
void UnitSortScene::setLayerID()
{
    int b = m_360;
    m_338 = b + 1;
    m_33c = b + 2;
    m_340 = b + 3;
    m_344 = b + 4;
    m_348 = b + 5;
}
void UnitSortScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    m_230 |= 1;
    GameLayer::shared()->setActive(m_33c, true);
    int id = m_338;
    float w = (float)BaseScene::getScreenWidth();
    float h = (float)BaseScene::getScreenHeight();
    GameScene::setMask(id, 0.0f, 0.0f, w, h);
    for (int i = m_35c; i <= m_360; i++) {
        GameLayer::shared()->setVisible(i, false);
        GameLayer::shared()->setActive(i, false);
    }
}
void UnitSortScene::onSceneInvisible()
{
    GameScene::onSceneInvisible();
    GameScene::removeMask(m_338);
    for (int i = m_338; i <= m_348; i++)
        GameLayer::shared()->clear(i);
    for (int i = m_35c; i <= m_360; i++) {
        GameLayer::shared()->setVisible(i, true);
        GameLayer::shared()->setActive(i, true);
    }
    if (m_365 && !UserState::shared()->isMultiPlayingFlg())
        setHeaderMenu(true);
}
void UnitSortScene::updateEvent() {  }
static const long long kFilterTab1[5] = {1, 2, 4, 8, 16};
static const long long kFilterTab2[7] = {64, 128, 256, 512, 1024, 2048, 16777216};
static inline int find9c(UnitSortScene* s, cocos2d::CCTouch* t, int& id)
{
    id = 0x9c40;
    if (s->isTouchObject(s->m_344, id, t)) return 0;
    id = 0x9c41;
    if (s->isTouchObject(s->m_344, id, t)) return 1;
    id = 0x9c42;
    if (s->isTouchObject(s->m_344, id, t)) return 2;
    id = 0x9c43;
    if (s->isTouchObject(s->m_344, id, t)) return 3;
    id = 0x9c44;
    if (s->isTouchObject(s->m_344, id, t)) return 4;
    id = 0x9c45;
    if (s->isTouchObject(s->m_344, id, t)) return 5;
    return -1;
}
static inline int find0a(UnitSortScene* s, cocos2d::CCTouch* t, int& id)
{
    id = 0xa028;
    if (s->isTouchObject(s->m_344, id, t)) return 0;
    id = 0xa029;
    if (s->isTouchObject(s->m_344, id, t)) return 1;
    id = 0xa02a;
    if (s->isTouchObject(s->m_344, id, t)) return 2;
    id = 0xa02b;
    if (s->isTouchObject(s->m_344, id, t)) return 3;
    id = 0xa02c;
    if (s->isTouchObject(s->m_344, id, t)) return 4;
    id = 0xa02d;
    if (s->isTouchObject(s->m_344, id, t)) return 5;
    id = 0xa02e;
    if (s->isTouchObject(s->m_344, id, t)) return 6;
    id = 0xa02f;
    if (s->isTouchObject(s->m_344, id, t)) return 7;
    return -1;
}
static inline int find75(UnitSortScene* s, cocos2d::CCTouch* t)
{
    if (s->isTouchObject(0x7530, t)) return 0;
    if (s->isTouchObject(0x7531, t)) return 1;
    if (s->isTouchObject(0x7532, t)) return 2;
    if (s->isTouchObject(0x7533, t)) return 3;
    if (s->isTouchObject(0x7534, t)) return 4;
    if (s->isTouchObject(0x7535, t)) return 5;
    if (s->isTouchObject(0x7536, t)) return 6;
    if (s->isTouchObject(0x7537, t)) return 7;
    if (s->isTouchObject(0x7538, t)) return 8;
    if (s->isTouchObject(0x7539, t)) return 9;
    if (s->isTouchObject(0x753a, t)) return 10;
    if (s->isTouchObject(0x753b, t)) return 11;
    if (s->isTouchObject(0x753c, t)) return 12;
    if (s->isTouchObject(0x753d, t)) return 13;
    return -1;
}
static inline void filterFinish(UnitSortScene* s)
{
    if (((~s->m_380) & 0x30330) == 0) return;
    s->m_378 = 0;
    s->m_380 = 0x383f0;
    s->updateFilterBtn(0);
}
static inline void filterToggle(UnitSortScene* s, int id, long long mask)
{
    if ((s->m_378 & mask) == mask) s->playOkSe();
    else s->playCancelSe();
    long long cur = s->m_378;
    long long on = cur | mask;
    long long off = cur ^ mask;
    s->m_378 = ((cur & mask) == mask) ? off : on;
    s->m_354 = id;
    s->updateFilterBtn(id);
}
static inline void filterApply(UnitSortScene* s, int id, long long mask)
{
    filterToggle(s, id, mask);
    s->clearLithographFlg(1, mask);
}
bool UnitSortScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchBegan(touch, event);
    GameLayer::shared()->getLayer(m_344)->unlockScrl();
    m_350 = false;
    if (isTouchObject(0x270f, touch)) {
        playCancelSe();
        m_170 &= ~0x28000;
        m_178 &= ~12;
        pushDecideButton();
        popScene(false);
        return true;
    }
    if (isTouchObject(0x2711, touch) && !m_364) {
        playOkSe();
        m_364 = true;
        GameLayer::shared()->setActive(m_344, true);
        GameLayer::shared()->setVisible(m_344, true);
        GameLayer::shared()->setActive(m_348, true);
        GameLayer::shared()->setVisible(m_348, true);
        GameLayer::shared()->setActive(m_340, false);
        GameLayer::shared()->setVisible(m_340, false);
        setTickerMessage("UNIT_FILTER");
        updateHeaderBtn();
        if (!m_374) {
            clock();
            setFilterBtn();
            m_374 = true;
            clock();
        }
        return true;
    }
    if (isTouchObject(0x2710, touch) && m_364) {
        playOkSe();
        m_364 = false;
        GameLayer::shared()->setActive(m_344, false);
        GameLayer::shared()->setVisible(m_344, false);
        GameLayer::shared()->setActive(m_348, false);
        GameLayer::shared()->setVisible(m_348, false);
        GameLayer::shared()->setActive(m_340, true);
        GameLayer::shared()->setVisible(m_340, true);
        setTickerMessage("UNIT_SORT");
        updateHeaderBtn();
        if (!m_374) {
            setSortBtn();
            m_374 = true;
        }
        return true;
    }
    if (isTouchObject(m_340, 0xea61, touch) || isTouchObject(m_348, 0xea62, touch)) {
        pushDecideButton();
        m_170 &= ~0x28000;
        m_178 &= ~12;
        playOkSe();
        popScene(false);
        return true;
    }
    if (m_364) {
        if (!GameUtils::isTouchRect(touch, m_208->getObject("clip_area"))) return true;
        int id = 0;
        int idx = find9c(this, touch, id);
        if (idx >= 0) {
            m_350 = true;
            GameLayer::shared()->getLayer(m_344)->lockScrl();
            unsigned int k = idx;
            long long mask;
            if (k <= 4) mask = kFilterTab1[k];
            else mask = 0x20;
            filterApply(this, id, mask);
        }
        int id2 = 0;
        int idx2 = find0a(this, touch, id2);
        if (idx2 >= 0) {
            m_350 = true;
            GameLayer::shared()->getLayer(m_344)->lockScrl();
            unsigned int k2 = idx2;
            long long mask2;
            if (k2 == 7) mask2 = 1LL << 32;
            else mask2 = kFilterTab2[k2];
            filterApply(this, id2, mask2);
        }
        int id3 = 0;
        id3 = 0xabe0;
        if (!(isTouchObject(m_344, id3, touch) && m_354 != id3)) {
        id3 = 0xabe1;
        if (!(isTouchObject(m_344, id3, touch) && m_354 != id3)) {
        id3 = 0xabe2;
        if (!(isTouchObject(m_344, id3, touch) && m_354 != id3)) {
        id3 = 0xabe3;
        if (isTouchObject(m_344, id3, touch) && m_354 != id3) {
            m_350 = true;
            GameLayer::shared()->getLayer(m_344)->lockScrl();
            filterToggle(this, id3, 0x8000);
            filterFinish(this);
        }
        return true;
        }
            m_350 = true;
            GameLayer::shared()->getLayer(m_344)->lockScrl();
            filterToggle(this, id3, 0x4000);
            filterFinish(this);
        return true;
        }
            m_350 = true;
            GameLayer::shared()->getLayer(m_344)->lockScrl();
            filterToggle(this, id3, 0x2000);
            filterFinish(this);
        return true;
        }
            m_350 = true;
            GameLayer::shared()->getLayer(m_344)->lockScrl();
            filterToggle(this, id3, 0x1000);
            filterFinish(this);
        return true;
    } else {
        int sel = find75(this, touch);
        if (sel >= 0) {
            int old = m_370;
            m_370 = (sel != 0);
            if (old != m_370 || m_368 != sel) {
                playOkSe();
                m_368 = sel;
            }
        }
        if (isTouchObject(0x7918, touch) && m_370) {
            playOkSe();
            m_370 = 0;
        } else if (isTouchObject(0x7919, touch) && !m_370) {
            playOkSe();
            m_370 = 1;
        }
        updateSortBtn();
        return true;
    }
}
void UnitSortScene::pushDecideButton()
{
    UserSortInfo::shared()->setSelectTab(m_364);
    if (m_368 == -1 && m_36c == -1) {
        UserSortInfo::shared()->setSelectState1(0);
        UserSortInfo::shared()->setSelectState2(-1);
        UserSortInfo::shared()->setOrderFlg(0);
    } else {
        UserSortInfo::shared()->setSelectState1(m_368);
        UserSortInfo::shared()->setSelectState2(m_36c);
        UserSortInfo::shared()->setOrderFlg(m_370);
    }
    UserSortInfo::shared()->setFilterState1((long long)m_378);
    UserSortInfo::shared()->setFilterState2((long long)m_380);
    UserSortInfo::shared()->setFlgWithSceneID(m_34c);
}
void UnitSortScene::updateHeaderBtn()
{
    LayoutCache* c = m_208->getObject(std::string("sort_btn"));
    float x = c->getX();
    float y = c->getY();
    setTabBtn((int)x, (int)y, 0, 10000, !m_364, std::string("sort_header_tab1_1.png"), std::string("sort_header_tab1_2.png"));
    LayoutCache* c2 = m_208->getObject(std::string("filter_btn"));
    float x2 = c2->getX();
    float y2 = c2->getY();
    setTabBtn((int)x2, (int)y2, 0, 10001, m_364, std::string("sort_header_tab2_1.png"), std::string("sort_header_tab2_2.png"));
}
void UnitSortScene::setSelectFlg(int v)
{
    int f = v != 0;
    int old = m_370;
    m_370 = f;
    if (old != f || m_368 != v) {
        playOkSe();
        m_368 = v;
    }
}
void UnitSortScene::updateSortBtn()
{
    LayoutCache* el = m_208->getObject("element_btn");
    for (int i = 0; i < 14; i++) {
        float x = el->getX();
        int row = i / 3;
        int col = i % 3;
        float fc = (float)col;
        float px = x + el->getWidth() * fc;
        float y = el->getY();
        float fr = (float)row;
        float py = y + (el->getHeight() + 18.0f) * fr;
        int w5 = col * 204;
        int w6 = row * 84;
                setChangeBtn((int)px, (int)py, m_340, i + 30000, w5, w6, !(i == m_368 || i == m_36c),
                     "sub_m_option_btn1.png", "sub_m_option_btn3.png");
    }
    LayoutCache* a = m_208->getObject("ascending_order_btn");
    float ax = a->getX();
    float ay = a->getY();
    setChangeBtn((int)ax, (int)ay, m_340, 31000, 0, 420, m_370 != 0,
                 "sub_s_option_btn1.png", "sub_s_option_btn2.png");
    LayoutCache* d = m_208->getObject("descending_order_btn");
    float dx = d->getX();
    float dy = d->getY();
    setChangeBtn((int)dx, (int)dy, m_340, 31001, 188, 420, m_370 == 0,
                 "sub_s_option_btn1.png", "sub_s_option_btn2.png");
}
void UnitSortScene::pushFilterBtn1(int idx, long long f)
{
    if ((m_378 & f) != f)
        playCancelSe();
    else
        playOkSe();
    long long m = (long long)m_378;
    m_354 = idx;
    m_378 = (f & ~m) != 0 ? (m | f) : (m ^ f);
    updateFilterBtn(idx);
    clearLithographFlg(1, f);
}
static const long long kBitTable[] = {1, 2, 4, 8, 16, 64, 128, 256, 512, 1024};
void* UnitSortScene::getBitElem(int i)
{
    if ((unsigned int)i <= 4)
        return (void*)kBitTable[i];
    return (void*)0x20;
}
static const long long kRareTable[] = {64, 128, 256, 512, 1024, 2048, 16777216};
void* UnitSortScene::getBitRare(int i)
{
    if ((unsigned int)i <= 6)
        return (void*)kRareTable[i];
    return (void*)0x100000000LL;
}
void UnitSortScene::touchMoved(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    BaseScene::touchMoved(t, e);
    if (m_364 && m_350) {
        long long bit = 0;
        int id = 0;
        if (isTouchObject(m_344, 0x9c40, t) && m_354 != 0x9c40) { bit = 1; id = 0x9c40; }
        else if (isTouchObject(m_344, 0x9c41, t) && m_354 != 0x9c41) { bit = 2; id = 0x9c41; }
        else if (isTouchObject(m_344, 0x9c42, t) && m_354 != 0x9c42) { bit = 4; id = 0x9c42; }
        else if (isTouchObject(m_344, 0x9c43, t) && m_354 != 0x9c43) { bit = 8; id = 0x9c43; }
        else if (isTouchObject(m_344, 0x9c44, t) && m_354 != 0x9c44) { bit = 0x10; id = 0x9c44; }
        else if (isTouchObject(m_344, 0x9c45, t) && m_354 != 0x9c45) { bit = 0x20; id = 0x9c45; }
        if (bit != 0) {
            if ((m_378 & bit) == bit) playOkSe();
            else playCancelSe();
            m_354 = id;
            if ((m_378 & bit) == bit) m_378 ^= bit;
            else m_378 |= bit;
            updateFilterBtn(id);
            clearLithographFlg(1, bit);
        }
        long long bit2 = 0;
        int id2 = 0;
        if (isTouchObject(m_344, 0xa028, t) && m_354 != 0xa028) { bit2 = 0x40; id2 = 0xa028; }
        else if (isTouchObject(m_344, 0xa029, t) && m_354 != 0xa029) { bit2 = 0x80; id2 = 0xa029; }
        else if (isTouchObject(m_344, 0xa02a, t) && m_354 != 0xa02a) { bit2 = 0x100; id2 = 0xa02a; }
        else if (isTouchObject(m_344, 0xa02b, t) && m_354 != 0xa02b) { bit2 = 0x200; id2 = 0xa02b; }
        else if (isTouchObject(m_344, 0xa02c, t) && m_354 != 0xa02c) { bit2 = 0x400; id2 = 0xa02c; }
        else if (isTouchObject(m_344, 0xa02d, t) && m_354 != 0xa02d) { bit2 = 0x800; id2 = 0xa02d; }
        else if (isTouchObject(m_344, 0xa02e, t) && m_354 != 0xa02e) { bit2 = 0x1000000; id2 = 0xa02e; }
        else if (isTouchObject(m_344, 0xa02f, t) && m_354 != 0xa02f) { bit2 = 0x100000000LL; id2 = 0xa02f; }
        if (bit2 != 0) {
            if ((m_378 & bit2) == bit2) playOkSe();
            else playCancelSe();
            m_354 = id2;
            if ((m_378 & bit2) == bit2) m_378 ^= bit2;
            else m_378 |= bit2;
            updateFilterBtn(id2);
            clearLithographFlg(1, bit2);
        }
                if (isTouchObject(m_344, 0xabe0, t) && m_354 != 0xabe0) {
            if (m_378 & 0x1000) playOkSe(); else playCancelSe();
            if (m_378 & 0x1000) m_378 ^= 0x1000; else m_378 |= 0x1000;
            m_354 = 0xabe0;
            updateFilterBtn(0xabe0);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        }
        else if (isTouchObject(m_344, 0xabe1, t) && m_354 != 0xabe1) {
            if (m_378 & 0x2000) playOkSe(); else playCancelSe();
            if (m_378 & 0x2000) m_378 ^= 0x2000; else m_378 |= 0x2000;
            m_354 = 0xabe1;
            updateFilterBtn(0xabe1);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        }
        else if (isTouchObject(m_344, 0xabe2, t) && m_354 != 0xabe2) {
            if (m_378 & 0x4000) playOkSe(); else playCancelSe();
            if (m_378 & 0x4000) m_378 ^= 0x4000; else m_378 |= 0x4000;
            m_354 = 0xabe2;
            updateFilterBtn(0xabe2);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        }
        else if (isTouchObject(m_344, 0xabe3, t) && m_354 != 0xabe3) {
            if (m_378 & 0x8000) playOkSe(); else playCancelSe();
            if (m_378 & 0x8000) m_378 ^= 0x8000; else m_378 |= 0x8000;
            m_354 = 0xabe3;
            updateFilterBtn(0xabe3);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        }
    }
}
void UnitSortScene::touchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    GameScene::touchEnded(touch, event);
    m_350 = false;
    m_354 = 0;
    if (!m_364) return;
    if (GameUtils::isTouchRect(touch, m_208->getObject("clip_area"))) {
        int y = GameLayer::shared()->getScrlY(m_344);
        if (isTouchObject(0xabe4, touch, 0, y)) {
            if (m_378 & 0x10000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x10000LL) m_378 ^= 0x10000LL; else m_378 |= 0x10000LL;
            m_354 = 0xabe4;
            updateFilterBtn(0xabe4);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if ((m_378 & 0x30000) == 0x30000) {
                m_378 ^= 0x20000;
                updateFilterBtn(0xabe5);
            }
        } else if (isTouchObject(0xabe5, touch, 0, y)) {
            if (m_378 & 0x20000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x20000LL) m_378 ^= 0x20000LL; else m_378 |= 0x20000LL;
            m_354 = 0xabe5;
            updateFilterBtn(0xabe5);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if ((m_378 & 0x30000) == 0x30000) {
                m_378 ^= 0x10000;
                updateFilterBtn(0xabe4);
            }
        } else if (isTouchObject(0xabe6, touch, 0, y)) {
            if (m_378 & 0x40000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x40000LL) m_378 ^= 0x40000LL; else m_378 |= 0x40000LL;
            m_354 = 0xabe6;
            updateFilterBtn(0xabe6);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if ((m_378 & 0xc0000) == 0xc0000) {
                m_378 ^= 0x80000;
                updateFilterBtn(0xabe7);
            }
        } else if (isTouchObject(0xabe7, touch, 0, y)) {
            if (m_378 & 0x80000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x80000LL) m_378 ^= 0x80000LL; else m_378 |= 0x80000LL;
            m_354 = 0xabe7;
            updateFilterBtn(0xabe7);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if ((m_378 & 0xc0000) == 0xc0000) {
                m_378 ^= 0x40000;
                updateFilterBtn(0xabe6);
            }
        } else if (isTouchObject(0xabe8, touch, 0, y)) {
            if (m_378 & 0x100000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x100000LL) m_378 ^= 0x100000LL; else m_378 |= 0x100000LL;
            m_354 = 0xabe8;
            updateFilterBtn(0xabe8);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if ((m_378 & 0x300000) == 0x300000) {
                m_378 ^= 0x200000;
                updateFilterBtn(0xabe9);
            }
        } else if (isTouchObject(0xabe9, touch, 0, y)) {
            if (m_378 & 0x200000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x200000LL) m_378 ^= 0x200000LL; else m_378 |= 0x200000LL;
            m_354 = 0xabe9;
            updateFilterBtn(0xabe9);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if ((m_378 & 0x300000) == 0x300000) {
                m_378 ^= 0x100000;
                updateFilterBtn(0xabe8);
            }
        } else if (isTouchObject(0xabea, touch, 0, y)) {
            if (m_378 & 0x400000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x400000LL) m_378 ^= 0x400000LL; else m_378 |= 0x400000LL;
            m_354 = 0xabea;
            updateFilterBtn(0xabea);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabeb, touch, 0, y)) {
            if (m_378 & 0x800000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x800000LL) m_378 ^= 0x800000LL; else m_378 |= 0x800000LL;
            m_354 = 0xabeb;
            updateFilterBtn(0xabeb);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabec, touch, 0, y)) {
            if (m_378 & 0x2000000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x2000000LL) m_378 ^= 0x2000000LL; else m_378 |= 0x2000000LL;
            m_354 = 0xabec;
            updateFilterBtn(0xabec);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabed, touch, 0, y)) {
            if (m_378 & 0x4000000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x4000000LL) m_378 ^= 0x4000000LL; else m_378 |= 0x4000000LL;
            m_354 = 0xabed;
            updateFilterBtn(0xabed);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabee, touch, 0, y)) {
            if (m_378 & 0x8000000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x8000000LL) m_378 ^= 0x8000000LL; else m_378 |= 0x8000000LL;
            m_354 = 0xabee;
            updateFilterBtn(0xabee);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabef, touch, 0, y)) {
            if (m_378 & 0x10000000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x10000000LL) m_378 ^= 0x10000000LL; else m_378 |= 0x10000000LL;
            m_354 = 0xabef;
            updateFilterBtn(0xabef);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabf0, touch, 0, y)) {
            if (m_378 & 0x20000000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x20000000LL) m_378 ^= 0x20000000LL; else m_378 |= 0x20000000LL;
            m_354 = 0xabf0;
            updateFilterBtn(0xabf0);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabf1, touch, 0, y)) {
            if (m_378 & 0x40000000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x40000000LL) m_378 ^= 0x40000000LL; else m_378 |= 0x40000000LL;
            m_354 = 0xabf1;
            updateFilterBtn(0xabf1);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if ((m_378 & 0x40000000) && (m_380 & 1)) {
                m_380 ^= 0x1;
                updateFilterBtn(0xabf4);
            }
        } else if (isTouchObject(0xabf2, touch, 0, y)) {
            if (m_378 & 0x80000000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x80000000LL) m_378 ^= 0x80000000LL; else m_378 |= 0x80000000LL;
            m_354 = 0xabf2;
            updateFilterBtn(0xabf2);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabf3, touch, 0, y)) {
            if (m_378 & 0x800000000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x800000000LL) m_378 ^= 0x800000000LL; else m_378 |= 0x800000000LL;
            m_354 = 0xabf3;
            updateFilterBtn(0xabf3);
            if ((m_380 & 0x30330) != 0x30330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabf4, touch, 0, y)) {
            if (m_380 & 0x1LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x1LL) m_380 ^= 0x1LL; else m_380 |= 0x1LL;
            m_354 = 0xabf4;
            updateFilterBtn(0xabf4);
            if ((m_380 & 0x10330) != 0x10330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if ((m_378 & 0x40000000) && (m_380 & 1)) {
                m_378 ^= 0x40000000;
                updateFilterBtn(0xabf1);
            }
        } else if (isTouchObject(0xabf5, touch, 0, y)) {
            if (m_380 & 0x2LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x2LL) m_380 ^= 0x2LL; else m_380 |= 0x2LL;
            m_354 = 0xabf5;
            updateFilterBtn(0xabf5);
            if ((m_380 & 0x10330) != 0x10330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if ((m_380 & 0x6) == 0x6) {
                m_380 ^= 0x4;
                updateFilterBtn(0xabf6);
            }
        } else if (isTouchObject(0xabf6, touch, 0, y)) {
            if (m_380 & 0x4LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x4LL) m_380 ^= 0x4LL; else m_380 |= 0x4LL;
            m_354 = 0xabf6;
            updateFilterBtn(0xabf6);
            if ((m_380 & 0x10330) != 0x10330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if ((m_380 & 0x6) == 0x6) {
                m_380 ^= 0x2;
                updateFilterBtn(0xabf5);
            }
        } else if (isTouchObject(0xabf7, touch, 0, y)) {
            if (m_380 & 0x8LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x8LL) m_380 ^= 0x8LL; else m_380 |= 0x8LL;
            m_354 = 0xabf7;
            updateFilterBtn(0xabf7);
            if ((m_380 & 0x10330) != 0x10330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabf8, touch, 0, y)) {
            if (m_380 & 0x10LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x10LL) m_380 ^= 0x10LL; else m_380 |= 0x10LL;
            m_354 = 0xabf8;
            updateFilterBtn(0xabf8);
            if (m_380 & 0x10) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            } else {
                m_378 = ~0x101000fc0LL;
                m_380 = ~0x10LL;
                if (m_389) {
                    m_378 &= ~0x40000000LL;
                    m_380 &= ~1LL;
                }
                if (m_388) m_380 &= ~6LL;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabf9, touch, 0, y)) {
            if (m_380 & 0x20LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x20LL) m_380 ^= 0x20LL; else m_380 |= 0x20LL;
            m_354 = 0xabf9;
            updateFilterBtn(0xabf9);
            if (m_380 & 0x20) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            } else {
                m_378 = -1;
                m_380 = ~0x20LL;
                if (m_389) {
                    m_378 &= ~0x40000000LL;
                    m_380 &= ~1LL;
                }
                if (m_388) m_380 &= ~6LL;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabfa, touch, 0, y)) {
            if (m_380 & 0x40LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x40LL) m_380 ^= 0x40LL; else m_380 |= 0x40LL;
            m_354 = 0xabfa;
            updateFilterBtn(0xabfa);
            long long flg = 0;
            if ((m_380 & 0x330) != 0x330) {
                flg = 0x383b0;
            } else if (!(m_380 & 0x10000)) {
                flg = 0x383f0;
            }
            if (flg) {
                m_378 = 0;
                m_380 = flg;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabfb, touch, 0, y)) {
            if (m_380 & 0x80LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x80LL) m_380 ^= 0x80LL; else m_380 |= 0x80LL;
            m_354 = 0xabfb;
            updateFilterBtn(0xabfb);
            long long flg = 0;
            if ((m_380 & 0x330) != 0x330) {
                flg = 0x38370;
            } else if (!(m_380 & 0x10000)) {
                flg = 0x383f0;
            }
            if (flg) {
                m_378 = 0;
                m_380 = flg;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabfc, touch, 0, y)) {
            if (m_380 & 0x100LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x100LL) m_380 ^= 0x100LL; else m_380 |= 0x100LL;
            m_354 = 0xabfc;
            updateFilterBtn(0xabfc);
            if (m_380 & 0x100) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            } else {
                m_378 = ~0x101000fc0LL;
                m_380 = ~0x100LL;
                if (m_389) {
                    m_378 &= ~0x40000000LL;
                    m_380 &= ~1LL;
                }
                if (m_388) m_380 &= ~6LL;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabfd, touch, 0, y)) {
            if (m_380 & 0x200LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x200LL) m_380 ^= 0x200LL; else m_380 |= 0x200LL;
            m_354 = 0xabfd;
            updateFilterBtn(0xabfd);
            if (m_380 & 0x200) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            } else {
                m_378 = ~0x101000fc0LL;
                m_380 = ~0x200LL;
                if (m_389) {
                    m_378 &= ~0x40000000LL;
                    m_380 &= ~1LL;
                }
                if (m_388) m_380 &= ~6LL;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabff, touch, 0, y)) {
            if (m_380 & 0x8000LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x8000LL) m_380 ^= 0x8000LL; else m_380 |= 0x8000LL;
            m_354 = 0xabff;
            updateFilterBtn(0xabff);
            long long flg = 0;
            if ((m_380 & 0x330) != 0x330) {
                flg = 0x383f0;
            } else if (!(m_380 & 0x10000)) {
                flg = 0x303f0;
            }
            if (flg) {
                m_378 = 0;
                m_380 = flg;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xabfe, touch, 0, y)) {
            if (m_380 & 0x10000LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x10000LL) m_380 ^= 0x10000LL; else m_380 |= 0x10000LL;
            m_354 = 0xabfe;
            updateFilterBtn(0xabfe);
            if (m_380 & 0x10000) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            } else {
                m_378 = ~0x3fLL;
                m_380 = ~0x10000LL;
                if (m_389) {
                    m_378 &= ~0x40000000LL;
                    m_380 &= ~1LL;
                }
                if (m_388) m_380 &= ~6LL;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xac00, touch, 0, y)) {
            if (m_378 & 0x200000000000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x200000000000LL) m_378 ^= 0x200000000000LL; else m_378 |= 0x200000000000LL;
            m_354 = 0xac00;
            updateFilterBtn(0xac00);
            if ((m_380 & 0x10330) != 0x10330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if (!(m_380 & 0x20000) && (m_378 & 0x600000000000LL) == 0x600000000000LL) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xac01, touch, 0, y)) {
            if (m_378 & 0x400000000000LL) playOkSe(); else playCancelSe();
            if (m_378 & 0x400000000000LL) m_378 ^= 0x400000000000LL; else m_378 |= 0x400000000000LL;
            m_354 = 0xac01;
            updateFilterBtn(0xac01);
            if ((m_380 & 0x10330) != 0x10330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if (!(m_380 & 0x20000) && (m_378 & 0x600000000000LL) == 0x600000000000LL) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        } else if (isTouchObject(0xac02, touch, 0, y)) {
            if (m_380 & 0x20000LL) playOkSe(); else playCancelSe();
            if (m_380 & 0x20000LL) m_380 ^= 0x20000LL; else m_380 |= 0x20000LL;
            m_354 = 0xac02;
            updateFilterBtn(0xac02);
            if ((m_380 & 0x10330) != 0x10330) {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
            if (!(m_380 & 0x20000)) {
                m_378 = ~0x60000000003fLL;
                m_380 = ~0x20000LL;
                if (m_389) {
                    m_378 &= ~0x40000000LL;
                    m_380 &= ~1LL;
                }
                if (m_388) m_380 &= ~6LL;
                updateFilterBtn(0);
            } else {
                m_378 = 0;
                m_380 = 0x383f0;
                updateFilterBtn(0);
            }
        }
        for (int i = 0; i < 3; i++) {
            if (isTouchObject(0xa410 + i, touch, 0, y)) {
                long long bit = GameUtils::getBitSex(i);
                if ((m_378 & bit) == bit) playOkSe(); else playCancelSe();
                if ((m_378 & bit) == bit) m_378 ^= bit; else m_378 |= bit;
                m_354 = 0xa410 + i;
                updateFilterBtn(0xa410 + i);
                clearLithographFlg(1, bit);
                break;
            }
        }
        for (int i = 0; i < 6; i++) {
            if (isTouchObject(0xa7f8 + i, touch, 0, y)) {
                long long bit = GameUtils::getBitUnitType(i);
                if ((m_378 & bit) == bit) playOkSe(); else playCancelSe();
                if ((m_378 & bit) == bit) m_378 ^= bit; else m_378 |= bit;
                m_354 = 0xa7f8 + i;
                updateFilterBtn(0xa7f8 + i);
                clearLithographFlg(1, bit);
                break;
            }
        }
    }
    if (isTouchObject(m_348, 0xac04, touch)) {
        playOkSe();
        m_378 = 0;
        m_380 = 0x383f0;
        updateFilterBtn(0);
    } else if (isTouchObject(m_348, 0xac03, touch)) {
        playCancelSe();
        m_378 = -1;
        m_380 = -1;
        if (m_389) {
            m_378 &= ~0x40000000LL;
            m_380 &= ~1LL;
        }
        if (m_388) m_380 &= ~6LL;
        m_380 ^= 0x1c00;
        updateFilterBtn(0);
    }
}
bool UnitSortScene::checkFilterState1(long long x)
{
    return (x & ~(long long)m_378) == 0;
}
void UnitSortScene::setFilterState1(long long v) {
    if ((v & ~m_378) == 0) m_378 = m_378 ^ v;
    else m_378 = m_378 | v;
}
extern bool FUNC_UNIT_VIRTUALLY;
static inline long long getSortBit(int i)
{
    switch (i) {
    case 0: return 1LL << 0;
    case 1: return 1LL << 1;
    case 2: return 1LL << 2;
    case 3: return 1LL << 3;
    case 4: return 1LL << 4;
    default: return 1LL << 5;
    }
}
static inline long long getRareBit(int i)
{
    switch (i) {
    case 0: return 1LL << 6;
    case 1: return 1LL << 7;
    case 2: return 1LL << 8;
    case 3: return 1LL << 9;
    case 4: return 1LL << 10;
    case 5: return 1LL << 11;
    case 6: return 1LL << 24;
    default: return 1LL << 32;
    }
}
#define isFilterOn(b) (((b) & ~m_378) == 0)
#define isFilter2On(b) (((b) & ~m_380) == 0)
void UnitSortScene::updateFilterBtn(int filterType)
{
    if (filterType == 0 || (filterType >= 40000 && filterType < 40006)) {
        LayoutCache* p = m_208->getObject("element_1_btn");
        for (int i = 0; i < 6; i++) {
            float x = p->getX() + (i % 6) * (p->getWidth() + 1.7);
            float y = p->getY();
            setChangeBtn(x, y, m_344, 40000 + i, i * 98, 484,
                         isFilterOn(getSortBit(i)), "sub_sss_option_btn1.png", "sub_sss_option_btn2.png");
        }
    }
    if (filterType == 0 || (filterType >= 41000 && filterType < 41008)) {
        if (FUNC_UNIT_VIRTUALLY) {
            LayoutCache* p = m_208->getObject("rare_1_btn");
            for (int i = 0; i < 8; i++) {
                float x = p->getX() + i * 37.8f;
                float y = p->getY();
            std::string btn1 = "sub_ssss2_option_btn1.png";
            std::string btn2 = "sub_ssss2_option_btn2.png";
            setChangeBtn(x, y, m_344, 41000 + i, i * 74, 568, isFilterOn(getRareBit(i)), btn1, btn2);
            }
        } else {
            LayoutCache* p = m_208->getObject("rare_1_btn");
            for (int i = 0; i < 7; i++) {
                float x = p->getX() + i * (p->getWidth() + 1.33);
                float y = p->getY();
            setChangeBtn(x, y, m_344, 41000 + i, i * 84, 568,
                             isFilterOn(getRareBit(i)), "sub_ssss_option_btn1.png", "sub_ssss_option_btn2.png");
            }
        }
    }
if (filterType == 0 || filterType == 44000) {
        LayoutCache* p = m_208->getObject("general_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44000, 0, 652, isFilterOn(1LL << 12), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44001) {
        LayoutCache* p = m_208->getObject("evo_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44001, 151, 652, isFilterOn(1LL << 13), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44002) {
        LayoutCache* p = m_208->getObject("reinforce_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44002, 302, 652, isFilterOn(1LL << 14), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44003) {
        LayoutCache* p = m_208->getObject("sell_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44003, 453, 652, isFilterOn(1LL << 15), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44004) {
        LayoutCache* p = m_208->getObject("level_max_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44004, 0, 736, isFilterOn(1LL << 16), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44005) {
        LayoutCache* p = m_208->getObject("level_not_max_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44005, 151, 736, isFilterOn(1LL << 17), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44010) {
        LayoutCache* p = m_208->getObject("param_on_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44010, 302, 736, isFilterOn(1LL << 22), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44011) {
        LayoutCache* p = m_208->getObject("param_off_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44011, 453, 736, isFilterOn(1LL << 23), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44006) {
        LayoutCache* p = m_208->getObject("sphere_eqp_on_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44006, 0, 820, isFilterOn(1LL << 18), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44007) {
        LayoutCache* p = m_208->getObject("sphere_eqp_off_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44007, 151, 820, isFilterOn(1LL << 19), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44008) {
        LayoutCache* p = m_208->getObject("sphere_num_1_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44008, 302, 820, isFilterOn(1LL << 20), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44009) {
        LayoutCache* p = m_208->getObject("sphere_num_2_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44009, 453, 820, isFilterOn(1LL << 21), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44012) {
        LayoutCache* p = m_208->getObject("bb_type_atk_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44012, 0, 904, isFilterOn(1LL << 25), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44013) {
        LayoutCache* p = m_208->getObject("bb_type_heal_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44013, 151, 904, isFilterOn(1LL << 26), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44014) {
        LayoutCache* p = m_208->getObject("bb_type_support_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44014, 302, 904, isFilterOn(1LL << 27), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44015) {
        LayoutCache* p = m_208->getObject("wakeup_SBB_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44015, 0, 988, isFilterOn(1LL << 28), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44016) {
        LayoutCache* p = m_208->getObject("wakeup_UBB_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44016, 151, 988, isFilterOn(1LL << 29), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44018) {
        LayoutCache* p = m_208->getObject("extra_skill2_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44018, 302, 988, isFilterOn(1LL << 31), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44019) {
        LayoutCache* p = m_208->getObject("fe_skill_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44019, 453, 1408, isFilterOn(1LL << 35), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (!m_389) {
        if (filterType == 0 || filterType == 44017) {
            LayoutCache* p = m_208->getObject("favorite_btn");
            float x = p->getX();
            float y = p->getY();
            setChangeBtn(x, y, m_344, 44017, 453, 988, isFilterOn(1LL << 30), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
        }
        if (filterType == 0 || filterType == 44020) {
            LayoutCache* p = m_208->getObject("favorite_not_btn");
            float x = p->getX();
            float y = p->getY();
            setChangeBtn(x, y, m_344, 44020, 453, 1072, isFilter2On(1LL << 0), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
        }
    }
    if (!m_388) {
        if (filterType == 0 || filterType == 44021) {
            LayoutCache* p = m_208->getObject("party_btn");
            float x = p->getX();
            float y = p->getY();
            setChangeBtn(x, y, m_344, 44021, 151, 1072, isFilter2On(1LL << 1), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
        }
        if (filterType == 0 || filterType == 44022) {
            LayoutCache* p = m_208->getObject("party_not_btn");
            float x = p->getX();
            float y = p->getY();
            setChangeBtn(x, y, m_344, 44022, 302, 1072, isFilter2On(1LL << 2), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
        }
    }
    if (filterType == 0 || filterType == 44023) {
        LayoutCache* p = m_208->getObject("param_max_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44023, 0, 1072, isFilter2On(1LL << 3), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || (filterType >= 42000 && filterType < 42003)) {
        const int posX[] = {151, 453, 0};
        const int posY[] = {1324, 1240, 1324};
        for (int i = 0; i < 3; i++) {
            std::string name = "sex_";
            name += CommonUtils::IntToString(i);
            name += "_btn";
            LayoutCache* p = m_208->getObject(name);
            float x = p->getX();
            float y = p->getY();
            setChangeBtn(x, y, m_344, 42000 + i, posX[i], posY[i],
                         isFilterOn(GameUtils::getBitSex(i)), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
        }
    }
    if (filterType == 0 || (filterType >= 43000 && filterType < 43006)) {
        const int posX[] = {302, 453, 0, 151, 302};
        const int posY[] = {1324, 1324, 1408, 1408, 1408};
        for (int i = 0; i < 6; i++) {
            std::string name = "type_";
            name += CommonUtils::IntToString(i + 1);
            name += "_btn";
            LayoutCache* p = m_208->getObject(name);
            float x = p->getX();
            float y = p->getY();
            setChangeBtn(x, y, m_344, 43000 + i, posX[i], posY[i],
                         isFilterOn(GameUtils::getBitUnitType(i)), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
        }
    }
    if (m_38a) {
        return;
    }
    int off = 0;
    if (m_388) {
        off = -42;
    }
    if (m_389) {
        off -= 42;
    }
    {
        LayoutCache* p = m_208->getObject("not_elgif_btn");
        float x = p->getX();
        float y = p->getY() + off;
        GraphicUtils::fillRect(m_344, x, y - 7.0f, CommonUtils::getScreenWidth() - x * 2, 1.0f,
                               GameScene::getSystemColor("INFO_LABEL"));
    }
if ((filterType == 0 || filterType == 44028) && !m_38d) {
        LayoutCache* p = m_208->getObject("elgif_detail_btn");
        float x = p->getX();
        float y = p->getY() + off;
        if (m_38c) {
            LayoutCache* q = m_208->getObject("emgif_only_btn");
            x = q->getX();
        }
        setChangeBtn(x, y, m_344, 44028, 453, 1156, isFilter2On(1LL << 8), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if ((filterType == 0 || filterType == 44029) && !m_38e) {
        LayoutCache* p = m_208->getObject("exskill2_detail_btn");
        float x = p->getX();
        float y = p->getY() + off;
        if (m_38d && m_38c) {
            LayoutCache* q = m_208->getObject("not_elgif_btn");
            x = q->getX();
            y = q->getY() + off;
        }
        setChangeBtn(x, y, m_344, 44029, 0, 1240, isFilter2On(1LL << 9), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if ((filterType == 0 || filterType == 44024) && !m_38b) {
        LayoutCache* p = m_208->getObject("elgif_only_btn");
        float x = p->getX();
        float y = p->getY() + off;
        setChangeBtn(x, y, m_344, 44024, 453, 904, isFilter2On(1LL << 4), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if ((filterType == 0 || filterType == 44025) && !m_38c) {
        LayoutCache* p = m_208->getObject("emgif_only_btn");
        float x = p->getX();
        float y = p->getY() + off;
        setChangeBtn(x, y, m_344, 44025, 0, 1156, isFilter2On(1LL << 5), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if ((filterType == 0 || filterType == 44026) && !m_38b) {
        LayoutCache* p = m_208->getObject("not_elgif_btn");
        float x = p->getX();
        float y = p->getY() + off;
        setChangeBtn(x, y, m_344, 44026, 151, 1156, isFilter2On(1LL << 6), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if ((filterType == 0 || filterType == 44027) && !m_38c) {
        LayoutCache* p = m_208->getObject("not_emgif_btn");
        float x = p->getX();
        float y = p->getY() + off;
        setChangeBtn(x, y, m_344, 44027, 302, 1156, isFilter2On(1LL << 7), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if ((filterType == 0 || filterType == 44031) && !m_38f) {
        LayoutCache* p = m_208->getObject("not_golems_btn");
        float x = p->getX();
        float y = p->getY() + off;
        setChangeBtn(x, y, m_344, 44031, 151, 1156, isFilter2On(1LL << 15), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if ((filterType == 0 || filterType == 44030) && !m_38f) {
        LayoutCache* p = m_208->getObject("golems_only_btn");
        float x = p->getX();
        float y = p->getY() + off;
        setChangeBtn(x, y, m_344, 44030, 453, 904, isFilter2On(1LL << 16), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44032) {
        LayoutCache* p = m_208->getObject("dbb_unlock_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44032, 0, 652, isFilterOn(1LL << 45), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44033) {
        LayoutCache* p = m_208->getObject("dbb_locked_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44033, 151, 652, isFilterOn(1LL << 46), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
    if (filterType == 0 || filterType == 44034) {
        LayoutCache* p = m_208->getObject("dbb_only_btn");
        float x = p->getX();
        float y = p->getY();
        setChangeBtn(x, y, m_344, 44034, 151, 652, isFilter2On(1LL << 17), "sub_ss_option_btn1.png", "sub_ss_option_btn2.png");
    }
}
bool UnitSortScene::checkFilterState2(long long v) {
    return (v & ~m_380) == 0;
}
void UnitSortScene::setFilterState2(long long v) {
    if ((v & ~m_380) == 0) m_380 = m_380 ^ v;
    else m_380 = m_380 | v;
}
void UnitSortScene::pushFilterBtn2(int v, long long x) {
    if ((x & m_380) == x) GameScene::playOkSe();
    else GameScene::playCancelSe();
    m_354 = v;
    setFilterState2(x);
    updateFilterBtn(v);
    unsigned int k = (unsigned int)(v - 0xabf8);
    if (k <= 6 && ((1u << k) & 0x73)) return;
    clearLithographFlg(2, x);
}
void UnitSortScene::clearAllFlgForLithograph(int id) {
    m_378 = -1;
    m_380 = -1;
    switch (id) {
    case 0xabf8:
        setFilterState2(0x10);
        setFilterState1(0x101000fc0LL);
        break;
    case 0xabf9:
        setFilterState2(0x20);
        break;
    case 0xabfc:
        setFilterState2(0x100);
        setFilterState1(0x101000fc0LL);
        break;
    case 0xabfd:
        setFilterState2(0x200);
        setFilterState1(0x101000fc0LL);
        break;
    case 0xabfe:
        setFilterState2(0x10000);
        setFilterState1(0x3f);
        break;
    case 0xac02:
        setFilterState2(0x20000);
        setFilterState1(0x60000000003fLL);
        break;
    }
    if (m_389) {
        setFilterState1(0x40000000);
        setFilterState2(1);
    }
    if (m_388) setFilterState2(6);
}
void UnitSortScene::selectAllFlg() {
    m_378 = 0;
    m_380 = 230384;
}
void UnitSortScene::clearAllFlg() {
    m_380 = -1;
    m_378 = -1;
    long long v = -1;
    if (m_389) {
        m_378 = -1073741825LL;
        m_380 = -2;
        v = -2;
    }
    if (m_388) {
        v &= ~6LL;
        m_380 = v;
    }
    m_380 = v ^ 0x1c00;
}
bool UnitSortScene::touchBackPressed() {
    GameScene::playCancelSe();
    m_170 &= 0xfffd7fff;
    m_178 &= 0xf3;
    pushDecideButton();
    popScene(false);
    return true;
}
void UnitSortScene::setTabBtn(int x, int y, int, int tag, bool sel, std::string a, std::string b) {
    {
        std::string batchName = a + "_B";
        std::string key = a;
        cocos2d::CCSpriteBatchNode* batch = getCacheBatchNode(batchName, std::string());
        if (!batch) {
            batch = new cocos2d::CCSpriteBatchNode();
            batch->autorelease();
            batch->initWithTexture(CommonUtils::getTextureForResource(a), 1);
            GameLayer::shared()->addChild(m_33c, 0, batch);
            setCacheBatchNode(batchName, std::string(), batch);
        }
        std::string spriteName = a + "_S";
        GameSprite* sprite = getCacheSprite(key, spriteName);
        if (!sprite) {
            sprite = GameSprite::init(batch->getTexture());
            batch->addChild(sprite);
            setCacheSprite(key, spriteName, sprite);
        }
        sprite->setVisible(sel);
        sprite->setTag(tag);
        sprite->setPosition(x, y);
    }
    {
        std::string batchName = b + "_B";
        std::string key = b;
        cocos2d::CCSpriteBatchNode* batch = getCacheBatchNode(batchName, std::string());
        if (!batch) {
            batch = new cocos2d::CCSpriteBatchNode();
            batch->autorelease();
            batch->initWithTexture(CommonUtils::getTextureForResource(b), 1);
            GameLayer::shared()->addChild(m_33c, 0, batch);
            setCacheBatchNode(batchName, std::string(), batch);
        }
        std::string spriteName = b + "_S";
        GameSprite* sprite = getCacheSprite(key, spriteName);
        if (!sprite) {
            sprite = GameSprite::init(batch->getTexture());
            batch->addChild(sprite);
            setCacheSprite(key, spriteName, sprite);
        }
        sprite->setVisible(!sel);
        sprite->setTag(tag);
        sprite->setPosition(x, y);
    }
}
void UnitSortScene::setChangeBtn(int x, int y, int layer, int id, int w, int h, bool on, std::string img1, std::string img2) {
    bool isA = id == 0xa7fd;
    bool isB = id == 0xabff;
    bool isC = id == 0xabfe;
    bool isD = id == 0xac00;
    bool isE = id == 0xac01;
    bool isF = id == 0xac02;
    float bw;
    int bh;
    {
        std::string key = img1;
        key += CommonUtils::IntToString(layer);
        key += "_key";
        CCSpriteBatchNode* batch = getCacheBatchNode(key, "");
        if (!batch) {
            batch = new CCSpriteBatchNode();
            batch->autorelease();
            batch->initWithTexture(CommonUtils::getTextureForResource(img1), 1);
            GameLayer::shared()->addChild(layer, 10, batch);
            setCacheBatchNode(key, "", batch);
        }
        std::string name = "btn";
        name += CommonUtils::IntToString(id);
        GameSprite* btn = getCacheSprite(key, name);
        if (!btn) {
            btn = GameSprite::init(batch->getTexture());
            batch->addChild(btn);
            setCacheSprite(key, name, btn);
            btn->setPosition(x, y);
        }
        bw = btn->getWidth();
        bh = btn->getHeight();
        btn->setVisible(false);
        btn->setTag(-1);
        if (!on) {
            btn->setVisible(true);
            btn->setTag(id);
        }
    }
    {
        std::string key = "btn_sort_filter_on_label";
        key += CommonUtils::IntToString(layer);
int lw = bw;
        int lh = bh;

        if ((id >= 0xabfe && id <= 0xac02) || id == 0xa7fd) {
            key += CommonUtils::IntToString(id);
        }
        CCSpriteBatchNode* batch = getCacheBatchNode(key, "");
        if (!batch) {
            CCTexture2D* tex;
            if (isA)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_unittype6_label1.png");
            else if (isB)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_notgolems_label1.png");
            else if (isC)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_golemsonly_label1.png");
            else if (isD)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_dbb_unlock_label1.png");
            else if (isE)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_dbb_lock_label1.png");
            else if (isF)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_dbb_only_label1.png");
            else 
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_label1.png");
            batch = new CCSpriteBatchNode();
            batch->autorelease();
            batch->initWithTexture(tex, 1);
            GameLayer::shared()->addChild(layer, 100, batch);
            setCacheBatchNode(key, "", batch);
        }
                std::string name = "label" + CommonUtils::IntToString(id);
        GameSprite* label = getCacheSprite(key, name);
        if (!label) {
            CCTexture2D* tex = batch->getTexture();
            if ((id >= 0xabfe && id <= 0xac02) || id == 0xa7fd) {
                label = GameSprite::init(tex);
                label->setAnchorPoint(CCPoint(0.5f, 0.5f));
            } else {
                label = GameSprite::init(tex, CCRect(w / 2, h / 2, lw, lh));
            }
            batch->addChild(label);
            setCacheSprite(key, name, label);
        }
        label->setVisible(false);
        float px = lw * 0.5f + x;
        float py = lh * 0.5f + y;
        label->setPosition(px, py);
        if (!on) {
            label->setVisible(true);
        }
    }
    {
        std::string key = img2;
        key += CommonUtils::IntToString(layer);
        key += "_key";
        CCSpriteBatchNode* batch = getCacheBatchNode(key, "");
        if (!batch) {
            batch = new CCSpriteBatchNode();
            batch->autorelease();
            batch->initWithTexture(CommonUtils::getTextureForResource(img2), 1);
            GameLayer::shared()->addChild(layer, 10, batch);
            setCacheBatchNode(key, "", batch);
        }
        std::string name = "btn" + CommonUtils::IntToString(id);
        GameSprite* btn = getCacheSprite(key, name);
        if (!btn) {
            btn = GameSprite::init(batch->getTexture());
            batch->addChild(btn);
            btn->setPosition(x, y);
            setCacheSprite(key, name, btn);
        }
        btn->setVisible(false);
        btn->setTag(-1);
        if (on) {
            btn->setVisible(true);
            btn->setTag(id);
        }
    }
    {
        std::string key = "btn_sort_filter_off_label";
        key += CommonUtils::IntToString(layer);
        if ((id >= 0xabfe && id <= 0xac02) || id == 0xa7fd) {
            key += CommonUtils::IntToString(id);
        }
        CCSpriteBatchNode* batch = getCacheBatchNode(key, "");
        if (!batch) {
            CCTexture2D* tex;
            if (isA)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_unittype6_label2.png");
            else if (isB)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_notgolems_label2.png");
            else if (isC)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_golemsonly_label2.png");
            else if (isD)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_dbb_unlock_label2.png");
            else if (isE)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_dbb_lock_label2.png");
            else if (isF)
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_dbb_only_label2.png");
            else 
                tex = CommonUtils::getTextureForResource("sub_option_btn_sort_label2.png");
            batch = new CCSpriteBatchNode();
            batch->autorelease();
            batch->initWithTexture(tex, 1);
            GameLayer::shared()->addChild(layer, 100, batch);
            setCacheBatchNode(key, "", batch);
        }
        int lw = bw;
        int lh = bh;
        std::string name = "label" + CommonUtils::IntToString(id);
        GameSprite* label = getCacheSprite(key, name);
        if (!label) {
            CCTexture2D* tex = batch->getTexture();
            if ((id >= 0xabfe && id <= 0xac02) || id == 0xa7fd) {
                label = GameSprite::init(tex);
                label->setAnchorPoint(CCPoint(0.5f, 0.5f));
            } else {
                label = GameSprite::init(tex, CCRect(w / 2, h / 2, lw, lh));
            }
            batch->addChild(label);
            setCacheSprite(key, name, label);
        }
        label->setVisible(false);
        float px = lw * 0.5f + x;
        float py = lh * 0.5f + y;
        label->setPosition(px, py);
        if (on) {
            label->setVisible(true);
        }
    }
}
bool UnitSortScene::checkSelectFlg(int v) {
    if (m_368 == v) return true;
    return m_36c == v;
}
void UnitSortScene::clearLithographFlg(int kind, long long id)
{
int st = 0;
if (!(m_380 & 0x10)) {
switch (kind) {
case 1:
switch (id) {
case 0x40:
case 0x80:
case 0x100:
case 0x200:
case 0x400:
case 0x800:
case 0x1000000:
case 0x100000000LL:
break;
default:
m_378 = 0;
m_380 = 0x383F0;
updateFilterBtn(0);
return;
}
break;
case 2:
st = 1;
break;
}
}
if (st == 0 && !(m_380 & 0x20))
st = 1;
if (st == 0 && !(m_380 & 0x100)) {
switch (kind) {
case 1:
switch (id) {
case 0x40:
case 0x80:
case 0x100:
case 0x200:
case 0x400:
case 0x800:
case 0x1000000:
case 0x100000000LL:
break;
default:
m_378 = 0;
m_380 = 0x383F0;
updateFilterBtn(0);
return;
}
break;
case 2:
st = 1;
break;
}
}
if (st == 0 && !(m_380 & 0x200)) {
switch (kind) {
case 1:
switch (id) {
case 0x40:
case 0x80:
case 0x100:
case 0x200:
case 0x400:
case 0x800:
case 0x1000000:
case 0x100000000LL:
break;
default:
m_378 = 0;
m_380 = 0x383F0;
updateFilterBtn(0);
return;
}
break;
case 2:
st = 1;
break;
}
}
if (st == 0 && !(m_380 & 0x10000)) {
switch (kind) {
case 1:
switch (id) {
case 1:
case 2:
case 4:
case 8:
case 0x10:
case 0x20:
break;
default:
m_378 = 0;
m_380 = 0x383F0;
updateFilterBtn(0);
return;
}
break;
case 2:
m_378 = 0;
if (id == 0x8000)
m_380 = 0x303F0;
else
m_380 = 0x383F0;
updateFilterBtn(0);
return;
}
}
if (st == 0 && kind == 1 && !(m_380 & 0x20000)) {
switch (id) {
case 1:
case 2:
case 4:
case 8:
case 0x10:
case 0x20:
case 0x200000000000LL:
case 0x400000000000LL:
break;
default:
m_378 = 0;
m_380 = 0x383F0;
updateFilterBtn(0);
return;
}
}
if (st == 1) {
m_378 = 0;
m_380 = 0x383F0;
if (id == 0x40) {
m_380 = 0x383B0;
updateFilterBtn(0);
} else if (id == 0x80) {
m_380 = 0x38370;
updateFilterBtn(0);
} else {
updateFilterBtn(0);
}
}
}
void UnitSortScene::setPlaySE(bool on) {
    if (on) GameScene::playOkSe();
    else GameScene::playCancelSe();
}
