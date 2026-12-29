// UnitMixBaseSelectScene: functions in the order of the library
#include "UnitMixBaseSelectScene.hpp"
#include "BasePartyInfoList.hpp"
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
#include "ScriptEngine.hpp"
#include "ScrlLayer.hpp"
#include "StringLabel.hpp"
#include "TutorialInfoPopup.hpp"
#include "UICacheList.hpp"
#include "UnitCacheList.hpp"
#include "UnitExSkillHaveListMixBaseScene.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitSkillLevelMstList.hpp"
#include "UnitSkillMstList.hpp"
#include "UnitStatusInfo.hpp"
#include "UserFontSetting.hpp"
#include "UserInfo.hpp"
#include "UserPartyInfoList.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitMixBaseSelectScene::UnitMixBaseSelectScene()
    : UnitListBaseScene("UnitMixBaseSelectScene")
{
    m_3e8 = false;
    m_3e9 = false;
}
UnitMixBaseSelectScene::~UnitMixBaseSelectScene()
{
}
void UnitMixBaseSelectScene::initConnect() { m_170 &= 4294963199; }
void UnitMixBaseSelectScene::downloadFiles() { m_170 &= 4294959103; }
void UnitMixBaseSelectScene::loadFiles() { m_170 &= 4294950911; }
void UnitMixBaseSelectScene::initialize()
{
    if (UnitCacheList::shared()->isThumbnailSpriteEmpty()) {
        UnitCacheList::shared()->loadThumbnailSprite();
    }
    m_394 = true;
    setTickerMessage("UNIT_MIX_BASE_SELECT");
    loadLayout("layout_unit_mix_base_select.csv");
    float py = UserState::shared()->getScrollPositionSave(3).y;
    int page = UserState::shared()->getUnitMixBasePageNum();
    int a = (int)((py - 45.0f) / 58.0f) * m_338;
    if (a < 0) a = 0;
    m_398 = a;
    m_3ac = page;
    m_39c = m_398 - m_338 * 2;
    if (m_39c < 0) m_39c = 0;
    sortUnitList();
    setPageNumMax();
    setLineNum();
    setScrlH();
    setPageChangeButton(2, 0x32c9, 0x32c8);
    setUnitList(m_398, m_338 * m_33c);
    m_398 = m_338 * m_33c + m_398;
    setUnitList(m_39c, m_338 * 2);
    int step = m_338;
    m_39c = m_39c - step;
    ScrlLayer* layer = GameLayer::shared()->getLayer(2);
    layer->setScrollPosition(UserState::shared()->getScrollPositionSave(3));
    UserState::shared()->setScrollPositionSave(4, cocos2d::CCPoint(0.0f, 0.0f));
    UserState::shared()->setUnitMixElemPageNum(1);
}
void UnitMixBaseSelectScene::setLayoutControl(LayoutControl* ctrl)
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
void UnitMixBaseSelectScene::onSceneVisible()
{
    UnitListBaseScene::onSceneVisible(0x82);
    if ((UserSortInfo::shared()->getFilterState2() >> 9) & 1) {
        m_230 |= 3;
        ScriptEngine::shared()->setGameScene(this);
        GameLayer::shared()->setActive(2, true);
        setLongTouchEnable(true);
        setFooter();
        slideInHeader();
        slideInFooter();
        GameUtils::resetAnimeFlashing(getStopAnimeList(), getFlashAnimeList());
        m_3a4 = -1;
        if (UserInfo::shared()->isTutoPlaying()) {
            m_3e8 = true;
        }
        clearVisibleUIList();
        setTickerMessage("UNIT_MIX_BASE_SELECT");
        if (m_170 & 1) {
            onSceneVisibleResetUnit(2);
            onSceneVisibleResetParam(2, 4, 5, 0);
            onSceneVisibleResetScroll(2);
            onSceneVisibleLoadUnit(2);
            onSceneVisibleEnd();
        } else {
            GameLayer::shared()->clearWork();
        }
    } else {
        UnitExSkillHaveListMixBaseScene* s = new UnitExSkillHaveListMixBaseScene();
        m_3e9 = true;
        changeStepScene(s);
    }
}
bool UnitMixBaseSelectScene::checkFilterExSkillDetail()
{
    return (UserSortInfo::shared()->getFilterState2() >> 9) & 1;
}
static inline void saveLayerScroll(UnitMixBaseSelectScene* self)
{
    cocos2d::CCPoint pos = GameLayer::shared()->getLayer(2)->getScrollPosition();
    UserState::shared()->setScrollPositionSave(3, pos);
    UserState::shared()->setUnitMixBasePageNum(self->m_3ac);
}
void UnitMixBaseSelectScene::onSceneInvisible()
{
    UnitListBaseScene::onSceneInvisible();
    if (m_3e9) {
        UserState::shared()->setScrollPositionSave(3, cocos2d::CCPoint(0.0f, 0.0f));
        UserState::shared()->setUnitMixBasePageNum(1);
    } else {
        saveLayerScroll(this);
    }
}
void UnitMixBaseSelectScene::initSubHeader()
{
    setSubHeader(getText("BASE_SELECT"));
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
void UnitMixBaseSelectScene::updateEvent()
{
    if (m_3e8) {
        ScriptEngine::shared()->process();
    }
    UnitListBaseScene::updateEvent();
}
bool UnitMixBaseSelectScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchBegan(touch, event);
    if (m_3c6) {
        m_3c6 = false;
    }
    if (m_3e8) {
        ScriptEngine::shared()->touchBegan(touch, event);
    } else {
        if (isTouchObject(-2000, touch)) {
            playCancelSe();
            UserState::shared()->removeAllUserUnitList();
            changeSceneWithSceneID(0x136);
        } else if (isTouchObject(-1999, touch)) {
            playOkSe();
            TutorialInfoPopup* popup = new TutorialInfoPopup(1);
            pushScene(popup, false);
        } else {
            if (isTouchObject(4, 0x2ee0, touch)) {
                pushSortScene(2, 5, 0x82);
            }
            isTouchCheckPageChange(touch, 2);
        }
    }
    return true;
}
void UnitMixBaseSelectScene::touchLong(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchLong(touch, event);
    if (!m_3e8 && !m_3c6) {
        int idx = isTouchUnitThumbnail(touch, 2);
        if (idx < 0) {
            return;
        }
        GameLayer::shared()->setActive(2, false);
        GameLayer::shared()->setTransParentNodeList(2);
        playOkSe();
        UserUnitInfo* u = nullptr;
        if ((unsigned int)idx < m_358->count()) {
            u = m_358->getObjectAtIndex(idx);
        }
        UnitStatusInfo* info = new UnitStatusInfo(u, true, false, false);
        pushUnitDetailScene(info, 5, 0x11);
    }
}
void UnitMixBaseSelectScene::touchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchEnded(touch, event);
    if (m_3e8) {
        ScriptEngine::shared()->touchEnded(touch, event);
    } else if (!m_3c6) {
        int idx = isTouchUnitThumbnail(touch, 2);
        if (idx >= 0) {
            UserUnitInfo* unit = nullptr;
            if ((unsigned int)idx < m_358->count())
                unit = m_358->getObjectAtIndex(idx);
            if (selectCheck(unit)) {
                playOkSe();
                UserState::shared()->setSelectUserUnitID(unit->getUserUnitID());
                UserState::shared()->removeUserUnitList(unit->getUserUnitID());
                UserState::shared()->setUnitTypeID(unit->getUnitTypeID());
                changeSceneWithSceneID(0x83);
                return;
            }
        }
        bool hit = GameUtils::isTouchRect(touch, m_208->getObject("scroll_area"));
        if (hit) {
            if (isTouchObject(2, 5000000, touch)) {
                if (UserSortInfo::shared()->isFilterUse())
                    pushRemoveFilter(this, 0x82);
            }
        }
    }
}
extern bool FUNC_ADD_EXTRA_SKILL;
bool UnitMixBaseSelectScene::selectCheck(UserUnitInfo* info)
{
    UnitMst* mst = UnitMstList::shared()->getObject(info->getUnitID());
    int kind = mst->getKind();
    bool ok = kind == 0;
    if (FUNC_ADD_EXTRA_SKILL)
        return ok;
    UnitSkillMst* skill = UnitSkillMstList::shared()->getObject(info->getSkillID());
    int skillMaxLv = UnitSkillLevelMstList::shared()->getMaxLevel(info->getSkillID());
    bool hasExtra = info->getExtraSkillID() != "" && info->getExtraSkillID() != "0";
    if (hasExtra) {
        int extraMaxLv = UnitSkillLevelMstList::shared()->getMaxLevel(info->getExtraSkillID());
        if (info->getUnitLv() != mst->getMaxLv())
            return ok;
        if (info->getExtraSkillLv() != extraMaxLv)
            return ok;
        if (info->getEquipItemFrameID2() != "-1") {
                ok = kind == 0;
                if (mixStatusUpCheck(info))
                    ok = false;
            }
        return ok;
    } else {
        if (info->getUnitLv() != mst->getMaxLv())
            return ok;
        int sl = info->getSkillLv();
        if (skill != nullptr && sl != skillMaxLv)
            return ok;
        if (info->getEquipItemFrameID2() != "-1") {
                ok = kind == 0;
                if (mixStatusUpCheck(info))
                    ok = false;
            }
        return ok;
    }
}
void UnitMixBaseSelectScene::setUnitList(int a1, int a2)
{
    int end = a1 + a2;
    if (end < 0)
        return;
    int disp = getDispUnitCount();
    LayoutCache* lc = m_208->getObject("unit_thum");
    void* fav = GameUtils::getFavUnitIconNode(this, 2, 50);
    if (m_378.size() < (size_t)disp)
        m_378.resize(disp);
    for (int i = a1; i < end; i++) {
        if (i < 0)
            continue;
        if (i >= disp)
            break;
        int id = m_3ac * 1000 + i;
        unsigned int k = (unsigned int)(id - 1000);
        if (k >= m_358->count())
            break;
        UserUnitInfo* u = m_358->getObjectAtIndex(k);
        float x = lc->getX();
        int col = m_338;
        float w = lc->getWidth();
        float y = lc->getY();
        int row = m_338;
        float h = lc->getHeight();
        float w2 = lc->getWidth();
        float h2 = lc->getHeight();
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        m_360.push_back(key);
        UnitListBaseScene::UnitSpriteBuffer buf = {0, 0, 0};
        bool sel = selectCheck(u);
        x += (w + 11.0f) * (float)(i % col);
        y += (h + 8.0f) * (float)(i / row);
        setupUnitThumbnail(u, key, 2, id, x, y, &buf);
        bool deck = GameUtils::isDeckUnit(u->getUserUnitID());
        if (deck)
            GameUtils::setPartyIcon(this, key, 2, x, y, GameUtils::isCurrentDeckUnit(u->getUserUnitID()));
        int state = UserSortInfo::shared()->getSelectState1();
        GameUtils::setParamIcon(this, key, 2, u, state, x, y, w2, h2);
        if (!sel)
            setupMask(2, key, x, y);
        GameUtils::setEquipSphereIcon(this, key, 2, u, x, y, w2, h2, 10, false, (GameSprite**)&buf.b, (GameSprite**)&buf.c);
        GameUtils::setAddExtraSkillIcon(this, key, 2, u, x, y, x, h2, 10);
        setupNewIcon(u, 2, key, x, y, w2, h2);
        GameUtils::setFavUnitIcon(this, key, u, (cocos2d::CCSpriteBatchNode*)fav, (int)x, (int)y);
        UICacheList* cache = m_210;
        cache->setIsVisible(key, true);
        m_378[i] = buf;
        GameUtils::setDbbFusedIcon(this, key, 2, u, x, y, x, h2, 10);
    }
    setupRemoveFilterButton(2, 0x4c4b40, disp);
    setupScrollBar(2, 4);
    updateUnitVisible(2);
}
void UnitMixBaseSelectScene::sortUnitList()
{
    m_358->removeAllObjects();
    if (m_3e8) {
        UserUnitInfo* leader = static_cast<UserUnitInfo*>(UserPartyInfoList::shared()->getLeaderUserUnitInfo());
        m_358->addObject(leader);
        std::vector<std::string> keys = UserUnitInfoList::shared()->getAllKeys();
        for (size_t i = 0; keys.size() > i; i++) {
            UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(keys[i]);
            if (u == leader) continue; m_358->addObject(u);
        }
    } else {
        cocos2d::CCMutableArray<UserUnitInfo*>* a1 = GameUtils::sortUnitList(UserUnitInfoList::shared()->getParty(), 1);
        m_358->addObjectsFromArray(a1);
        cocos2d::CCMutableArray<UserUnitInfo*>* a2 = GameUtils::sortUnitList(UserUnitInfoList::shared()->getNotParty(), 2);
        m_358->addObjectsFromArray(a2);
        m_378.clear();
    }
}
extern bool FUNC_LIMIT_OVER;
bool UnitMixBaseSelectScene::mixStatusUpCheck(UserUnitInfo* info)
{
    int eHp = info->getExtHp();
    int eAtk = info->getExtAtk();
    int eDef = info->getExtDef();
    int eHeal = info->getExtHeal();
    UnitMst* mst = UnitMstList::shared()->getObject(info->getUnitID());
    if (mst == nullptr)
        return true;
    std::vector<std::string> p = CommonUtils::parseList(mst->getParamMax(), ":");
    int mHp = CommonUtils::StrToInt(p[0]);
    int mAtk = CommonUtils::StrToInt(p[1]);
    int mDef = CommonUtils::StrToInt(p[2]);
    int mHeal = CommonUtils::StrToInt(p[3]);
    bool ok = false;
    if (eHp >= mHp && eAtk >= mAtk && eDef >= mDef && eHeal >= mHeal) {
        if (FUNC_LIMIT_OVER)
            ok = !mixStatusLimitOverCheck(info);
        else
            ok = true;
    }
    return ok;
}
bool UnitMixBaseSelectScene::mixStatusLimitOverCheck(UserUnitInfo* info)
{
    int lHp = info->getLimitOverHp();
    int lAtk = info->getLimitOverAtk();
    int lDef = info->getLimitOverDef();
    int lHeal = info->getLimitOverHeal();
    if (lHp == 0 && lAtk == 0 && lDef == 0 && lHeal == 0)
        return true;
    int eHp = info->getExtHp();
    int eAtk = info->getExtAtk();
    int eDef = info->getExtDef();
    int eHeal = info->getExtHeal();
    UnitMst* mst = UnitMstList::shared()->getObject(info->getUnitID());
    if (mst == nullptr)
        return true;
    std::vector<std::string> p = CommonUtils::parseList(mst->getParamMax(), ":");
    int mHp = CommonUtils::StrToInt(p[0]);
    int mAtk = CommonUtils::StrToInt(p[1]);
    int mDef = CommonUtils::StrToInt(p[2]);
    int mHeal = CommonUtils::StrToInt(p[3]);
    return (eHp < mHp + lHp) | (eAtk < mAtk + lAtk) | (eDef < mDef + lDef) | (eHeal < mHeal + lHeal);
}
bool UnitMixBaseSelectScene::mixRareCheck(UserUnitInfo* info)
{
    UnitMst* mst = UnitMstList::shared()->getObject(info->getUnitID());
    return mst->getRare() > 5;
}
void UnitMixBaseSelectScene::messageEvent(std::string const& a0) {  }
void UnitMixBaseSelectScene::scriptEvent(const std::string& key, const std::string& value) {
    if (key == "change_unit_mix_main_scene") {
        UserUnitInfo* u = nullptr;
        if (m_358->count() > 0) {
            u = m_358->getObjectAtIndex(0);
        }
        UserState::shared()->setSelectUserUnitID(u->getUserUnitID());
        changeSceneWithSceneID(0x83);
    }
}
bool UnitMixBaseSelectScene::isFinishedScriptEvent(const std::string& key, const std::string& value) {
    bool done = false;
    if (key == "change_unit_mix_base_scene") {
        done = !isSlideOutLayer();
    } else if (key == "change_unit_mix_main_scene") {
        isSlideOutLayer();
    }
    return done;
}
void UnitMixBaseSelectScene::onBackPressedTutorial() {
    if (m_3e8) {
        ScriptEngine::shared()->onBackButtonPressedTutorial();
    }
}
