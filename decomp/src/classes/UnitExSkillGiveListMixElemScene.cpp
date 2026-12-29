// UnitExSkillGiveListMixElemScene: functions in the order of the library
#include "UnitExSkillGiveListMixElemScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "GuildRaidInfo.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "PartyEditTopScene2.hpp"
#include "RaidInfo.hpp"
#include "ScrlLayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "UnitDetailUserUnitScene.hpp"
#include "UnitExSkillGiveListBaseScene.hpp"
#include "UnitExtMst.hpp"
#include "UnitExtMstList.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitSellTopScene2.hpp"
#include "UnitStatusInfo.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitExSkillGiveListMixElemScene::UnitExSkillGiveListMixElemScene() {
    m_404 = 0x84;
    m_3e8 = 2;
    m_3ec = 4;
    m_3f0 = 5;
}
UnitExSkillGiveListMixElemScene::~UnitExSkillGiveListMixElemScene() {
}
void UnitExSkillGiveListMixElemScene::initConnect() { m_170 &= 4294963199; }
void UnitExSkillGiveListMixElemScene::downloadFiles() { m_170 &= 4294959103; }
void UnitExSkillGiveListMixElemScene::loadFiles() { m_170 &= 4294950911; }
void UnitExSkillGiveListMixElemScene::initialize() {
    m_410 = UserUnitInfoList::shared()->getObjectWithUserUnitID(UserState::shared()->getSelectUserUnitID());
    m_40c = UserState::shared()->getMenuMode();
    m_408 = 0;
    UnitExSkillGiveListBaseScene::initialize(5, std::string("UNIT_MIX_ELEM_SELECT"));
    setInfoFrame();
}
void UnitExSkillGiveListMixElemScene::setInfoFrame() {
    LayoutCache* layout = m_208->getObject("ope_info_frame");
    int x = layout->getX();
    int y = layout->getY();
    GameSprite* plate = GameSprite::init(CommonUtils::getTextureForResource("unit_common_plate.png"));
    plate->setPosition(x, y);
    GameLayer::shared()->addChild(4, plate);

    GraphicUtils::drawString(4, std::string(getText("UNIT_MIX_ZEL")).c_str(), x + 235.0f, y + 13.5f, getSystemColor("INFO_LABEL"), 5, 10);

    cocos2d::ccColor3B white = getSystemColor("WHITE_LABEL");
    {
        std::string price = "";
        if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_410, UserState::shared()->getUserUnitList())) {
            price += "<color=" + getSystemColorStr("RED_LABEL") + ">";
        }
        price += CommonUtils::IntToString(GameUtils::getMixGold(m_410, UserState::shared()->getUserUnitList()));
        if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_410, UserState::shared()->getUserUnitList())) {
            price += "</color>";
        }
        StringLabelList* label = GraphicUtils::drawString(4, price.c_str(), x + 311.5f, y + 13.0f, white, 6, 9);
        setCacheStringLabelList("mix_info", "mix_price", label);
    }
    {
        cocos2d::ccColor3B info = getSystemColor("INFO_LABEL");
        std::string text = getText("GET_EXP");
        StringLabelList* label = GraphicUtils::drawString(4, text.c_str(), x + 220.0f, y + 31.5f, info, 4, 9);
        setCacheStringLabelList("mix_info", "mix_expcap", label);
        if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_410, UserState::shared()->getUserUnitList())) {
            label->setOpacity(0);
        }
    }
    {
        cocos2d::ccColor3B color = getSystemColor("WHITE_LABEL");
        std::string text = CommonUtils::IntToString(GameUtils::getMixExp(m_410, UserState::shared()->getUserUnitList()));
        StringLabelList* label = GraphicUtils::drawString(4, text.c_str(), x + 311.0f, y + 31.5f, color, 6, 9);
        setCacheStringLabelList("mix_info", "mix_exp", label);
        if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_410, UserState::shared()->getUserUnitList())) {
            label->setOpacity(0);
        }
    }
    {
        cocos2d::ccColor3B red = getSystemColor("RED_LABEL");
        std::string text = getText("UNIT_MIX_ZEL_NG");
        StringLabelList* label = GraphicUtils::drawString(4, text.c_str(), x + 265.5f, y + 31.5f, red, 5, 9);
        setCacheStringLabelList("mix_info", "mix_zelng", label);
        if (UserTeamInfo::shared()->getZel() >= GameUtils::getMixGold(m_410, UserState::shared()->getUserUnitList())) {
            label->setOpacity(0);
        }
    }

    SpriteButton::initForChangeSprite(4, x + 109.0f, y + 2.5f, 0x4c4b49,
        BaseScene::getTextureForResource("sub_m_btn1.png"),
        BaseScene::getTextureForResource("ok_btn_label1.png"),
        BaseScene::getTextureForResource("sub_m_btn2.png"),
        BaseScene::getTextureForResource("ok_btn_label2.png"));
    SpriteButton::initForChangeSprite(4, x + 6.5f, y + 6.5f, 0x4c4b4a,
        BaseScene::getTextureForResource("sub_s_r_btn1.png"),
        BaseScene::getTextureForResource("selection_clear_btn_label1.png"),
        BaseScene::getTextureForResource("sub_s_r_btn2.png"),
        BaseScene::getTextureForResource("selection_clear_btn_label2.png"));
}
void UnitExSkillGiveListMixElemScene::setLayoutControl(LayoutControl* lc)
{
    m_208->addObject(lc);
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    std::string id = lc->getCustomID();

    if (id.compare("sort_btn") == 0) {
        if (UserSortInfo::shared()->isFilterUse()) {
            std::string n1 = "sub_square2_r_btn1.png";
            cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(n1);
            std::string n2 = "sub_square2_r_btn_filter_label1.png";
            cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(n2);
            std::string n3 = "sub_square2_r_btn2.png";
            cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(n3);
            std::string n4 = "sub_square2_r_btn_filter_label2.png";
            cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource(n4);
            SpriteButton::initForChangeSprite(4, x, y, 12000, t1, t2, t3, t4);
        } else {
            std::string n1 = "sub_square2_btn1.png";
            cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(n1);
            std::string n2 = "sub_square2_btn_sort_label1.png";
            cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(n2);
            std::string n3 = "sub_square2_btn2.png";
            cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(n3);
            std::string n4 = "sub_square2_btn_sort_label2.png";
            cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource(n4);
            SpriteButton::initForChangeSprite(4, x, y, 12000, t1, t2, t3, t4);
        }
    }

    bool flag = m_3c4;
    bool plate = (id.compare("plate_possession") == 0);
    if (flag) {
        if (plate) {
            GameUtils::drawPageLimitNumber(4, UserUnitInfoList::shared()->getCount(),
                UserTeamInfo::shared()->getSumUnitCnt(), (int)(x + 4.0f), (int)y, (int)w, (int)h);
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
            GameUtils::drawPageLimitNumber(4, UserUnitInfoList::shared()->getCount(),
                UserTeamInfo::shared()->getSumUnitCnt(), (int)x, (int)y, (int)w, (int)h);
        }
    }
}
void UnitExSkillGiveListMixElemScene::onSceneVisible() {
    if (checkFilterElgifDetail()) {
        changeStepScene(m_404);
        m_400 = true;
    } else {
        UnitExSkillGiveListBaseScene::onSceneVisible();
        setTickerMessage(std::string("UNIT_MIX_ELEM_SELECT"));
        if (m_170 & 1) {
            onSceneVisibleResetUnit();
            onSceneVisibleResetParam();
            onSceneVisibleResetScroll();
            onSceneVisibleLoadUnit();
            onSceneVisibleEnd();
            setInfoFrame();
        } else {
            GameLayer::shared()->clearWork();
        }
    }
}
void UnitExSkillGiveListMixElemScene::onSceneInvisible() {
    UnitListBaseScene::onSceneInvisible();
    cocos2d::CCPoint pos = GameLayer::shared()->getLayer(m_3e8)->getScrollPosition();
    if (m_400) {
        cocos2d::CCPoint zero(0.0f, 0.0f);
        pos = zero;
    }
    UserState::shared()->setScrollPositionSave(4, pos);
    UserState::shared()->setUnitMixElemPageNum(m_3ac);
    GameLayer::shared()->clearWork();
}
void UnitExSkillGiveListMixElemScene::initSubHeader() { UnitExSkillGiveListBaseScene::initSubHeader(); }
void UnitExSkillGiveListMixElemScene::updateEvent() { UnitListBaseScene::updateEvent(); }
void UnitExSkillGiveListMixElemScene::setMixInfo()
{
    {
        std::string text = "";
        int zel = UserTeamInfo::shared()->getZel();
        if (zel < GameUtils::getMixGold(m_410, UserState::shared()->getUserUnitList())) {
            text += "<color=" + GameScene::getSystemColorStr("RED_LABEL") + ">";
        }
        text += CommonUtils::IntToString(GameUtils::getMixGold(m_410, UserState::shared()->getUserUnitList()));
        if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_410, UserState::shared()->getUserUnitList())) {
            text += "</color>";
        }
        StringLabelList* lbl = GameScene::getCacheStringLabelList("mix_info", "mix_price");
        lbl->changeString(text, false);
        lbl->draw();
    }
    std::string exp = CommonUtils::IntToString(GameUtils::getMixExp(m_410, UserState::shared()->getUserUnitList()));
    StringLabelList* lexp = GameScene::getCacheStringLabelList("mix_info", "mix_exp");
    StringLabelList* lcap = GameScene::getCacheStringLabelList("mix_info", "mix_expcap");
    StringLabelList* lzel = GameScene::getCacheStringLabelList("mix_info", "mix_zelng");
    lexp->changeString(exp, false);
    int zel = UserTeamInfo::shared()->getZel();
    int gold = GameUtils::getMixGold(m_410, UserState::shared()->getUserUnitList());
    int dim = zel < gold ? 0 : 255;
    int lit = zel < gold ? 255 : 0;
    lcap->setOpacity(dim);
    lzel->setOpacity(lit);
    lexp->setOpacity(dim);
    lexp->draw();
}
int UnitExSkillGiveListMixElemScene::getMixPrice() {
    return GameUtils::getMixGold(m_410, UserState::shared()->getUserUnitList());
}
int UnitExSkillGiveListMixElemScene::getMixExp() {
    return GameUtils::getMixExp(m_410, UserState::shared()->getUserUnitList());
}
bool UnitExSkillGiveListMixElemScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchBegan(t, e);
    if (m_3c6) {
        m_3c6 = false;
    }
    if (isTouchObject(-0x7d0, t)) {
        playCancelSe();
        changeSceneWithSceneID(0x83);
    }
    if (isTouchObject(m_3ec, 0x2ee0, t)) {
        pushSortScene(m_3e8, m_3f0, m_404);
    }
    if (isTouchObject(m_3ec, 0x4c4b49, t)) {
        playOkSe();
        changeSceneWithSceneID(0x83);
    } else if (isTouchObject(m_3ec, 0x4c4b4a, t)) {
        playCancelSe();
        UserState::shared()->removeAllUserUnitList();
        setMixInfo();
        setCountBadge();
    } else {
        isTouchCheckPageChange(t, m_3e8);
    }
    return true;
}
void UnitExSkillGiveListMixElemScene::touchLong(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchLong(t, e);
    if (m_3c6) {
        return;
    }
    int idx = isTouchUnitThumbnail(t, m_3e8);
    if (idx >= 0) {
        GameLayer::shared()->setActive(2, false);
        GameLayer::shared()->setTransParentNodeList(m_3e8);
        playOkSe();
        UserUnitInfo* u = m_358->getObjectAtIndex(idx);
        m_178 |= 4;
        UnitDetailUserUnitScene* d = new UnitDetailUserUnitScene();
        UnitStatusInfo* s = new UnitStatusInfo(u, true);
        d->setParams(this, s, 7, 1);
        d->setNeedHeader(true);
        d->setLowerLayerVisible(false);
        d->setSendUnitList(m_358);
        pushScene(d, true);
    }
}
void UnitExSkillGiveListMixElemScene::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchEnded(t, e);
    if (m_3c6) {
        return;
    }
    UserUnitInfo* u = nullptr;
    int idx = isTouchUnitThumbnail(t, 2);
    if (idx >= 0) {
        u = m_358->getObjectAtIndex(idx);
        int r = checkPermitSell(u);
        if (r != 0) {
            playOkSe();
            createCanNotMixMessage(r);
            return;
        }
        if (m_40c == 1) {
            if (isUseElemUnit(u) && mixExtraSkillGiveCheck(u) && !containsElemList(u)) {
                playOkSe();
                addElemList(u);
                changeSceneWithSceneID(0x83);
                return;
            }
        } else {
            if (isUseElemUnit(u)) {
                if (containsElemList(u)) {
                    playCancelSe();
                    UserState::shared()->removeUserUnitList(u);
                    setMixInfo();
                    setCountBadge();
                    return;
                }
                if ((int)UserState::shared()->getUserUnitList()->count() <= 4 && mixExtraSkillGiveCheck(u)) {
                    playOkSe();
                    addElemList(u);
                }
                setCountBadge();
                return;
            }
        }
    }
    if (GameUtils::isTouchRect(t, m_208->getObject(std::string("scroll_area")))) {
        if (isTouchObject(2, 0x4c4b40, t)) {
            if (UserSortInfo::shared()->isFilterUse()) {
                pushRemoveFilter(this, m_404);
            }
        }
    }
}
void UnitExSkillGiveListMixElemScene::createCanNotMixMessage(int f)
{
    std::string msg = getText("UNIT_NOT_PERMIT_MIX_ELEM_MESSAGE");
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
bool UnitExSkillGiveListMixElemScene::isUseElemUnit(UserUnitInfo* info)
{
    if (GameUtils::isDeckUnit(info->getUserUnitID())) {
        return false;
    }
    return info->getUserUnitID() != UserState::shared()->getSelectUserUnitID();
}
bool UnitExSkillGiveListMixElemScene::checkElemUnit(UserUnitInfo* a0) { return mixExtraSkillGiveCheck(a0); }
bool UnitExSkillGiveListMixElemScene::containsElemList(UserUnitInfo* info)
{
    return UserState::shared()->getUserUnitList()->containsObject(info);
}
static inline UserUnitInfo* findUnitByWorkValue(int work)
{
    CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (u->getWorkValue() == work) {
            return u;
        }
    }
    return nullptr;
}
void UnitExSkillGiveListMixElemScene::addElemList(UserUnitInfo* info)
{
    if (m_40c == 2) {
        for (int i = 0; i < 5; i++) {
            if (!findUnitByWorkValue(i)) {
                m_408 = i;
                break;
            }
        }
    }
    removeElemList(m_408);
    info->setWorkValue(m_408);
    UserState::shared()->addUserUnitList(info);
    setMixInfo();
}
void UnitExSkillGiveListMixElemScene::removeElemList(UserUnitInfo* info)
{
    UserState::shared()->removeUserUnitList(info);
    setMixInfo();
}
unsigned int UnitExSkillGiveListMixElemScene::getElemeCount()
{
    return UserState::shared()->getUserUnitList()->count();
}
bool UnitExSkillGiveListMixElemScene::mixExtraSkillGiveCheck(UserUnitInfo* info)
{
    int cnt = 0;
    CCMutableArray<UnitExtMst*>* extList = UnitExtMstList::shared()->getList();
    CCMutableArray<UserUnitInfo*>* userList = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < extList->count(); i++) {
        UnitExtMst* ext = extList->getObjectAtIndex(i);
        for (unsigned int j = 0; j < userList->count(); j++) {
            UserUnitInfo* u = userList->getObjectAtIndex(j);
            if (u->getUnitID() == ext->getUnitID() && ext->isExtraSkillFlgUnit()) {
                if (cnt < 1) {
                    cnt++;
                }
            }
        }
    }
    if (!UnitExtMstList::shared()->getObject(info->getUnitID())) {
        return true;
    }
    UnitExtMst* ext2 = UnitExtMstList::shared()->getObject(info->getUnitID());
    if (info->getUnitID() == ext2->getUnitID() && ext2->isExtraSkillFlgGiveUnit()) {
        return cnt < 1;
    }
    return true;
}
void* UnitExSkillGiveListMixElemScene::getElemUnit(int id)
{
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (u->getWorkValue() == id)
            return u;
    }
    return nullptr;
}
void UnitExSkillGiveListMixElemScene::removeElemList(int id)
{
    UserUnitInfo* found = nullptr;
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (u->getWorkValue() == id) {
            found = u;
            break;
        }
    }
    if (found)
        UserState::shared()->removeUserUnitList(found);
}
static inline int indexOfUnit(cocos2d::CCMutableArray<UserUnitInfo*>* list, UserUnitInfo* p)
{
    if (list->begin() == list->end() || !p)
        return 0;
    int i = 0;
    for (auto it = list->begin(); it != list->end(); ++it) {
        if (*it == p)
            return i;
        i++;
    }
    return 0;
}
int UnitExSkillGiveListMixElemScene::getElemIndex(UserUnitInfo* p)
{
    return indexOfUnit(UserState::shared()->getUserUnitList(), p);
}
static inline int unitIndex(cocos2d::CCMutableArray<UserUnitInfo*>* ul, UserUnitInfo* u)
{
    int k = 0;
    for (auto it = ul->begin(); it != ul->end(); ++it) {
        if (*it == u) return k;
        k++;
    }
    return 0;
}
void UnitExSkillGiveListMixElemScene::setCountBadge()
{
    clearCountBadge(5);
    LayoutCache* thum = m_208->getObject("unit_thum");
    LayoutCache* bg = m_208->getObject("back_ground");
    for (unsigned int i = 0; i < m_358->count(); i++) {
        UserUnitInfo* u = m_358->getObjectAtIndex(i);
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        std::string mk = key + "mask";
        setUnitMaskVisible(mk, false);
    }
    int n = getDispUnitCount();
    for (int i = 0; i < n; i++) {
        float x = thum->getX();
        float y = thum->getY();
        float bh = bg->getHeight();
        float w = thum->getWidth();
        float h = thum->getHeight();
        float fi = (float)i;
        float py = y + (bh + 5.0f) * fi;
        unsigned int idx = m_3ac * 1000 + i - 1000;
        if (idx >= m_358->count()) return;
        UserUnitInfo* u = m_358->getObjectAtIndex(idx);
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        cocos2d::CCMutableArray<UserUnitInfo*>* ul = UserState::shared()->getUserUnitList();
        if (ul->containsObject(u)) {
            int id = unitIndex(UserState::shared()->getUserUnitList(), u);
            if (m_40c != 1) UnitExSkillGiveListBaseScene::setCountBadge(x, py, w, h, id + 1);
            setUnitMaskVisible(key, false);
        } else {
            int mask = getMaskFlg(idx);
            std::string mk = key + "mask";
            setUnitMaskVisible(mk, mask & 1);
        }
    }
}
void UnitExSkillGiveListMixElemScene::setCountBadge(float a, float b, float c, float d, int e)
{
    if (m_40c != 1)
        UnitExSkillGiveListBaseScene::setCountBadge(a, b, c, d, e);
}
bool UnitExSkillGiveListMixElemScene::getMaskFlg(int idx)
{
    UserUnitInfo* u = nullptr;
    cocos2d::CCMutableArray<UserUnitInfo*>* list = m_358;
    if ((unsigned int)idx < list->count())
        u = list->getObjectAtIndex(idx);
    int res = checkPermitSell(u);
    if (!isUseElemUnit(u) || (res = (res != 0), !mixExtraSkillGiveCheck(u)))
        res = 1;
    return res | ((int)UserState::shared()->getUserUnitList()->count() > 4);
}
int UnitExSkillGiveListMixElemScene::getMaxSellUnit() { return 5; }
