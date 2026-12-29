// UnitExSkillGiveListDedicateScene: functions in the order of the library
#include "UnitExSkillGiveListDedicateScene.hpp"
#include "AchievementDeliverRequest.hpp"
#include "AchievementSubjectMst.hpp"
#include "AchievementSubjectMstList.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GetAchievementInfoRequest.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "RandallAchievementConnectScene.hpp"
#include "RandallAchievementDedicateScene.hpp"
#include "RandallAchievementDedicateUnitScene.hpp"
#include "ScrlLayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "UnitDetailUserUnitScene.hpp"
#include "UnitExSkillGiveListBaseScene.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitStatusInfo.hpp"
#include "UserAchievementInfo.hpp"
#include "UserAchievementSubjectInfo.hpp"
#include "UserAchievementSubjectInfoList.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitExSkillGiveListDedicateScene::UnitExSkillGiveListDedicateScene() {
    m_404 = 0x548;
    m_438 = new cocos2d::CCMutableArray<UserUnitInfo*>();
    m_440 = new cocos2d::CCMutableArray<GameSprite*>();
    m_430 = nullptr;
    UserState::shared()->removeAllUserUnitList();
    m_454 = 0x29;
    m_40c = false;
    m_414 = false;
    m_450 = false;
    m_458 = false;
    m_408 = 0;
    m_3e8 = 13;
    m_3ec = 14;
    m_3f0 = 0xf;
}
UnitExSkillGiveListDedicateScene::~UnitExSkillGiveListDedicateScene() {
}
void UnitExSkillGiveListDedicateScene::initConnect() {
    m_170 &= ~0x1000;
    if (m_450 && m_458) {
        m_170 |= 0x1000;
        GetAchievementInfoRequest* req = new GetAchievementInfoRequest();
        req->m_20 = 1;
        req->m_24 = 3;
        req->m_28 = -1;
        accessPhp(req);
    }
}
void UnitExSkillGiveListDedicateScene::downloadFiles() { m_170 &= 4294959103; }
void UnitExSkillGiveListDedicateScene::loadFiles() { m_170 &= 4294950911; }
void UnitExSkillGiveListDedicateScene::initialize() {
    UnitExSkillGiveListBaseScene::initialize(getMaxSellUnit(), "ACTIVE_DELI_UNIT");
    createSubjectMstList();
    float w = (float)BaseScene::getScreenWidth();
    float h = (float)BaseScene::getScreenHeight();
    GameSprite* s = GraphicUtils::fillRect(12, 0.0f, 0.0f, w, h, 180, 0, cocos2d::ccColor3B());
    s->setLayerId(12);
    setSellInfo();
}
void UnitExSkillGiveListDedicateScene::createSubjectMstList() {
    m_430 = nullptr;
    m_418.clear();
    UserAchievementSubjectInfoList::Data* data = UserAchievementSubjectInfoList::shared()->getDataObject(3, 8);
    UserAchievementSubjectInfoList::List* list = data->getInfoList();
    if (data == nullptr) return;
    int n = list->getObjectCount();
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            UserAchievementSubjectInfo* item = list->getObject(i);
            void* found = AchievementSubjectMstList::shared()->find(item->m_18.c_str());
            if (found) {
                m_418.push_back(found);
                m_430 = item;
            }
        }
    }
}
void UnitExSkillGiveListDedicateScene::setSellInfo()
{
    GameLayer::shared()->clear(m_3f0);
    LayoutCache* lc = m_208->getObject("ope_info_frame");
    float fx = lc->getX();
    float fy = lc->getY();
    {
        int pt = GameUtils::getSellAchievePoint((cocos2d::CCMutableArray<UserUnitInfo*>*)m_438);
        if (pt > 99999) pt = 99999;
        std::string pointStr = CommonUtils::IntToString(pt);
        StringLabelList* labelList = getCacheStringLabelList("sell_info", "mix_zell");
        if (!labelList) {
            fy += 14.0f;
            fx += 262.0f;
            labelList = GraphicUtils::drawString(m_3f0, pointStr.c_str(), fx, fy, cocos2d::ccc3(255, 255, 255), 6, 9);
            setCacheStringLabelList("sell_info", "mix_zell", labelList);
        }
        labelList->changeString(pointStr.c_str(), false);
        labelList->draw();
    }
    fx = lc->getX();
    fy = lc->getY();
    {
        int m = UserAchievementInfo::shared()->m_18;
        int q = (m > 99999) ? 8 : 9;
        std::string pointStr = CommonUtils::IntToString(m);
        StringLabelList* labelP = getCacheStringLabelList("sell_info", "possess_pt");
        fx += 314.0f;
        fy += 14.0f;
        labelP = GraphicUtils::drawString(m_3f0, pointStr.c_str(), fx, fy, cocos2d::ccc3(255, 255, 255), 6, q);
        setCacheStringLabelList("sell_info", "possess_pt", labelP);
        labelP->changeString(pointStr.c_str(), false);
        labelP->draw();
    }
    fx = lc->getX();
    fy = lc->getY();
    {
        fx += 314.0f;
        fy += 32.0f;
    cocos2d::_ccColor3B color = getSystemColor("WHITE_LABEL");
    long long ll = m_430 ? m_430->m_30 : 0;
    std::string s;
    s += CommonUtils::LLToString(ll);
    s += "/";
    s += CommonUtils::IntToString(GameUtils::getMaxAchievePointUnitPerDay());
    {
        StringLabelList* l3 = getCacheStringLabelList("sell_info", "select_num");
        if (!l3) {


            l3 = GraphicUtils::drawString(15, s.c_str(), fx, fy, color, 6, 9);
            setCacheStringLabelList("sell_info", "select_num", l3);
        }
        l3->changeString(s.c_str(), false);
        l3->draw();
    }
    }
    float bx, by, bw, bh;
    if (!m_3c4) {
        LayoutCache* a = m_208->getObject("unit_num");
        bx = a->getX();
        by = a->getY();
        bw = a->getWidth();
        bh = a->getHeight();
    } else {
        LayoutCache* a = m_208->getObject("plate_possession");
        bx = a->getX();
        by = a->getY();
        bw = a->getWidth();
        bh = a->getHeight();
        bx += 4.0f;
    }
    {
        BitmapLabel* p = getCacheBitmapLabel("page_limit_number", "active");
        if (p) GameLayer::shared()->removeChild(m_3f0, (cocos2d::CCNode*)p);
    }
    {
        BitmapLabel* p = getCacheBitmapLabel("page_limit_number", "active_red");
        if (p) GameLayer::shared()->removeChild(m_3f0, (cocos2d::CCNode*)p);
    }
    {
        BitmapLabel* p = getCacheBitmapLabel("page_limit_number", "limit");
        if (p) GameLayer::shared()->removeChild(m_3f0, (cocos2d::CCNode*)p);
    }
    GameUtils::drawPageLimitNumber(this, m_3f0, UserUnitInfoList::shared()->getCount(), UserTeamInfo::shared()->getSumUnitCnt(), (int)bx, (int)by, (int)bw, (int)bh);
    setPageNumInfo(m_3f0, false);
}
void UnitExSkillGiveListDedicateScene::setLayoutControl(LayoutControl* lc)
{
    m_208->addObject(lc);
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    std::string id = lc->getCustomID();
    if (id.compare("sort_btn") == 0) {
        if (UserSortInfo::shared()->isFilterUse()) {
            std::string b1 = "sub_square2_r_btn1.png";
            cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
            std::string l1 = "sub_square2_r_btn_filter_label1.png";
            cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
            std::string b2 = "sub_square2_r_btn2.png";
            cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
            std::string l2 = "sub_square2_r_btn_filter_label2.png";
            SpriteButton::initForChangeSprite(14, x, y, 12000, t1, t2, t3, BaseScene::getTextureForResource(l2));
        } else {
            std::string b1 = "sub_square2_btn1.png";
            cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
            std::string l1 = "sub_square2_btn_sort_label1.png";
            cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
            std::string b2 = "sub_square2_btn2.png";
            cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
            std::string l2 = "sub_square2_btn_sort_label2.png";
            SpriteButton::initForChangeSprite(14, x, y, 12000, t1, t2, t3, BaseScene::getTextureForResource(l2));
        }
    }
    bool flag = m_3c4;
    bool plate = (id.compare("plate_possession") == 0);
    if (flag) {
        if (plate) {
            GameUtils::drawPageLimitNumber(14, UserUnitInfoList::shared()->getCount(), UserTeamInfo::shared()->getSumUnitCnt(), (int)(x + 4.0f), (int)y, (int)w, (int)h);
        }
        if (id.compare("unit_num") == 0) {
            setPageNumInfo(15, false);
        }
    } else {
        if (plate) {
            GameSprite* s = GameSprite::init(CommonUtils::getTextureForResource(std::string("plate_unit.png")));
            s->setPosition(x, y);
            GameLayer::shared()->addChild(14, s);
        }
        if (id.compare("unit_num") == 0) {
            GameUtils::drawPageLimitNumber(14, UserUnitInfoList::shared()->getCount(), UserTeamInfo::shared()->getSumUnitCnt(), (int)x, (int)y, (int)w, (int)h);
        }
    }
    if (id.compare("ope_info_frame") == 0) {
        GameSprite* sp = GameSprite::init(CommonUtils::getTextureForResource(std::string("unit_common_plate_payment.png")));
        sp->setPosition(x, y);
        GameLayer::shared()->addChild(14, sp);
        {
            std::string text = getText("RANDALL_ACHIEVEMENT_DEDICATE_GET");
            GraphicUtils::drawString(14, text.c_str(), x + 222.0f, y + 13.0f, getSystemColor(std::string("INFO_LABEL")), 5, 9);
        }
        {
            std::string text = getText("RANDALL_ACHIEVEMENT_DEDICATE_POSSESS");
            GraphicUtils::drawString(14, text.c_str(), x + 277.0f, y + 13.0f, getSystemColor(std::string("INFO_LABEL")), 5, 9);
        }
        {
            std::string text = getText("RANDALL_ACHIEVEMENT_DEDICATE_LIMIT");
            GraphicUtils::drawString(14, text.c_str(), x + 235.0f, y + 31.0f, getSystemColor(std::string("INFO_LABEL")), 5, 9);
        }
        int bid = 0x4c4b49;
        float bx = x + 109.0f;
        float by = y + 2.0f;
        {
            std::string b1 = "sub_m_btn1.png";
            cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
            std::string l1 = "sub_m_btn_payment_label1.png";
            cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
            std::string b2 = "sub_m_btn2.png";
            cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
            std::string l2 = "sub_m_btn_payment_label2.png";
            SpriteButton::initForChangeSprite(14, bx, by, bid, t1, t2, t3, BaseScene::getTextureForResource(l2));
        }
        float sx = x + 6.0f;
        float sy = y + 6.0f;
        {
            std::string b1 = "sub_s_r_btn1.png";
            cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
            std::string l1 = "selection_clear_btn_label1.png";
            cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
            std::string b2 = "sub_s_r_btn2.png";
            cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
            std::string l2 = "selection_clear_btn_label2.png";
            SpriteButton::initForChangeSprite(14, sx, sy, bid + 1, t1, t2, t3, BaseScene::getTextureForResource(l2));
        }
    }
}
void UnitExSkillGiveListDedicateScene::onSceneVisible() {
    if (checkFilterElgifDetail()) {
        if (m_450 && m_404 == 0x548) {
            RandallAchievementDedicateUnitScene* scene = new RandallAchievementDedicateUnitScene();
            scene->raidRoomFlag(m_454, false);
            changeStepScene(scene);
        } else {
            changeStepScene(m_404);
        }
        m_400 = true;
        return;
    }
    UnitExSkillGiveListBaseScene::onSceneVisible();
    setHeader();
    setTickerMessage("ACTIVE_DELI_UNIT");
    if (m_450) {
        if (m_454 != 0x510) {
            removeFooterMask();
            cocos2d::CCNode* footer = (cocos2d::CCNode*)setFooterMask();
            GameLayer::shared()->reEntry(0x42, footer);
        }
        GameLayer::shared()->getLayer(0x41)->setActive(false);
    }
    if (!(m_170 & 1)) {
        GameLayer::shared()->clearWork();
    } else {
        if (m_414) {
            createSubjectMstList();
            m_438->removeAllObjects();
            UserState::shared()->removeAllUserUnitList();
            updateHeader();
        }
        onSceneVisibleResetUnit();
        onSceneVisibleResetParam();
        onSceneVisibleResetScroll();
        onSceneVisibleLoadUnit();
        onSceneVisibleEnd();
        setSellInfo();
    }
}
void UnitExSkillGiveListDedicateScene::onSceneInvisible() {
    UnitExSkillGiveListBaseScene::onSceneInvisible();
    GameLayer::shared()->clearWork();
}
void UnitExSkillGiveListDedicateScene::initSubHeader() {
    UnitExSkillGiveListBaseScene::initSubHeader();
    setSellInfo();
}
void UnitExSkillGiveListDedicateScene::updateEvent() {
    if (m_40c) {
        sellUnit();
        m_40c = false;
    } else {
        UnitExSkillGiveListBaseScene::updateEvent();
        if (m_408 == 1) {
            changeConfirmScene(1, getText("UNIT_DEDICATE_CONFIRM"));
        }
        if (m_414) m_414 = false;
    }
}
void UnitExSkillGiveListDedicateScene::sellUnit()
{
    if (m_438->count() == 0)
        return;
    if (!m_430)
        return;
    AchievementSubjectMst* subject = (AchievementSubjectMst*)AchievementSubjectMstList::shared()->find(m_430->m_18.c_str());
    if (!subject)
        return;
    m_410 = 0;
    m_410 = GameUtils::getSellAchievePoint(m_438);
    {
        std::string ids;
        int count = m_438->count();
        for (int i = 0; i < count; i++) {
            UserUnitInfo* unit = m_438->getObjectAtIndex(i);
            if (i != 0)
                ids.append(",");
            ids.append(unit->getUserUnitID());
        }
        AchievementDeliverRequest* req = new AchievementDeliverRequest();
        req->m_20 = subject->m_48;
        req->m_28 = subject->m_0.c_str();
        req->m_40 = 0;
        req->m_44 = m_410;
        req->m_48 = ids.c_str();
        RandallAchievementConnectScene* scene = new RandallAchievementConnectScene();
        std::string msg = CommonUtils::IntToString(m_410) + getText("RANDALL_ACHIEVEMENT_DEDICATE_SUCCESS");
        scene->setParameter(req, msg.c_str());
        pushScene(scene, false);
    }
    m_414 = true;
}
bool UnitExSkillGiveListDedicateScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchBegan(touch, event);
    if (m_3c6)
        m_3c6 = false;
    if (isTouchObject(-2000, touch))
        touchBackPressed();
    if (isTouchObject(m_3ec, 0x2ee0, touch))
        pushSortScene(m_3e8, m_3f0, m_404);
    if (isTouchObject(m_3ec, 0x4c4b49, touch)) {
        playOkSe();
        if (m_438->count() == 0) {
            const std::string& text = getText("UNIT_DEDICATE_NOT_SELECT");
            changeNoticeScene(0x4c4b4b, text, true, -1);
        } else {
            long long base = m_430->m_30;
            int achieved = GameUtils::getSellAchievePoint(m_438);
            int maxPoint = GameUtils::getMaxAchievePointUnitPerDay();
            if (base + achieved > maxPoint) {
                const std::string& text = getText("RANDALL_ACHIEVEMENT_DEDICATE_UNIT_MAX");
                changeNoticeScene(0, text, true, -1);
            } else {
                m_408 = 1;
            }
            return true;
        }
    }
    if (isTouchObject(m_3ec, 0x4c4b4a, touch)) {
        playCancelSe();
        m_438->removeAllObjects();
        setSellInfo();
        clearCountBadge(getMaxSellUnit());
    } else {
        isTouchCheckPageChange(touch, m_3e8);
    }
    return true;
}
void UnitExSkillGiveListDedicateScene::touchLong(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchLong(touch, event);
    if (m_3c6)
        return;
    int idx = isTouchUnitThumbnail(touch, m_3e8);
    if (idx < 0)
        return;
    GameLayer::shared()->setActive(m_3e8, false);
    GameLayer::shared()->setTransParentNodeList(m_3e8);
    playOkSe();
    UserUnitInfo* unit = m_358->getObjectAtIndex(idx);
    m_178 |= 4;
    UnitDetailUserUnitScene* scene = new UnitDetailUserUnitScene();
    UnitStatusInfo* info = new UnitStatusInfo(unit, true);
    scene->setParams(this, info, 0x11, 1);
    scene->setNeedHeader(true);
    scene->setLowerLayerVisible(false);
    scene->setSendUnitList(m_358);
    pushScene(scene, true);
}
void UnitExSkillGiveListDedicateScene::touchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchEnded(touch, event);
    if (m_3c6)
        return;
    int idx = isTouchUnitThumbnail(touch, m_3e8);
    if (idx < 0) {
        bool touched = GameUtils::isTouchRect(touch, m_208->getObject("scroll_area"));
        if (touched && isTouchObject(m_3e8, 0x4c4b40, touch) && UserSortInfo::shared()->isFilterUse())
            pushRemoveFilter(this, m_404);
        return;
    }
    UserUnitInfo* unit = nullptr;
    if ((unsigned int)idx < m_358->count())
        unit = m_358->getObjectAtIndex(idx);
    int permit = checkPermitSell(unit);
    if (permit) {
        playOkSe();
        createCanNotSellMessage(permit);
        return;
    }
    if (!m_438->containsObject(unit)) {
        playOkSe();
        setSellUnit(unit);
    } else {
        playCancelSe();
        removeSellUnit(unit);
    }
    setCountBadge();
}
void UnitExSkillGiveListDedicateScene::createCanNotSellMessage(int f)
{
    std::string msg = getText("UNIT_NOT_PERMIT_DEDICATE_MESSAGE");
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
void UnitExSkillGiveListDedicateScene::removeSellUnit(UserUnitInfo* u)
{
    if (u) {
        m_438->removeObject(u);
    }
    setSellInfo();
}
void UnitExSkillGiveListDedicateScene::setSellUnit(UserUnitInfo* u)
{
    unsigned int n = m_438->count();
    if ((unsigned int)getMaxSellUnit() > n) {
        if (m_438->containsObject(u)) {
            return;
        }
        m_438->addObject(u);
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
void UnitExSkillGiveListDedicateScene::setCountBadge()
{
    clearCountBadge(getMaxSellUnit());
    LayoutCache* thumb = m_208->getObject("unit_thum");
    LayoutCache* back = m_208->getObject("back_ground");

    for (unsigned int i = 0; i < m_358->count(); i++) {
        UserUnitInfo* u = m_358->getObjectAtIndex(i);
        std::string ck = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        std::string mk = ck + "mask";
        setUnitMaskVisible(mk, false);
    }

    int n = getDispUnitCount();
    for (int i = 0; i < n; i++) {
        float tx = thumb->getX();
        float ty = thumb->getY();
        float bh = back->getHeight();
        float tw = thumb->getWidth();
        float th = thumb->getHeight();
        float fi = (float)i;
        float py = ty + (bh + 5.0f) * fi;
        unsigned int idx = m_3ac * 1000 + i - 1000;
        if ((unsigned int)idx >= m_358->count())
            return;
        UserUnitInfo* u = m_358->getObjectAtIndex(idx);
        std::string ck = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        if (m_438->containsObject(u)) {
            UnitExSkillGiveListBaseScene::setCountBadge(tx, py, tw, th, posOfUnit(m_438, u) + 1);
            std::string mk2 = ck + "mask";
            setUnitMaskVisible(mk2, false);
        } else {
            std::string mk = ck + "mask";
            bool flag = getMaskFlg(idx);
            setUnitMaskVisible(mk, flag);
        }
    }
}
bool UnitExSkillGiveListDedicateScene::getMaskFlg(int idx)
{
    UserUnitInfo* u = nullptr;
    if (m_358->count() > (unsigned int)idx) {
        u = m_358->getObjectAtIndex(idx);
    }
    int a = checkPermitSell(u) != 0;
    unsigned int n = m_438->count();
    return a | ((unsigned int)getMaxSellUnit() <= n);
}
void UnitExSkillGiveListDedicateScene::setInfoFrame()
{
    LayoutCache* lc = m_208->getObject("ope_info_frame");
    int px = lc->getX();
    int py = lc->getY();
    GameSprite* plate = GameSprite::init(CommonUtils::getTextureForResource("unit_common_plate_payment.png"));
    plate->setPosition(px, py);
    GameLayer::shared()->addChild(14, plate);
    {
        std::string t = getText("RANDALL_ACHIEVEMENT_DEDICATE_GET");
        GraphicUtils::drawString(14, t.c_str(), (float)px + 222.0f, (float)py + 13.0f, GameScene::getSystemColor("INFO_LABEL"), 5, 9);
    }
    {
        std::string t = getText("RANDALL_ACHIEVEMENT_DEDICATE_POSSESS");
        GraphicUtils::drawString(14, t.c_str(), (float)px + 277.0f, (float)py + 13.0f, GameScene::getSystemColor("INFO_LABEL"), 5, 9);
    }
    {
        std::string t = getText("RANDALL_ACHIEVEMENT_DEDICATE_LIMIT");
        GraphicUtils::drawString(14, t.c_str(), (float)px + 235.0f, (float)py + 31.0f, GameScene::getSystemColor("INFO_LABEL"), 5, 9);
    }
    SpriteButton::initForChangeSprite(14, (float)px + 109.0f, (float)py + 2.0f, 0x4c4b49,
        BaseScene::getTextureForResource("sub_m_btn1.png"),
        BaseScene::getTextureForResource("sub_m_btn_payment_label1.png"),
        BaseScene::getTextureForResource("sub_m_btn2.png"),
        BaseScene::getTextureForResource("sub_m_btn_payment_label2.png"));
    SpriteButton::initForChangeSprite(14, (float)px + 6.0f, (float)py + 6.0f, 0x4c4b4a,
        BaseScene::getTextureForResource("sub_s_r_btn1.png"),
        BaseScene::getTextureForResource("selection_clear_btn_label1.png"),
        BaseScene::getTextureForResource("sub_s_r_btn2.png"),
        BaseScene::getTextureForResource("selection_clear_btn_label2.png"));
}
int UnitExSkillGiveListDedicateScene::getMaxSellUnit() { return 99; }
bool UnitExSkillGiveListDedicateScene::touchBackPressed()
{
    if (!m_40c) {
        playCancelSe();
        if (m_450) {
            slideOutHeader();
            changeStepScene(m_454);
        } else {
            RandallAchievementDedicateScene* s = new RandallAchievementDedicateScene();
            s->setReturnOfUnitDedicate();
            changeScene(s);
        }
    }
    return true;
}
void UnitExSkillGiveListDedicateScene::confirmAnswerYes(int v)
{
    if (v == 1) {
        m_40c = true;
        m_408 = 0;
    }
}
void UnitExSkillGiveListDedicateScene::confirmAnswerNo(int v)
{
    if (v == 1) {
        m_408 = 0;
    }
}
void UnitExSkillGiveListDedicateScene::raidRoomFlag(int v, bool f)
{
    m_450 = true;
    m_454 = v;
    m_458 = f;
}
