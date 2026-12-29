// UnitEvoSelectScene2: functions in the order of the library
#include "UnitEvoSelectScene2.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "ScrlLayer.hpp"
#include "StringLabel.hpp"
#include "TutorialInfoPopup.hpp"
#include "UICacheList.hpp"
#include "UnitCacheList.hpp"
#include "UnitEvoMstList.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitOmniEvoMstList.hpp"
#include "UnitStatusInfo.hpp"
#include "UserFontSetting.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitEvoSelectScene2::UnitEvoSelectScene2() : UnitListBaseScene("UnitEvoSelectScene2")
{
    UserState::shared()->removeAllUserUnitList();
    UserState::shared()->setSelectUserUnitID(std::string());
}
UnitEvoSelectScene2::~UnitEvoSelectScene2()
{
}
void UnitEvoSelectScene2::initConnect() { m_170 &= 4294963199; }
void UnitEvoSelectScene2::downloadFiles() { m_170 &= 4294959103; }
void UnitEvoSelectScene2::loadFiles() { m_170 &= 4294950911; }
void UnitEvoSelectScene2::initialize()
{
    m_394 = true;
    if (UnitCacheList::shared()->isThumbnailSpriteEmpty()) {
        UnitCacheList::shared()->loadThumbnailSprite();
    }
    setTickerMessage("UNIT_EVO_SELECT");
    loadLayout("layout_unit_evo_select2.csv");
    float sy;
    {
        cocos2d::CCPoint p = UserState::shared()->getScrollPositionSave(2);
        sy = p.y;
    }
    int pageNum = UserState::shared()->getUnitEvoPageNum();
    int h = (int)((sy - 45.0f) / 58.0f);
    int n = h * 5;
    int lim = n > 0 ? n : 0;
    m_3ac = pageNum;
    int off = lim > 10 ? n - 10 : 0;
    m_398 = lim;
    m_39c = off;
    UnitListBaseScene::sortUnitList();
    UnitListBaseScene::setPageNumMax();
    UnitListBaseScene::setLineNum();
    UnitListBaseScene::setScrlH();
    UnitListBaseScene::setPageChangeButton(2, 0x32c9, 0x32c8);
    setUnitList(m_398, 0x1e);
    m_398 += 0x1e;
    setUnitList(m_39c, 10);
    m_39c -= 5;
    ScrlLayer* scrl = GameLayer::shared()->getLayer(2);
    scrl->setScrollPosition(UserState::shared()->getScrollPositionSave(2));
}
void UnitEvoSelectScene2::setLayoutControl(LayoutControl* ctrl)
{
    std::string key = ctrl->getCustomID();
    float offY = GameLayer::getOffsetY();
    if (offY != 0.0f) {
        if (key.compare("unit_thum") == 0) {
            ctrl->setY(ctrl->getY() + offY * 0.5f);
        }
        if (!key.compare("clip_area")) {
            ctrl->setY(ctrl->getY() + offY * 0.5f);
            ctrl->setHeight(ctrl->getHeight() + offY * -1.5f);
        }
        else if (!key.compare("scroll_area")) {
            ctrl->setY(ctrl->getY() + offY * 0.5f);
            ctrl->setHeight(ctrl->getHeight() + offY * -1.5f);
        }
        else if (!key.compare("scroll_bar")) {
            ctrl->setY(ctrl->getY() + offY * 0.5f);
            ctrl->setHeight(ctrl->getHeight() + offY * -1.5f);
        }
    }
    m_208->addObject(ctrl);
    float x = ctrl->getX();
    float y = ctrl->getY();
    float half = GameLayer::getOffsetY() * 0.5f;
    float w = ctrl->getWidth();
    float h = ctrl->getHeight();
    bool shown = m_3c4;
    bool plate = key.compare("plate_possession") == 0;
    y += half;
    if (shown) {
        if (plate) {
            int cnt = UserUnitInfoList::shared()->getCount();
            int team = UserTeamInfo::shared()->getSumUnitCnt();
            GameUtils::drawPageLimitNumber(4, cnt, team, (int)(x + 4.0f), (int)y, (int)w, (int)h);
        }
        if (key.compare("unit_num") == 0) {
            UnitListBaseScene::setPageNumInfo(5, false);
        }
    } else {
        if (plate) {
            GameSprite* spr = GameSprite::init(CommonUtils::getTextureForResource("plate_unit.png"));
            spr->setPosition(x, y);
            GameLayer::shared()->addChild(4, spr);
        }
        if (key.compare("unit_num") == 0) {
            int cnt = UserUnitInfoList::shared()->getCount();
            int team = UserTeamInfo::shared()->getSumUnitCnt();
            GameUtils::drawPageLimitNumber(4, cnt, team, (int)x, (int)y, (int)w, (int)h);
        }
    }
}
void UnitEvoSelectScene2::onSceneVisible()
{
    UnitListBaseScene::onSceneVisible(0x13d);
    m_230 |= 3;
    GameLayer::shared()->setActive(2, true);
    setFooter();
    slideInHeader();
    slideInFooter();
    GameUtils::resetAnimeFlashing(getStopAnimeList(), getFlashAnimeList());
    m_3a4 = -1;
    clearVisibleUIList();
    setTickerMessage("UNIT_EVO_SELECT");
    if (!(m_170 & 1)) {
        GameLayer::shared()->clearWork();
        return;
    }
    onSceneVisibleResetUnit(2);
    onSceneVisibleResetParam(2, 4, 5, 0);
    onSceneVisibleResetScroll(2);
    onSceneVisibleLoadUnit(2);
    onSceneVisibleEnd();
}
void UnitEvoSelectScene2::onSceneInvisible()
{
    UnitListBaseScene::onSceneInvisible();
    cocos2d::CCPoint p = GameLayer::shared()->getLayer(2)->getScrollPosition();
    UserState::shared()->setScrollPositionSave(2, p);
    UserState::shared()->setUnitEvoPageNum(m_3ac);
}
void UnitEvoSelectScene2::initSubHeader()
{
    setSubHeader(getText("UNIT_EVO_SELECT_TITLE"));
    LayoutCache* cache = m_208->getObject("sort_cap");
    float x = cache->getX();
    float y = cache->getY();
    float offY = GameLayer::getOffsetY();
    float w = cache->getWidth();
    float h = cache->getHeight();
    int fs = cache->getFontSize();
    {
        std::string cap = getText("SORT_CAP");
        y += offY * 0.5f;
        float fsf = fs;
        GraphicUtils::drawString(0x3a, cap.c_str(), x, y, w, h, cocos2d::ccc3(255, 255, 255), 4, (int)fsf, 1, false, true);
        {
            std::string font = UserFontSetting::shared()->getActiveFont();
            StringLabel* label = StringLabel::init(cap.c_str(), 0.0f, 0.0f, 0.0f, 0.0f, cocos2d::ccc3(0, 0, 0), 1, font.c_str(), (int)fsf);
            x += label->getContentSize().width;
        }
        x += 5.0f;
    }
    LayoutCache* sc = m_208->getObject("sort_type");
    if (x == 0.0f) x = sc->getX();
    y = sc->getY();
    offY = GameLayer::getOffsetY();
    w = sc->getWidth();
    h = sc->getHeight();
    fs = sc->getFontSize();
    {
        std::string sortLabel = getSortUnitLabelStr(UserState::shared()->getUnitSortID());
        y += offY * 0.5f;
        float fsf = fs;
        m_350 = GraphicUtils::drawString(0x3a, sortLabel.c_str(), x, y, w, h, cocos2d::ccc3(0xeb, 0xcb, 0x74), 4, (int)fsf, 1, false);
        changeSortLabel();
        setFilterBtn(4, 0x2ee0);
        setPageNumInfo(5, true);
    }
    setSubHeaderInfoBtn(0x3a, -1.0f, 83.0f);
}
void UnitEvoSelectScene2::updateEvent() { UnitListBaseScene::updateEvent(2); }
bool UnitEvoSelectScene2::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchBegan(t, e);
    if (m_3c6 != 0) m_3c6 = 0;
    if (isTouchObject(-2000, t)) {
        playCancelSe();
        changeSceneWithSceneID(0x136);
    } else if (isTouchObject(-1999, t)) {
        playOkSe();
        TutorialInfoPopup* p = new TutorialInfoPopup(2);
        pushScene(p, false);
    } else if (isTouchObject(0x2ee0, t)) {
        pushSortScene(2, 5, 0x13d);
    } else {
        isTouchCheckPageChange(t, 2);
    }
    return true;
}
void UnitEvoSelectScene2::touchLong(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchLong(t, e);
    if (m_3c6 != 0) return;
    int r = isTouchUnitThumbnail(t, 2);
    if (r < 0) return;
    GameLayer::shared()->setActive(2, false);
    GameLayer::shared()->setTransParentNodeList(2);
    playOkSe();
    UserUnitInfo* u = nullptr;
    if ((unsigned int)r < m_358->count()) u = m_358->getObjectAtIndex(r);
    UnitStatusInfo* s = new UnitStatusInfo(u, true);
    pushUnitDetailScene(s, 5, 1);
}
static inline void* evoOf(UserUnitInfo* u)
{
    return UnitEvoMstList::shared()->getObjectWithUnitID(u->getUnitID());
}
void UnitEvoSelectScene2::touchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchEnded(touch, event);
    if (!m_3c6) {
        bool rect = GameUtils::isTouchRect(touch, m_208->getObject("scroll_area"));
        if (rect && isTouchObject(2, 0x4c4b40, touch) && UserSortInfo::shared()->isFilterUse()) {
            pushRemoveFilter(this, 0x13d);
            return;
        }
        int idx = isTouchUnitThumbnail(touch, 2);
        if (idx >= 0) {
            UserUnitInfo* u = m_358->getObjectAtIndex(idx);
            void* mst = evoOf(u);
            if (mst) {
                playOkSe();
                UserState::shared()->setSelectUserUnitID(u->getUserUnitID());
                changeSceneWithSceneID(0x13e);
            } else if (isOmniEvo(u)) {
                playOkSe();
                UserState::shared()->setSelectUserUnitID(u->getUserUnitID());
                changeSceneWithSceneID(0x1b199);
            }
        }
    }
}
bool UnitEvoSelectScene2::isEvo(UserUnitInfo* info)
{
    return UnitEvoMstList::shared()->getObjectWithUnitID(info->getUnitID()) != nullptr;
}
bool UnitEvoSelectScene2::isOmniEvo(UserUnitInfo* info)
{
    UnitMst* mst = UnitMstList::shared()->getObject(info->getUnitID());
    if (mst != nullptr && mst->getRare() == 8 && info->getExtraSkillLv() == 10
        && info->getOmniLevel() >= 0 && info->getOmniLevel() <= 2) {
        UnitOmniEvoMstList* list = UnitOmniEvoMstList::shared();
        if (list->getObject(mst->getCost(), info->getOmniLevel() + 1)) return true;
    }
    return false;
}
static inline void* findEvoMst(UserUnitInfo* u)
{
    return UnitEvoMstList::shared()->getObjectWithUnitID(u->getUnitID());
}
void UnitEvoSelectScene2::setUnitList(int a, int b)
{
    int end = a + b;
    if (end < 0) return;
    int cnt = getDispUnitCount();
    LayoutCache* thumb = m_208->getObject("unit_thum");
    void* fav = GameUtils::getFavUnitIconNode(this, 2, 50);
    if (m_378.size() < (size_t)cnt) m_378.resize(cnt);
    if (b >= 1) {
        float zero = 0.0f;
        for (int i = a; i < end; i++) {
            if (i < 0) continue;
            if (i >= cnt) break;
            int sel = m_3ac * 1000 + i;
            unsigned int k = sel - 1000;
            if (k >= m_358->count()) break;
            UserUnitInfo* u = m_358->getObjectAtIndex(k);
            float px = thumb->getX();
            float pw = thumb->getWidth();
            float py = thumb->getY();
            float ph = thumb->getHeight();
            float pw2 = thumb->getWidth();
            float ph2 = thumb->getHeight();
            std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
            m_360.push_back(key);
            UnitListBaseScene::UnitSpriteBuffer buf = {0, 0, 0};
            float t0 = (pw + 11.0f) * (float)(i % 5);
            float t1 = (ph + 8.0f) * (float)(i / 5);
            pw = px + t0;
            px = py + t1;
            setupUnitThumbnail(u, key, 2, sel, pw, px, &buf);
            void* mst = findEvoMst(u);
            bool mask = false;
            if (mst == nullptr && !isOmniEvo(u)) {
                setupMask(2, key, pw, px);
                mask = true;
            }
            bool deck = GameUtils::isDeckUnit(u->getUserUnitID());
            if (deck) {
                GameUtils::setPartyIcon(this, key, 2, pw, px, GameUtils::isCurrentDeckUnit(u->getUserUnitID()));
            }
            int sortState = UserSortInfo::shared()->getSelectState1();
            GameUtils::setParamIcon(this, key, 2, u, sortState, pw, px, pw2, ph2);
            GameUtils::setEquipSphereIcon(this, key, 2, u, pw, px, pw2, ph2, 11, mask, (GameSprite**)&buf.b, (GameSprite**)&buf.c);
            GameUtils::setAddExtraSkillIcon(this, key, 2, u, pw, px, pw, ph2, 11);
            GameUtils::setDbbFusedIcon(this, key, 2, u, pw, px, pw, ph2, 11);
            setupNewIcon(u, 2, key, pw, px, pw2 * zero, ph2 * zero);
            GameUtils::setFavUnitIcon(this, key, u, (cocos2d::CCSpriteBatchNode*)fav, (int)pw, (int)px);
            m_210->setIsVisible(key, true);
            m_378[i] = buf;
        }
    }
    setupRemoveFilterButton(2, 5000000, cnt);
    setupScrollBar(2, 4);
    updateUnitVisible(2);
}
