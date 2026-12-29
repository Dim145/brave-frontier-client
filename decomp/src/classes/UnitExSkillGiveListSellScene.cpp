// UnitExSkillGiveListSellScene: functions in the order of the library
#include "UnitExSkillGiveListSellScene.hpp"
#include "BaseScene.hpp"
#include "ColosseumGivingSelectScene.hpp"
#include "CommonUtils.hpp"
#include "ConnectRequestList.hpp"
#include "DefineMst.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "ParamList.hpp"
#include "PartyEditTopScene2.hpp"
#include "ScrlLayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "UnitDetailUserUnitScene.hpp"
#include "UnitExSkillGiveListBaseScene.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitSellRequest.hpp"
#include "UnitStatusInfo.hpp"
#include "UserPartyDeck.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitExSkillGiveListSellScene::UnitExSkillGiveListSellScene()
{
    m_404 = 0x13c;
    m_418 = new cocos2d::CCMutableArray<UserUnitInfo*>();
    m_408 = 0;
    memset(&m_410, 0, 2);
    memset(&m_428, 0, 16);
    m_438 = 0;
    m_3e8 = 2;
    m_3ec = 4;
    m_3f0 = 5;
}
UnitExSkillGiveListSellScene::~UnitExSkillGiveListSellScene()
{
    m_418->release();
}
void UnitExSkillGiveListSellScene::initConnect() { m_170 &= 4294963199; }
void UnitExSkillGiveListSellScene::downloadFiles() { m_170 &= 4294959103; }
void UnitExSkillGiveListSellScene::loadFiles() { m_170 &= 4294950911; }
void UnitExSkillGiveListSellScene::initialize()
{
    UserState::shared()->removeAllUserUnitList();
    UnitExSkillGiveListBaseScene::initialize(getMaxSellUnit(), "UNIT_SELL");
}
static inline const char* addY(const char* c, float& y, float oy) { y += oy * 0.5f; return c; }
void UnitExSkillGiveListSellScene::setLayoutControl(LayoutControl* lc)
{
    m_208->addObject(lc);
    float x = lc->getX();
    float y = lc->getY();
    float oy = GameLayer::getOffsetY() * 1.0f;
    float w = lc->getWidth();
    float h = lc->getHeight();
    std::string id = addY(lc->getCustomID(), y, oy);
    if (id.compare("sort_btn") == 0) {
        if (UserSortInfo::shared()->isFilterUse()) {
            SpriteButton::initForChangeSprite(4, x, y, 12000,
                BaseScene::getTextureForResource("sub_square2_r_btn1.png"),
                BaseScene::getTextureForResource("sub_square2_r_btn_filter_label1.png"),
                BaseScene::getTextureForResource("sub_square2_r_btn2.png"),
                BaseScene::getTextureForResource("sub_square2_r_btn_filter_label2.png"));
        } else {
            SpriteButton::initForChangeSprite(4, x, y, 12000,
                BaseScene::getTextureForResource("sub_square2_btn1.png"),
                BaseScene::getTextureForResource("sub_square2_btn_sort_label1.png"),
                BaseScene::getTextureForResource("sub_square2_btn2.png"),
                BaseScene::getTextureForResource("sub_square2_btn_sort_label2.png"));
        }
    }
    bool flag = m_3c4;
    bool plate = (id.compare("plate_possession") == 0);
    if (flag) {
        if (plate) {
            GameUtils::drawPageLimitNumber(4, UserUnitInfoList::shared()->getCount(), UserTeamInfo::shared()->getSumUnitCnt(), (int)(x + 4.0f), (int)y, (int)w, (int)h);
        }
        if (id.compare("unit_num") == 0) {
            setPageNumInfo(5, false);
        }
    } else {
        if (plate) {
            GameSprite* s = GameSprite::init(CommonUtils::getTextureForResource("plate_unit.png"));
            s->setPosition(x, y);
            GameLayer::shared()->addChild(4, s);
        }
        if (id.compare("unit_num") == 0) {
            GameUtils::drawPageLimitNumber(4, UserUnitInfoList::shared()->getCount(), UserTeamInfo::shared()->getSumUnitCnt(), (int)x, (int)y, (int)w, (int)h);
        }
    }
    float y2 = lc->getY();
    float off2 = GameLayer::getOffsetY();
    if (id.compare("ope_info_frame") == 0) {
        float py = y2 - off2;
        GameSprite* s = GameSprite::init(CommonUtils::getTextureForResource("unit_common_plate.png"));
        s->setPosition(x, py);
        GameLayer::shared()->addChild(4, s);
        {
            std::string sell = getText("SELL_ZEL");
            GraphicUtils::drawString(4, sell.c_str(), x + 235.0f, py + 13.5f, GameScene::getSystemColor("INFO_LABEL"), 5, 10);
        }
        SpriteButton::initForChangeSprite(4, x + 109.0f, py + 2.5f, 0x4c4b49,
                BaseScene::getTextureForResource("sub_m_btn1.png"),
                BaseScene::getTextureForResource("sell_btn_label1.png"),
                BaseScene::getTextureForResource("sub_m_btn2.png"),
                BaseScene::getTextureForResource("sell_btn_label2.png"));
        SpriteButton::initForChangeSprite(4, x + 6.5f, py + 6.5f, 0x4c4b4a,
                BaseScene::getTextureForResource("sub_s_r_btn1.png"),
                BaseScene::getTextureForResource("selection_clear_btn_label1.png"),
                BaseScene::getTextureForResource("sub_s_r_btn2.png"),
                BaseScene::getTextureForResource("selection_clear_btn_label2.png"));
    }
}
void UnitExSkillGiveListSellScene::onSceneVisible()
{
    if (checkFilterElgifDetail()) {
        changeStepScene(m_404);
        m_400 = true;
    } else {
        UnitExSkillGiveListBaseScene::onSceneVisible();
        removeMask();
        GameLayer::shared()->getLayer(0x41)->setActive(true);
        setTickerMessage("UNIT_SELL");
        if (!(m_170 & 1)) {
            GameLayer::shared()->clearWork();
            return;
        }
        onSceneVisibleResetUnit();
        onSceneVisibleResetParam();
        onSceneVisibleResetScroll();
        onSceneVisibleLoadUnit();
        onSceneVisibleEnd();
        updateClearBtn();
        setSellInfo();
    }
}
void UnitExSkillGiveListSellScene::updateClearBtn()
{
    if (m_428 && m_430) {
        if (m_418->count()) {
            m_428->setIsVisible(true);
            m_428->setTouchEnable(true);
            m_430->setIsVisible(false);
            m_430->setTouchEnable(false);
        } else {
            m_428->setIsVisible(false);
            m_428->setTouchEnable(false);
            m_430->setIsVisible(true);
            m_430->setTouchEnable(true);
        }
    }
}
void UnitExSkillGiveListSellScene::setSellInfo()
{
    GameLayer::shared()->clear(5);
    LayoutCache* frame = m_208->getObject("ope_info_frame");
    float x = frame->getX();
    float y = frame->getY();
    {
        std::string gold = CommonUtils::IntToString(GameUtils::getSellGold(m_418));
        StringLabelList* sl = getCacheStringLabelList("sell_info", "mix_zell");
        if (!sl) {
            y += 13.0f;
            x += 311.0f;
            sl = GraphicUtils::drawString(5, gold.c_str(), x, y, cocos2d::ccc3(255, 255, 255), 6, 9);
            setCacheStringLabelList("sell_info", "mix_zell", sl);
        }
        sl->changeString(gold.c_str(), false);
        sl->draw();
    }
    x = frame->getX();
    y = frame->getY();
    cocos2d::_ccColor3B white = getSystemColor("WHITE_LABEL");
    {
        std::string text = "";
        text += "<color=" + GameScene::getSystemColorStr("INFO_LABEL") + ">";
        text += getText("UNIT_SELL_UNIT_NUM");
        text += "</color>";
        text += " ";
        text += CommonUtils::IntToString(m_418->count());
        StringLabelList* sl2 = getCacheStringLabelList("sell_info", "select_num");
        if (!sl2) {
            y += 31.0f;
            x += 266.0f;
            sl2 = GraphicUtils::drawString(5, text.c_str(), x, y, white, 5, 9);
            setCacheStringLabelList("sell_info", "select_num", sl2);
        }
        sl2->changeString(text.c_str(), false);
        sl2->draw();
    }
    if (!m_3c4) {
        LayoutCache* unitNum = m_208->getObject("unit_num");
        float ux = unitNum->getX();
        float uy = unitNum->getY();
        float uw = unitNum->getWidth();
        float uh = unitNum->getHeight();
        int cnt = UserUnitInfoList::shared()->getCount();
        int team = UserTeamInfo::shared()->getSumUnitCnt();
        GameUtils::drawPageLimitNumber(5, cnt, team, (int)ux, (int)uy, (int)uw, (int)uh);
    } else {
        LayoutCache* plate = m_208->getObject("plate_possession");
        float px = plate->getX();
        float py = plate->getY();
        float pw = plate->getWidth();
        float ph = plate->getHeight();
        int cnt = UserUnitInfoList::shared()->getCount();
        int team = UserTeamInfo::shared()->getSumUnitCnt();
        GameUtils::drawPageLimitNumber(5, cnt, team, (int)(px + 4.0f), (int)py, (int)pw, (int)ph);
        setPageNumInfo(5, false);
    }
}
void UnitExSkillGiveListSellScene::onSceneInvisible()
{
    UnitExSkillGiveListBaseScene::onSceneInvisible();
    GameLayer::shared()->clearWork();
    createConnectRequestList();
}
void UnitExSkillGiveListSellScene::createConnectRequestList()
{
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    int n = list->count();
    UnitSellRequest* req = nullptr;
    for (int i = 0; i < n; i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (i % 99 == 0) {
            req = new UnitSellRequest();
            ConnectRequestList::shared()->addObject(req, false);
        }
        req->addResult(u);
    }
}
void UnitExSkillGiveListSellScene::initSubHeader()
{
    UnitExSkillGiveListBaseScene::initSubHeader();
    setInfoFrame();
}
void UnitExSkillGiveListSellScene::setInfoFrame() {
    LayoutCache* layout = m_208->getObject("ope_info_frame");
    int x = layout->getX();
    int y = layout->getY() - GameLayer::getOffsetY();
    GameSprite* plate = GameSprite::init(CommonUtils::getTextureForResource("unit_common_plate.png"));
    plate->setPosition(x, y);
    GameLayer::shared()->addChild(4, plate);

    GraphicUtils::drawString(4, std::string(getText("SELL_ZEL")).c_str(), x + 235.0f, y + 13.5f, getSystemColor("INFO_LABEL"), 5, 10);

    {
        float fx = layout->getX();
        float fy = layout->getY();
        float off = GameLayer::getOffsetY();
        std::string price = CommonUtils::IntToString(GameUtils::getSellGold(m_418));
        StringLabelList* label = getCacheStringLabelList("sell_info", "mix_zell");
        if (label == nullptr) {
            float py = fy + 13.0f - off; float px = fx + 311.0f; label = GraphicUtils::drawString(5, price.c_str(), px, py, cocos2d::ccc3(255, 255, 255), 6, 9);
            setCacheStringLabelList("sell_info", "mix_zell", label);
        }
        label->changeString(price.c_str(), false);
        label->draw();
    }
    {
        float fx = layout->getX();
        float fy = layout->getY();
        float off = GameLayer::getOffsetY();
        cocos2d::ccColor3B white = getSystemColor("WHITE_LABEL");
        std::string num = "";
        num += "<color=" + getSystemColorStr("INFO_LABEL") + ">";
        num += getText("UNIT_SELL_UNIT_NUM");
        num += "</color>";
        num += " ";
        num += CommonUtils::IntToString(m_418->count());
        StringLabelList* label = getCacheStringLabelList("sell_info", "select_num");
        if (label == nullptr) {
            float py = fy + 31.0f - off; float px = fx + 266.0f; label = GraphicUtils::drawString(5, num.c_str(), px, py, white, 5, 9);
            setCacheStringLabelList("sell_info", "select_num", label);
        }
        label->changeString(num.c_str(), false);
        label->draw();
    }

    SpriteButton::initForChangeSprite(4, x + 109.0f, y + 2.5f, 0x4c4b49,
        BaseScene::getTextureForResource("sub_m_btn1.png"),
        BaseScene::getTextureForResource("sell_btn_label1.png"),
        BaseScene::getTextureForResource("sub_m_btn2.png"),
        BaseScene::getTextureForResource("sell_btn_label2.png"));
    m_428 = SpriteButton::initForChangeSprite(4, x + 6.5f, y + 6.5f, 0x4c4b4a,
        BaseScene::getTextureForResource("sub_s_r_btn1.png"),
        BaseScene::getTextureForResource("selection_clear_btn_label1.png"),
        BaseScene::getTextureForResource("sub_s_r_btn2.png"),
        BaseScene::getTextureForResource("selection_clear_btn_label2.png"));
    m_428->setVisible(false);
    m_428->setTouchEnable(false);
    setCacheSpriteButton("clear_key", "clear_name", m_428);
    m_430 = SpriteButton::initForChangeSprite(4, x + 6.5f, y + 6.5f, 0x4c4b4b,
        BaseScene::getTextureForResource("sub_s_r_btn1.png"),
        BaseScene::getTextureForResource("sub_s_r_btn_select_label1.png"),
        BaseScene::getTextureForResource("sub_s_r_btn2.png"),
        BaseScene::getTextureForResource("sub_s_r_btn_select_label2.png"));
    setCacheSpriteButton("all_select_key", "all_select_name", m_428);
}
void UnitExSkillGiveListSellScene::updateEvent()
{
    UnitExSkillGiveListBaseScene::updateEvent();
    if (m_408 == 1) {
        int gold = 0;
        if (m_418) {
            gold = GameUtils::getSellGold(m_418);
        }
        unsigned int total = UserTeamInfo::shared()->getZel() + gold;
        if ((unsigned int)DefineMst::shared()->getMaxZel() < total) {
            changeConfirmScene(3, getText("UNIT_SELL_ZEL_OVER"));
        } else {
            m_408 = 2;
        }
    }
    if (m_408 == 2) {
        if (sellUnitRareCheck()) {
            ParamList::shared()->setValue("rare", 3);
            changeConfirmScene(2, getText("UNIT_SELL_CONFIRM_RARE"));
        } else {
            m_408 = 3;
        }
    }
    if (m_408 == 3) {
        changeConfirmScene(1, getText("UNIT_SELL_CONFIRM"));
    }
    if (m_410) {
        ParamList::shared()->setValue("price", CommonUtils::IntToString(m_40c));
        changeNoticeScene(0x4c4b4d, getText("UNIT_SELL_RESULT"), false, -1);
        m_410 = false;
    }
    if (m_438 >= 1) {
        if (--m_438 == 0) {
            updateClearBtn();
        }
    }
}
bool UnitExSkillGiveListSellScene::sellUnitRareCheck()
{
    for (unsigned int i = 0; i < m_418->count(); i++) {
        UserUnitInfo* u = m_418->getObjectAtIndex(i);
        UnitMst* m = UnitMstList::shared()->getObject(u->getUnitID());
        if (m->getRare() >= 3 && m->getKind() != 3) {
            return true;
        }
    }
    return false;
}
void UnitExSkillGiveListSellScene::setSellUnitConfirm()
{
    ParamList::shared()->setValue("rare", 3);
    changeConfirmScene(2, getText("UNIT_SELL_CONFIRM_RARE"));
}
bool UnitExSkillGiveListSellScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchBegan(touch, event);
    if (m_3c6) {
        m_3c6 = false;
    }
    if (isTouchObject(-2000, touch)) {
        playCancelSe();
        changeStepScene(0x136);
    }
    if (isTouchObject(m_3ec, 12000, touch)) {
        setMask(0x41, 0.0f, 423.0f, (float)getScreenWidth(), (float)getScreenHeight());
        GameLayer::shared()->getLayer(0x41)->setActive(false);
        pushSortScene(m_3e8, m_3f0, m_404);
    }
    if (m_438 <= 0) {
        if (isTouchObject(4, 0x4c4b4a, touch)) {
            playCancelSe();
            cocos2d::CCMutableArray<UserUnitInfo*>* sell = m_418;
            for (auto it = sell->begin(); it != sell->end(); ++it) {
                (*it)->release();
            }
            sell->removeAllObjects(false);
            setSellInfo();
            clearCountBadge(getMaxSellUnit());
            updateZellDisplay();
            allUnitMskClear();
            setCountBadge();
            m_438 = 0xf;
            return true;
        }
        if (isTouchObject(4, 0x4c4b4b, touch)) {
            playOkSe();
            setSellListMax();
            updateZellDisplay();
            m_438 = 0xf;
            return true;
        }
    }
    if (isTouchObject(4, 0x4c4b49, touch)) {
        playOkSe();
        if (m_418->count() == 0) {
            changeNoticeScene(0x4c4b4c, getText("UNIT_SELL_NOT_SELECT"), true, -1);
        } else {
            m_408 = 1;
        }
    }
    isTouchCheckPageChange(touch, 2);
    return true;
}
void UnitExSkillGiveListSellScene::updateZellDisplay()
{
    StringLabelList* a = getCacheStringLabelList("sell_info", "mix_zell");
    a->setBaseFontSize(GameUtils::getSellGold(m_418) > 99999999 ? 8 : 9);
    getCacheStringLabelList("sell_info", "mix_zell")->changeString(CommonUtils::IntToString(GameUtils::getSellGold(m_418)), false);
    getCacheStringLabelList("sell_info", "mix_zell")->draw();
}
void UnitExSkillGiveListSellScene::allUnitMskClear()
{
    for (unsigned int i = 0; i < m_358->count(); i++) {
        UserUnitInfo* u = m_358->getObjectAtIndex(i);
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        std::string name = key + "mask";
        setUnitMaskVisible(name, false);
    }
}
void UnitExSkillGiveListSellScene::setSellListMax()
{
    cocos2d::CCMutableArray<UserUnitInfo*>* sell = m_418;
    for (auto it = sell->begin(); it != sell->end(); ++it) {
        (*it)->release();
    }
    sell->removeAllObjects(false);
    for (unsigned int i = 0; i < m_358->count(); i++) {
        unsigned int idx = m_3ac * 1000 + i - 1000;
        if (idx >= m_358->count()) break;
        UserUnitInfo* u = m_358->getObjectAtIndex(idx);
        if (!checkPermitSell(u)) {
            if (u) {
                m_418->addObject(u);
            }
            if (m_418->count() == 99) break;
        }
    }
    setSellInfo();
    setCountBadge();
}
void UnitExSkillGiveListSellScene::touchLong(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchLong(t, e);
    if (m_3c6) return;
    int id = isTouchUnitThumbnail(t, 2);
    if (id < 0) return;
    GameLayer::shared()->setActive(2, false);
    GameLayer::shared()->setTransParentNodeList(2);
    playOkSe();
    UserUnitInfo* u = nullptr;
    if ((unsigned int)id < m_358->count()) u = m_358->getObjectAtIndex(id);
    m_178 |= 4;
    UnitDetailUserUnitScene* d = new UnitDetailUserUnitScene();
    UnitStatusInfo* s = new UnitStatusInfo(u, true);
    d->setParams(this, s, 7, 1);
    d->setNeedHeader(true);
    d->setLowerLayerVisible(false);
    d->setSendUnitList(m_358);
    pushScene(d, true);
}
void UnitExSkillGiveListSellScene::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchEnded(t, e);
    if (m_3c6) return;
    int idx = -1;
    if (isTouchUnitThumbnail(t, m_3e8) >= 0) idx = isTouchUnitThumbnail(t, m_3e8);
    if (idx < 0) {
        bool touched = GameUtils::isTouchRect(t, m_208->getObject("scroll_area"));
        if (touched && isTouchObject(m_3e8, 0x4c4b40, t) && UserSortInfo::shared()->isFilterUse()) {
            pushRemoveFilter(this, m_404);
        }
        return;
    }
    UserUnitInfo* u = nullptr;
    if ((unsigned int)idx < m_358->count()) u = m_358->getObjectAtIndex(idx);
    int r = checkPermitSell(u);
    if (r != 0) {
        playOkSe();
        createCanNotSellMessage(r);
        return;
    }
    if (m_418->containsObject(u)) {
        playCancelSe();
        removeSellUnit(u);
    } else {
        playOkSe();
        setSellUnit(u);
    }
    setCountBadge();
    updateClearBtn();
    updateZellDisplay();
}
void UnitExSkillGiveListSellScene::createCanNotSellMessage(int f)
{
    std::string msg = getText("UNIT_NOT_PERMIT_SELL_MESSAGE");
    if (f & 1) {
        msg += getText("UNIT_NOT_PERMIT_APPEND_FAVORITE");
    }
    if (f & 2) {
        msg += getText("UNIT_NOT_PERMIT_APPEND_NORMAL_PARTY");
    }
    if (f & 4) {
        msg += getText("UNIT_NOT_PERMIT_APPEND_ARENA_PARTY");
    }
    if (f & 8) {
        msg += getText("UNIT_NOT_PERMIT_APPEND_RAID_PARTY");
    }
    if (f & 0x1000) {
        msg += getText("UNIT_NOT_PERMIT_APPEND_GUILD_RAID_PARTY");
    }
    if (f & 0x10) {
        msg += getText("UNIT_NOT_PERMIT_APPEND_EP3_PARTY");
    }
    if (f & 0x20) {
        msg += getText("UNIT_NOT_PERMIT_APPEND_MULTI_PARTY");
    }
    if (f & 0x1001) {
        msg += getText("UNIT_NOT_PERMIT_APPEND_DBB_UNIT_BONDED");
    }
    changeNoticeScene(msg);
}
void UnitExSkillGiveListSellScene::removeSellUnit(UserUnitInfo* u)
{
    if (u) {
        m_418->removeObject(u);
    }
    setSellInfo();
}
void UnitExSkillGiveListSellScene::setSellUnit(UserUnitInfo* u)
{
    unsigned int n = m_418->count();
    if ((unsigned int)getMaxSellUnit() > n) {
        if (m_418->containsObject(u)) {
            return;
        }
        m_418->addObject(u);
        setSellInfo();
    }
}
static inline int posOfUnit(cocos2d::CCMutableArray<UserUnitInfo*>* list, UserUnitInfo* p)
{
    if (list->begin() == list->end() || !p) return 0;
    int i = 0;
    for (auto it = list->begin(); it != list->end(); ++it) {
        if (*it == p) return i;
        i++;
    }
    return 0;
}
void UnitExSkillGiveListSellScene::setCountBadge()
{
    clearCountBadge(getMaxSellUnit());
    LayoutCache* thum = m_208->getObject("unit_thum");
    LayoutCache* back = m_208->getObject("back_ground");
    for (unsigned int i = 0; i < m_358->count(); i++) {
        UserUnitInfo* u = m_358->getObjectAtIndex(i);
        std::string ck = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        std::string key = ck + "mask";
        setUnitMaskVisible(key, false);
    }
    int disp = getDispUnitCount();
    for (int i = 0; i < disp; i++) {
        float x = thum->getX();
        float y = thum->getY();
        float bh = back->getHeight();
        float w = thum->getWidth();
        float h = thum->getHeight();
        float fi = (float)i;
        float py = y + (bh + 5.0f) * fi;
        int k = m_3ac * 1000 + i - 1000;
        if ((unsigned int)k >= m_358->count()) return;
        UserUnitInfo* u = m_358->getObjectAtIndex(k);
        std::string ck = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        if (m_418->containsObject(u)) {
            UnitExSkillGiveListBaseScene::setCountBadge(x, py, w, h, posOfUnit(m_418, u) + 1);
        } else {
            std::string key = ck + "mask";
            bool vis = getMaskFlg(k);
            setUnitMaskVisible(key, vis);
        }
    }
}
void UnitExSkillGiveListSellScene::sellUnit() {
    if (m_418->count() == 0) return;
    m_40c = 0;
    for (unsigned int i = 0; i < m_418->count(); i++) {
        UserUnitInfo* u = m_418->getObjectAtIndex(i);
        int gold = GameUtils::getSellGold(u);
        UserTeamInfo::shared()->incZel(gold);
        m_40c += gold;
        UserUnitInfoList::shared()->removeObject(u);
        UserState::shared()->addUserUnitList(u);
    }
    GameLayer::shared()->clear(5);
    m_418->removeAllObjects();
    sortUnitList();
    clearCountBadge(getMaxSellUnit());
    setUnitList(m_390, 0);
    setSellInfo();
    m_410 = true;
    updateHeader();
}
int UnitExSkillGiveListSellScene::getMaxSellUnit() { return 99; }
bool UnitExSkillGiveListSellScene::getMaskFlg(int id) {
    UserUnitInfo* u = nullptr;
    if (m_358->count() > (unsigned int)id) u = m_358->getObjectAtIndex(id);
    bool r = checkPermitSell(u) != 0;
    unsigned int cnt = m_418->count();
    if ((unsigned int)getMaxSellUnit() > cnt || (m_418->containsObject(u))) return r;
    return 1;
}
void UnitExSkillGiveListSellScene::confirmAnswerYes(int id) {
    switch (id) {
    case 1:
        sellUnit();
        m_408 = 0;
        break;
    case 3:
        m_408 = 2;
        break;
    case 2:
        m_408 = 3;
        break;
    }
}
void UnitExSkillGiveListSellScene::confirmAnswerNo(int id) {
    if (id >= 1 && id <= 3) m_408 = 0;
}
