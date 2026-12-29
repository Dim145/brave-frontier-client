// UnitSellTopScene2: functions in the order of the library
#include "UnitSellTopScene2.hpp"
#include "BaseScene.hpp"
#include "BitmapLabel.hpp"
#include "CommonUtils.hpp"
#include "ConnectRequestList.hpp"
#include "DefineMst.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "GuildRaidInfo.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "ParamList.hpp"
#include "PartyEditTopScene2.hpp"
#include "RaidInfo.hpp"
#include "ScrlLayer.hpp"
#include "ScrollablePopupScene.hpp"
#include "SpriteButton.hpp"
#include "StringLabel.hpp"
#include "StringLabelList.hpp"
#include "UICacheList.hpp"
#include "UnitCacheList.hpp"
#include "UnitDetailUserUnitScene.hpp"
#include "UnitExSkillGiveListMixElemScene.hpp"
#include "UnitExSkillGiveListSellScene.hpp"
#include "UnitExtMst.hpp"
#include "UnitExtMstList.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitSellRequest.hpp"
#include "UnitStatusInfo.hpp"
#include "UnitTypeMst.hpp"
#include "UnitTypeMstList.hpp"
#include "UserFontSetting.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitDbbInfoList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
#include "Utils.hpp"
#include <cstring>
using namespace cocos2d;

UnitSellTopScene2::UnitSellTopScene2() : UnitListBaseScene("UnitSellTopScene2")
{
    m_408 = 3;
    m_3f0 = false;
    m_3f8 = new cocos2d::CCMutableArray<UserUnitInfo*>();
    m_410 = 0;
    UserState::shared()->removeAllUserUnitList();
    m_40c = 0;
    m_40e = false;
    m_3f1 = false;
    m_430 = 0;
    m_418 = false;
    m_3e8 = 0;
    m_41c = 0x29;
    memset(&m_420, 0, 16);
}
UnitSellTopScene2::~UnitSellTopScene2()
{
    m_3f8->release();
}
void UnitSellTopScene2::initConnect() { m_170 &= 4294963199; }
void UnitSellTopScene2::downloadFiles() { m_170 &= 4294959103; }
void UnitSellTopScene2::loadFiles() { m_170 &= 4294950911; }
void UnitSellTopScene2::initialize()
{
    m_394 = true;
    m_390 = m_338 * m_33c;
    if (UnitCacheList::shared()->isThumbnailSpriteEmpty())
        UnitCacheList::shared()->loadThumbnailSprite();
    setTickerMessage(std::string("UNIT_SELL"));
    loadLayout("layout_unit_sell_top2.csv");
    setupCountBadge(2, 99);
    sortUnitList();
    setPageNumMax();
    setLineNum();
    setScrlH();
    setPageChangeButton(2, 0x32c9, 0x32c8);
    setSellInfo();
    setUnitList(m_398, m_338 * m_33c);
    m_398 = m_338 * m_33c + m_398;
    setUnitList(m_39c, m_338 * 2);
    int rest = m_338;
    m_39c = m_39c - rest;
    setCountBadge();
    updateClearBtn();
}
int UnitSellTopScene2::getMaxSellUnit() { return 99; }
void UnitSellTopScene2::setSellInfo()
{
    GameLayer::shared()->clear(5);
    LayoutCache* frame = m_208->getObject("ope_info_frame");
    float fx = frame->getX();
    float fy = frame->getY();
    float foff = GameLayer::getOffsetY();
    {
        std::string gold = CommonUtils::IntToString(GameUtils::getSellGold(m_3f8));
        StringLabelList* sl = getCacheStringLabelList("sell_info", "mix_zell");
        if (!sl) {
            fy = fy + 13.0f - (float)(int)foff;
            fx += 311.0f;
            sl = GraphicUtils::drawStringSingleLineFixLineSpace(5, gold.c_str(), fx, fy, cocos2d::ccc3(255, 255, 255), 6, 9);
            setCacheStringLabelList("sell_info", "mix_zell", sl);
        }
        sl->changeString(gold.c_str(), false);
        sl->draw();
    }
    fx = frame->getX();
    fy = frame->getY();
    foff = GameLayer::getOffsetY();
    cocos2d::_ccColor3B color = GameScene::getSystemColor("WHITE_LABEL");
    {
        std::string cnt = CommonUtils::IntToString(m_3f8->count());
        StringLabelList* sl2 = getCacheStringLabelList("sell_info", "select_num");
        if (!sl2) {
            fy = fy + 31.0f - (float)(int)foff;
            fx += 311.0f;
            sl2 = GraphicUtils::drawStringSingleLineFixLineSpace(5, cnt.c_str(), fx, fy, color, 6, 9);
            setCacheStringLabelList("sell_info", "select_num", sl2);
        }
        sl2->changeString(cnt.c_str(), false);
        sl2->draw();
    }
    if (!m_3c4) {
        LayoutCache* unit = m_208->getObject("unit_num");
        float ux = unit->getX();
        float uy = unit->getY();
        float ty = uy + GameLayer::getOffsetY() * 0.5f;
        float uw = unit->getWidth();
        float uh = unit->getHeight();
        int count = UserUnitInfoList::shared()->getCount();
        GameUtils::drawPageLimitNumber(5, count, UserTeamInfo::shared()->getSumUnitCnt(), (int)ux, (int)ty, (int)uw, (int)uh);
    } else {
        LayoutCache* plate = m_208->getObject("plate_possession");
        float px = plate->getX();
        float py = plate->getY();
        float ty = py + GameLayer::getOffsetY() * 0.5f;
        float pw = plate->getWidth();
        float ph = plate->getHeight();
        int count = UserUnitInfoList::shared()->getCount();
        GameUtils::drawPageLimitNumber(5, count, UserTeamInfo::shared()->getSumUnitCnt(), (int)(px + 4.0f), (int)ty, (int)pw, (int)ph);
        setPageNumInfo(5, false);
    }
}
static inline int indexInList(cocos2d::CCMutableArray<UserUnitInfo*>* a, UserUnitInfo* u)
{
    int k = 0;
    for (auto it = a->begin(); it != a->end(); ++it) {
        if (*it == u)
            return k;
        k++;
    }
    return 0;
}
void UnitSellTopScene2::setCountBadge()
{
    clearCountBadge();
    LayoutCache* cache = m_208->getObject("unit_thum");
    int count = getDispUnitCount();
    if (count < 1)
        return;
    for (int i = 0; i < count; i++) {
        float x = cache->getX();
        int cols = m_338;
        float w = cache->getWidth();
        float y = cache->getY();
        int rows = m_338;
        float h = cache->getHeight();
        float w2 = cache->getWidth();
        float h2 = cache->getHeight();
        float dy = (h + 8.0f) * (float)(i / rows);
        float dx = (w + 11.0f) * (float)(i % cols);
        int idx = m_3ac * 1000 + i - 1000;
        if ((unsigned)idx >= m_358->count())
            return;
        UserUnitInfo* u = m_358->getObjectAtIndex(idx);
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        float bx = x + dx;
        float by = y + dy;
        if (m_3f8->containsObject(u)) {
            setCountBadge(bx, by, w2, h2, indexInList(m_3f8, u) + 1);
        } else {
            std::string mask = key + "mask";
            bool permit = checkPermitSell(u) != 0;
            bool flag;
            if (m_3f8->count() < 99)
                flag = permit;
            else if (m_3f8->containsObject(u))
                flag = permit;
            else
                flag = true;
            setupMask(2, mask, bx, by, flag);
        }
    }
}
void UnitSellTopScene2::updateClearBtn()
{
    if (m_420 && m_428) {
        if (m_3f8->count()) {
            m_420->setIsVisible(true);
            m_420->setTouchEnable(true);
            m_428->setIsVisible(false);
            m_428->setTouchEnable(false);
        } else {
            m_420->setIsVisible(false);
            m_420->setTouchEnable(false);
            m_428->setIsVisible(true);
            m_428->setTouchEnable(true);
        }
    }
}
void UnitSellTopScene2::setCountBadge(float a, float b, float c, float d, int n)
{
    std::string key = CommonUtils::IntToString(n);
    std::string name = "cnt_base";
    GameSprite* sprite = getCacheSprite(name, key);
    if (!sprite) {
        if (n <= 9) {
            sprite = GameSprite::init(BaseScene::getTextureForResource("badge_01.png"));
        } else {
            sprite = GameSprite::init(BaseScene::getTextureForResource("badge_02.png"));
        }
        setCacheSprite(name, key, sprite);
        sprite->setScale(0.8f);
    }
    sprite->setVisible(true);
    GameLayer::shared()->reEntry(2, 100, sprite);

    std::string cntNum = "cnt_num";
    BitmapLabel* label = getCacheBitmapLabel(cntNum, key);
    if (!label) {
        label = BitmapLabel::init(key.c_str(), "num32_font.fnt");
        label->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        setCacheBitmapLabel(cntNum, key, label);
    }
    label->setVisible(true);
    GameLayer::shared()->reEntry(2, 100, label);
    GameUtils::setCntBadge(2, a, b, c, d, sprite, label);
    float py = label->getPositionY();
    if (n < 10)
        label->setPositionY(py - 2.0f);
    else
        label->setPositionY(py - 1.5f);
    label->setScale(0.6f);
}
void UnitSellTopScene2::clearCountBadge()
{
    for (int i = 1; i < 100; i++) {
        std::string idx = CommonUtils::IntToString(i);
        GameSprite* sprite = getCacheSprite("cnt_base", idx);
        if (sprite)
            sprite->setVisible(false);
        BitmapLabel* label = getCacheBitmapLabel("cnt_num", idx);
        if (label)
            label->setVisible(false);
    }
}
void UnitSellTopScene2::setLayoutControl(LayoutControl* ctrl)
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
            GameUtils::drawPageLimitNumber(5, cnt, team, (int)(x + 4.0f), (int)y, (int)w, (int)h);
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
            GameUtils::drawPageLimitNumber(5, cnt, team, (int)x, (int)y, (int)w, (int)h);
        }
    }
}
void UnitSellTopScene2::onSceneVisible() {
    UnitListBaseScene::onSceneVisible(0x13c);
    if (!(UserSortInfo::shared()->getFilterState2() >> 8 & 1)) {
        UnitExSkillGiveListSellScene* scene = new UnitExSkillGiveListSellScene();
        GameScene::changeStepScene(scene);
        return;
    }
    m_178 &= ~8;
    m_230 |= 3;
    if (m_418) {
        GameScene::setHeader(0);
        GameScene::slideInHeader();
        GameScene::slideInFooter();
        int y = (int)(423.0f - GameLayer::getOffsetY());
        GameScene::removeMask();
        float fy = (float)y;
        float fw = (float)BaseScene::getScreenWidth();
        float fh = (float)BaseScene::getScreenHeight();
        GameScene::setMask(0x41, 0.0f, fy, fw, fh);
        GameLayer::shared()->getLayer(0x41)->setActive(false);
        float oy = GameLayer::getOffsetY();
        float ow = (float)BaseScene::getScreenWidth();
        float oh = (float)BaseScene::getScreenHeight();
        GameScene::setMask(1, 0.0f, oy, ow, oh);
    }
    if (!m_418) {
        GameScene::setHeader();
        GameScene::setFooter();
        GameScene::slideInHeader();
        GameScene::slideInFooter();
        GameScene::removeMask();
        GameLayer::shared()->getLayer(0x41)->setActive(true);
    }
    GameScene::setLongTouchEnable(true);
    m_3a4 = -1;
    cocos2d::CCMutableArray<GameSprite*>* stopList = GameScene::getStopAnimeList();
    GameUtils::resetAnimeFlashing(stopList, GameScene::getFlashAnimeList());
    GameLayer::shared()->setActive(2, true);
    GameScene::slideInHeader();
    GameScene::slideInFooter();
    UnitListBaseScene::clearVisibleUIList();
    UnitListBaseScene::removeAllExSkillGive(2);
    GameScene::setTickerMessage("UNIT_SELL");
    UnitSellTopScene2::allUnitMskClear();
    if (!(m_170 & 1)) {
        GameLayer::shared()->clearWork();
        return;
    }
    UnitListBaseScene::onSceneVisibleResetUnit(2);
    UnitListBaseScene::onSceneVisibleResetParam(2, 4, 5, 0x63);
    UnitListBaseScene::onSceneVisibleResetScroll(2);
    UnitListBaseScene::onSceneVisibleLoadUnit(2);
    UnitSellTopScene2::setSellInfo();
    UnitSellTopScene2::setCountBadge();
    UnitSellTopScene2::updateClearBtn();
    UnitListBaseScene::onSceneVisibleEnd();
}
long long UserSortInfo::getFilterState2();
void* UnitSellTopScene2::checkFilterElgifDetail() {
    return (void*)(UserSortInfo::shared()->getFilterState2() >> 8 & 1);
}
void UnitSellTopScene2::allUnitMskClear()
{
    for (unsigned int i = 0; i < m_358->count(); i++) {
        UserUnitInfo* u = m_358->getObjectAtIndex(i);
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        std::string name = key + "mask";
        setUnitMaskVisible(name, false);
    }
}
void UnitSellTopScene2::onSceneInvisible() {
    UnitListBaseScene::onSceneInvisible();
    GameLayer::shared()->clearWork();
    createConnectRequestList();
}
void UnitSellTopScene2::createConnectRequestList() {
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    int n = list->count();
    if (n >= 1) {
        UnitSellRequest* req = nullptr;
        bool sent = false;
        for (unsigned int i = 0; i < (unsigned int)n; i++) {
            UserUnitInfo* u = list->getObjectAtIndex(i);
            if (i % 99 == 0) {
                req = new UnitSellRequest();
                ConnectRequestList::shared()->addObject(req, false);
                sent = true;
            }
            req->addResult(u);
        }
        if (sent) {
            Utils::trackEvent("Unit", "Sell", 0);
        }
    }
}
void UnitSellTopScene2::initSubHeader()
{
    setSubHeader(getText("UNIT_SELL_TOP_PAGE_TITLE"));
    LayoutCache* cache = m_208->getObject("sort_cap");
    float x = cache->getX();
    float y = cache->getY();
    float oy = GameLayer::getOffsetY();
    float w = cache->getWidth();
    float h = cache->getHeight();
    int fs = cache->getFontSize();
    float lh = 0.0f;
    {
        std::string text = getText("SORT_CAP");
        y += oy * 0.5f;
        float fsf = (float)fs;
        GraphicUtils::drawString(58, std::string(text.c_str()), x, y, w, h, cocos2d::ccc3(0xff, 0xff, 0xff), 4, (int)fsf, 1, false, true);
        std::string font = UserFontSetting::shared()->getActiveFont();
        StringLabel* label = StringLabel::init(text.c_str(), 0.0f, 0.0f, 0.0f, 0.0f, cocos2d::ccc3(0, 0, 0), 1, font.c_str(), (int)fsf);
        lh = label->getContentSize().width;
        x += lh;
        x += 5.0f;
    }
    cache = m_208->getObject("sort_type");
    if (x == 0.0f)
        x = cache->getX();
    y = cache->getY();
    float oy2 = GameLayer::getOffsetY();
    w = cache->getWidth();
    h = cache->getHeight();
    int fs2 = cache->getFontSize();
    y += oy2 * 0.5f;
    float fsf2 = (float)fs2;
    std::string sortStr = getSortUnitLabelStr(UserState::shared()->getUnitSortID());
    m_350 = GraphicUtils::drawString(58, std::string(sortStr.c_str()), x, y, w, h, cocos2d::ccc3(0xeb, 0xcb, 0x74), 4, (int)fsf2, 1, false);
    changeSortLabel();
    setFilterBtn(4, 0x2ee0);
    setPageNumInfo(5, false);
    setInfoFrame();
}
void UnitSellTopScene2::setInfoFrame()
{
    LayoutCache* lc = m_208->getObject("ope_info_frame");
    int ix = (int)lc->getX();
    int iy = (int)lc->getY();
    float off = GameLayer::getOffsetY();
    int jy = iy - off;
    GameSprite* plate = GameSprite::init(CommonUtils::getTextureForResource("unit_common_plate.png"));
    float sx = (float)ix;
    float sy = (float)jy;
    plate->setPosition(sx, sy);
    GameLayer::shared()->addChild(4, plate);
    GraphicUtils::drawString(4, std::string(getText("SELL_ZEL")).c_str(), sx + 235.0f, sy + 13.5f, GameScene::getSystemColor("INFO_LABEL"), 5, 10);
    SpriteButton::initForChangeSprite(4, sx + 109.0f, sy + 2.5f, 5000009,
        BaseScene::getTextureForResource("sub_m_btn1.png"), BaseScene::getTextureForResource("sell_btn_label1.png"),
        BaseScene::getTextureForResource("sub_m_btn2.png"), BaseScene::getTextureForResource("sell_btn_label2.png"));
    m_420 = SpriteButton::initForChangeSprite(4, sx + 6.5f, sy + 6.5f, 5000010,
        BaseScene::getTextureForResource("sub_s_r_btn1.png"), BaseScene::getTextureForResource("selection_clear_btn_label1.png"),
        BaseScene::getTextureForResource("sub_s_r_btn2.png"), BaseScene::getTextureForResource("selection_clear_btn_label2.png"));
    m_420->setVisible(false);
    m_420->setTouchEnable(false);
    setCacheSpriteButton("clear_key", "clear_name", m_420);
    m_428 = SpriteButton::initForChangeSprite(4, sx + 6.5f, sy + 6.5f, 5000011,
        BaseScene::getTextureForResource("sub_s_r_btn1.png"), BaseScene::getTextureForResource("sub_s_r_btn_select_label1.png"),
        BaseScene::getTextureForResource("sub_s_r_btn2.png"), BaseScene::getTextureForResource("sub_s_r_btn_select_label2.png"));
    setCacheSpriteButton("all_select_key", "all_select_name", m_420);
}
static inline bool hasExtStatus(cocos2d::CCMutableArray<UserUnitInfo*>* const& list)
{
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (u->getExtHp() || u->getExtAtk() || u->getExtDef() || u->getExtHeal())
            return true;
    }
    return false;
}
void UnitSellTopScene2::updateEvent()
{
    UnitListBaseScene::updateEvent();
    if (m_3e8 == 1) {
        int sellGold = 0;
        if (m_3f8)
            sellGold = GameUtils::getSellGold(m_3f8);
        unsigned int zel = UserTeamInfo::shared()->getZel() + sellGold;
        if (DefineMst::shared()->getMaxZel() < zel)
            changeConfirmScene(12, getText("UNIT_SELL_ZEL_OVER"));
        else
            m_3e8 = 2;
    }
    if (m_3e8 == 2) {
        if (sellUnitRareCheck() || hasExtStatus(m_3f8) || sellUnitDoubleSphereCheck())
            setSellUnitConfirm();
        else
            m_3e8 = 3;
    }
    if (m_3e8 == 3) {
        if (sellUnitExSkillCheck())
            changeConfirmScene(10, getText("UNIT_SELL_EX_SKILL"));
        else
            m_3e8 = 4;
    }
    if (m_3e8 == 4) {
        if (sellUnitNaviCheck()) {
            const std::string& title = getText("NAVI_UNIT_SELL_CONFIRM_TITLE");
            changeConfirmScene(11, title, getText("NAVI_UNIT_SELL_CONFIRM"), true);
        } else {
            m_3e8 = 5;
        }
    }
    if (m_3e8 == 5) {
        std::string list;
        int sum = 0;
        for (unsigned int i = 0; i < m_3f8->count(); i++) {
            UserUnitInfo* item = m_3f8->getObjectAtIndex(i);
            UnitMst* mst = UnitMstList::shared()->getObject(item->getUnitID());
            if (!mst)
                continue;
            UnitTypeMst* typeMst = UnitTypeMstList::shared()->getObject(item->getUnitTypeID());
            std::string name = typeMst->getUnitTypeName();
            std::string level = getText("LV") + ". " + CommonUtils::IntToString(item->getUnitLv());
            list += cocos2d::CCString::createWithFormat("- [<color=0:255:0>%s</color>] [<color=255:165:0>%s</color>]", name.c_str(), level.c_str())->getCString();
            if (mst->getCautionType() == 1)
                list += cocos2d::CCString::createWithFormat(" <color=255:0:0>%s</color>", getText(mst->getUnitName()).c_str())->getCString();
            else
                list += cocos2d::CCString::createWithFormat(" %s", getText(mst->getUnitName()).c_str())->getCString();
            if (i < m_3f8->count() - 1)
                list += "<br>";
            sum += GameUtils::getSellGold(item);
        }
        std::string desc = cocos2d::CCString::createWithFormat(getText("SELL_UNIT_CONFIRM_DESC").c_str(), m_3f8->count(), sum)->getCString();
        ScrollablePopupScene* popup = new ScrollablePopupScene();
        popup->setParam(this, 1, getText("SELL_UNIT_CONFIRM_TITLE"), desc, list, getText("SELL_UNIT_FINE_PRINT"), 2, 6);
        pushScene(popup, false);
    }
    if (m_3f0) {
        ParamList::shared()->setValue("price", CommonUtils::IntToString(m_3ec));
        changeNoticeScene(0x4c4b4d, getText("UNIT_SELL_RESULT"), false, -1);
        m_3f0 = false;
    }
    int old = m_430;
    if (old - 1 >= 0) {
        m_430 = old - 1;
        if (old == 1)
            updateClearBtn();
    }
}
bool UnitSellTopScene2::sellUnitRareCheck() {
    for (unsigned int i = 0; i < m_3f8->count(); i++) {
        UserUnitInfo* u = m_3f8->getObjectAtIndex(i);
        UnitMst* m = UnitMstList::shared()->getObject(u->getUnitID());
        if (!m) {
            return false;
        }
        if (m->getRare() >= m_408 && m->getKind() != 3) {
            return true;
        }
    }
    return false;
}
bool UnitSellTopScene2::sellUnitStatusUpCheck() {
    for (unsigned int i = 0; i < m_3f8->count(); i++) {
        UserUnitInfo* u = m_3f8->getObjectAtIndex(i);
        if (u->getExtHp() || u->getExtAtk() || u->getExtDef() || u->getExtHeal()) {
            return true;
        }
    }
    return false;
}
bool UnitSellTopScene2::sellUnitDoubleSphereCheck() {
    for (unsigned int i = 0; i < m_3f8->count(); i++) {
        UserUnitInfo* u = m_3f8->getObjectAtIndex(i);
        std::string frame = u->getEquipItemFrameID2();
        if (frame.length() != 2 || frame != "-1") {
            return true;
        }
    }
    return false;
}
static inline bool hasSpecialUnit(UnitSellTopScene2* s) {
    for (unsigned int i = 0; i < s->m_3f8->count(); i++) {
        UserUnitInfo* u = s->m_3f8->getObjectAtIndex(i);
        if (u->getExtHp() || u->getExtAtk() || u->getExtDef() || u->getExtHeal()) {
            return true;
        }
    }
    return false;
}
void UnitSellTopScene2::setSellUnitConfirm() {
    if (sellUnitRareCheck()) {
        if (sellUnitDBBFuseCheck()) {
            ParamList::shared()->setValue("rare", m_408);
            changeConfirmScene(8, getText("UNIT_SELL_CONFIRM_RARE_STATUS_DBB_FUSED_UNIT"));
        }
        if (hasSpecialUnit(this)) {
            if (sellUnitDoubleSphereCheck() && sellUnitExSkillCheck()) {
                ParamList::shared()->setValue("rare", m_408);
                changeConfirmScene(8, getText("UNIT_SELL_CONFIRM_RARE_STATUS_SPHERE_EXSKILL"));
                return;
            }
        }
        if (sellUnitDoubleSphereCheck() && sellUnitExSkillCheck()) {
            ParamList::shared()->setValue("rare", m_408);
            changeConfirmScene(8, getText("UNIT_SELL_CONFIRM_RARE_SPHERE_EXSKILL"));
            return;
        }
        if (hasSpecialUnit(this)) {
            if (sellUnitExSkillCheck()) {
                ParamList::shared()->setValue("rare", m_408);
                changeConfirmScene(8, getText("UNIT_SELL_CONFIRM_RARE_STATUS_EXSKILL"));
                return;
            }
        }
        if (hasSpecialUnit(this)) {
            if (sellUnitDoubleSphereCheck()) {
                ParamList::shared()->setValue("rare", m_408);
                changeConfirmScene(8, getText("UNIT_SELL_CONFIRM_RARE_STATUS_SPHERE"));
                return;
            }
        }
        if (hasSpecialUnit(this)) {
            ParamList::shared()->setValue("rare", m_408);
            changeConfirmScene(5, getText("UNIT_SELL_CONFIRM_RARE_STATUS"));
            return;
        }
        if (sellUnitDoubleSphereCheck()) {
            ParamList::shared()->setValue("rare", m_408);
            changeConfirmScene(6, getText("UNIT_SELL_CONFIRM_RARE_SPHERE"));
            return;
        }
        if (hasSpecialUnit(this)) {
            if (sellUnitExSkillCheck()) {
                ParamList::shared()->setValue("rare", m_408);
                changeConfirmScene(8, getText("UNIT_SELL_CONFIRM_RARE_EXSKILL"));
                return;
            }
        }
    }
    if (hasSpecialUnit(this)) {
        if (sellUnitDoubleSphereCheck()) {
            changeConfirmScene(7, getText("UNIT_SELL_CONFIRM_STATUS_SPHERE"));
        } else {
            changeConfirmScene(3, getText("UNIT_SELL_CONFIRM_STATUS"));
        }
        return;
    }
    if (sellUnitDoubleSphereCheck()) {
        changeConfirmScene(4, getText("UNIT_SELL_CONFIRM_SPHERE"));
        return;
    }
    int n = getRareUnitCountInSellList();
    std::string msg;
    if (n >= 2) {
        msg = cocos2d::CCString::createWithFormat(getText("UNIT_SELL_CONFIRM_RARE_MULTIPLE").c_str(), n)->getCString();
    } else if (n == 1) {
        UserUnitInfo* u = nullptr;
        UnitMst* mst = nullptr;
        for (unsigned int i = 0; i < m_3f8->count(); i++) {
            UserUnitInfo* e = m_3f8->getObjectAtIndex(i);
            UnitMst* m = UnitMstList::shared()->getObject(e->getUnitID());
            if (m != nullptr && m->getRare() >= m_408) {
                u = e;
                mst = m;
                break;
            }
        }
        int lv = u->getUnitLv();
        UnitTypeMst* tm = UnitTypeMstList::shared()->getObject(u->getUnitTypeID());
        std::string tn = tm->getUnitTypeName();
        std::string un = mst->getUnitName();
        msg = cocos2d::CCString::createWithFormat(getText("UNIT_SELL_CONFIRM_RARE_SINGLE").c_str(), un.c_str(), tn.c_str(), lv)->getCString();
    } else {
        msg = getText("UNIT_SELL_CONFIRM_RARE");
    }
    ParamList::shared()->setValue("rare", m_408);
    changeConfirmScene(2, msg);
}
bool UnitSellTopScene2::sellUnitExSkillCheck() {
    for (unsigned int i = 0; i < m_3f8->count(); i++) {
        UserUnitInfo* u = m_3f8->getObjectAtIndex(i);
        bool r = false;
        {
            std::string skill = u->getExtraPassiveSkillID2();
            if (skill.length() != 0) {
                std::string skill2 = u->getExtraPassiveSkillID2();
                if (skill2.length() != 1 || skill2 != "0") {
                    r = true;
                }
            }
        }
        if (r) {
            return true;
        }
    }
    return false;
}
bool UnitSellTopScene2::sellUnitNaviCheck() {
    for (unsigned int i = 0; i < m_3f8->count(); i++) {
        UserUnitInfo* u = m_3f8->getObjectAtIndex(i);
        UnitMstList* ml = UnitMstList::shared();
        int caution = ml->getObject(u->getUnitID())->getCautionType();
        if (caution == 1) return true;
    }
    return false;
}
int UnitSellTopScene2::getMaskFlg(UserUnitInfo* u) {
    int permit = 0;
    if (checkPermitSell(u)) permit = 1;
    if (m_3f8->count() >= 99) {
        if (!m_3f8->containsObject(u)) return 1;
    }
    return permit;
}
static inline bool containsUnit(cocos2d::CCMutableArray<UserUnitInfo*>* list, UserUnitInfo* p) {
    if (!p) return false;
    for (auto it = list->begin(); it != list->end(); ++it)
        if (*it == p) return true;
    return false;
}
void UnitSellTopScene2::setUnitList(int first, int n)
{
    int total = first + n;
    if (total < 0)
        return;
    int cnt = getDispUnitCount();
    LayoutCache* layout0 = m_208->getObject("unit_thum");
    void* favNode = GameUtils::getFavUnitIconNode(this, 2, 50);
    if (m_378.size() < (size_t)(long)cnt)
        m_378.resize((long)cnt);
    if (n >= 1) {
        for (int i = first; i < total; i++) {
            if (i < 0)
                continue;
            if (i >= cnt)
                break;
            int idx = m_3ac * 1000 + i;
            int k = idx - 1000;
            if ((unsigned int)k >= m_358->count())
                break;
            UserUnitInfo* u = m_358->getObjectAtIndex(k);
            LayoutCache* layout = layout0;
            float px = layout->getX();
            int perRow = m_338;
            float pw = layout->getWidth();
            float py = layout->getY();
            int perRow2 = m_338;
            float ph = layout->getHeight();
            float pw2 = layout->getWidth();
            float ph2 = layout->getHeight();
            std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
            m_360.push_back(key);
            UnitListBaseScene::UnitSpriteBuffer buf = {};
            int c = i % perRow;
            int r = i / perRow2;
            px += (pw + 11.0f) * (float)c;
            py += (ph + 8.0f) * (float)r;
            setupUnitThumbnail(u, key, 2, idx, px, py, &buf);
            {
            std::string mask = key + "mask";
            bool canSell = checkPermitSell(u) != 0;
            bool flag = true;
            if (m_3f8->count() < 99)
                flag = canSell;
            else if (containsUnit(m_3f8, u))
                flag = canSell;
            setupMask(2, mask, px, py, flag);
            }
            int sortState = UserSortInfo::shared()->getSelectState1();
            bool skipParam = false;
            UnitExtMst* ext = UnitExtMstList::shared()->getObject(u->getUnitID());
            if (ext) {
                ext = UnitExtMstList::shared()->getObject(u->getUnitID());
                if (ext->isExtraSkillFlgGiveUnit() && sortState != 2) {
                    skipParam = true;
                    if (getUnitVisibleFlg(2, i))
                        createExSkillGive(2, u, i);
                }
            }
            if (!skipParam)
                GameUtils::setParamIcon(this, key, 2, u, sortState, px, py, pw2, ph2);
            GameUtils::setEquipSphereIcon(this, key, 2, u, px, py, pw2, ph2, 100,
                                          (GameSprite**)&buf.b, (GameSprite**)&buf.c);
            GameUtils::setAddExtraSkillIcon(this, key, 2, u, px, py, px, ph2, 100);
            if (GameUtils::isDeckUnit(u->getUserUnitID()))
                GameUtils::setPartyIcon(this, key, 2, px, py, GameUtils::isCurrentDeckUnit(u->getUserUnitID()));
            setupNewIcon(u, 2, key, px, py, pw2, ph2);
            GameUtils::setFavUnitIcon(this, key, u, (cocos2d::CCSpriteBatchNode*)favNode, (int)px, (int)py);
            m_210->setIsVisible(key, true);
            m_378[i] = buf;
            GameUtils::setDbbFusedIcon(this, key, 2, u, px, py, px, ph2, 100);
        }
    }
    setupRemoveFilterButton(2, 5000000, cnt);
    setupScrollBar(2, 4);
    UnitListBaseScene::updateUnitVisible(2);
}
void UnitSellTopScene2::sellCheckWindow() {
    if (sellUnitRareCheck()) {
        setSellUnitConfirm();
        return;
    }
    for (unsigned int i = 0; i < m_3f8->count(); i++) {
        UserUnitInfo* u = m_3f8->getObjectAtIndex(i);
        if (u->getExtHp() || u->getExtAtk() || u->getExtDef() || u->getExtHeal()) {
            setSellUnitConfirm();
            return;
        }
    }
    if (sellUnitDoubleSphereCheck()) {
        setSellUnitConfirm();
        return;
    }
    if (sellUnitNaviCheck()) {
        const std::string& title = getText("NAVI_UNIT_SELL_CONFIRM_TITLE");
        changeConfirmScene(1, title, getText("NAVI_UNIT_SELL_CONFIRM"), true);
        return;
    }
    changeConfirmScene(1, getText("UNIT_SELL_CONFIRM"));
}
void UnitSellTopScene2::setSellUnit(UserUnitInfo* u) {
    if (m_3f8->count() > 98) return;
    if (u != nullptr) {
        for (auto it = m_3f8->begin(); it != m_3f8->end(); ++it) {
            if (*it == u) return;
        }
    }
    UnitMstList* ml = UnitMstList::shared();
    UnitMst* mst = ml->getObject(u->getUnitID());
    int caution = mst->getCautionType();
    if (caution == 1) {
        m_410 = u;
        const std::string& title = getText("NAVI_UNIT_SELL_CHECK_TITLE");
        changeConfirmScene(9, title, getText("NAVI_UNIT_SELL_CHECK"), true);
        return;
    }
    m_3f8->addObject(u);
    setSellInfo();
}
void UnitSellTopScene2::removeSellUnit(UserUnitInfo* u)
{
    if (u) {
        m_3f8->removeObject(u);
    }
    setSellInfo();
}
bool UnitSellTopScene2::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchBegan(t, e);
    if (m_3c6) m_3c6 = false;
    if (isTouchObject(-2000, t)) {
        playCancelSe();
        int step = 0x136;
        if (m_418) {
            slideOutHeader();
            step = m_41c;
        }
        changeStepScene(step);
    }
    if (isTouchObject(4, 12000, t)) {
        float py = 0.0f;
        py += 423.0f - GameLayer::getOffsetY();
        int y = (int)py;
        float fy = (float)y;
        float sw = (float)getScreenWidth();
        float sh = (float)getScreenHeight();
        GameScene::setMask(0x41, 0.0f, fy, sw, sh);
        GameLayer::shared()->getLayer(0x41)->setActive(false);
        pushSortScene(2, 5, 0x13c);
        return true;
    }
    if (isTouchObject(4, 0x4c4b49, t)) {
        playOkSe();
        if (m_3f8->count() != 0) {
            cocos2d::CCMutableArray<UserUnitInfo*>* all = UserUnitInfoList::shared()->get();
            if (all->count() != m_3f8->count()) {
                m_3e8 = 1;
                return true;
            }
            const std::string& text = getText("UNIT_SELL_ALL_EXCEPT_SUMMONER");
            changeNoticeScene(0x4c4b4c, text, true, -1);
        } else {
            const std::string& text = getText("UNIT_SELL_NOT_SELECT");
            changeNoticeScene(0x4c4b4c, text, true, -1);
        }
    }
    if (m_430 <= 0) {
        if (isTouchObject(4, 0x4c4b4a, t)) {
            playCancelSe();
            m_3f8->removeAllObjects();
            setSellInfo();
            clearCountBadge();
            setUnitList(m_390, 1);
            updateZellDisplay();
            allUnitMskClear();
            setCountBadge();
            m_430 = 15;
            return true;
        }
        if (isTouchObject(4, 0x4c4b4b, t)) {
            playOkSe();
            setSellListMax();
            updateZellDisplay();
            m_430 = 15;
            return true;
        }
    }
    isTouchCheckPageChange(t, 2);
    return true;
}
void UnitSellTopScene2::updateZellDisplay()
{
    StringLabelList* a = getCacheStringLabelList("sell_info", "mix_zell");
    a->setBaseFontSize(GameUtils::getSellGold(m_3f8) > 99999999 ? 8 : 9);
    getCacheStringLabelList("sell_info", "mix_zell")->changeString(CommonUtils::IntToString(GameUtils::getSellGold(m_3f8)), false);
    getCacheStringLabelList("sell_info", "mix_zell")->draw();
}
void UnitSellTopScene2::setSellListMax()
{
    m_3f8->removeAllObjects();
    for (unsigned int i = 0; i < m_358->count(); i++) {
        int idx = i + m_3ac * 1000 - 1000;
        if ((unsigned int)idx >= m_358->count())
            break;
        UserUnitInfo* u = m_358->getObjectAtIndex(idx);
        if (!checkPermitSell(u)) {
            m_3f8->addObject(u);
            if (m_3f8->count() == 99)
                break;
        }
    }
    setSellInfo();
    setCountBadge();
    if (sellUnitNaviCheck())
        changeConfirmScene(13, getText("NAVI_UNIT_SELL_CONFIRM_TITLE"), getText("NAVI_UNIT_SELL_CONFIRM"), true);
}
void UnitSellTopScene2::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchEnded(t, e);
    if (m_3c6)
        return;
    int idx = isTouchUnitThumbnail(t, 2);
    UserUnitInfo* u = nullptr;
    if (idx < 0) {
        bool inRect = GameUtils::isTouchRect(t, m_208->getObject("scroll_area"));
        if (inRect) {
            if (isTouchObject(2, 0x4c4b40, t)) {
                if (UserSortInfo::shared()->isFilterUse())
                    pushRemoveFilter(this, 0x13c);
            }
        }
        return;
    }
    if ((unsigned int)idx < m_358->count())
        u = m_358->getObjectAtIndex(idx);
    int r = checkPermitSell(u);
    if (r) {
        playOkSe();
        createCanNotSellMessage(r);
        return;
    }
    if (!m_3f8->containsObject(u)) {
        playOkSe();
        setSellUnit(u);
    } else {
        playCancelSe();
        removeSellUnit(u);
    }
    setCountBadge();
    updateClearBtn();
    updateZellDisplay();
}
int UnitSellTopScene2::checkPermitSell(UserUnitInfo* u) {
    int ret = (u->getFavorite() == 1);
    if (GameUtils::isNormalDeckUnit(u->getUserUnitID())) ret |= 2;
    if (GameUtils::isArenaDeckUnit(u->getUserUnitID())) ret |= 4;
    if (GameUtils::isRaidDeckUnit(u->getUserUnitID())) ret |= 8;
    if (GameUtils::isGuildRaidDeckUnit(u->getUserUnitID())) ret |= 0x1000;
    if (GameUtils::isEp3DeckUnit(u->getUserUnitID())) ret ^= 0x10;
    if (GameUtils::isMultiDeckUnit(u->getUserUnitID())) ret ^= 0x20;
    size_t n = UserUnitDbbInfoList::shared()->isUnitBondedToAnotherUnit(u->getUserUnitID()).length();
    return n == 0 ? ret : (ret ^ 0x1001);
}
void UnitSellTopScene2::createCanNotSellMessage(int f)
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
void UnitSellTopScene2::confirmAnswerYes(int a)
{
    switch (a) {
    case 2:
        m_3e8 = 3;
        break;
    case 3:
        m_3e8 = 3;
        break;
    case 4:
        m_3e8 = 3;
        break;
    case 5:
        m_3e8 = 3;
        break;
    case 6:
        m_3e8 = 3;
        break;
    case 7:
        m_3e8 = 3;
        break;
    case 8:
        m_3e8 = 3;
        break;
    case 12:
        m_3e8 = 2;
        break;
    case 10:
        m_3e8 = 4;
        break;
    case 1:
        sellUnit();
        m_3e8 = 0;
        break;
    case 11:
        m_3e8 = 5;
        break;
    case 9:
        if (m_410)
            m_3f8->addObject(m_410);
        setSellInfo();
        break;
    default:
        break;
    }
}
void UnitSellTopScene2::sellUnit()
{
    if (m_3f8->count() == 0)
        return;
    m_3ec = 0;
    cocos2d::CCMutableArray<UnitMst*>* units = new cocos2d::CCMutableArray<UnitMst*>(m_3f8->count());
    for (unsigned int i = 0; i < m_3f8->count(); i++) {
        UserUnitInfo* u = m_3f8->getObjectAtIndex(i);
        int gold = GameUtils::getSellGold(u);
        UserTeamInfo::shared()->incZel(gold);
        m_3ec += gold;
        UserUnitInfoList::shared()->removeObject(u);
        UserState::shared()->addUserUnitList(u);
        UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
        if (mst)
            units->addObject(mst);
    }
    GameLayer::shared()->clear(5);
    m_3f8->removeAllObjects();
    sortUnitList();
    clearCountBadge();
    setUnitList(m_390, 0);
    setSellInfo();
    m_3f0 = true;
    updateHeader();
}
void UnitSellTopScene2::confirmAnswerNo(int id) {
    switch (id) {
        case 1:
            m_3e8 = 0;
            break;
        case 2:
            m_3e8 = 0;
            break;
        case 3:
            m_3e8 = 0;
            break;
        case 4:
            m_3e8 = 0;
            break;
        case 5:
            m_3e8 = 0;
            break;
        case 6:
            m_3e8 = 0;
            break;
        case 7:
            m_3e8 = 0;
            break;
        case 8:
            m_3e8 = 0;
            break;
        case 10:
            m_3e8 = 0;
            break;
        case 11:
            m_3e8 = 0;
            break;
        case 12:
            m_3e8 = 0;
            break;
        case 13: {
            cocos2d::CCMutableArray<UserUnitInfo*>* list = m_3f8;
            list->removeAllObjects();
            setSellInfo();
            clearCountBadge();
            setUnitList(m_390, 1);
            allUnitMskClear();
            break;
        }
        default:
            break;
    }
}
void UnitSellTopScene2::updateUnitVisible(int unitId, bool force)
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
        UnitListBaseScene::UnitSpriteBuffer it = m_378[i];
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
void UnitSellTopScene2::touchLong(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchLong(t, e);
    if (m_3c6) return;
    int idx = isTouchUnitThumbnail(t, 2);
    if (idx < 0) return;
    UserUnitInfo* u = m_358->getObjectAtIndex(idx);
    GameLayer::shared()->setActive(2, false);
    playOkSe();
    GameLayer::shared()->setTransParentNodeList(2);
    m_178 |= 4;
    UnitDetailUserUnitScene* scene = new UnitDetailUserUnitScene();
    UnitStatusInfo* info = new UnitStatusInfo(u, true);
    scene->setParams(this, info, 6, 1);
    scene->setNeedHeader(true);
    scene->setLowerLayerVisible(false);
    scene->setSendUnitList(m_358);
    pushScene(scene, true);
}
int UnitSellTopScene2::getRareUnitCountInSellList() {
    int cnt = 0;
    for (unsigned int i = 0; i < m_3f8->count(); i++) {
        UserUnitInfo* u = m_3f8->getObjectAtIndex(i);
        UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
        if (mst) {
            if (mst->getRare() >= m_408) cnt++;
        }
    }
    return cnt;
}
bool UnitSellTopScene2::sellUnitDBBFuseCheck() {
    for (unsigned int i = 0; i < m_3f8->count(); i++) {
        UserUnitInfo* u = m_3f8->getObjectAtIndex(i);
        if (!u) continue;
        if (UserUnitDbbInfoList::shared()->objectForKey(u->getUserUnitID())) return true;
    }
    return false;
}
void UnitSellTopScene2::raidRoomFlag(int a0) { m_418 = 1; m_41c = a0; }
