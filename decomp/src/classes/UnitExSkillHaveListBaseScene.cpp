// UnitExSkillHaveListBaseScene: functions in the order of the library
#include "UnitExSkillHaveListBaseScene.hpp"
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
#include "UnitListBaseScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UserFontSetting.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitExSkillHaveListBaseScene::UnitExSkillHaveListBaseScene() : UnitListBaseScene("UnitListBaseScene")
{
    m_400 = false;
    m_404 = 0;
}
UnitExSkillHaveListBaseScene::~UnitExSkillHaveListBaseScene() {
}
void UnitExSkillHaveListBaseScene::initConnect() { m_170 &= 4294963199; }
void UnitExSkillHaveListBaseScene::downloadFiles() { m_170 &= 4294959103; }
void UnitExSkillHaveListBaseScene::loadFiles() { m_170 &= 4294950911; }
void UnitExSkillHaveListBaseScene::initialize(int id, std::string s)
{
    if (UnitCacheList::shared()->isThumbnailSpriteEmpty()) {
        UnitCacheList::shared()->loadThumbnailSprite();
    }
    resetUnitList();
    m_394 = true;
    loadLayout("layout_unit_exskill_detail.csv");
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
static inline bool keepUnit(UserUnitInfo* u, cocos2d::CCMutableArray<UserUnitInfo*>* const& list, int i, int& n) {
    std::string id = u->getExtraPassiveSkillID2();
    if (id.empty() || id == "0") {
        n--;
        list->removeObjectAtIndex(i);
        return false;
    }
    return true;
}
void UnitExSkillHaveListBaseScene::resetUnitList() {
    m_358->removeAllObjects();
    cocos2d::CCMutableArray<UserUnitInfo*>* party = UserUnitInfoList::shared()->getParty();
    if (UserSortInfo::shared()->getSelectState1() == 2) {
        party = GameUtils::sortUnitList(party, 1, 0x63);
    } else {
        party = GameUtils::sortUnitList(party, 1);
    }
    m_358->addObjectsFromArray(party);
    cocos2d::CCMutableArray<UserUnitInfo*>* other = UserUnitInfoList::shared()->getNotParty();
    if (UserSortInfo::shared()->getSelectState1() == 2) {
        other = GameUtils::sortUnitList(other, 2, 0x63);
    } else {
        other = GameUtils::sortUnitList(other, 2);
    }
    m_358->addObjectsFromArray(other);
    int n = m_358->count();
    for (int i = 0; i < n; ) {
        if (i < m_358->count()) {
            UserUnitInfo* u = m_358->getObjectAtIndex(i);
            if (!u || keepUnit(u, m_358, i, n)) {
                i++;
            }
        } else {
            i++;
        }
    }
    m_378.clear();
}
void UnitExSkillHaveListBaseScene::setLineNum() {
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
void UnitExSkillHaveListBaseScene::setScrlH() {
    int base = (m_3b4 == 1) ? 0 : 0x33;
    LayoutCache* scroll = m_208->getObject("scroll_area");
    LayoutCache* back = m_208->getObject("back_ground");
    float pad = 0.0f;
    int h = (int)(back->getHeight() + pad);
    float s = (float)(m_3a8 * h + base);
    s = s - 3.0f;
    if (s > scroll->getHeight()) {
        m_3b8 = true;
    } else {
        m_3b8 = false;
        s = scroll->getHeight();
    }
    m_3bc = (int)s;
}
void UnitExSkillHaveListBaseScene::setPageChangeButton(int z, int tagBack, int tagNext)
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
    float fy = (float)((double)py - 23.0 + 2.0);
    lc->getWidth();
    lc->getHeight();
     
     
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
void UnitExSkillHaveListBaseScene::setCountBadge(float a, float b, float c, float d, int e) {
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
void UnitExSkillHaveListBaseScene::clearCountBadge(int n) {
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
void UnitExSkillHaveListBaseScene::onSceneVisible() {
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
    removeMask();
    GameLayer::shared()->getLayer(0x41)->setActive(true);
}
void UnitExSkillHaveListBaseScene::onSceneVisibleResetUnit() {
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
void UnitExSkillHaveListBaseScene::onSceneVisibleResetParam() {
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
    setFilterBtn(m_3ec, 0x2ee0);
    setPageNumInfo(m_3f0, true);
}
void UnitExSkillHaveListBaseScene::onSceneVisibleResetScroll() {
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
void UnitExSkillHaveListBaseScene::onSceneVisibleLoadUnit() {
    ScrlLayer* scrl = GameLayer::shared()->getLayer(m_3e8);
    m_398 = 0;
    m_39c = 0;
    float y = scrl->getScrlY();
    int yi = (int)y;
    LayoutCache* lc = m_208->getObject("back_ground");
    float pad = 0.0f;
    int h = (int)(lc->getHeight() + pad);
    m_398 = yi / h;
    m_39c = m_398 - m_338 * 2;
    setUnitList(m_398, m_33c * m_338);
    m_398 += m_338 * m_33c;
    setUnitList(m_39c, m_338 * 2);
    m_39c -= m_338;
}
void UnitExSkillHaveListBaseScene::onSceneVisibleEnd()
{
    setCountBadge();
    if (m_3a0) {
        GameScene::slideInWorkLayer();
    }
    m_3a0 = false;
    m_3c5 = false;
}
void UnitExSkillHaveListBaseScene::onSceneInvisible() { UnitListBaseScene::onSceneInvisible(); }
void UnitExSkillHaveListBaseScene::initSubHeader()
{
    setSubHeader(getText("EXSKILL_DETAIL_SELECT"));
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
        GraphicUtils::drawString(0x3a, sortCap.c_str(), x, y, w, h, cocos2d::_ccColor3B{255, 255, 255}, 4, fsf);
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
void UnitExSkillHaveListBaseScene::updateEvent()
{
    UnitListBaseScene::updateEvent(m_3e8);
}
bool UnitExSkillHaveListBaseScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchBegan(t, e);
    return true;
}
void UnitExSkillHaveListBaseScene::touchLong(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchLong(a0, a1); }
void UnitExSkillHaveListBaseScene::touchEnded(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchEnded(a0, a1); }
extern unsigned char FUNC_UNIT_VIRTUALLY;
void UnitExSkillHaveListBaseScene::setUnitList(int a, int b)
{
    int end = a + b;
    if (end < 0) return;
    LayoutCache* thumb = m_208->getObject("unit_thum");
    LayoutCache* back = m_208->getObject("back_ground");
    LayoutCache* skillName = m_208->getObject("skill_name");
    LayoutCache* skillRare = m_208->getObject("skill_rare");
    int height = back->getHeight();
    int cnt = getDispUnitCount();
    if (m_378.size() < (size_t)cnt) m_378.resize(cnt);
    if (b >= 1) {
        for (int i = a; i < end && i < cnt; i++) {
            if (i < 0) continue;
            int sel = m_3ac * 1000 + i;
            unsigned int k = sel - 1000;
            if (k >= m_358->count()) break;
            UserUnitInfo* u = m_358->getObjectAtIndex(k);
            std::string exSkill = u->getExtraPassiveSkillID2();
            if (exSkill != "" && exSkill != "0") {
                ExtraPassiveSkillMstList::shared()->getObject(exSkill);
            }
            std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
            m_360.push_back(key);
            UnitListBaseScene::UnitSpriteBuffer buf = {0, 0, 0};
            float tx = thumb->getX();
            float ty = thumb->getY();
            float oy = i * height;
            setupUnitThumbnail(u, key, m_3e8, -1, tx, ty + oy, 5, &buf);
            ((cocos2d::CCSprite*)buf.a)->setScale(0.7f);
            {
                std::string name = "background";
                float x = back->getX();
                float y = back->getY();
                GameSprite* sprite = getCacheSprite(key, name);
                std::string batchName = "base_frame_batch";
                CCSpriteBatchNode* batch = getCacheBatchNode(batchName, "");
                y += oy;
                if (!batch) {
                    batch = new CCSpriteBatchNode();
                    batch->autorelease();
                    batch->initWithTexture(CommonUtils::getTextureForResource("list_frame1.png"), 1);
                    GameLayer::shared()->addChild(m_3e8, batch);
                    setCacheBatchNode(batchName, "", batch);
                }
                y += -2.0f;
                if (!sprite) {
                    sprite = GameSprite::init(batch->getTexture());
                    sprite->setScaleY(1.3f);
                    batch->addChild(sprite);
                    setCacheSprite(key, name, sprite);
                }
                sprite->setTag(sel);
                sprite->setPosition(x, y);
            }
            bool isNew = !GameUtils::isDeckUnit(u->getUserUnitID()) && GameUtils::isNewUserUnitId(u->getUserUnitID());
            if (isNew) {
                std::string name = "newIcon";
                float x = thumb->getX();
                float y = thumb->getY() + oy - 5.0f;
                float w = thumb->getWidth();
                float h = thumb->getHeight();
                GameSprite* sprite = getCacheSprite(key, name);
                if (!sprite) {
                    sprite = GameUtils::getNewIcon(this, x, y, w, h);
                    sprite->setScale(0.8f);
                    GameLayer::shared()->reEntry(m_3e8, 1000, sprite);
                    setCacheSprite(key, name, sprite);
                }
                GameUtils::setNewIconPos(sprite, x, y, w, h);
            }
            if (GameUtils::isDeckUnit(u->getUserUnitID())) {
                float x = thumb->getX();
                float y = thumb->getY();
                GameUtils::setPartyIcon(this, key, 2, x - 2.0f, y + oy, GameUtils::isCurrentDeckUnit(u->getUserUnitID()), 0.8f);
            }
            {
                float x = skillRare->getX();
                float y = skillRare->getY();
                float w = skillRare->getWidth();
                std::string batchName = "rare_skill_batch";
                std::string feName = "rare_fe_batch";
                CCSpriteBatchNode* batch = getCacheBatchNode(batchName, "");
                CCSpriteBatchNode* feBatch = getCacheBatchNode(feName, "");
                if (!batch) {
                    batch = CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource("star_rare_extra2.png"), 29);
                    GameLayer::shared()->addChild(m_3e8, 5, batch);
                    setCacheBatchNode(batchName, "", batch);
                }
                if (!feBatch) {
 if (FUNC_UNIT_VIRTUALLY) {
                    feBatch = CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource("phantom_icon.png"), 29);
                    GameLayer::shared()->addChild(m_3e8, 5, feBatch);
                    setCacheBatchNode(feName, "", feBatch);
                }
 }
                UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
                if (mst) {
                    int rare = mst->getRare();
                    ExtraPassiveSkillMst* ex = ExtraPassiveSkillMstList::shared()->getObject(u->getExtraPassiveSkillID2());
                    y += oy;
                    bool isEx = false;
                    if (ex) {
                        rare = ex->getRare();
                        isEx = true;
                    }
                    y += 4.0f;
                    x += w;
                    if (rare == 8 && FUNC_UNIT_VIRTUALLY) {
                        std::string name = "rareFe";
                        GameSprite* sprite = getCacheSprite(key, name);
                        if (!sprite) {
                            sprite = new GameSprite();
                            sprite->initWithTexture(feBatch->getTexture());
                            sprite->setAnchorPoint(ccp(1.0f, 0.5f));
                            sprite->setScale(0.5f);
                            feBatch->addChild(sprite);
                            setCacheSprite(key, name, sprite);
                        }
                        sprite->setPosition(x - sprite->getWidth(), y);
                        sprite->setOpacity(255);
                        sprite->stopAllActions();
                    } else {
                        for (int j = 0; j < rare; j++) {
                            std::string name = "rare" + CommonUtils::IntToString(j);
                            GameSprite* sprite = getCacheSprite(key, name);
                            if (!sprite) {
                                sprite = new GameSprite();
                                if (isEx) {
                                    sprite->initWithTexture(batch->getTexture());
                                    sprite->setAnchorPoint(ccp(1.0f, 0.5f));
                                    sprite->setScale(0.5f);
                                    batch->addChild(sprite);
                                    setCacheSprite(key, name, sprite);
                                }
                            }
                            if (sprite && isEx) {
                                sprite->setPosition(x - sprite->getWidth() * j, y);
                                sprite->setOpacity(255);
                                sprite->stopAllActions();
                            }
                        }
                    }
                }
            }
            {
                std::string name = "bar";
                float x = skillName->getX();
                float y = skillName->getY() + skillName->getHeight() + oy - 8.0f;
                float w = skillName->getWidth();
                float w2 = skillRare->getWidth();
                GameSprite* sprite = getCacheSprite(key, name);
                if (sprite) {
                    sprite->setPosition(x, y);
                } else {
                    sprite = GraphicUtils::fillRect(m_3e8, x, y, w + w2, 1.0f, getSystemColor("GOLD_LABEL"));
                    setCacheSprite(key, name, sprite);
                }
            }
            createSkillText(u, i);
            {
                float x = back->getX();
                float y = back->getY();
                std::string maskKey = key + "mask";
                setupMask(m_3e8, maskKey, x, y + oy, false);
            }
            m_210->setIsVisible(key, true);
            m_378[i] = buf;
        }
    }
    setupRemoveFilterButton(m_3e8, 5000000, cnt);
    setupScrollBar(m_3e8, m_3ec);
    updateUnitVisible(m_3e8, false);
    setCountBadge();
}
void UnitExSkillHaveListBaseScene::createSkillText(UserUnitInfo* u, int w)
{
    LayoutCache* bg = m_208->getObject(std::string("back_ground"));
    LayoutCache* unitLc = m_208->getObject(std::string("unit_name"));
    LayoutCache* skillLc = m_208->getObject(std::string("skill_name"));
    LayoutCache* descLc = m_208->getObject(std::string("skill_desc"));
    float bgH = bg->getHeight();
    std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
    std::string id2 = u->getExtraPassiveSkillID2();
    if (!id2.empty()) {
        ExtraPassiveSkillMst* ex = ExtraPassiveSkillMstList::shared()->getObject(id2);
        if (ex && m_3a4 <= w && w < m_3a4 + 7) {
            int row = (int)bgH;
            {
                std::string key2 = "unitname";
                std::string name = "";
                float ux = unitLc->getX();
                float uy = unitLc->getY();
                float off = (float)(row * w);
                float uw = unitLc->getWidth();
                float uh = unitLc->getHeight();
                UnitMst* um = UnitMstList::shared()->getObject(u->getUnitID());
                uy += off;
                if (um) {
                    name = um->getUnitName();
                }
                StringLabelList* lab = getCacheStringLabelList(key, key2);
                if (lab) {
                    lab->setIsVisible(true);
                    lab->setPosition(ux, uy);
                } else {
                    lab = GraphicUtils::drawString(m_3e8, name.c_str(), ux, uy, uw + 15.0f, uh,
                                                   GameScene::getSystemColor("WHITE_LABEL"), 4, 13);
                    lab->setShadowFlg(false);
                    setCacheStringLabelList(key, key2, lab);
                }
                if (!GameLayer::shared()->containsChild(m_3e8, lab))
                    GameLayer::shared()->addChild(m_3e8, 5, lab);
            }
            {
                std::string key3 = "skillname";
                std::string sname = "";
                float sx = skillLc->getX();
                float sy = skillLc->getY();
                float off = (float)(row * w);
                sy = sy + off - 7.0f;
                float sw = skillLc->getWidth();
                float sh = skillLc->getHeight();
                sname = ex->getSkillName();
                StringLabelList* lab3 = getCacheStringLabelList(key, key3);
                if (lab3) {
                    lab3->setIsVisible(true);
                    lab3->setPosition(sx, sy);
                } else {
                    lab3 = GraphicUtils::drawString(m_3e8, sname.c_str(), sx, sy, sw + 60.0f, sh,
                                                    GameScene::getSystemColor("INFO_LABEL"), 4, 13);
                    lab3->setShadowFlg(false);
                    setCacheStringLabelList(key, key3, lab3);
                }
                if (!GameLayer::shared()->containsChild(m_3e8, lab3))
                    GameLayer::shared()->addChild(m_3e8, 5, lab3);
            }
            {
                std::string key4 = "skilldesc";
                std::string desc = "";
                float dx = descLc->getX();
                float dy = descLc->getY();
                float dw = descLc->getWidth();
                float dh = descLc->getHeight();
                UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
                float off = (float)(row * w);
                desc = ex->getDescription();
                dy = dy + off - 8.0f;
                int fs = desc.length() > 0x90 ? 10 : 12;
                if (desc.length() > 0xae)
                    fs = 8;
                StringLabelList* lab4 = getCacheStringLabelList(key, key4);
                if (!lab4) {
                    lab4 = GraphicUtils::drawString(m_3e8, desc.c_str(), dx, dy, dw, dh,
                                                    cocos2d::ccc3(255, 255, 255), 1, fs);
                    lab4->setShadowFlg(false);
                    setCacheStringLabelList(key, key4, lab4);
                } else {
                    lab4->changeString(desc, false);
                    lab4->setPosition(dx, dy);
                }
                if (!GameLayer::shared()->containsChild(m_3e8, lab4))
                    GameLayer::shared()->addChild(m_3e8, 5, lab4);
                UserFontSetting::shared()->resetFont();
            }
        }
    }
}
void UnitExSkillHaveListBaseScene::setupMask(int id, std::string key, float x, float y, bool flag) {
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
void UnitExSkillHaveListBaseScene::setupRemoveFilterButton(int a, int b, int c)
{
    if (UserSortInfo::shared()->isFilterUse()) {
        LayoutCache* lc = m_208->getObject("back_ground");
        float fx = lc->getX();
        float fy = lc->getY();
        int n = m_3a8 - 1;
        float py = fy + (float)(n * (int)lc->getHeight());
        float py10 = py + 10.0f;
        float w = lc->getWidth();
        std::string key = "filter_remove";
        GameSprite* spr = getCacheSprite(key, "filter_btn");
        if (!spr) {
            spr = GameSprite::init(CommonUtils::getTextureForResource("remove_filter_1.png"));
            setCacheSprite(key, "filter_btn", spr);
            GameLayer::shared()->addChild(a, spr);
        }
        float gwf = (float)spr->getWidth();
        spr->setPosition(fx + w - gwf, py10);
        spr->setTag(b);
        spr->setVisible(true);
        m_360.push_back(key);
    }
}
void UnitExSkillHaveListBaseScene::updateUnitVisible(int i)
{
    updateUnitVisible(i, false);
}
int UnitExSkillHaveListBaseScene::isUnitVisible(int i)
{
    return (m_3a4 <= i) & (m_3a4 + 7 > i);
}
void UnitExSkillHaveListBaseScene::removeSkillText(UserUnitInfo* unit)
{
    std::string key = GameUtils::getCacheKeyUserUnit(unit->getUserUnitID());
    {
        std::string name = "unitname";
        StringLabelList* list = m_210->getStringLabelList(key, name);
        if (list) {
            list->removeLayer();
            GameLayer::shared()->removeChild(m_3e8, list);
            m_210->removeStringLabelList(key, name);
        }
    }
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
void UnitExSkillHaveListBaseScene::setLineNum(int n) {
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
void UnitExSkillHaveListBaseScene::updateUnitVisible(int a, bool b)
{
    ScrlLayer* sl = GameLayer::shared()->getLayer(a);
    ScrollBar* sb = sl->getScrollBar();
    float mn = 0.0f;
    float now = 0.0f;
    if (sb) {
        mn = sb->getMinValue();
        now = sb->getNowValue();
    }
    LayoutCache* lc = m_208->getObject("back_ground");
    float hf = 0.0f;
    hf += lc->getHeight();
    int rows = (int)hf;
    if (rows >= 1) {
        int q = (int)(now - mn) / rows;
        int idx = (q > 1 ? q : 1) - 1;
        if (!b && idx == m_3a4) {
            return;
        }
        m_3a4 = idx;
        for (int k = 0; k < 1000; k++) {
            if ((size_t)k >= m_378.size()) {
                break;
            }
            bool vis = (k >= m_3a4) & (k < m_3a4 + 7);
            if (m_378[k].a) {
                m_378[k].a->setVisible(vis);
            }
            unsigned int id = m_3ac * 1000 + k - 1000;
            if (id >= m_358->count()) {
                break;
            }
            UserUnitInfo* u = m_358->getObjectAtIndex(id);
            std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
            bool ex = m_210->exist(key);
            if (ex) {
                if (vis) {
                    createSkillText(u, k);
                } else {
                    removeSkillText(u);
                }
            }
        }
    }
}
void UnitExSkillHaveListBaseScene::setupMask(int id, std::string text, float x, float y)
{
    setupMask(id, text, x, y, true);
}
bool UnitExSkillHaveListBaseScene::checkFilterExSkillDetail()
{
    return (UserSortInfo::shared()->getFilterState2() >> 9) & 1;
}
