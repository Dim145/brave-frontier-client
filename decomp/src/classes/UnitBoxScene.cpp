// UnitBoxScene: functions in the order of the library
#include "UnitBoxScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "DbbBondBoostTransitionHelper.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "ItemSphereSelectScene.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "RaidInfo.hpp"
#include "RaidMissionMst.hpp"
#include "RaidMissionMstList.hpp"
#include "RaidRoomInfo.hpp"
#include "RaidUtils.hpp"
#include "ScrlLayer.hpp"
#include "StringLabel.hpp"
#include "UICacheList.hpp"
#include "UnitCacheList.hpp"
#include "UnitExSkillGiveListBoxScene.hpp"
#include "UnitExSkillHaveListBoxScene.hpp"
#include "UnitExtMst.hpp"
#include "UnitExtMstList.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitStatusInfo.hpp"
#include "UserFontSetting.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitBoxScene::UnitBoxScene(int n) : UnitListBaseScene("UnitBoxScene")
{
    m_3e8 = n;
    m_3ec = false;
    m_3f0 = 0x29;
    m_3f8 = nullptr;
    UserUnitInfoList::shared()->unitCacheClearOff();
}
UnitBoxScene::~UnitBoxScene()
{
}
void UnitBoxScene::initConnect() { m_170 &= 4294963199; }
void UnitBoxScene::downloadFiles() { m_170 &= 4294959103; }
void UnitBoxScene::loadFiles() { m_170 &= 4294950911; }
void UnitBoxScene::initialize()
{
    m_394 = true;
    if (UnitCacheList::shared()->isThumbnailSpriteEmpty())
        UnitCacheList::shared()->loadThumbnailSprite();
    if (m_3e8 == 0x142)
        setTickerMessage(std::string("ITEM_SPHERE_EQP_UNIT_SELECT"));
    else
        setTickerMessage(std::string("UNIT_BOX"));
    loadLayout("layout_unit_box.csv");
    UnitListBaseScene::sortUnitList();
    if (m_3ec && m_3f8) {
        std::vector<int> ids = RaidUtils::getVectorOfAllowedElementsByMissionID(m_3f8->getMissionID());
        if (ids.size() != 0) {
            for (unsigned int i = 0; i < m_358->count(); i++) {
                UserUnitInfo* u = m_358->getObjectAtIndex(i);
                bool found = false;
                for (int j = 0; j < ids.size(); j++) {
                    int want = *(ids.begin() + j);
                    if (u->getElement() == want) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    m_358->removeObject(u);
                    i--;
                }
            }
        }
    }
    setPageNumMax();
    setLineNum();
    setScrlH();
    setPageChangeButton(2, 0x32c9, 0x32c8);
    setUnitList(m_398, m_338 * m_33c);
    m_398 = m_338 * m_33c + m_398;
    setUnitList(m_39c, m_338 * 2);
    m_39c -= m_338;
}
void UnitBoxScene::setLayoutControl(LayoutControl* lc)
{
    std::string id = lc->getCustomID();
    float off = GameLayer::getOffsetY();
    if (off != 0.0f) {
        if (id.compare("header_mask_area") == 0 || id.compare("unit_thum") == 0) {
            lc->setY(lc->getY() + off * 0.5f);
        }
        if (id.compare("clip_area") == 0) {
            lc->setY(lc->getY() + off * 0.5f);
            lc->setHeight(lc->getHeight() + off * -1.5f);
        } else if (id.compare("scroll_area") == 0) {
            lc->setY(lc->getY() + off * 0.5f);
            lc->setHeight(lc->getHeight() + off * -1.5f);
        } else if (id.compare("scroll_bar") == 0) {
            lc->setY(lc->getY() + off * 0.5f);
            lc->setHeight(lc->getHeight() + off * -1.5f);
        }
    }
    m_208->addObject(lc);
    float x = lc->getX();
    float y = lc->getY();
    float hy = GameLayer::getOffsetY() * 0.5f;
    float w = lc->getWidth();
    float h = lc->getHeight();
    y += hy;
    if (m_3c4) {
        if (id.compare("plate_possession") == 0) {
            x += 4.0f;
            int n = UserUnitInfoList::shared()->getCount();
            GameUtils::drawPageLimitNumber(4, n, UserTeamInfo::shared()->getSumUnitCnt(), (int)x, (int)y, (int)w, (int)h);
        }
        if (id.compare("unit_num") == 0) {
            setPageNumInfo(5, false);
        }
    } else {
        if (id.compare("plate_possession") == 0) {
            GameSprite* spr = GameSprite::init(CommonUtils::getTextureForResource(std::string("plate_unit.png")));
            spr->setPosition(x, y);
            GameLayer::shared()->addChild(4, spr);
        }
        if (id.compare("unit_num") == 0) {
            int n = UserUnitInfoList::shared()->getCount();
            GameUtils::drawPageLimitNumber(4, n, UserTeamInfo::shared()->getSumUnitCnt(), (int)x, (int)y, (int)w, (int)h);
        }
    }
}
void UnitBoxScene::onSceneVisible()
{
    UnitListBaseScene::onSceneVisible(m_3e8 + 0x141);
    if (!(UserSortInfo::shared()->getFilterState2() & 0x100)) {
        GameScene* s = new UnitExSkillGiveListBoxScene();
        changeStepScene(s);
    } else if (!(UserSortInfo::shared()->getFilterState2() & 0x200)) {
        GameScene* s = new UnitExSkillHaveListBoxScene();
        changeStepScene(s);
    } else {
        m_230 |= 3;
        GameUtils::resetAnimeFlashing(getStopAnimeList(), getFlashAnimeList());
        GameLayer::shared()->setActive(2, true);
        if (m_3ec)
            setHeader(0);
        slideInHeader();
        slideInFooter();
        removeMask();
        favUnitIconRenewal();
        if (m_3ec) {
            setFooter();
            int y = (int)(float)(int)(423.0f - GameLayer::getOffsetY());
            GameLayer::shared()->getLayer(0x41)->setActive(false);
            setMask(0x41, 0.0f, (float)y, (float)BaseScene::getScreenWidth(), (float)BaseScene::getScreenHeight());
        }
        m_3a4 = -1;
        clearVisibleUIList();
        removeAllExSkillGive(2);
        if (m_3e8 == 0x142)
            setTickerMessage(std::string("ITEM_SPHERE_EQP_UNIT_SELECT"));
        else
            setTickerMessage(std::string("UNIT_BOX"));
        if (m_170 & 1) {
            onSceneVisibleResetUnit(2);
            onSceneVisibleResetParam(2, 4, 5, 0);
            onSceneVisibleResetScroll(2);
            onSceneVisibleLoadUnit(2);
            onSceneVisibleEnd();
        } else {
            GameLayer::shared()->clearWork();
        }
    }
}
bool UnitBoxScene::checkFilterElgifDetail()
{
    return (UserSortInfo::shared()->getFilterState2() >> 8) & 1;
}
bool UnitBoxScene::checkFilterExSkillDetail()
{
    return (UserSortInfo::shared()->getFilterState2() >> 9) & 1;
}
void UnitBoxScene::favUnitIconRenewal()
{
    if (m_358 == nullptr)
        return;
    for (unsigned int i = 0; i < m_358->count(); i++) {
        UserUnitInfo* u = m_358->getObjectAtIndex(i);
        if (u == nullptr)
            continue;
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        GameUtils::favUnitIconVisible(this, key, u);
    }
}
void UnitBoxScene::onSceneInvisible()
{
    UnitListBaseScene::onSceneInvisible();
    if (m_3ec)
        GameLayer::shared()->getLayer(0x41)->setActive(true);
}
void UnitBoxScene::initSubHeader()
{
    setSubHeader(getText(m_3e8 == 0x142 ? "UNIT_BOX_FOR_SPHERE_EQP" : "UNIT_BOX"));
    LayoutCache* c = m_208->getObject(std::string("sort_cap"));
    float x = c->getX();
    float y = c->getY();
    float off = GameLayer::getOffsetY();
    float w = c->getWidth();
    float h = c->getHeight();
    int fs = c->getFontSize();
    {
        std::string label = getText("SORT_CAP");
        y += off * 0.5f;
        float fsf = (float)fs;
        GraphicUtils::drawString(58, label.c_str(), x, y, w, h, cocos2d::ccc3(0xff, 0xff, 0xff), 4, (int)fsf, 1, false, true);
        std::string font = UserFontSetting::shared()->getActiveFont();
        StringLabel* sl = StringLabel::init(label.c_str(), 0.0f, 0.0f, 0.0f, 0.0f, cocos2d::ccc3(0, 0, 0), 1, font.c_str(), (int)fsf);
        x += sl->getContentSize().width;
        x += 5.0f;
    }
    LayoutCache* c2 = m_208->getObject(std::string("sort_type"));
    if (x == 0.0f) {
        x = c2->getX();
    }
    y = c2->getY();
    off = GameLayer::getOffsetY();
    w = c2->getWidth();
    h = c2->getHeight();
    int fs2 = c2->getFontSize();
    std::string text = getSortUnitLabelStr(UserState::shared()->getUnitSortID());
    y += off * 0.5f;
    float fs2f = (float)fs2;
    m_350 = GraphicUtils::drawString(58, text.c_str(), x, y, w, h, cocos2d::ccc3(0xeb, 0xcb, 0x74), 4, (int)fs2f, 1, false);
    changeSortLabel();
    setFilterBtn(4, 12000);
    setPageNumInfo(5, true);
}
void UnitBoxScene::setParamsRaid(int id)
{
    m_3ec = true;
    m_3f0 = id;
    RaidRoomInfo* room = RaidInfo::shared()->getRoom();
    if (room) {
        m_3f8 = RaidMissionMstList::shared()->getObjectID(room->getMissionID());
    }
}
bool UnitBoxScene::isAddSummonerToUnitList()
{
    if (!UserState::shared()->getEp3ModeFlg() && m_3e8 == 0x141)
        return true;
    return false;
}
extern bool FUNC_UNIT_VIRTUALLY;
void UnitBoxScene::updateEvent()
{
    if (DbbBondBoostTransitionHelper::shared()->getOriginScene() == 0x141) {
        GameLayer::shared()->setActive(2, false);
        setFooter();
        UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(
            DbbBondBoostTransitionHelper::shared()->getLastUserUnitId());
        int flag = isAddSummonerToUnitList() ? 0x10000 : 0;
        if (!FUNC_UNIT_VIRTUALLY || m_3ec) {
            UnitStatusInfo* info = new UnitStatusInfo(u, true, true);
            pushUnitDetailScene(info, 6, flag);
        } else {
            UnitStatusInfo* info = new UnitStatusInfo(u, true, true);
            pushUnitDetailScene(info, 6, flag | 4);
        }
    } else {
        UnitListBaseScene::updateEvent();
    }
}
bool UnitBoxScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchBegan(t, e);
    if (m_3c6)
        m_3c6 = false;
    if (BaseScene::isTouchObject(-2000, t)) {
        playCancelSe();
        if (m_3ec) {
            changeStepScene(m_3f0);
            slideOutHeader();
        } else {
            changeStepScene(0x136);
        }
    } else if (BaseScene::isTouchObject(4, 0x2ee0, t)) {
        pushSortScene(2, 6, m_3e8 + 0x141);
    } else {
        isTouchCheckPageChange(t, 2);
    }
    return true;
}
void UnitBoxScene::touchMoved(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) {  }
void UnitBoxScene::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchEnded(t, e);
    if (m_3c6)
        return;
    if (GameUtils::isTouchRect(t, m_208->getObject("scroll_area"))) {
        if (BaseScene::isTouchObject(2, 0x4c4b40, t)) {
            if (UserSortInfo::shared()->isFilterUse()) {
                pushRemoveFilter(this, m_3e8 + 0x141);
                return;
            }
        }
    }
    int idx = isTouchUnitThumbnail(t, 2);
    if (idx < 0)
        return;
    playOkSe();
    UserUnitInfo* u = m_358->getObjectAtIndex(idx);
    u->updatePlayerUnit();
    if (m_3e8 == 0x142) {
        ItemSphereSelectScene* s = new ItemSphereSelectScene();
        s->setParams(u, 0, 6, false);
        if (m_3ec)
            s->setParamsRaid(m_3f0);
        m_178 |= 4;
        pushScene(s, true);
    } else {
        GameLayer::shared()->setActive(2, false);
        int flag = isAddSummonerToUnitList() ? 0x10000 : 0;
        if (!FUNC_UNIT_VIRTUALLY || m_3ec) {
            UnitStatusInfo* info = new UnitStatusInfo(u, true, true);
            pushUnitDetailScene(info, 6, flag);
        } else {
            UnitStatusInfo* info = new UnitStatusInfo(u, true, true);
            pushUnitDetailScene(info, 6, flag | 4);
        }
    }
}
void UnitBoxScene::touchLong(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchLong(t, e);
    if (m_3c6)
        return;
    int idx = isTouchUnitThumbnail(t, 2);
    if (idx < 0)
        return;
    playOkSe();
    UserUnitInfo* u = nullptr;
    if ((unsigned int)idx < m_358->count())
        u = m_358->getObjectAtIndex(idx);
    GameLayer::shared()->setActive(2, false);
    u->updatePlayerUnit();
    int flag = isAddSummonerToUnitList() ? 0x10000 : 0;
    if (!FUNC_UNIT_VIRTUALLY || m_3ec) {
        UnitStatusInfo* info = new UnitStatusInfo(u, true, true);
        pushUnitDetailScene(info, 6, flag);
    } else {
        UnitStatusInfo* info = new UnitStatusInfo(u, true, true);
        pushUnitDetailScene(info, 6, flag | 4);
    }
}
void UnitBoxScene::setUnitList(int a, int b)
{
    int last = a + b;
    if (last < 0)
        return;
    int dispCount = getDispUnitCount();
    LayoutCache* lc = m_208->getObject(std::string("unit_thum"));
    cocos2d::CCSpriteBatchNode* fav = (cocos2d::CCSpriteBatchNode*)GameUtils::getFavUnitIconNode(this, 2, 50);
    if (m_378.size() < (size_t)dispCount)
        m_378.resize(dispCount);
    if (b >= 1) {
        for (int i = a; i < last; i++) {
            if (i < 0)
                continue;
            if (i >= dispCount)
                break;
            if ((unsigned int)i >= m_358->count())
                break;
            int unitNo = m_3ac * 1000 + i;
            int ai = unitNo - 1000;
            UserUnitInfo* u = nullptr;
            if ((unsigned int)ai < m_358->count())
                u = m_358->getObjectAtIndex(ai);
            float x = lc->getX(); x += (i % m_338) * (lc->getWidth() + 11.0f);
            float y = lc->getY(); y += (i / m_338) * (lc->getHeight() + 8.0f);
            float w2 = lc->getWidth();
            float h2 = lc->getHeight();
            std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
            m_360.push_back(key);
            UnitSpriteBuffer buf = {};
            float nx = x; float ny = y;
            setupUnitThumbnail(u, key, 2, unitNo, nx, ny, &buf);
            GameUtils::setEquipSphereIcon(this, key, 2, u, nx, ny, w2, h2, 1, (GameSprite**)&buf.b, (GameSprite**)&buf.c);
            GameUtils::setAddExtraSkillIcon(this, key, 2, u, nx, ny, nx, h2, 1);
            GameUtils::setDbbFusedIcon(this, key, 2, u, nx, ny, nx, h2, 1);
            if (GameUtils::isDeckUnit(u->getUserUnitID())) {
                GameUtils::setPartyIcon(this, key, 2, nx, ny, GameUtils::isCurrentDeckUnit(u->getUserUnitID()));
            }
            int sel = UserSortInfo::shared()->getSelectState1();
            bool give = false;
            if (UnitExtMstList::shared()->getObject(u->getUnitID()) != nullptr) {
                UnitExtMst* ext = UnitExtMstList::shared()->getObject(u->getUnitID());
                give = ext->isExtraSkillFlgGiveUnit();
            }
            if (give && sel != 2) {
                if (getUnitVisibleFlg(2, i))
                    createExSkillGive(2, u, i);
            } else {
                GameUtils::setParamIcon(this, key, 2, u, sel, nx, ny, w2, h2);
            }
            setupNewIcon(u, 2, key, nx, ny, w2, h2);
            GameUtils::setFavUnitIcon(this, key, u, fav, (int)nx, (int)ny);
            m_210->setIsVisible(key, true);
            m_378[i] = buf;
        }
    }
    setupRemoveFilterButton(2, 5000000, dispCount);
    setupScrollBar(2, 4);
}
void UnitBoxScene::updateUnitVisible(int unitId, bool force)
{
    int dump = getUnitDumpIndex(unitId);
    if (!force && dump == m_3a4) {
        return;
    }
    int n = getDispUnitCount();
    for (int i = 0; i < n; i++) {
        if (i >= m_378.size()) {
            break;
        }
        bool vis = getUnitVisibleFlg(unitId, dump, i);
        UnitSpriteBuffer it = m_378[i];
        if (it.a) {
            it.a->setVisible(vis);
        }
        if (it.b) {
            it.b->setVisible(vis);
        }
        if (it.c) {
            it.c->setVisible(vis);
        }
        unsigned int cnt = m_358->count();
        int idx = m_3ac * 1000 + i - 1000;
        if ((unsigned int)idx >= cnt) {
            idx = cnt - 1;
        }
        if (idx < 0) {
            idx = 0;
        }
        if ((unsigned int)idx >= cnt) {
            continue;
        }
        UserUnitInfo* u = m_358->getObjectAtIndex(idx);
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        bool extra = false;
        {
            std::string s1 = u->getAddExtraPassiveSkillID();
            extra = !s1.empty() && u->getAddExtraPassiveSkillID() != "0";
        }
        if (extra) {
            if (UserSortInfo::shared()->getSelectState1() != 2 && vis) {
                createExSkillGive(2, u, i);
            } else {
                removeExSkillGive(2, u);
            }
        }
    }
    m_3a4 = dump;
}
