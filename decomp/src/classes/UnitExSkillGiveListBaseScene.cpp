// UnitExSkillGiveListBaseScene: functions in the order of the library
#include "UnitExSkillGiveListBaseScene.hpp"
#include "BaseScene.hpp"
#include "BitmapLabel.hpp"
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
#include "ScriptEngine.hpp"
#include "ScrlLayer.hpp"
#include "ScrollBar.hpp"
#include "StringLabel.hpp"
#include "StringLabelList.hpp"
#include "UICacheList.hpp"
#include "UnitCacheList.hpp"
#include "UnitExtMst.hpp"
#include "UnitExtMstList.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UserFontSetting.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitExSkillGiveListBaseScene::UnitExSkillGiveListBaseScene() : UnitListBaseScene("UnitListBaseScene")
{
    m_400 = false;
    m_404 = 0;
}
UnitExSkillGiveListBaseScene::~UnitExSkillGiveListBaseScene()
{
}
void UnitExSkillGiveListBaseScene::initConnect() { m_170 &= 4294963199; }
void UnitExSkillGiveListBaseScene::downloadFiles() { m_170 &= 4294959103; }
void UnitExSkillGiveListBaseScene::loadFiles() { m_170 &= 4294950911; }
void UnitExSkillGiveListBaseScene::initialize(int id, std::string s)
{
    initialize(id, s, false);
}
void UnitExSkillGiveListBaseScene::initialize(int id, std::string s, bool flag)
{
    if (UnitCacheList::shared()->isThumbnailSpriteEmpty()) {
        UnitCacheList::shared()->loadThumbnailSprite();
    }
    resetUnitList();
    m_394 = true;
    loadLayout(flag ? "layout_unit_elgif_detail_wide.csv" : "layout_unit_elgif_detail.csv");
    setTickerMessage(s);
    setupCountBadge(m_3e8, id);
    setPageNumMax();
    setLineNum();
    setScrlH();
    setPageChangeButton(m_3e8, 0x32c9, 0x32c8);
    m_39c = 0;
    m_398 = m_338 * 2;
    setUnitList(m_338 * 2, m_33c * m_338);
    int rows = m_338;
    m_398 = m_33c * rows + m_398;
    setUnitList(m_39c, m_338 * 2);
    int r = m_338;
    m_39c = m_39c - r;
    setCountBadge();
    ScrlLayer* layer = GameLayer::shared()->getLayer(m_3e8);
    layer->setScrollPosition(cocos2d::CCPoint(0.0f, 0.0f));
    updateUnitVisible(m_3e8, true);
}
template<> void cocos2d::CCMutableArray<UserUnitInfo*>::addObjectsFromArray(cocos2d::CCMutableArray<UserUnitInfo*>*);
void UnitExSkillGiveListBaseScene::resetUnitList()
{
    m_358->removeAllObjects();
    cocos2d::CCMutableArray<UserUnitInfo*>* party = GameUtils::sortUnitList(UserUnitInfoList::shared()->getParty(), 1);
    m_358->addObjectsFromArray(party);
    cocos2d::CCMutableArray<UserUnitInfo*>* other = GameUtils::sortUnitList(UserUnitInfoList::shared()->getNotParty(), 2);
    m_358->addObjectsFromArray(other);
    int n = m_358->count();
    for (int i = 0; i < n; ) {
        bool removed = false;
        if (i < m_358->count()) {
            UserUnitInfo* u = m_358->getObjectAtIndex(i);
            if (u) {
                UnitExtMst* ext = UnitExtMstList::shared()->getObject(u->getUnitID());
                if (!(ext && ext->isExtraSkillFlgGiveUnit())) {
                    n--;
                    m_358->removeObjectAtIndex(i);
                    removed = true;
                }
            }
        }
        if (!removed) i++;
    }
    m_378.clear();
}
void UnitExSkillGiveListBaseScene::setLineNum() {
    size_t size = m_358->end() - m_358->begin();
    int base;
    if (m_3c4) {
        if (m_3ac != m_3b4) {
            base = 1000;
        } else if ((int)size == 0) {
            base = 0;
        } else {
            int v = (int)size + m_3ac * -1000 + 1000;
            base = (v == 0) ? 1000 : v;
        }
    } else {
        base = (int)size;
    }
    m_3a8 = base + UserSortInfo::shared()->isFilterUse();
}
void UnitExSkillGiveListBaseScene::setScrlH()
{
    int base = (m_3b4 == 1) ? 0 : 0x33;
    LayoutCache* scroll = m_208->getObject("scroll_area");
    LayoutCache* back = m_208->getObject("back_ground");
    float s = (back->getHeight() + 5.0f) * (float)m_3a8;
    s = s + (float)base;
    s = s - 3.0f;
    s = s + GameLayer::shared()->getOffsetY() * -0.5f;
    if (s > scroll->getHeight()) {
        m_3b8 = true;
    } else {
        m_3b8 = false;
        s = scroll->getHeight();
        s = s + GameLayer::shared()->getOffsetY() * -0.5f;
    }
    m_3bc = (int)s;
}
void UnitExSkillGiveListBaseScene::setPageChangeButton(int z, int tagBack, int tagNext)
{
    if (!m_3c4)
        return;
    LayoutCache* lc = m_208->getObject(std::string("unit_thum"));
    std::string key1;
    std::string key2;
    float top = lc->getY() + (float)m_3bc;
    float cy = top - 46.0f;
    lc->getWidth();
    lc->getHeight();
    key1 = "change_page";
    key2 = "background";
    GameSprite* spr = getCacheSprite(key1, key2);
    if (!spr) {
        spr = GraphicUtils::fillRect(z, 0.0f, cy, 320.0f, 48.0f, ccc3(0, 0, 0));
        spr->setOpacity(63);
        setCacheSprite(key1, key2, spr);
        GameLayer::shared()->addChild(z, spr);
    }
    spr->setPosition(0.0f, cy);
    spr->setVisible(m_3b4 != 1);

    key2 = "back_button";
    GameSprite* back = getCacheSprite(key1, key2);
    if (!back) {
        CCTexture2D* tex = CommonUtils::getTextureForResource(std::string("page_feed_arrow_l.png"));
        back = GameSprite::init(tex);
        back->setTag(tagBack);
        back->setAnchorPoint(CCPoint(0.5f, 1.0f));
        back->setScaleX(1.5f);
        setCacheSprite(key1, key2, back);
        GameLayer::shared()->addChild(z, back);
        GameUtils::setAnimeFlashing(back, getStopAnimeList(), getFlashAnimeList(), false);
    }
    float bx = lc->getX() + lc->getWidth();
    back->setPosition(bx, cy + (float)((46 - (int)back->getHeight()) / 2));
    back->setVisible(m_3b4 != 1);

    key2 = "next_button";
    GameSprite* next = getCacheSprite(key1, key2);
    if (!next) {
        CCTexture2D* tex = CommonUtils::getTextureForResource(std::string("page_feed_arrow_r.png"));
        next = GameSprite::init(tex);
        next->setTag(tagNext);
        next->setAnchorPoint(CCPoint(0.5f, 1.0f));
        next->setScaleX(1.5f);
        setCacheSprite(key1, key2, next);
        GameLayer::shared()->addChild(z, next);
        GameUtils::setAnimeFlashing(next, getStopAnimeList(), getFlashAnimeList(), false);
    }
    float sw = (float)CommonUtils::getScreenWidth();
    float nx = sw - (lc->getX() + lc->getWidth());
    next->setPosition(nx, cy + (float)((46 - (int)next->getHeight()) / 2));
    next->setVisible(m_3b4 != 1);

    std::string onKey;
    std::string offKey;
    int pages = DefineMst::shared()->getMaxUnitCnt() / 1000;
    for (int i = 0; i < pages; i++) {
        onKey = "page_icon_on_" + CommonUtils::IntToString(i);
        offKey = "page_icon_off_" + CommonUtils::IntToString(i);
        GameSprite* on = getCacheSprite(key1, onKey);
        GameSprite* off = getCacheSprite(key1, offKey);
        if (on)
            on->setVisible(false);
        if (off)
            off->setVisible(false);
    }

    int sw2 = CommonUtils::getScreenWidth();
    int cnt = m_3b4;
    if (cnt < 2)
        return;
    float fx = (float)((double)sw2 * 0.5 + ((double)(cnt - 1) * 0.5) * -31.0);
    float ly = lc->getY();
    float py = ly + (float)m_3bc;
     
     
    lc->getWidth();
    lc->getHeight();
    float fy = (float)((double)py - 23.0 + 2.0);
     
    CCTexture2D* home = BaseScene::getTextureForResource(std::string("home_position_mark.png"));
     
     
    for (int i = 0; i < m_3b4; i++) {
        onKey = "page_icon_on_" + CommonUtils::IntToString(i);
        offKey = "page_icon_off_" + CommonUtils::IntToString(i);
        float px = fx + (float)(i * 31);
        GameSprite* on = getCacheSprite(key1, onKey);
        GameSprite* off = getCacheSprite(key1, offKey);
        if (on || off) {
            on->setPosition(px, fy);
            off->setPosition(px, fy);
        } else {
            off = GameSprite::init(home, CCRect(20.0f, 0.0f, 20.0f, 20.0f));
            off->setAnchorPoint(CCPoint(0.5f, 0.5f));
            off->setScale(1.25f);
            off->setPosition(px, fy);
            GameLayer::shared()->addChild(z, off);
            setCacheSprite(key1, offKey, off);
            on = GameSprite::init(home, CCRect(0.0f, 0.0f, 20.0f, 20.0f));
            on->setAnchorPoint(CCPoint(0.5f, 0.5f));
            on->setScale(1.25f);
            on->setPosition(px, fy);
            on->setTag(i + 0x4c4b41);
            GameLayer::shared()->addChild(z, on);
            setCacheSprite(key1, onKey, on);
        }
        if (i == m_3ac - 1) {
            on->setVisible(true);
            off->setVisible(false);
        } else {
            on->setVisible(false);
            off->setVisible(true);
        }
    }
}
void UnitExSkillGiveListBaseScene::setCountBadge(float a, float b, float c, float d, int e) {
    std::string num = CommonUtils::IntToString(e);
    GameSprite* sp = getCacheSprite("cnt_base", num);
    if (sp) {
        sp->setVisible(true);
    }
    BitmapLabel* lbl = (BitmapLabel*)getCacheBitmapLabel("cnt_num", num);
    if (lbl) {
        lbl->setVisible(true);
    }
    GameUtils::setCntBadge(m_3e8, a - 10.0f, b, c, d, sp, lbl);
    if (e < 10) {
        lbl->setPositionY(lbl->getPositionY() + -2.0f);
    } else {
        lbl->setPositionY(lbl->getPositionY() + -1.5f);
    }
    lbl->setScale(0.6f);
}
void UnitExSkillGiveListBaseScene::clearCountBadge(int n) {
    if (n >= 1) {
        int i = 0;
        do {
            i++;
            std::string num = CommonUtils::IntToString(i);
            GameSprite* sp = getCacheSprite("cnt_base", num);
            if (sp) {
                sp->setVisible(false);
            }
            BitmapLabel* lbl = (BitmapLabel*)getCacheBitmapLabel("cnt_num", num);
            if (lbl) {
                lbl->setVisible(false);
            }
        } while (i != n);
    }
}
void UnitExSkillGiveListBaseScene::onSceneVisible() {
    UnitListBaseScene::onSceneVisible(m_404);
    m_230 |= 3;
    ScriptEngine::shared()->setGameScene(this);
    GameUtils::resetAnimeFlashing(getStopAnimeList(), getFlashAnimeList());
    GameLayer::shared()->setActive(m_3e8, true);
    slideInHeader();
    slideInFooter();
    setLongTouchEnable(true);
    m_3a4 = -1;
    clearVisibleUIList();
}
void UnitExSkillGiveListBaseScene::onSceneVisibleResetUnit() {
    if (m_3a0) {
        m_210->removeAllObjects();
        removeScrollBar(m_3e8);
        GameLayer::shared()->clear(m_3e8);
        removeScrollBar(m_3e8);
    } else if (m_3c5) {
        m_378.clear();
        return;
    }
    resetUnitList();
}
void UnitExSkillGiveListBaseScene::onSceneVisibleResetParam() {
    m_170 &= 0xfffd7fff;
    m_178 &= 0xf3;
    setHeaderMenu(true);
    m_394 = true;
    setPageNumMax();
    size_t n = m_358->end() - m_358->begin();
    int cnt = 0;
    if (!m_3c4) {
        cnt = n;
    } else if (m_3ac != m_3b4) {
        cnt = 1000;
    } else {
        if ((int)n == 0) {
            cnt = 0;
        } else {
            int r = n - m_3ac * 1000 + 1000;
            cnt = (r == 0) ? 1000 : r;
        }
    }
    m_3a8 = cnt + UserSortInfo::shared()->isFilterUse();
    setScrlH();
    setPageChangeButton(m_3e8, 0x32c9, 0x32c8);
    setupScrollBar(m_3e8, m_3ec);
    setupCountBadge(m_3e8, getMaxSellUnit());
    setFilterBtn(m_3ec, 0x2ee0);
    setPageNumInfo(m_3f0, true);
}
void UnitExSkillGiveListBaseScene::onSceneVisibleResetScroll() {
    cocos2d::CCPoint pos(0.0f, 0.0f);
    ScrlLayer* scrl = GameLayer::shared()->getLayer(m_3e8);
    bool end = m_3a0;
    if (end) {
        cocos2d::CCPoint zero(0.0f, 0.0f);
        pos = zero;
    } else {
        float y;
        if (m_3c5) {
            y = scrl->getMaxPositionY();
        } else {
            y = scrl->getScrlY();
        }
        pos.y = y;
    }
    scrl->setScrollPosition(pos);
    scrl->stopAllActions();
}
void UnitExSkillGiveListBaseScene::onSceneVisibleLoadUnit() {
    ScrlLayer* scrl = GameLayer::shared()->getLayer(m_3e8);
    m_398 = 0;
    m_39c = 0;
    float y = scrl->getScrlY();
    int yi = (int)y;
    LayoutCache* lc = m_208->getObject("back_ground");
    int h = (int)(lc->getHeight() + 5.0f);
    m_398 = yi / h;
    m_39c = m_398 - m_338 * 2;
    setUnitList(m_398, m_33c * m_338);
    m_398 += m_338 * m_33c;
    setUnitList(m_39c, m_338 * 2);
    m_39c -= m_338;
}
void UnitExSkillGiveListBaseScene::onSceneVisibleEnd() {
    setCountBadge();
    if (m_3a0) {
        slideInWorkLayer();
    }
    m_3a0 = false;
    m_3c5 = false;
}
void UnitExSkillGiveListBaseScene::onSceneInvisible() { UnitListBaseScene::onSceneInvisible(); }
void UnitExSkillGiveListBaseScene::initSubHeader()
{
    setSubHeader(getText("ELGIF_DETAIL_SELECT"));
    LayoutCache* lc = m_208->getObject(std::string("sort_cap"));
    float x = lc->getX();
    float y = lc->getY();
    float offY = GameLayer::shared()->getOffsetY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    int fs = lc->getFontSize();
    {
        std::string sortCap = getText("SORT_CAP");
        float half = offY * 0.5f;
        y += half;
        float fsf = fs;
        GraphicUtils::drawString(0x3a, sortCap.c_str(), x, y, w, h, cocos2d::_ccColor3B{255, 255, 255}, 4, fsf, 1, false, true);
        {
            std::string font = UserFontSetting::shared()->getActiveFont();
            StringLabel* lab = StringLabel::init(sortCap.c_str(), 0.0f, 0.0f, 0.0f, 0.0f, cocos2d::_ccColor3B{0, 0, 0}, 1, font.c_str(), fsf);
            x += lab->getContentSize().width;
        }
        x += 5.0f;
    }
    LayoutCache* lc2 = m_208->getObject(std::string("sort_type"));
    if (x == 0.0f) {
        x = lc2->getX();
    }
    y = lc2->getY();
    float offY2 = GameLayer::shared()->getOffsetY();
    w = lc2->getWidth();
    h = lc2->getHeight();
    int fs2 = lc2->getFontSize();
    std::string sortLabel = GameScene::getSortUnitLabelStr(UserState::shared()->getUnitSortID());
    float half2 = offY2 * 0.5f;
    y += half2;
    float fsf2 = fs2;
    m_350 = GraphicUtils::drawString(0x3a, sortLabel.c_str(), x, y, w, h, cocos2d::_ccColor3B{0xeb, 0xcb, 0x74}, 4, fsf2, 1, false);
    changeSortLabel();
    setFilterBtn(m_3ec, 0x2ee0);
    setPageNumInfo(m_3f0, true);
}
void UnitExSkillGiveListBaseScene::updateEvent() {
    UnitListBaseScene::updateEvent(m_3e8);
}
bool UnitExSkillGiveListBaseScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchBegan(t, e);
    return true;
}
void UnitExSkillGiveListBaseScene::touchLong(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchLong(a0, a1); }
void UnitExSkillGiveListBaseScene::touchEnded(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchEnded(a0, a1); }
extern bool FUNC_UNIT_VIRTUALLY;
static inline void createFeBatch(UnitExSkillGiveListBaseScene* scene, CCSpriteBatchNode*& feBatch, const std::string& feBatchName)
{
            if (!feBatch && FUNC_UNIT_VIRTUALLY) {
                feBatch = CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource("phantom_icon.png"), 29);
                GameLayer::shared()->addChild(scene->m_3e8, 5, feBatch);
                scene->setCacheBatchNode(feBatchName, "", feBatch);
            }
}
void UnitExSkillGiveListBaseScene::setUnitList(int a, int b)
{
    int end = a + b;
    if (end < 0) return;
    LayoutCache* thumb = m_208->getObject("unit_thum");
    LayoutCache* bg = m_208->getObject("back_ground");
    LayoutCache* skillName = m_208->getObject("skill_name");
    LayoutCache* skillRare = m_208->getObject("skill_rare");
    float bgH = bg->getHeight();
    int cnt = getDispUnitCount();
    if (m_378.size() < (size_t)cnt) m_378.resize(cnt);
    for (int i = a; i < end && i < cnt; i++) {
        if (i < 0) continue;
        int lineH = bgH;
        int sel = m_3ac * 1000 + i;
        unsigned int k = sel - 1000;
        if (k >= m_358->count()) break;
        UserUnitInfo* u = m_358->getObjectAtIndex(k);
        std::string exId = u->getAddExtraPassiveSkillID();
        if (exId.length() != 0) {
            ExtraPassiveSkillMstList::shared()->getObject(exId);
        }
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        m_360.push_back(key);
        UnitListBaseScene::UnitSpriteBuffer buf = {0, 0, 0};
        float x = thumb->getX();
        float y = thumb->getY();
        float dy = (float)((lineH + 5) * i);
        setupUnitThumbnail(u, key, m_3e8, -1, x, y + dy, 5, &buf);
        ((CCSprite*)buf.a)->setScale(0.4f);
        {
            std::string bgName = "background";
            float bx = bg->getX();
            float by = bg->getY();
            GameSprite* s = getCacheSprite(key, bgName);
            std::string batchName = "base_frame_batch";
            CCSpriteBatchNode* batch = getCacheBatchNode(batchName, "");
            if (!batch) {
                batch = new CCSpriteBatchNode();
                batch->autorelease();
                batch->initWithTexture(CommonUtils::getTextureForResource("list_frame1.png"), 1);
                GameLayer::shared()->addChild(m_3e8, batch);
                setCacheBatchNode(batchName, "", batch);
            }
            by += dy;
            if (!s) {
                s = GameSprite::init(batch->getTexture());
                batch->addChild(s);
                setCacheSprite(key, bgName, s);
            }
            s->setTag(sel);
            s->setPosition(bx, by);
        }
        if (!GameUtils::isDeckUnit(u->getUserUnitID()) && GameUtils::isNewUserUnitId(u->getUserUnitID())) {
            std::string iconName = "newIcon";
            float nx = thumb->getX();
            float ny = thumb->getY() + dy - 5.0f;
            float nw = thumb->getWidth();
            float nh = thumb->getHeight();
            GameSprite* icon = getCacheSprite(key, iconName);
            if (!icon) {
                icon = (GameSprite*)GameUtils::getNewIcon(this, nx, ny, nw, nh);
                icon->setScale(0.8f);
                GameLayer::shared()->reEntry(m_3e8, 1000, icon);
                setCacheSprite(key, iconName, icon);
            }
            GameUtils::setNewIconPos(icon, nx, ny, nw, nh);
        }
        {
            float rx = skillRare->getX();
            float ry = skillRare->getY() + dy + 12.0f;
            float rw = skillRare->getWidth();
            std::string rareBatchName = "rare_skill_batch";
            std::string feBatchName = "rare_fe_batch";
            CCSpriteBatchNode* rareBatch = getCacheBatchNode(rareBatchName, "");
            CCSpriteBatchNode* feBatch = getCacheBatchNode(feBatchName, "");
            if (!rareBatch) {
                rareBatch = CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource("star_rare_extra2.png"), 29);
                GameLayer::shared()->addChild(m_3e8, 5, rareBatch);
                setCacheBatchNode(rareBatchName, "", rareBatch);
            }
            createFeBatch(this, feBatch, feBatchName);
            UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
            if (mst) {
                int rare = mst->getRare();
                bool isGive = false;
                if (UnitExtMstList::shared()->getObject(u->getUnitID())) {
                    UnitExtMst* ext = UnitExtMstList::shared()->getObject(u->getUnitID());
                    if (ext->isExtraSkillFlgGiveUnit()) {
                        if (ExtraPassiveSkillMstList::shared()->getObject(u->getAddExtraPassiveSkillID())) {
                            rare = mst->getRare(u->getUserUnitID());
                            isGive = true;
                        }
                    }
                }
                rx += rw;
                if (rare == 8 && FUNC_UNIT_VIRTUALLY) {
                    std::string feName = "rareFe";
                    GameSprite* s = getCacheSprite(key, feName);
                    if (!s) {
                        s = new GameSprite();
                        s->initWithTexture(feBatch->getTexture());
                        s->setAnchorPoint(CCPoint(1.0f, 0.5f));
                        s->setScale(0.5f);
                        feBatch->addChild(s);
                        setCacheSprite(key, feName, s);
                    }
                    s->setPosition(rx - (float)s->getWidth(), ry);
                    s->setOpacity(255);
                    s->stopAllActions();
                } else {
                    for (int n = 0; n < rare; n++) {
                        std::string rareName = "rare" + CommonUtils::IntToString(n);
                        GameSprite* s = getCacheSprite(key, rareName);
                        if (!s) {
                            s = new GameSprite();
                            if (!isGive) continue;
                            s->initWithTexture(rareBatch->getTexture());
                            s->setAnchorPoint(CCPoint(1.0f, 0.5f));
                            s->setScale(0.5f);
                            rareBatch->addChild(s);
                            setCacheSprite(key, rareName, s);
                        }
                        if (s && isGive) {
                            s->setPosition(rx - (float)(s->getWidth() * n), ry);
                            s->setOpacity(255);
                            s->stopAllActions();
                        }
                    }
                }
            }
        }
        {
            std::string barName = "bar";
            float lx = skillName->getX();
            float ly = skillName->getY();
            ly = ly + skillName->getHeight() + dy;
            float lw = skillName->getWidth();
            float lw2 = skillRare->getWidth();
            GameSprite* bar = getCacheSprite(key, barName);
            if (bar) {
                bar->setPosition(lx, ly);
            } else {
                bar = GraphicUtils::fillRect(m_3e8, lx, ly, lw + lw2, 1.0f, GameScene::getSystemColor("GOLD_LABEL"));
                setCacheSprite(key, barName, bar);
            }
        }
        createSkillText(u, i);
        bool maskFlg = getMaskFlg(i);
        float mx = bg->getX();
        float my = bg->getY();
        {
            std::string mk = key + "mask";
            setupMask(m_3e8, mk, mx, my + dy, maskFlg);
        }
        m_210->setIsVisible(key, true);
        m_378[i] = buf;
    }
    setupRemoveFilterButton(m_3e8, 5000000, cnt);
    setupScrollBar(m_3e8, m_3ec);
    updateUnitVisible(m_3e8, false);
}
void UnitExSkillGiveListBaseScene::createSkillText(UserUnitInfo* unit, int idx)
{
    LayoutCache* backCache = m_208->getObject("back_ground");
    LayoutCache* nameCache = m_208->getObject("skill_name");
    LayoutCache* descCache = m_208->getObject("skill_desc");
    float bgHeight = backCache->getHeight();
    std::string key = GameUtils::getCacheKeyUserUnit(unit->getUserUnitID());
    std::string addSkillID = unit->getAddExtraPassiveSkillID();
    if (!addSkillID.empty()) {
        ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(addSkillID);
        if (mst) {
            int row = (int)bgHeight;
            if (m_3a4 <= idx && idx < m_3a4 + 7) {
                std::string nameKey = "skillname";
                std::string skillName = "";
                float nx = nameCache->getX();
                float ny = nameCache->getY();
                float dy = (float)((row + 5) * idx);
                float nw = nameCache->getWidth();
                float nh = nameCache->getHeight();
                ny += dy;
                skillName = mst->getSkillName();
                StringLabelList* lbl = getCacheStringLabelList(key, nameKey);
                if (lbl) {
                    lbl->setIsVisible(true);
                    lbl->setPosition(nx, ny);
                } else {
                    lbl = GraphicUtils::drawString(m_3e8, skillName.c_str(), nx, ny, nw + 15.0f, nh, GameScene::getSystemColor("INFO_LABEL"), 4, 14);
                    lbl->setShadowFlg(false);
                    setCacheStringLabelList(key, nameKey, lbl);
                }
                if (!GameLayer::shared()->containsChild(m_3e8, lbl))
                    GameLayer::shared()->addChild(m_3e8, 5, lbl);
            }
            if (m_3a4 <= idx && idx < m_3a4 + 7) {
                std::string descKey = "skilldesc";
                std::string skillDesc = "";
                float dx = descCache->getX();
                float dy = descCache->getY();
                int rowY = row + 5;
                float dw = descCache->getWidth();
                float dh = descCache->getHeight();
                UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
                int dyi = rowY * idx;
                skillDesc = mst->getDescription();
                dy += (float)dyi;
                int fontSize = skillDesc.length() > 0x90 ? 10 : 12;
                if (skillDesc.length() > 0xae)
                    fontSize = 8;
                StringLabelList* lbl = getCacheStringLabelList(key, descKey);
                if (lbl) {
                    lbl->setIsVisible(true);
                    lbl->setPosition(dx, dy);
                } else {
                    lbl = GraphicUtils::drawString(m_3e8, skillDesc.c_str(), dx, dy, dw, dh, cocos2d::ccc3(255, 255, 255), 1, fontSize);
                    lbl->setShadowFlg(false);
                    setCacheStringLabelList(key, descKey, lbl);
                }
                if (!GameLayer::shared()->containsChild(m_3e8, lbl))
                    GameLayer::shared()->addChild(m_3e8, 5, lbl);
                UserFontSetting::shared()->resetFont();
            }
        }
    }
}
void UnitExSkillGiveListBaseScene::setupMask(int id, std::string key, float x, float y, bool flag) {
    float px = x + 8.0f;
    float py = y + 10.0f;
    std::string mask = "thumMaskS";
    GameSprite* sprite = getCacheSprite(key, mask);
    if (sprite == nullptr) {
        LayoutCache* lc = m_208->getObject(std::string("back_ground"));
        float w = lc->getWidth() - 14.0f;
        float h = lc->getHeight();
        sprite = GraphicUtils::fillRect(id, px, py, w, h, 10, cocos2d::ccc3(0, 0, 0));
        sprite->setOpacity(112);
        setCacheSprite(key, mask, sprite);
    }
    sprite->setPosition(px, py);
    sprite->setVisible(flag);
}
void UnitExSkillGiveListBaseScene::setupRemoveFilterButton(int a, int b, int) {
    if (UserSortInfo::shared()->isFilterUse()) {
        LayoutCache* lc = m_208->getObject(std::string("back_ground"));
        float x = lc->getX();
        float y = lc->getY();
        float rows = (float)(m_3a8 - 1);
        float h = (lc->getHeight() + 5.0f) * rows;
        float py = y + h + 10.0f;
        float lw = lc->getWidth();
        std::string remove = "filter_remove";
        GameSprite* btn = getCacheSprite(remove, std::string("filter_btn"));
        if (btn == nullptr) {
            btn = GameSprite::init(CommonUtils::getTextureForResource(std::string("remove_filter_1.png")));
            setCacheSprite(remove, std::string("filter_btn"), btn);
            GameLayer::shared()->addChild(a, btn);
        }
        float bw = (float)btn->getWidth();
        btn->setPosition(x + lw - bw, py);
        btn->setTag(b);
        btn->setVisible(true);
        m_360.push_back(remove);
    }
}
void UnitExSkillGiveListBaseScene::updateUnitVisible(int unit) {
    updateUnitVisible(unit, false);
}
int UnitExSkillGiveListBaseScene::isUnitVisible(int unit) {
    bool a = m_3a4 <= unit;
    bool b = m_3a4 + 7 > unit;
    return a && b;
}
void UnitExSkillGiveListBaseScene::removeSkillText(UserUnitInfo* u)
{
    std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
    {
        std::string name = "skillname";
        StringLabelList* list = m_210->getStringLabelList(key, name);
        if (list) {
            list->removeLayer();
            GameLayer::shared()->removeChild(m_3e8, list);
            m_210->removeStringLabelList(key, name);
        }
    }
    {
        std::string name = "skilldesc";
        StringLabelList* list = m_210->getStringLabelList(key, name);
        if (list) {
            list->removeLayer();
            GameLayer::shared()->removeChild(m_3e8, list);
            m_210->removeStringLabelList(key, name);
        }
    }
}
void UnitExSkillGiveListBaseScene::setLineNum(int n) {
    size_t size = m_358->end() - m_358->begin();
    int base;
    if (m_3c4) {
        if (m_3ac != m_3b4) {
            base = 1000;
        } else if ((int)size == 0) {
            base = 0;
        } else {
            int v = (int)size + m_3ac * -1000 + 1000;
            base = (v == 0) ? 1000 : v;
        }
    } else {
        base = (int)size;
    }
    m_3a8 = (UserSortInfo::shared()->isFilterUse() ? 1 : 0) + base + n;
}
void UnitExSkillGiveListBaseScene::updateUnitVisible(int id, bool flag)
{
    float minV = 0.0f;
    float nowV = 0.0f;
    ScrollBar* sb = GameLayer::shared()->getLayer(id)->getScrollBar();
    if (sb) {
        minV = sb->getMinValue();
        nowV = sb->getNowValue();
    }
    LayoutCache* lc = m_208->getObject("back_ground");
    int rows = (int)(lc->getHeight() + 5.0f);
    if (rows < 1)
        return;
    int page = (int)(nowV - minV) / rows;
    if (page < 2)
        page = 1;
    int idx = page - 1;
    if (!flag && idx == m_3a4)
        return;
    m_3a4 = idx;
    for (unsigned long i = 0; i < 1000; i++) {
        if (m_378.size() <= i)
            return;
        bool sel = ((long)i >= m_3a4) & ((long)i < m_3a4 + 7);
        cocos2d::CCNode* node = m_378[i].a;
        if (node)
            node->setVisible(sel);
        unsigned int k = (unsigned int)i + m_3ac * 1000 - 1000;
        if (k >= m_358->count())
            return;
        UserUnitInfo* u = m_358->getObjectAtIndex(k);
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        if (m_210->exist(key)) {
            if (sel)
                createSkillText(u, (int)i);
            else
                removeSkillText(u);
        }
    }
}
void UnitExSkillGiveListBaseScene::setupMask(int id, std::string text, float x, float y)
{
    setupMask(id, text, x, y, true);
}
bool UnitExSkillGiveListBaseScene::getMaskFlg(int a0) { return 0; }
int UnitExSkillGiveListBaseScene::checkPermitSell(UserUnitInfo* u)
{
    int r = u->getFavorite() == 1;
    if (GameUtils::isNormalDeckUnit(u->getUserUnitID())) r |= 2;
    if (GameUtils::isArenaDeckUnit(u->getUserUnitID())) r |= 4;
    if (GameUtils::isRaidDeckUnit(u->getUserUnitID())) r |= 8;
    if (GameUtils::isGuildRaidDeckUnit(u->getUserUnitID())) r |= 0x1000;
    if (GameUtils::isEp3DeckUnit(u->getUserUnitID())) r ^= 0x10;
    if (GameUtils::isMultiDeckUnit(u->getUserUnitID())) r ^= 0x20;
    return r;
}
bool UnitExSkillGiveListBaseScene::checkFilterElgifDetail()
{
    return (UserSortInfo::shared()->getFilterState2() >> 8) & 1;
}
