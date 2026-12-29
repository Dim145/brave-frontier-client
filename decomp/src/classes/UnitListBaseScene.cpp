// UnitListBaseScene: functions in the order of the library
#include "UnitListBaseScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "DefineMst.hpp"
#include "ExtraPassiveSkillMst.hpp"
#include "ExtraPassiveSkillMstList.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "ScrlLayer.hpp"
#include "ScrollBar.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "UICacheList.hpp"
#include "UnitCacheList.hpp"
#include "UnitSortScene.hpp"
#include "UserFontSetting.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitListBaseScene::UnitListBaseScene(const char* name) : GameScene(name) {
    m_3a8 = -1;
    m_3ac = 1;
    m_3b0 = 1;
    m_3b4 = 1;
    m_3bc = -1;
    m_3c5 = false;
    m_3c6 = false;
    m_3b8 = false;
    m_390 = 0;
    m_398 = 0;
    m_39c = 0;
    m_394 = true;
    m_3a0 = false;
    m_358 = new cocos2d::CCMutableArray<UserUnitInfo*>();
    m_3c4 = UserTeamInfo::shared()->getSumUnitCnt() > 1000;
    m_3c5 = false;
    m_3c6 = false;
    m_3c8 = 0;
    m_338 = 5;
    m_33c = 6;
    m_340 = 5;
    m_344 = 35;
    m_348 = false;
}
UnitListBaseScene::~UnitListBaseScene() {
    m_358->release();
}
void UnitListBaseScene::onSceneVisible(int a) {
    GameScene::onSceneVisible();
    UserSortInfo::shared()->getFlgWithSceneID(a);
    m_3c0 = a;
}
void UnitListBaseScene::onSceneVisibleResetUnit(int a) {
    if (m_3a0) {
        m_210->removeAllObjects();
        removeScrollBar(a);
        GameLayer::shared()->clear(a);
        removeScrollBar(a);
    } else if (m_3c5) {
        m_378.clear();
        removeExSkillGive(a);
        return;
    }
    sortUnitList();
}
static inline bool isSkillId(const std::string& s) {
    return !(s.length() == 1 && s[0] == '0');
}
void UnitListBaseScene::removeExSkillGive(int id) {
    int n = m_358->count();
    for (int i = 0; i < n; i++) {
        UserUnitInfo* u = m_358->getObjectAtIndex(i);
        if (u->getAddExtraPassiveSkillID().length() > 0 && isSkillId(u->getAddExtraPassiveSkillID()))
            removeExSkillGive(id, u);
    }
}
void UnitListBaseScene::onSceneVisibleResetParam(int a, int b, int c, int d) {
    onSceneVisibleResetParam(a, b, c, d, 0);
}
void UnitListBaseScene::onSceneVisibleResetParam(int a, int b, int c, int d, int e) {
    m_170 &= 0xFFFD7FFF;
    m_178 &= 0xF3;
    setHeaderMenu(!UserState::shared()->isMultiPlayingFlg());
    m_394 = true;
    setPageNumMax();
    setLineNum(e);
    setScrlH();
    setPageChangeButton(a, 13001, 13000);
    setupScrollBar(a, b);
    setupCountBadge(a, d);
    setFilterBtn(b, 12000);
    setPageNumInfo(c, true);
}
void UnitListBaseScene::setPageNumMax() {
    if (!m_3c4) {
        m_3ac = 1;
        m_3b4 = 1;
        return;
    }
    int sum = UserTeamInfo::shared()->getSumUnitCnt();
    int pmax = sum / 1000;
    if (sum % 1000 != 0) pmax++;
    int c = m_358->count();
    bool none = c == 0;
    bool rest = c % 1000 != 0;
    int q2 = c / 1000;
    if (rest || none) q2++;
    if (q2 > pmax) q2 = pmax;
    m_3b4 = q2;
    if (m_3ac > q2) m_3ac = q2;
}
void UnitListBaseScene::setLineNum(int line) {
    int base;
    if (m_3c4) {
        if (m_3ac == m_3b4) {
            int cnt = m_358->count();
            if (cnt == 0) {
                base = 0;
            } else {
                int t = cnt - m_3ac * 1000 + 1000;
                base = (t == 0) ? 1000 : t;
            }
        } else {
            base = 1000;
        }
    } else {
        base = m_358->count();
    }
    bool f = UserSortInfo::shared()->isFilterUse();
    int tot = f + base + line;
    int q = tot / m_338;
    if (tot % m_338 != 0) q++;
    m_3a8 = q;
}
void UnitListBaseScene::setScrlH()
{
    int t = (m_3b4 == 1) ? 0 : 0x33;
    LayoutCache* a = m_208->getObject("unit_thum");
    LayoutCache* b = m_208->getObject("scroll_area");
    float y = (a->getHeight() + 8.0f) * (float)m_3a8 + (float)t;
    if (y - 3.0f > b->getHeight()) {
        m_3b8 = true;
        y = (a->getHeight() + 8.0f) * (float)m_3a8 + (float)t - 3.0f;
    } else {
        m_3b8 = false;
        y = b->getHeight();
    }
    m_3bc = (int)y;
}
void UnitListBaseScene::setPageChangeButton(int zorder, int prevTag, int nextTag)
{
    if (!m_3c4) return;
    LayoutCache* lc = m_208->getObject("unit_thum");
    std::string k1;
    std::string k2;
    float y8 = lc->getY() + m_3bc - 46.0f;
    lc->getWidth();
    lc->getHeight();
    k1 = "change_page";
    k2 = "background";
    GameSprite* spr = getCacheSprite(k1, k2);
    if (!spr) {
        spr = GraphicUtils::fillRect(zorder, 0.0f, y8, 320.0f, 48.0f, cocos2d::_ccColor3B());
        spr->setOpacity(63);
        setCacheSprite(k1, k2, spr);
        GameLayer::shared()->addChild(zorder, spr);
    }
    spr->setPosition(0.0f, y8);
    spr->setVisible(m_3b4 != 1);

    k2 = "back_button";
    spr = getCacheSprite(k1, k2);
    if (!spr) {
        cocos2d::CCTexture2D* tex = CommonUtils::getTextureForResource("page_feed_arrow_l.png");
        spr = GameSprite::init(tex);
        spr->setTag(prevTag);
        spr->setAnchorPoint(cocos2d::CCPoint(0.5f, 1.0f));
        spr->setScaleX(1.5f);
        setCacheSprite(k1, k2, spr);
        GameLayer::shared()->addChild(zorder, spr);
        GameUtils::setAnimeFlashing(spr, (cocos2d::CCMutableArray<GameSprite*>*)getStopAnimeList(), (cocos2d::CCMutableArray<GameSprite*>*)getFlashAnimeList(), false);
    }
    float x0 = lc->getX();
    double px = x0 + (lc->getWidth() + 11.0f) * 0.0f;
    float ox = lc->getWidth() * 0.5 + px;
    spr->setPosition(ox, y8 + (46 - (int)spr->getHeight()) / 2);
    spr->setVisible(m_3b4 != 1);

    k2 = "next_button";
    spr = getCacheSprite(k1, k2);
    if (!spr) {
        cocos2d::CCTexture2D* tex = CommonUtils::getTextureForResource("page_feed_arrow_r.png");
        spr = GameSprite::init(tex);
        spr->setTag(nextTag);
        spr->setAnchorPoint(cocos2d::CCPoint(0.5f, 1.0f));
        spr->setScaleX(1.5f);
        setCacheSprite(k1, k2, spr);
        GameLayer::shared()->addChild(zorder, spr);
        GameUtils::setAnimeFlashing(spr, (cocos2d::CCMutableArray<GameSprite*>*)getStopAnimeList(), (cocos2d::CCMutableArray<GameSprite*>*)getFlashAnimeList(), false);
    }
    float x1 = lc->getX();
    double px2 = x1 + (lc->getWidth() + 11.0f) * 4.0f;
    float ox2 = lc->getWidth() * 0.5 + px2;
    spr->setPosition(ox2, y8 + (46 - (int)spr->getHeight()) / 2);
    spr->setVisible(m_3b4 != 1);

    std::string A;
    std::string B;
    int total = DefineMst::shared()->getMaxUnitCnt();
    int last = total / 1000;
    for (int p = 0; p < last; p++) {
        A = "page_icon_on_" + CommonUtils::IntToString(p);
        B = "page_icon_off_" + CommonUtils::IntToString(p);
        GameSprite* on = getCacheSprite(k1, A);
        GameSprite* off = getCacheSprite(k1, B);
        if (on) on->setVisible(false);
        if (off) off->setVisible(false);
    }

    int sw = CommonUtils::getScreenWidth();
    int n3 = m_3b4;
    if (n3 < 2) return;
    float ly = lc->getY() + m_3bc;
    lc->getWidth();
    lc->getHeight();
    cocos2d::CCTexture2D* home = BaseScene::getTextureForResource("home_position_mark.png");
    for (int p = 0; p < m_3b4; p++) {
        A = "page_icon_on_" + CommonUtils::IntToString(p);
        B = "page_icon_off_" + CommonUtils::IntToString(p);
        double half = (double)(n3 - 1) * 0.5;
        float s13 = (double)sw * 0.5 + half * -31.0;
        float px3 = s13 + (float)(p * 31);
        float s11 = (double)ly + -23.0 + 2.0;
        GameSprite* on = getCacheSprite(k1, A);
        GameSprite* off = getCacheSprite(k1, B);
        if (on || off) {
            on->setPosition(px3, s11);
            off->setPosition(px3, s11);
        } else {
            off = GameSprite::init(home, cocos2d::CCRect(20.0f, 0.0f, 20.0f, 20.0f));
            off->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            off->setScale(1.25f);
            off->setPosition(px3, s11);
            GameLayer::shared()->addChild(zorder, off);
            setCacheSprite(k1, B, off);
            on = GameSprite::init(home, cocos2d::CCRect(0.0f, 0.0f, 20.0f, 20.0f));
            on->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            on->setScale(1.25f);
            on->setPosition(px3, s11);
            on->setTag(p + 5000001);
            GameLayer::shared()->addChild(zorder, on);
            setCacheSprite(k1, A, on);
        }
        if (p == m_3ac - 1) {
            on->setVisible(true);
            off->setVisible(false);
        } else {
            on->setVisible(false);
            off->setVisible(true);
        }
    }
}
void UnitListBaseScene::setupScrollBar(int id, int p)
{
    ScrlLayer* scrl = GameLayer::shared()->getLayer(id);
    if (m_3b8) {
        LayoutCache* bar = m_208->getObject("scroll_bar");
        LayoutCache* area = m_208->getObject("scroll_area");
        LayoutCache* clip = m_208->getObject("clip_area");
        float bx = bar->getX();
        float by = bar->getY();
        float bw = bar->getWidth();
        float bh = bar->getHeight();
        float fh = (float)m_3bc;
        float off = fh - area->getHeight();
        setScrollBar(id, p, bx, by, bw, bh, off);
        float cx = clip->getX();
        float cy = clip->getY();
        float cw = clip->getWidth();
        float ch = clip->getHeight();
        scrl->setClip(cx, cy, cw, ch);
        float ax = area->getX();
        float ay = area->getY();
        float aw = area->getWidth();
        float ah = area->getHeight();
        scrl->setScrlArea(ax, ay, aw, ah);
        if (m_394) {
            ScrollBar* sb = (ScrollBar*)GameLayer::shared()->getLayer(id)->getScrollBar();
            if (sb)
                sb->setScrollBarTouchFlag(false);
        }
    } else {
        scrl->clearClip();
        removeScrollBar(id);
    }
}
void UnitListBaseScene::setupCountBadge(int id, int count)
{
    if (count > 0) {
        int i = 0;
        do {
            i++;
            std::string num = CommonUtils::IntToString(i);
            cocos2d::CCSprite* sprite;
            {
                const char* pic;
                if (i <= 9) {
                    std::string base = "cnt_base";
                    pic = "badge_01.png";
                    std::string img = pic;
                    sprite = (cocos2d::CCSprite*)getCacheSpriteForResource(id, base, num, img);
                } else {
                    std::string base = "cnt_base";
                    pic = "badge_02.png";
                    std::string img = pic;
                    sprite = (cocos2d::CCSprite*)getCacheSpriteForResource(id, base, num, img);
                }
            }
            sprite->setVisible(false);
            sprite->setScale(0.8f);
            GameLayer::shared()->reEntry(id, 0x6e, sprite);
            CCNode* label;
            {
                std::string key = "cnt_num";
                std::string white = "WHITE_LABEL";
                cocos2d::_ccColor3B col = getSystemColor(white);
                label = (CCNode*)getCacheBitmapLabel(id, key, num, num, col, cocos2d::CCPoint(0.5f, 0.5f), 0.6f, "num32_font.fnt");
            }
            label->setVisible(false);
            GameLayer::shared()->reEntry(id, 0x6e, label);
        } while (i != count);
    }
}
void UnitListBaseScene::setFilterBtn(int id, int sel)
{
    LayoutCache* lc = m_208->getObject(std::string("sort_btn"));
    int x = (int)lc->getX();
    float y = lc->getY();
    int yi = (int)(y + GameLayer::getOffsetY() * 0.5f);
    if (UserSortInfo::shared()->isFilterUse()) {
        SpriteButton::initForChangeSprite(id, x, yi, sel,
            BaseScene::getTextureForResource("sub_square2_r_btn1.png"),
            BaseScene::getTextureForResource("sub_square2_r_btn_filter_label1.png"),
            BaseScene::getTextureForResource("sub_square2_r_btn2.png"),
            BaseScene::getTextureForResource("sub_square2_r_btn_filter_label2.png"));
    } else {
        SpriteButton::initForChangeSprite(id, x, yi, sel,
            BaseScene::getTextureForResource("sub_square2_btn1.png"),
            BaseScene::getTextureForResource("sub_square2_btn_sort_label1.png"),
            BaseScene::getTextureForResource("sub_square2_btn2.png"),
            BaseScene::getTextureForResource("sub_square2_btn_sort_label2.png"));
    }
}
void UnitListBaseScene::setPageNumInfo(int page, bool flag)
{
    if (m_3c4) {
        if (flag)
            GameLayer::shared()->clear(page);
        LayoutCache* lc = m_208->getObject(std::string("unit_num"));
        int ix = (int)lc->getX();
        float y = lc->getY();
        int iy = (int)(y + GameLayer::getOffsetY() * 0.5f);
        int iw = (int)lc->getWidth();
        int ih = (int)lc->getHeight();
        GameUtils::drawPageLimitNumber(page, m_3ac, m_3b4, (int)((float)ix - 10.0f), iy, iw, ih);
        std::string text = getText("PAGE_CHARACTER");
        GraphicUtils::drawString(page, text.c_str(), (float)ix + 28.0f, (float)iy - 1.0f, (float)iw, (float)ih, cocos2d::ccc3(255, 255, 255), 4, 8);
    }
}
void UnitListBaseScene::onSceneVisibleResetScroll(int id)
{
    cocos2d::CCPoint pos(0, 0);
    ScrlLayer* layer = GameLayer::shared()->getLayer(id);
    if (m_3a0) {
        cocos2d::CCPoint tmp(0, 0);
        pos = tmp;
    } else {
        if (m_3c5)
            pos.y = layer->getMaxPositionY();
        else
            pos.y = layer->getScrlY();
    }
    layer->setScrollPosition(pos);
    layer->stopAllActions();
}
void UnitListBaseScene::onSceneVisibleLoadUnit(int id)
{
    ScrlLayer* layer = GameLayer::shared()->getLayer(id);
    m_398 = 0;
    m_39c = 0;
    int scrl = (int)layer->getScrlY();
    LayoutCache* lc = m_208->getObject(std::string("unit_thum"));
    int per = scrl / (int)(lc->getHeight() + 8.0f);
    m_398 = m_338 * per;
    m_39c = m_398 - m_338 * 2;
    setUnitList(m_398, m_33c * m_338);
    m_398 += m_338 * m_33c;
    setUnitList(m_39c, m_338 * 2);
    m_39c -= m_338;
}
void UnitListBaseScene::onSceneVisibleEnd()
{
    if (m_3a0)
        slideInWorkLayer();
    m_3a0 = false;
    m_3c5 = false;
}
void UnitListBaseScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void UnitListBaseScene::changeSortLabel() {
    static_cast<StringLabelList*>(m_350)->changeString(getSortUnitLabelStr(UserSortInfo::shared()->getSelectState1()), false);
    static_cast<StringLabelList*>(m_350)->draw();
}
void UnitListBaseScene::updateEvent() { updateEvent(2); }
void UnitListBaseScene::updateEvent(int id) {
    if (m_3c5) {
        static_cast<GameScene*>(this)->onSceneVisible();
        updateUnitVisible(id, true);
        return;
    }
    if (m_394 && !isSlideLayer()) {
        int cnt = getDispUnitCount();
        if (m_39c < 0 && m_398 > cnt) {
            m_394 = false;
            ScrollBar* sb = GameLayer::shared()->getLayer(id)->getScrollBar();
            if (sb) sb->setScrollBarTouchFlag(true);
        }
        setUnitList(m_39c, m_338);
        int u = m_338;
        m_39c = m_39c - u;
        setUnitList(m_398, m_338);
        m_398 = m_338 + m_398;
    }
    updateUnitVisible(id, m_394);
    int k = m_3c8 - 1;
    if (k >= 0) m_3c8 = k;
}
int UnitListBaseScene::getDispUnitCount() {
    if (m_3c4) {
        if (m_3ac != m_3b4) return 1000;
        int n = m_358->count() - m_3ac * 1000 + 1000;
        if (n == 0) return 1000;
        return n;
    }
    return m_358->count();
}
void UnitListBaseScene::updateUnitVisible(int id) {
    updateUnitVisible(id, false);
}
void UnitListBaseScene::updateUnitVisible(int id, bool force) {
    int idx = getUnitDumpIndex(id);
    if (!force && idx == m_3a4) return;
    for (long i = 0; ; ) {
        if (m_378.size() <= (size_t)i) break;
        bool v = false;
        if (i >= idx) v = i < m_344 + idx;
        UnitSpriteBuffer item = m_378[i];
        if (item.a) item.a->setVisible(v);
        if (item.b) item.b->setVisible(v);
        if (item.c) item.c->setVisible(v);
        i++;
        if (i == 1000) break;
    }
    m_3a4 = idx;
}
int UnitListBaseScene::getUnitDumpIndex(int id) {
    int ret = m_3a4;
    LayoutCache* lc = m_208->getObject("unit_thum");
    int rows = (int)(lc->getHeight() + 8.0f);
    if (rows >= 1) {
        ScrollBar* sb = GameLayer::shared()->getLayer(id)->getScrollBar();
        float mn = 0.0f, now = 0.0f;
        if (sb) {
            mn = sb->getMinValue();
            now = sb->getNowValue();
        }
        int d = (int)(now - mn);
        int r = 0;
        if (d != 0) r = (d / rows) * m_338;
        r = r - m_340;
        if (m_348) {
            if (r >= m_338) r = r - 1;
        }
        ret = r < 0 ? 0 : r;
    }
    return ret;
}
bool UnitListBaseScene::getUnitVisibleFlg(int, int b, int c) {
    if (b > c) return 0;
    return m_344 + b > c;
}
bool UnitListBaseScene::getUnitVisibleFlg(int a, int b) {
    int idx = getUnitDumpIndex(a);
    if (idx > b) return false;
    return m_344 + idx > b;
}
bool UnitListBaseScene::isTouchCheckPageChange(cocos2d::CCTouch* t, int p) {
    bool r = false;
    bool touched = GameUtils::isTouchRect(t, m_208->getObject("scroll_area"));
    if (touched) {
        if (m_3b4 != 1) {
            if (m_3c4) {
                bool hit = false;
                int i = 0;
                if (m_3b4 >= 1) {
                    int nx;
                    do {
                        hit = isTouchObject(p, 5000001 + i, t);
                        nx = i + 1;
                        if (hit) break;
                        i = nx;
                    } while (nx < m_3b4);
                }
                if (hit) {
                    if (i - m_3ac != -1 && m_3c8 <= 0 && m_3c4) {
                        playOkSe();
                        m_3c5 = true;
                        m_3c6 = true;
                        int old = m_3ac;
                        m_3c8 = 15;
                        m_3ac = i + 1;
                        m_3b0 = old;
                    }
                    r = true;
                } else if (isTouchObject(p, 13000, t)) {
                    if (m_3c8 <= 0 && m_3c4) {
                        playOkSe();
                        m_3c5 = true;
                        m_3c6 = true;
                        int old = m_3ac;
                        m_3b0 = old;
                        m_3ac = old + 1;
                        if (old < 0) m_3ac = m_3b4;
                        else if (old >= m_3b4) m_3ac = 1;
                        m_3c8 = 10;
                    }
                    r = true;
                } else if (isTouchObject(p, 13001, t)) {
                    if (m_3c8 <= 0 && m_3c4) {
                        playOkSe();
                        m_3c5 = true;
                        m_3c6 = true;
                        int old = m_3ac;
                        m_3b0 = old;
                        m_3ac = old - 1;
                        if (old < 2) m_3ac = m_3b4;
                        else if (old - 1 > m_3b4) m_3ac = 1;
                        m_3c8 = 10;
                    }
                    r = true;
                }
            }
        }
    }
    return r;
}
void UnitListBaseScene::changePageDirect(int page)
{
    if (m_3ac == page)
        return;
    if (m_3c8 > 0)
        return;
    if (!m_3c4)
        return;
    playOkSe();
    m_3c5 = true;
    m_3c6 = true;
    int old = m_3ac;
    m_3ac = page;
    m_3c8 = 15;
    m_3b0 = old;
}
void UnitListBaseScene::changePage(int d)
{
    if (m_3c8 > 0)
        return;
    if (!m_3c4)
        return;
    playOkSe();
    m_3c5 = true;
    m_3c6 = true;
    m_3b0 = m_3ac;
    int page = m_3ac + d;
    m_3ac = page;
    if (page < 1)
        m_3ac = m_3b4;
    else if (page > m_3b4)
        m_3ac = 1;
    m_3c8 = 10;
}
int UnitListBaseScene::isTouchUnitThumbnail(cocos2d::CCTouch* touch, int idx)
{
    if (GameUtils::isTouchRect(touch, m_208->getObject("scroll_area"))) {
        int sy = (int)GameLayer::shared()->getScrlY(idx);
        int start = m_3a4 + m_3ac * 1000 - 1000;
        int i = start < 0 ? 0 : start;
        unsigned int last = start + m_344;
        if (last > m_358->count())
            last = m_358->count();
        for (; i < (int)last; i++) {
            if ((unsigned int)i >= m_358->count())
                break;
            if (isTouchObject(i + 1000, touch, 0, sy))
                return i;
        }
    }
    return -1;
}
void UnitListBaseScene::sortUnitList()
{
    m_358->removeAllObjects();
    bool summoner = isAddSummonerToUnitList();
    UserUnitInfoList* list = UserUnitInfoList::shared();
    cocos2d::CCMutableArray<UserUnitInfo*>* party = summoner ? list->getPartyWithSummoner() : list->getParty();
    cocos2d::CCMutableArray<UserUnitInfo*>* first = GameUtils::sortUnitList(party, 1);
    m_358->addObjectsFromArray(first);
    list = UserUnitInfoList::shared();
    cocos2d::CCMutableArray<UserUnitInfo*>* rest = summoner ? list->getNotPartyWithSummoner() : list->getNotParty();
    cocos2d::CCMutableArray<UserUnitInfo*>* second = GameUtils::sortUnitList(rest, 2);
    m_358->addObjectsFromArray(second);
    m_378.clear();
}
void UnitListBaseScene::setupRemoveFilterButton(int z, int tag, int idx)
{
    if (UserSortInfo::shared()->isFilterUse()) {
        LayoutCache* cache = m_208->getObject("unit_thum");
        float x = cache->getX();
        int col = idx % m_338;
        float colf = (float)col;
        float cw = (cache->getWidth() + 11.0f) * colf;
        float y = cache->getY();
        float rowf = (float)(m_3a8 - 1);
        float rh = (cache->getHeight() + 8.0f) * rowf;
        std::string key = "filter_remove";
        GameSprite* sprite = getCacheSprite(key, "filter_btn");
        float px = x + cw;
        float py = y + rh;
        if (sprite == nullptr) {
            sprite = GameSprite::init(CommonUtils::getTextureForResource("remove_filter_1.png"));
            setCacheSprite(key, "filter_btn", sprite);
            GameLayer::shared()->addChild(z, sprite);
        }
        sprite->setPosition(px, py);
        sprite->setTag(tag);
        sprite->setVisible(true);
        m_360.push_back(key);
    }
}
void UnitListBaseScene::setupMask(int id, std::string text, float x, float y)
{
    setupMask(id, text, x, y, true);
}
void UnitListBaseScene::setupMask(int id, std::string key, float x, float y, bool flag) {
    std::string batchName = "thumMaskB";
    cocos2d::CCSpriteBatchNode* batch = getCacheBatchNode(batchName, std::string());
    if (!batch) {
        batch = new cocos2d::CCSpriteBatchNode();
        batch->autorelease();
        batch->initWithTexture(CommonUtils::getTextureForResource("thum_mask.png"), 1);
        GameLayer::shared()->addChild(id, 10, batch);
        setCacheBatchNode(batchName, std::string(), batch);
    }
    std::string spriteName = "thumMaskS";
    GameSprite* sprite = getCacheSprite(key, spriteName);
    if (!sprite) {
        sprite = GameSprite::init(batch->getTexture());
        sprite->setOpacity(112);
        batch->addChild(sprite);
        setCacheSprite(key, spriteName, sprite);
    }
    sprite->setPosition(x, y);
    sprite->setVisible(flag);
}
void UnitListBaseScene::createExSkillGive(int layerId, UserUnitInfo* info, int index)
{
    std::string key = GameUtils::getCacheKeyUserUnit(info->getUserUnitID()) + "_exs";
    LayoutCache* layout = m_208->getObject("unit_thum");
    float baseX = layout->getX();
    int col = index % m_338;
    float cellW = layout->getWidth();
    float baseY = layout->getY();
    int row = index / m_338;
    float cellH = layout->getHeight();
    float w = layout->getWidth();
    float h = layout->getHeight();
    float px, py, ty;
    {
        std::string name = "ExSkillRectBack";
        GameSprite* sprite = getCacheSprite(key, name);
        if (!sprite) {
            m_360.push_back(key);
            sprite = GameSprite::init(CommonUtils::getTextureForResource("exs_base.png"));
            sprite->setAnchorPoint(CCPoint(0.5f, 1.0f));
            sprite->setOpacity(153);
            GameLayer::shared()->getLayer(layerId)->addChild(sprite, 100);
            setCacheSprite(key, name, sprite);
        }
        float stepW = cellW + 11.0f;
        float stepH = cellH + 8.0f;
        float oy = stepH * row;
        float halfW = w * 0.5f;
        float ox = stepW * col;
        py = baseY + oy;
        float halfH = h * 0.5f;
        px = baseX + ox + halfW;
        ty = py + halfH + 13.0f;
        sprite->setPosition(px, py);
        sprite->setVisible(true);
    }
    {
        std::string name = "ExSkillName";
        StringLabelList* label = getCacheStringLabelList(key, name);
        if (label) {
            label->setIsVisible(true);
            int x = px - label->getWidth() * 0.5f;
            int y = ty + 5.0f - label->getHeight() * 0.5f;
            label->setPosition(x, y);
        } else {
            m_3d0.push_back(key);
            label = new StringLabelList();
            ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(info->getAddExtraPassiveSkillID());
            if (!mst)
                return;
            UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
            label = GraphicUtils::drawString(layerId, mst->getSkillNameS().c_str(), px, ty + 5.0f, ccc3(124, 252, 0), 5, 10);
            UserFontSetting::shared()->resetFont();
            label->setShadowFlg(true);
            label->setZorder(101);
            label->setAnchorPoint(CCPoint(0, 0));
            setCacheStringLabelList(key, name, label);
        }
    }

    std::string lv = "lv_batch";
    std::string lvmax = "lvmax_batch";
    std::string font = "font_batch";
    std::string hp = "font_hp";
    std::string atk = "font_atk";
    std::string def = "font_def";
    std::string heal = "font_heal";
    std::string rare = "rare_batch";
    std::string rareSkill = "rare_skill_batch";
    std::string cost = "cost_batch";
    std::string bblv = "bblv_batch";
    std::string sphere = "sphere_batch";
    std::string param = "param_batch";
    std::string sp = "sp_batch";

    CCSpriteBatchNode* lvNode = getCacheBatchNode(lv, "");
    CCSpriteBatchNode* lvmaxNode = getCacheBatchNode(lvmax, "");
    CCSpriteBatchNode* fontNode = getCacheBatchNode(font, "");
    CCSpriteBatchNode* hpNode = getCacheBatchNode(hp, "");
    CCSpriteBatchNode* atkNode = getCacheBatchNode(atk, "");
    CCSpriteBatchNode* defNode = getCacheBatchNode(def, "");
    CCSpriteBatchNode* healNode = getCacheBatchNode(heal, "");
    CCSpriteBatchNode* rareNode = getCacheBatchNode(rare, "");
    CCSpriteBatchNode* rareSkillNode = getCacheBatchNode(rareSkill, "");
    CCSpriteBatchNode* costNode = getCacheBatchNode(cost, "");
    CCSpriteBatchNode* bblvNode = getCacheBatchNode(bblv, "");
    CCSpriteBatchNode* sphereNode = getCacheBatchNode(sphere, "");
    CCSpriteBatchNode* paramNode = getCacheBatchNode(param, "");
    CCSpriteBatchNode* spNode = getCacheBatchNode(sp, "");

    if (lvNode) lvNode->setVisible(false);
    if (lvmaxNode) lvmaxNode->setVisible(false);
    if (fontNode) fontNode->setVisible(false);
    if (hpNode) hpNode->setVisible(false);
    if (atkNode) atkNode->setVisible(false);
    if (defNode) defNode->setVisible(false);
    if (healNode) healNode->setVisible(false);
    if (rareNode) rareNode->setVisible(false);
    if (rareSkillNode) rareSkillNode->setVisible(false);
    if (costNode) costNode->setVisible(false);
    if (bblvNode) bblvNode->setVisible(false);
    if (sphereNode) sphereNode->setVisible(false);
    if (paramNode) paramNode->setVisible(false);
    if (spNode) spNode->setVisible(false);

    switch (UserSortInfo::shared()->getSelectState1()) {
    case 0:
    case 1:
    case 8:
    case 12:
        if (lvNode) lvNode->setVisible(true);
        if (lvmaxNode) lvmaxNode->setVisible(true);
        if (fontNode) fontNode->setVisible(true);
        break;
    case 7:
        if (healNode) healNode->setVisible(true);
        break;
    case 10:
        if (sphereNode) sphereNode->setVisible(true);
        break;
    case 11:
        if (paramNode) paramNode->setVisible(true);
        break;
    case 2:
        if (rareNode) rareNode->setVisible(true);
        if (rareSkillNode) rareSkillNode->setVisible(true);
        break;
    case 3:
        if (costNode) costNode->setVisible(true);
        break;
    case 4:
        if (hpNode) hpNode->setVisible(true);
        break;
    case 5:
        if (atkNode) atkNode->setVisible(true);
        break;
    case 6:
        if (defNode) defNode->setVisible(true);
        break;
    case 9:
        if (bblvNode) bblvNode->setVisible(true);
        break;
    case 13:
        if (spNode) spNode->setVisible(true);
        break;
    }
}
void UnitListBaseScene::removeExSkillGive(int id, UserUnitInfo* info) {
    std::string key = GameUtils::getCacheKeyUserUnit(info->getUserUnitID()) + "_exs";
    removeExSkillGive(id, key);
}
__attribute__((noinline)) void UnitListBaseScene::removeExSkillGive(int id, std::string key) {
    std::string bgName = "ExSkillRectBack";
    GameSprite* bg = getCacheSprite(key, bgName);
    if (bg) {
        bg->setVisible(false);
    }
    std::string name = "ExSkillName";
    StringLabelList* list = getCacheStringLabelList(key, name);
    if (list) {
        list->removeLayer();
        GameLayer::shared()->removeChild(id, list);
        m_210->removeStringLabelList(key, name);
    }
}
void UnitListBaseScene::removeAllExSkillGive(int id) {
    int n = m_3d0.size();
    for (int i = 0; i < n; i++) {
        std::string s = m_3d0[i];
        removeExSkillGive(id, s);
    }
    m_3d0.clear();
}
void UnitListBaseScene::setupNewIcon(UserUnitInfo* u, int a, std::string name, float x, float y, float w, float h) {
    bool isNew = GameUtils::isDeckUnit(u->getUserUnitID()) ? 0 : GameUtils::isNewUserUnitId(u->getUserUnitID());
    if (isNew) {
        std::string key = "newIcon";
        GameSprite* s = getCacheSprite(name, key);
        if (s == nullptr) {
            s = (GameSprite*)GameUtils::getNewIcon(this, x, y, w, h);
            GameLayer::shared()->reEntry(a, 1000, s);
            setCacheSprite(name, key, s);
        }
        GameUtils::setNewIconPos(s, x, y, w, h);
    }
}
void UnitListBaseScene::setupUnitThumbnail(UserUnitInfo* u, std::string name, int a, int b, float c, float d, UnitListBaseScene::UnitSpriteBuffer* buf) {
    setupUnitThumbnail(u, name, a, b, c, d, 0, buf);
}
void UnitListBaseScene::setupUnitThumbnail(UserUnitInfo* info, std::string key, int a, int b, float x, float y, int c, UnitListBaseScene::UnitSpriteBuffer* buf)
{
    UnitCacheList* cache = UnitCacheList::shared();
    UICacheList* ui = m_210;
    bool exists = ui->exist(key);
    std::string thumb = "unit_thum";
    GameSprite* sprite;
    bool setup = true;
    if (!info->getUnitCacheClear()) {
        sprite = (GameSprite*)cache->getThumbnailSprite(info, true);
        setup = !exists;
    } else {
        ui = m_210;
        ui->removeSprite(key, thumb);
        sprite = (GameSprite*)cache->getThumbnailSprite(info, true);
    }
    if (setup) {
        cache->defaultSpriteSettings(sprite);
        m_210->setSprite(key, thumb, sprite);
        GameLayer::shared()->addChild(a, c, sprite);
    }
    sprite->setPosition(x, y);
    sprite->setScale(1.0f);
    sprite->setTag(b);
    *(GameSprite**)buf = sprite;
}
void UnitListBaseScene::setUnitMaskVisible(std::string name, bool b) {
    std::string mask = "thumMaskS";
    GameSprite* s = getCacheSprite(name, mask);
    if (s) s->setVisible(b);
}
void UnitListBaseScene::pushSortScene(int a, int b, int c) {
    playOkSe();
    m_3a0 = true;
    int x = m_170;
    unsigned char y = m_178;
    m_170 = x & 0xfffd7fff;
    m_178 = y & 0xf3;
    UnitSortScene* s = new UnitSortScene();
    s->setParam(a, b, c);
    slideOutHeader(0.1f);
    slideOutHeader();
    slideOutSubHeader();
    slideOutWorkLayer();
    pushScene(s, false);
}
void UnitListBaseScene::pushRemoveFilter(GameScene* scene, int n) {
    m_3a0 = true;
    playOkSe();
    UserSortInfo::shared()->selectAllFilter(n);
    int a = m_170;
    unsigned char b = m_178;
    m_170 = a & 0xfffd7fff;
    m_178 = b & 0xf3;
    scene->onSceneVisible();
}
void UnitListBaseScene::setLineNum() {
    int line;
    if (m_3c4) {
        if (m_3ac == m_3b4) {
            int cnt = m_358->count();
            if (cnt == 0) {
                line = 0;
            } else {
                int v = cnt - m_3ac * 1000 + 1000;
                line = (v == 0) ? 1000 : v;
            }
        } else {
            line = 1000;
        }
    } else {
        line = m_358->count();
    }
    int total = line + (UserSortInfo::shared()->isFilterUse() ? 1 : 0);
    m_3a8 = total / m_338 + (total % m_338 != 0);
}
void UnitListBaseScene::clearVisibleUIList() {
    for (unsigned long i = 0; m_360.size() > i; i++) {
        std::string s = m_360[i];
        m_210->setIsVisible(s, false);
    }
    m_360.clear();
}
bool UnitListBaseScene::isAddSummonerToUnitList() { return 0; }
