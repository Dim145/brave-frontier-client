// UnitDetailVirtuallyInfoScene: functions in the order of the library
#include "UnitDetailVirtuallyInfoScene.hpp"
#include "BaseScene.hpp"
#include "BitmapLabel.hpp"
#include "CommonUtils.hpp"
#include "ConnectRequestList.hpp"
#include "DefineMst.hpp"
#include "DrawUtils.hpp"
#include "FESkillMst.hpp"
#include "FESkillMstList.hpp"
#include "FeSkillGetRequest.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "MissionBattleCoinListScene.hpp"
#include "ParamList.hpp"
#include "ScrlLayer.hpp"
#include "ShopUseRequest.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "UnitDetailUserUnitScene.hpp"
#include "UnitFEGategoryMst.hpp"
#include "UnitFEGategoryMstList.hpp"
#include "UnitFESkillMst.hpp"
#include "UnitFESkillMstList.hpp"
#include "UnitFavoriteRequest.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoBase.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitDetailVirtuallyInfoScene::UnitDetailVirtuallyInfoScene() : GameScene(nullptr), m_3d8(nullptr)
{
    m_33c = false;
    m_358 = "";
    m_3c0 = "";
    m_340 = "";
    m_3b8 = 0;
    m_390 = 27;
    m_394 = 28;
    m_398 = 29;
    m_39c = 30;
    m_3bc = 0;
    m_3a0 = 31;
    m_3b4 = true;
    m_374 = false;
    m_375 = false;
    m_3ac = false;
    m_370 = 0;
    m_3a8 = 0;
    m_378.clear();
    m_3b0 = 0;
    m_338 = 0;
}
UnitDetailVirtuallyInfoScene::~UnitDetailVirtuallyInfoScene()
{
}
void UnitDetailVirtuallyInfoScene::drawDel()
{
    GameLayer::shared()->getLayer(m_394)->clearClip();
    removeScrollBar(m_394);
    useLayerclear();
}
void UnitDetailVirtuallyInfoScene::useLayerclear()
{
    GameLayer::shared()->clear(m_390);
    GameLayer::shared()->clear(m_394);
    GameLayer::shared()->clear(m_398);
    GameLayer::shared()->clear(m_39c);
    GameLayer::shared()->clear(m_3a0);
    GameLayer::shared()->clear(m_3a4);
}
void UnitDetailVirtuallyInfoScene::initConnect()
{
    m_170 &= ~0x1000;
    if (m_33c) {
        BaseRequest* id = ConnectRequestList::shared()->getObjectRequestID("2p9LHCNh");
        if (id) {
            m_170 |= 0x1000;
            ConnectRequestList::shared()->removeObject(id);
            UnitFavoriteRequest* r = new UnitFavoriteRequest();
            accessPhp(r);
        }
    }
}
void UnitDetailVirtuallyInfoScene::downloadFiles() { m_170 &= 4294959103; }
void UnitDetailVirtuallyInfoScene::loadFiles() { m_170 &= 4294950911; }
bool UnitDetailVirtuallyInfoScene::checkConnectResult()
{
    return !GameScene::checkResponseMessage();
}
void UnitDetailVirtuallyInfoScene::initialize()
{
    UnitFEGategoryMstList::shared()->sort();
    UnitFESkillMstList::shared()->sort();
    bool multi = UserState::shared()->isMultiPlayingFlg();
    int id = m_3a0;
    float base = m_3a8;
    float y = multi ? 58.0f : 83.0f;
    float x = multi ? 0.0f : -1.0f;
    const char* layout = multi ? "layout_multi_unitDeatilVirtuallyInfo.csv" : "layout_unitDeatilVirtuallyInfo.csv";
    setSubHeaderBackBtn(id, x, y + base, -0x1380);
    loadLayout(layout);
    drawUP();
}
void UnitDetailVirtuallyInfoScene::drawUP()
{
    GameLayer::shared()->clear(m_394);
    GameLayer::shared()->clear(m_398);
    GameLayer::shared()->clear(m_39c);
    GameLayer::shared()->clear(m_3a4);
    std::string key = "frameLight";
    delCacheKey(key);
    GameLayer::shared()->getLayer(m_394)->setActive(true);
    drawUI();
    drawList();
}
static inline bool pass1Match(const std::string& id) {
    switch (id.length()) {
    case 5: return id == "frame";
    case 9: return id == "filterBtn";
    case 7: return id == "spPoint" || id == "spTitle";
    case 11: return id == "scroll_bar1" || id == "scroll_bar2";
    case 12: return id == "scroll_area1" || id == "scroll_area2" || id == "separate_bar";
    }
    return false;
}
static inline bool pass2Match(const std::string& id) {
    switch (id.length()) {
    case 12: return id == "scroll_area1" || id == "scroll_area2";
    case 11: return id == "scroll_bar1" || id == "scroll_bar2";
    }
    return false;
}
static inline bool isScrollArea(const std::string& id) {
    return id.length() == 12 && (id == "scroll_area1" || id == "scroll_area2");
}
static inline bool pass4Match(const std::string& id) {
    switch (id.length()) {
    case 5: return id == "btnNo" || id == "btnOK";
    case 9: return id == "syswindow" || id == "textTitle";
    case 7: return id == "textMsg" || id == "textBar";
    case 8: return id == "textIcon";
    case 6: return id == "btnYes" || id == "textSp";
    }
    return false;
}
void UnitDetailVirtuallyInfoScene::setLayoutControl(LayoutControl* lc)
{
    float y = lc->getY();
    std::string id = lc->getCustomID();
    if (pass1Match(id)) {
        lc->setY(y + (float)m_3a8);
        if (pass2Match(id)) {
            lc->setHeight(lc->getHeight() - (float)m_3a8 + 0.0f);
        }
        if (isScrollArea(id)) {
            float yy = lc->getY();
            lc->setY(yy - GameLayer::getOffsetY() + 0.0f);
        }
    }
    if (pass4Match(id)) {
        lc->setY(y + (float)(m_3a8 / 2));
    }
    if (id.length() == 9 && id == "InfoFrame") {
        lc->setY(y - GameLayer::getOffsetY() + 0.0f);
    }
    m_208->addObject(lc);
}
void UnitDetailVirtuallyInfoScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    GameLayer::shared()->setActive(m_390, m_3a4, true);
    slideInHeader();
    if (!(m_170 & 1)) {
        useLayerclear();
        setBack();
    }
}
void UnitDetailVirtuallyInfoScene::setBack() {
    int tag = m_390;
    GraphicUtils::fillRect(tag, 0.0f, 0.0f, (float)BaseScene::getScreenWidth(),
                           (float)BaseScene::getScreenHeight(), cocos2d::ccc3(0, 0, 0));
    UnitMst* unit = UnitMstList::shared()->getObject(m_340);
    if (unit) {
        std::string detail = unit->getDetailImgPos(m_370);
        std::vector<std::string> parts = CommonUtils::split(detail, ",");
        float px = CommonUtils::StrToFloat(parts[0]);
        float py = CommonUtils::StrToFloat(parts[1]);
        float sw = CommonUtils::StrToFloat(parts[2]);
        float sh = CommonUtils::StrToFloat(parts[3]);
        cocos2d::CCTexture2D* tex = CommonUtils::getTextureForLocal(GameUtils::getUnitIllsImage(unit->getUnitID(), "full", m_370));
        if (tex) {
            GameSprite* s = GameSprite::init(tex);
            if (s) {
                px *= 0.5f;
                py *= 0.5f;
                sw *= 0.5f;
                sh *= 0.5f;
                s->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
                s->setPosition(px, py);
                s->setSize(sw, sh);
                GameLayer::shared()->addChild(m_390, s);
                GameSprite* bg = GraphicUtils::fillRect(m_390, 0.0f, 0.0f, (float)BaseScene::getScreenWidth(),
                                                        (float)BaseScene::getScreenHeight(), cocos2d::ccc3(0, 0, 0));
                if (bg) {
                    bg->setOpacity(200);
                    bg->_setZOrder(100);
                }
            }
        }
    }
}
void UnitDetailVirtuallyInfoScene::onSceneInvisible() {
    GameScene::onSceneInvisible();
    removeMask(std::string("UnitDetailVirtuallyInfoScene_skillGet"));
}
void UnitDetailVirtuallyInfoScene::initSubHeader() { m_3d8->initSubHeader(); }
void UnitDetailVirtuallyInfoScene::updateEvent() {
    switch (m_338) {
    case 0:
        if (m_3ac) {
            m_3ac = 0;
            GameLayer::shared()->getLayer(m_394)->setActive(false);
            MissionBattleCoinListScene* scene = new MissionBattleCoinListScene();
            scene->setParams(m_3a4);
            pushScene(scene, false);
        }
        break;
    case 1:
        { int n = m_3b8 - 1; m_3b8 = n; if (n > 0) break; }
        setFrameReaction(m_3bc, false);
        skillGetDialog();
        break;
    case 2: {
        updateHeader();
        cocos2d::CCPoint pos = GameLayer::shared()->getLayer(m_394)->getScrollPosition();
        drawUP();
        m_338 = 0;
        GameLayer::shared()->getLayer(m_394)->setScrollPosition(pos);
        break;
    }
    case 4:
        { int n = m_3b8 - 1; m_3b8 = n; if (n > 0) break; }
        GameLayer::shared()->clear(m_3a4);
        GameLayer::shared()->getLayer(m_394)->setActive(true);
        m_338 = 0;
        break;
    case 5: {
        { int n = m_3b8 - 1; m_3b8 = n; if (n > 0) break; }
        const int t[3] = {1, 2, 0};
        int idx = m_3b0;
        if (idx >= 0 && idx <= 2) m_3b0 = t[idx];
        drawUP();
        m_338 = 0;
        break;
    }
    default:
        break;
    }
}
void UnitDetailVirtuallyInfoScene::setFrameReaction(int id, bool flag) {
    std::string key = "frameLight";
    std::string idStr = CommonUtils::IntToString(id);
    GameSprite* s = getCacheSprite(key, idStr);
    if (s) {
        s->setOpacity(flag ? 255 : 0);
    }
}
static inline bool isErr(int a, int b) { return b && !a; }
void UnitDetailVirtuallyInfoScene::skillGetDialog()
{
    GameLayer::shared()->clear(m_3a4);
    std::string subBtn = "sub_m_btn";
    LayoutCache* btnYes = m_208->getObject("btnYes");
    LayoutCache* btnNo = m_208->getObject("btnNo");
    LayoutCache* btnOK = m_208->getObject("btnOK");
    LayoutCache* textTitle = m_208->getObject("textTitle");
    LayoutCache* textMsg = m_208->getObject("textMsg");
    LayoutCache* textBar = m_208->getObject("textBar");
    LayoutCache* textIcon = m_208->getObject("textIcon");
    FESkillMst* fe = FESkillMstList::shared()->getObjectFeID(m_3c0);
    UnitFESkillMst* ufe = UnitFESkillMstList::shared()->getObjectFeID(m_340, m_3c0);
    if (!fe || !ufe) {
        m_338 = 0;
        return;
    }
    GameScene::setMask(std::string("UnitDetailVirtuallyInfoScene_skillGet"), m_3a4, 0.0f, 0.0f,
                       (float)BaseScene::getScreenWidth(), (float)BaseScene::getScreenHeight(),
                       cocos2d::ccc3(0, 0, 0), -1);
    windowFrameSet(m_3a4);
    DrawUtils::setLineLayout(textBar, m_3a4, 1, 1);
    bool multi = UserState::shared()->isMultiPlayingFlg();
    int extra = multi ? 25 : 0;
    int ix = textIcon->getX();
    int iy = textIcon->getY() + 4.0f + extra;
    setCategoryIcon(CommonUtils::StrToInt(ufe->getCategoryID()), m_3a4, (float)ix, (float)iy, 1.5f);
    std::string name = fe->getFeSkillName();
    std::string desc = fe->getDescription();
    int fs = name.length() > 171 ? 9 : 12;
    DrawUtils::setLabelLayout(textTitle, m_3a4, name, 4, false, 0, extra, cocos2d::ccc3(255, 255, 255), fs);
    DrawUtils::setLabelLayout(textMsg, m_3a4, desc, 1, false, 0, 0, cocos2d::ccc3(255, 255, 255), 12);
    bool a = false;
    int b = 0;
    if (m_33c) {
        skillDialogTermComment();
        a = mySkillCheck(fe);
        b = skillTermCheck(ufe, fe);
    }
    if (m_375 && !(a | b)) {
        skillDialogSp();
        int px = btnYes->getX();
        int py = btnYes->getY();
        float fx = btnNo->getX();
        float fy = btnNo->getY();
        int nx = fx;
        int ny = fy;
        btnSet((float)px, (float)py, subBtn, std::string("sub_m_btn_release_label"), -0x36b0, m_3a4, 1.0f);
        btnSet((float)nx, (float)ny, subBtn, std::string("sub_m_btn_not_release_label"), -0x36b1, m_3a4, 1.0f);
    } else {
        if (m_375 && m_33c && isErr(a, b)) { skillDialogErrSp(); skillDialogErr(b); }
        int px = btnOK->getX();
        float py = btnOK->getY();
        btnSet((float)px, (float)(int)py, subBtn, std::string("ok_btn_label"), -0x36b2, m_3a4, 1.0f);
    }
    GameLayer::shared()->getLayer(m_394)->setActive(false);
    m_338 = 3;
}
void UnitDetailVirtuallyInfoScene::noticeOK(int a0) { GameScene::noticeOK(a0); }
void UnitDetailVirtuallyInfoScene::setParamsMy(UnitDetailUserUnitScene* scene, std::string name, int a, bool b, bool c, int d)
{
    m_3d8 = scene;
    m_358 = name;
    m_370 = a;
    m_375 = b;
    m_374 = c;
    UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_358);
    if (info) {
        m_340 = info->getUnitID();
    }
    m_390 = d + 1;
    m_394 = d + 2;
    m_398 = d + 3;
    m_39c = d + 4;
    m_3a0 = d + 5;
    m_3a4 = d + 6;
    if (m_3d8) {
        m_3a8 = m_3d8->getSubHeaderAddPosY();
    }
    m_33c = true;
}
static inline bool has(const std::string& s) { return s.length() > 0; }
void UnitDetailVirtuallyInfoScene::setParamsFriend(UnitDetailUserUnitScene* scene, std::string name, int a, std::string list, int b)
{
    m_3d8 = scene;
    m_340 = name;
    m_370 = a;
    if (has(list)) {
        m_378 = CommonUtils::parseList(list, ",");
    }
    m_390 = b + 1;
    m_394 = b + 2;
    m_398 = b + 3;
    m_39c = b + 4;
    m_3a0 = b + 5;
    m_3a4 = b + 6;
    if (m_3d8) {
        m_3a8 = m_3d8->getSubHeaderAddPosY();
    }
    m_33c = false;
}
void UnitDetailVirtuallyInfoScene::confirmAnswerYes(int id)
{
    if (id == -0x36b4) {
        m_3ac = true;
        slideOutFooter();
    } else if (id == -0x36b5) {
        resetConnect();
    }
}
void UnitDetailVirtuallyInfoScene::resetConnect()
{
    if (m_33c && has(m_358)) {
        m_170 |= 0x1000;
        UserState::shared()->setShopUseType(9);
        UserState* us = UserState::shared();
        us->setBravecoin(DefineMst::shared()->getResetFeSkillDiaCnt());
        UserState::shared()->setExtCnt(0);
        ShopUseRequest* req = new ShopUseRequest();
        req->setUserUnitID(m_358);
        accessPhp(req);
        m_338 = 2;
    }
}
void UnitDetailVirtuallyInfoScene::confirmAnswerNo(int a0) {  }
bool UnitDetailVirtuallyInfoScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchBegan(t, e);
    if (m_338 == 0) {
        if (isTouchObject(-0x1380, t)) return touchBackPressed();
        if (isTouchObject(-0x36b6, t)) {
            playOkSe();
            m_3b8 = 3;
            m_338 = 5;
        } else if (isTouchObject(-0x36b7, t)) {
            playOkSe();
            sceneMixMove();
        } else {
            std::string key = "scroll_area1";
            if (!(m_33c && m_375)) key = "scroll_area2";
            bool hit = GameUtils::isTouchRect(t, m_208->getObject(key));
            if (hit) {
                if (isTouchObject(-0x36b3, t)) {
                    playOkSe();
                    resetDialog();
                }
            }
        }
    } else if (m_338 == 3) {
        if (isTouchObject(-0x1380, t)) return touchBackPressed();
        if (isTouchObject(-0x36b0, t)) {
            playOkSe();
            feSkillGetConnect();
            return true;
        }
        if (isTouchObject(-0x36b1, t) || isTouchObject(-0x36b2, t)) {
            if (isTouchObject(-0x36b2, t)) {
                playOkSe();
            } else {
                playCancelSe();
            }
            m_3b4 = false;
            m_3b8 = 3;
            m_338 = 4;
        }
    }
    return true;
}
void UnitDetailVirtuallyInfoScene::sceneMixMove()
{
    if (m_33c && m_374) {
        m_178 |= 4;
        UserState::shared()->removeAllUserUnitList();
        UserState::shared()->setSelectUserUnitID(m_358);
        UserState::shared()->removeUserUnitList(m_358);
        UserState::shared()->setUnitMixElemPageNum(1);
        UserState::shared()->setUnitMixBasePageNum(1);
        changeStepScene(0x83);
    }
}
void UnitDetailVirtuallyInfoScene::resetDialog()
{
    if (m_33c) {
        if (UserTeamInfo::shared()->getBraveCoin() < DefineMst::shared()->getResetFeSkillDiaCnt()) {
            std::string title = getText("SHOP_SHORTAGE_BRAVECOIN_TITLE");
            std::string text = getText("SHOP_SHORTAGE_BRAVECOIN_TEXT");
            std::string label1 = "buy_coin_action_btn_label1.png";
            std::string label2 = "buy_coin_action_btn_label2.png";
            changeConfirmScene(-14004, title, text, true, label1, label2, std::string(), std::string());
        } else {
            std::string title = getText("UNIT_VIRTUALLY_RESET_TITLE");
            std::string text = getText("UNIT_VIRTUALLY_RESET_TEXT");
            ParamList::shared()->setValue("coin", DefineMst::shared()->getResetFeSkillDiaCnt());
            std::string yes1 = "yes_btn_label1.png";
            std::string yes2 = "yes_btn_label2.png";
            std::string no1 = "no_btn_label1.png";
            std::string no2 = "no_btn_label2.png";
            changeConfirmScene(-14005, title, text, true, yes1, yes2, no1, no2, true);
        }
    }
}
void UnitDetailVirtuallyInfoScene::feSkillGetConnect()
{
    if (m_33c && errorSkillGetCheck()) {
        UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_358);
        if (u) {
            m_170 |= 0x1000;
            FeSkillGetRequest* req = new FeSkillGetRequest();
            req->setParam(u->getUnitID(), u->getUserUnitID(), m_3c0);
            accessPhp(req);
            m_3c0 = "";
            m_338 = 2;
        }
    }
}
void UnitDetailVirtuallyInfoScene::touchMoved(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchMoved(a0, a1); }
void UnitDetailVirtuallyInfoScene::touchLong(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchLong(a0, a1); }
void UnitDetailVirtuallyInfoScene::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchEnded(t, e);
    if (m_3b4) {
        if (m_338 == 0 && !isTouchObject(-1826, t)) {
            touchSkill(t);
        }
    } else {
        m_3b4 = true;
    }
}
int UnitDetailVirtuallyInfoScene::touchSkill(cocos2d::CCTouch* touch)
{
    std::string scroll = "scroll_area1";
    if (!(m_33c && m_375)) scroll = "scroll_area2";
    bool rect = GameUtils::isTouchRect(touch, m_208->getObject(scroll));
    if (rect && m_33c) {
        UserUnitInfo* uu = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_358);
        if (uu) {
            std::string cat = uu->getUnitID();
            cocos2d::CCMutableArray<UnitFEGategoryMst*>* ids = UnitFEGategoryMstList::shared()->getUnitIDList(cat);
            if (ids && ids->count() != 0) {
                int idx = 0;
                for (unsigned int i = 0; i < ids->count(); i++) {
                    UnitFEGategoryMst* p = ids->getObjectAtIndex(i);
                    if (!p) continue;
                    std::string pc = p->getCategoryID();
                    cocos2d::CCMutableArray<UnitFESkillMst*>* skills = UnitFESkillMstList::shared()->getUnitCategoryIDList(cat, pc);
                    if (skills) for (unsigned int j = 0; j < skills->count(); j++) {
                        UnitFESkillMst* s = skills->getObjectAtIndex(j);
                        if (!s) continue;
                        bool frame = false;
                        bool hit = true;
                        if (!isTouchObject(idx - 13000, touch)) {
                            if (isTouchObject(idx - 12000, touch)) frame = true;
                            else hit = false;
                        }
                        if (hit) {
                        FESkillMst* fe = FESkillMstList::shared()->getObjectFeID(s->getFeSkillID());
                        if (fe) {
                            playOkSe();
                            m_3c0 = fe->getFeSkillID();
                            m_3bc = idx;
                            m_3b8 = 3;
                            if (frame) setFrameReaction(idx, true);
                            m_338 = 1;
                            return 1;
                        }
                        }
                        idx++;
                    }
                }
            }
        }
    }
    return 0;
}
bool UnitDetailVirtuallyInfoScene::touchBackPressed()
{
    if (m_338 == 0) {
        GameLayer::shared()->getLayer(m_394)->clearClip();
        removeScrollBar(m_394);
        useLayerclear();
        playCancelSe();
        popScene(false);
    } else if (m_338 == 3) {
        playCancelSe();
        m_3b4 = false;
        m_3b8 = 3;
        m_338 = 4;
    }
    return true;
}
void UnitDetailVirtuallyInfoScene::drawUI()
{
    if (!m_33c)
        return;
    UserUnitInfoList* list = UserUnitInfoList::shared();
    UserUnitInfo* u = list->getObjectWithUserUnitID(m_358);
    if (!u)
        return;
    filterBtnSet();
    if (!m_375)
        return;
    int fe = u->getFeBP();
    LayoutCache* title = m_208->getObject(std::string("spTitle"));
    LayoutCache* point = m_208->getObject(std::string("spPoint"));
    std::string txt = CommonUtils::IntToString(fe);
    DrawUtils::setImageLayout(title, std::string("plate_possession_sp.png"), m_39c, false, false, 0, 0);
    StringLabelList* sl = (StringLabelList*)DrawUtils::setLabelLayout(point, m_39c, txt, 2, false, 0, 0, cocos2d::ccc3(255, 255, 255), 12);
    sl->setShadowFlg(true);
    LayoutCache* frame = m_208->getObject(std::string("InfoFrame"));
    DrawUtils::setImageLayout(frame, std::string("unit_common_plate_strengthen.png"), m_39c, false, false, 0, 0);
    pointDraw();
    mixBtnSet();
}
static inline size_t lenOf(const std::string& s) { return s.length(); }
void UnitDetailVirtuallyInfoScene::drawList()
{
    LayoutCache* lc = m_208->getObject("frame");
    cocos2d::CCSpriteBatchNode* b1 = cocos2d::CCSpriteBatchNode::createWithTexture(getTextureForResource("category_name_plate.png"), 29);
    cocos2d::CCSpriteBatchNode* b2 = cocos2d::CCSpriteBatchNode::createWithTexture(getTextureForResource("strengthen_item_btn3.png"), 29);
    cocos2d::CCSpriteBatchNode* b3 = cocos2d::CCSpriteBatchNode::createWithTexture(getTextureForResource("strengthen_item_btn4.png"), 29);
    cocos2d::CCSpriteBatchNode* b4 = cocos2d::CCSpriteBatchNode::createWithTexture(getTextureForResource("strengthen_item_list_frame1.png"), 29);
    cocos2d::CCSpriteBatchNode* b5 = cocos2d::CCSpriteBatchNode::createWithTexture(getTextureForResource("strengthen_item_list_frame2.png"), 29);
    cocos2d::CCSpriteBatchNode* b6 = cocos2d::CCSpriteBatchNode::createWithTexture(getTextureForResource("strengthen_item_list_frame3.png"), 29);
    cocos2d::CCSpriteBatchNode* b7 = cocos2d::CCSpriteBatchNode::createWithTexture(getTextureForResource("strengthen_item_list_frame4.png"), 29);
    GameLayer::shared()->addChild(m_394, 0, b1);
    GameLayer::shared()->addChild(m_394, 2, b2);
    GameLayer::shared()->addChild(m_394, 2, b3);
    GameLayer::shared()->addChild(m_394, 1, b4);
    GameLayer::shared()->addChild(m_394, 1, b5);
    GameLayer::shared()->addChild(m_394, 1, b6);
    GameLayer::shared()->addChild(m_394, 1, b7);
    float px = lc->getX();
    float py = lc->getY();
    if (lenOf(m_340) != 0) {
    int total = 0;
    cocos2d::CCMutableArray<UnitFEGategoryMst*>* gl = UnitFEGategoryMstList::shared()->getUnitIDList(m_340);
    if (gl != nullptr && gl->count() != 0) {
        int n = 0;
        for (unsigned int i = 0; i < gl->count(); i++) {
            UnitFEGategoryMst* c = gl->getObjectAtIndex(i);
            if (c == nullptr) continue;
            std::string cat = c->getCategoryID();
            int kx = (int)(px + 5.0f);
            int ky = total + (int)(py - 14.0f);
            int r = categoryFrameDraw(cat, kx, ky, b1, b4, b5, b6, b7);
            cocos2d::CCMutableArray<UnitFESkillMst*>* skills = UnitFESkillMstList::shared()->getUnitCategoryIDList(m_340, cat);
            if (skills != nullptr && skills->count() != 0) {
                int sy = (int)(ky + 30.0f);
                for (unsigned int j = 0; j < skills->count(); j++) {
                    UnitFESkillMst* us = skills->getObjectAtIndex(j);
                    if (us == nullptr) continue;
                    do {
                        FESkillMst* sk = FESkillMstList::shared()->getObjectFeID(us->getFeSkillID());
                        if (sk == nullptr) break;
                        if (m_33c) {
                            bool b = mySkillCheck(sk);
                            if (m_3b0 != 0) {
                                if (m_3b0 == 1) {
                                    if (!b) break;
                                } else if (b | (m_3b0 != 2)) break;
                            }
                        } else {
                            if (!friendSkillCheck(sk)) break;
                        }
                        int show = 1;
                        if (m_33c) show = skillTermCheck(us, sk);
                        int bx = kx + 5;
                        std::string cid = us->getCategoryID();
                        setCategoryIcon(CommonUtils::StrToInt(cid), m_394, bx + 5.0f, sy + 14.0f, 1.5f);
                        std::string name = sk->getFeSkillName();
                        int fs = 12;
                        if (name.length() > 144) fs = 9;
                        cocos2d::ccColor3B col = cocos2d::ccc3(255, 255, 255);
                        if (show == 1) col = cocos2d::ccc3(255, 242, 0);
                        DrawUtils::setLabel(m_394, name, (int)(bx + 33.0f), (int)(sy + 6.0f), 202, 39, 4, false, col, fs, 10, false);
                        setFrameBtnIcon(m_394, (int)(bx + 250.0f), sy, show, n, sk, b2, b3);
                        DrawUtils::setRect(m_394, (int)(bx - 2.0f), (int)(sy - 1.0f), 301, 52, cocos2d::ccc3(0, 0, 0), 0, n - 12000);
                        std::string light = "frameLight";
                        std::string num = CommonUtils::IntToString(n);
                        if (getCacheSprite(light, num) == nullptr) {
                            GameSprite* sp = DrawUtils::setImage("strengthen_item_list_frame_light.png", m_394, false, false, (int)(bx - 11.0f), (int)(sy - 12.0f), 20);
                            sp->setOpacity(0);
                            setCacheSprite(light, num, sp);
                        }
                        sy = (int)(sy + 58.0f);
                    } while (0);
                    n++;
                }
            }
            total = r + total;
        }
    }
    int h = (int)(total + 50.0f);
    if (m_33c && m_375) {
        if (resetBtnSet((int)(lc->getY() + h - 55.0f))) h = (int)(h + 51.0f);
    }
    windowBar(h, 5);
    }
}
void UnitDetailVirtuallyInfoScene::filterBtnSet()
{
    if (!m_33c)
        return;
    LayoutCache* lc = m_208->getObject(std::string("filterBtn"));
    int ix = lc->getX();
    int iy = lc->getY();
    std::string name = "sub_square2_btn";
    std::string lbl = "";
    switch (m_3b0) {
    case 0:
        lbl = "sub_square2_btn_release_done_label";
        break;
    case 1:
        lbl = "sub_square2_btn_unreleased_label";
        break;
    case 2:
        lbl = "sub_square2_btn_all_label";
        break;
    }
    btnSet(ix, iy, name, lbl, -0x36b6, m_39c, 1.0f);
}
void UnitDetailVirtuallyInfoScene::pointDraw()
{
    UserUnitInfoList* list = UserUnitInfoList::shared();
    UserUnitInfo* u = list->getObjectWithUserUnitID(m_358);
    if (!u)
        return;
    int used = u->getFeUsedBP();
    int max = u->getFeMaxUsableBP();
    int fe = u->getFeBP();
    LayoutCache* c1 = m_208->getObject("frameData1");
    LayoutCache* c2 = m_208->getObject("frameData2");
    if (!c1 || !c2)
        return;
    int sum = fe + used;
    std::string useSp = "<color=255:165:0>" + getText("UNIT_VIRTUALLY_USE_SP") + "</color>";
    std::string getSp = "<color=255:165:0>" + getText("UNIT_VIRTUALLY_GET_SP") + "</color>";
    std::string usedText = CommonUtils::IntToString(used);
    std::string total = CommonUtils::IntToString(sum) + "/" + CommonUtils::IntToString(max);
    DrawUtils::setLabelLayout(c1, m_39c, useSp, 1, false, 8, (int)(0.0f + (3.0f - GameLayer::getOffsetY())), cocos2d::ccc3(255, 255, 255), 12);
    DrawUtils::setLabelLayout(c2, m_39c, getSp, 1, false, 8, (int)(0.0f + (2.0f - GameLayer::getOffsetY())), cocos2d::ccc3(255, 255, 255), 12);
    DrawUtils::setLabelLayout(c1, m_39c, usedText, 3, false, -3, (int)(0.0f + (3.0f - GameLayer::getOffsetY())), cocos2d::ccc3(255, 255, 255), 12);
    DrawUtils::setLabelLayout(c2, m_39c, total, 3, false, -3, (int)(0.0f + (1.0f - GameLayer::getOffsetY())), cocos2d::ccc3(255, 255, 255), 12);
}
void UnitDetailVirtuallyInfoScene::mixBtnSet()
{
    if (!m_33c || !m_374)
        return;
    LayoutCache* lc = m_208->getObject(std::string("mixbtn"));
    int ix = lc->getX();
    float py = lc->getY() - GameLayer::getOffsetY();
    float fy = 0.0f;
    fy += py;
    int iy = fy;
    std::string name = "sub_m_btn";
    std::string label = "sub_m_btn_strengthen_synthesis_label";
    btnSet(ix, iy, name, label, -0x36b7, m_39c, 1.0f);
}
int UnitDetailVirtuallyInfoScene::categoryFrameDraw(std::string s, int a, int b, cocos2d::CCSpriteBatchNode* p1, cocos2d::CCSpriteBatchNode* p2, cocos2d::CCSpriteBatchNode* p3, cocos2d::CCSpriteBatchNode* p4, cocos2d::CCSpriteBatchNode* p5)
{
    int count = getCategoryCount(s);
    if (count == 0) return 0;
    int v = CommonUtils::StrToInt(s);
    DrawUtils::setImageNodeRect(p1, cocos2d::CCRect(1.0f, (float)(v * 25 - 24), 167.0f, 25.0f), a + 1, b + 2);
    int acc = 0;
    for (int i = 0; i < count; i++) {
        cocos2d::CCSpriteBatchNode* node;
        if (count == 1) {
            node = p5;
        } else if (i == 0) {
            node = p2;
        } else {
            cocos2d::_ccColor3B col = {0xb5, 0x8c, 0x39};
            node = (i + 1 == count) ? p4 : p3;
            cocos2d::CCNode* rn = (cocos2d::CCNode*)DrawUtils::setRect(m_394, a + 2.0f, acc + b, 302, 2, col, 255, -1);
            rn->_setZOrder(10);
        }
        if (!node) continue;
        DrawUtils::setImageNode(node, false, a, acc + b);
        cocos2d::CCTexture2D* t = node->getTexture();
        if (!t) continue;
        float x1 = (float)(t->getPixelsHigh() >> 1) - 2.0f;
        float x2 = (float)t->getPixelsHigh() * 0.0f * 0.5f;
        acc = (int)((x1 + x2) + (float)acc);
    }
    return (int)((float)acc + 10.0f);
}
bool UnitDetailVirtuallyInfoScene::skillDrawCheck(FESkillMst* s)
{
    if (m_33c) {
        bool r = mySkillCheck(s);
        if (m_3b0 == 0) return true;
        if (m_3b0 == 1) {
            if (r) return true;
        } else if (!(r | (m_3b0 != 2))) {
            return true;
        }
    } else if (friendSkillCheck(s)) {
        return true;
    }
    return false;
}
int UnitDetailVirtuallyInfoScene::skillTermCheck(UnitFESkillMst* ufs, FESkillMst* fs)
{
    UserUnitInfo* uui = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_358);
    if (uui == 0) {
        return 3;
    }
    if (uui->isFeSkill(fs->getFeSkillID())) {
        return 1;
    }
    if (ufs != 0 && fs != 0) {
    if (ufs->isTermSkill()) {
        std::string ts = ufs->getTermSkill();
        std::vector<std::string> terms = CommonUtils::split(ts, "/");
        for (size_t i = 0; terms.size() > i; i++) {
            std::vector<std::string> kv = CommonUtils::split(terms[i], "@"); if (kv.size() >= 2) { if (CommonUtils::StrToInt(kv[0]) == 1) { std::string nm = kv[1]; if (!uui->isFeSkill(nm)) return 2; } kv.size(); }
        }
    }
    if (uui->getFeBP() >= fs->getNeedBP()) {
        int used = uui->getFeUsedBP();
        if (fs->getNeedBP() + used <= uui->getFeMaxUsableBP()) {
            return 0;
        }
    }
    }
    return 3;
}
void UnitDetailVirtuallyInfoScene::setCategoryIcon(int idx, int tag, float x, float y, float z)
{
    int n = idx - 1;
    int row = n / 6;
    int col = n % 6;
    int ry = row * 16;
    int cx = col * 16;
    GameSprite* spr = GameSprite::init(CommonUtils::getTextureForResource("sphere_icon_hexa.png"), cocos2d::CCRect(cx, ry, 16, 16));
    spr->setPosition(x, y);
    spr->setAnchorPoint(cocos2d::CCPoint(0, 1));
    spr->setScale(z);
    GameLayer::shared()->addChild(tag, 100, spr);
}
void UnitDetailVirtuallyInfoScene::setFrameBtnIcon(int a1, int a2, int a3, int a4, int a5, FESkillMst* sk, cocos2d::CCSpriteBatchNode* b1, cocos2d::CCSpriteBatchNode* b2)
{
    if (sk == 0) {
        return;
    }
    std::string num = CommonUtils::IntToString(sk->getNeedBP());
    cocos2d::CCSpriteBatchNode* node = b1;
    float fa3 = (float)a3;
    float fa2 = (float)a2;
    switch (a4) {
    case 0:
    case 3: {
        int px = (int)(fa2 - 10.0f);
        int py = (int)(fa3 + 4.0f);
        int tag = a5 - 13000;
        std::string btn1 = "sub_square1_btn1.png";
        std::string btn2 = "sub_square1_btn2.png";
        std::string lab1 = "sub_square1_btn_need_sp_label1.png";
        std::string lab2 = "sub_square1_btn_need_sp_label2.png";
        if (a4 == 3) {
            btn1.assign("sub_square1_g_btn1.png");
            btn2.assign("sub_square1_g_btn2.png");
        }
        float fx = (float)px;
        float fy = (float)py;
        cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(btn1);
        cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(lab1);
        cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(btn2);
        cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource(lab2);
        SpriteButton* sb = SpriteButton::initForChangeSprite(a1, fx, fy, tag, t1, t2, t3, t4);
        if (sb) {
            sb->_setZOrder(80);
            sb->setZorder(80);
        }
        BitmapLabel* lb = BitmapLabel::init(num.c_str(), "num32_font.fnt");
        if (lb) {
            int iy = (int)(fa3 + 29.0f);
            int ix = (int)(fa2 + 18.0f);
            lb->setPosition((float)ix, (float)iy);
            lb->setScale(0.8f);
            lb->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.0f));
            GameLayer::shared()->addChild(a1, 100, lb);
        }
        break;
    }
    case 1:
        DrawUtils::setImageNode(b1, false, (int)(fa2 - 4.0f), (int)(fa3 + 4.0f));
        break;
    case 2:
        DrawUtils::setImageNode(b2, false, (int)(fa2 - 4.0f), (int)(fa3 + 4.0f));
        break;
    default:
        break;
    }
    if (a4 == 1 || a4 == 2) {
        BitmapLabel* lb = BitmapLabel::init(num.c_str(), "num32_font.fnt");
        if (lb) {
            int iy = (int)(fa3 + 36.0f);
            int ix = (int)(fa2 + 18.0f);
            lb->setPosition((float)ix, (float)iy);
            lb->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.0f));
            lb->setScale(0.8f);
            GameLayer::shared()->addChild(a1, 100, lb);
        }
    }
}
bool UnitDetailVirtuallyInfoScene::resetBtnSet(int lv)
{
    UserUnitInfoList* list = UserUnitInfoList::shared();
    UserUnitInfo* u = list->getObjectWithUserUnitID(m_358);
    if (u == 0) return false;
    std::string a = "sub_m_r_btn";
    std::string lbl = "sub_m_r_btn_sp_reset_label";
    float fy = lv - 8;
    SpriteButton* btn = btnSet(4.0f, fy, a, lbl, -0x36b3, m_394, 1.0f);
    if (btn) {
        if (!u->getFeUsedBP()) btn->setIsEnable(false);
        return true;
    }
    return false;
}
void UnitDetailVirtuallyInfoScene::windowBar(int a, int b)
{
    ScrlLayer* layer = GameLayer::shared()->getLayer(m_394);
    LayoutCache* bar;
    LayoutCache* area;
    LayoutCache* clip;
    if (m_33c && m_375) {
        bar = m_208->getObject("scroll_bar1");
        area = m_208->getObject("scroll_area1");
        clip = m_208->getObject("scroll_area1");
    } else {
        bar = m_208->getObject("scroll_bar2");
        area = m_208->getObject("scroll_area2");
        clip = m_208->getObject("scroll_area2");
    }
    if (layer) {
        if (area->getHeight() < (float)a) {
            int ny = (int)((float)a - area->getHeight() + (float)b);
            setScrollBar(m_394, m_398, bar->getX(), bar->getY(), bar->getWidth(), bar->getHeight(), (float)ny);
            layer->setScrlArea(area->getX(), area->getY(), area->getWidth(), area->getHeight());
            layer->setClip(clip->getX(), clip->getY(), clip->getWidth(), clip->getHeight());
        } else {
            layer->clearClip();
            removeScrollBar(m_394);
        }
    }
}
int UnitDetailVirtuallyInfoScene::getCategoryCount(std::string cat)
{
    int n = 0;
    size_t len = lenOf(m_340);
    if (len != 0) {
        cocos2d::CCMutableArray<UnitFESkillMst*>* arr = UnitFESkillMstList::shared()->getUnitCategoryIDList(m_340, cat);
        if (arr && arr->count() != 0) {
            for (unsigned int i = 0; i < arr->count(); i++) {
                UnitFESkillMst* u = arr->getObjectAtIndex(i);
                if (!u) continue;
                FESkillMstList* fl = FESkillMstList::shared();
                FESkillMst* fe = fl->getObjectFeID(u->getFeSkillID());
                if (!fe) continue;
                bool ok;
                if (m_33c) {
                    bool r = mySkillCheck(fe);
                    int mode = m_3b0;
                    if (mode == 0) ok = true;
                    else if (mode == 1) ok = r;
                    else ok = !(r || mode != 2);
                } else {
                    ok = friendSkillCheck(fe);
                }
                if (ok) n++;
            }
        }
    }
    return n;
}
bool UnitDetailVirtuallyInfoScene::mySkillCheck(FESkillMst* mst)
{
    if (m_33c) {
        UserUnitInfoList* list = UserUnitInfoList::shared();
        UserUnitInfo* info = list->getObjectWithUserUnitID(m_358);
        if (info) {
            if (info->isFeSkill(mst->getFeSkillID())) return true;
        }
    }
    return false;
}
bool UnitDetailVirtuallyInfoScene::friendSkillCheck(FESkillMst* skill) {
    if (!m_33c) {
        for (size_t i = 0; m_378.size() > i; i++) {
            if (m_378[i] == skill->getFeSkillID()) return true;
        }
    }
    return false;
}
void UnitDetailVirtuallyInfoScene::windowFrameSet(int windowFrame)
{
    LayoutCache* base = m_208->getObject("syswindow");
    int width = base->getWidth();
    float height = base->getHeight();
    GameSprite* bg = GameUtils::setImage(base, windowFrame, "sys_win_base", 4, 4, 0);
    int ih = (int)height;
    int iw9 = width - 9;
    GameSprite* lineTop = GameUtils::setImage(base, windowFrame, "sys_win_line_top", 9, 0, 1);
    int ih9 = ih - 9;
    GameSprite* lineLeft = GameUtils::setImage(base, windowFrame, "sys_win_line_left", 0, 9, 1);
    GameSprite* lineRight = GameUtils::setImage(base, windowFrame, "sys_win_line_right", iw9, 9, 1);
    GameSprite* lineBottom = GameUtils::setImage(base, windowFrame, "sys_win_line_bottom", 9, ih9, 1);
    GameSprite* cornerLT = GameUtils::setImage(base, windowFrame, "sys_win_corner_lt", 0, 0, 2);
    float px = iw9 - 18.0f;
    float py = ih9 - 19.0f;
    GameSprite* cornerRT = GameUtils::setImage(base, windowFrame, "sys_win_corner_rt", iw9, 0, 2);
    GameSprite* cornerLB = GameUtils::setImage(base, windowFrame, "sys_win_corner_lb", 0, ih9, 2);
    int cx = px;
    int cy = py;
    GameSprite* cornerRB = GameUtils::setImage(base, windowFrame, "sys_win_corner_rb", iw9, ih9, 2);
    GameSprite* deco1 = GameUtils::setImage(base, windowFrame, "sys_win_deco_1", -3, -3, 5);
    GameSprite* deco2 = GameUtils::setImage(base, windowFrame, "sys_win_deco_2", cx, cy, 5);

    float fw = width;
    float fh = ih;
    bg->setSize(fw - 8.0f, fh - 8.0f);
    float tw = fw - 18.0f;
    lineTop->setSize(tw, 9.0f);
    lineLeft->setSize(9.0f, fh - 17.0f);
    lineRight->setSize(9.0f, fh - 17.0f);
    lineBottom->setSize(tw, 9.0f);
    cornerLT->setSize(9.0f, 9.0f);
    cornerRT->setSize(9.0f, 9.0f);
    cornerLB->setSize(9.0f, 9.0f);
    cornerRB->setSize(9.0f, 9.0f);
    deco1->setSize(30.5f, 31.5f);
    deco2->setSize(30.5f, 31.5f);
}
void UnitDetailVirtuallyInfoScene::skillDialogTermComment()
{
    LayoutCache* lc = m_208->getObject("textSp");
    std::string s;
    if (lc && lenOf(m_3c0) != 0) {
        UnitFESkillMst* skill = UnitFESkillMstList::shared()->getObjectFeID(m_340, m_3c0);
        if (skill) {
            std::string tc = skill->getTermComment();
            if (!tc.empty()) {
                s += getText("UNIT_VIRTUALLY_DIALOG_TERM1");
            } else {
                tc = getTermComment(skill);
                if (!tc.empty()) {
                    s += getText("UNIT_VIRTUALLY_DIALOG_TERM2");
                }
            }
            if (!tc.empty()) {
                s.append("<br>", 4);
                s += tc;
                DrawUtils::setLabelLayout(lc, m_3a4, s, 7, false, 0, -(lc->getHeight() + 19.0f), cocos2d::ccc3(255, 255, 0), 11);
            }
        }
    }
}
void UnitDetailVirtuallyInfoScene::skillDialogSp()
{
    int sw = CommonUtils::getScreenWidth();
    LayoutCache* lc = m_208->getObject("textSp");
    float ly = lc->getY();
    float lw = lc->getWidth();
    float lh = lc->getHeight();
    FESkillMst* fe = FESkillMstList::shared()->getObjectFeID(m_3c0);
    if (!fe)
        return;
    UserUnitInfo* uu = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_358);
    if (!uu)
        return;
    int bp = uu->getFeBP();
    int diff = bp - fe->getNeedBP();
    if (diff < 0)
        diff = 0;
    std::string t = CommonUtils::IntToString(bp) + " → " + CommonUtils::IntToString(diff);
    GameSprite* img = DrawUtils::setImage("possession_sp.png", m_3a4, true, false, 0, 0, 0);
    if (img) {
        cocos2d::_ccColor3B col = {0xff, 0x80, 0x40};
        StringLabelList* lab = DrawUtils::setLabel(m_3a4, t, 0, 0, (int)lw, (int)lh, 1, true, col, 12, 5, false);
        if (lab) {
            int yy = (int)((float)(int)ly - 7.0f);
            img->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            lab->setAnchorPoint(cocos2d::CCPoint(0.0f, 0.0f));
            int lwid = lab->getStringWidth();
            int iw = (float)((unsigned int)img->getTexture()->getPixelsWide() / 2);
            int wx = sw / 2 - (iw + 10 + lwid) / 2;
            img->setPosition((float)wx, (float)yy);
            lab->setPosition((float)(wx + iw + 10), (float)yy + 2.0f);
            lab->draw();
        }
    }
}
SpriteButton* UnitDetailVirtuallyInfoScene::btnSet(float x, float y, std::string n1, std::string n2, int e, int f, float g)
{
    std::string f1 = n1 + "1.png";
    std::string f2 = n1 + "2.png";
    std::string g1 = n2 + "1.png";
    std::string g2 = n2 + "2.png";
    GameSprite* s1 = nullptr;
    GameSprite* s2 = nullptr;
    if (n2 != "") {
        s1 = GameSprite::init(CommonUtils::getTextureForResource(g1.c_str()));
        s2 = GameSprite::init(CommonUtils::getTextureForResource(g2.c_str()));
        s1->setScale(g);
        s2->setScale(g);
    }
    GameSprite* t1 = GameSprite::init(CommonUtils::getTextureForResource(f1.c_str()));
    GameSprite* t2 = GameSprite::init(CommonUtils::getTextureForResource(f2.c_str()));
    t1->setScale(g);
    t2->setScale(g);
    SpriteButton* btn;
    if (n2 != "") {
        btn = SpriteButton::initForChangeSprite(f, x, y, e, t1, s1, t2, s2);
    } else {
        btn = SpriteButton::initForChangeSprite(f, x, y, e, t1, t2);
    }
    return btn;
}
void UnitDetailVirtuallyInfoScene::skillDialogErrSp()
{
    int scrW = CommonUtils::getScreenWidth();
    LayoutCache* lc = m_208->getObject("textSp");
    float ly = lc->getY();
    float lw = lc->getWidth();
    float lh = lc->getHeight();
    FESkillMst* skill = FESkillMstList::shared()->getObjectFeID(m_3c0);
    if (!skill) return;
    UserUnitInfo* uu = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_358);
    if (!uu) return;
    int userBP = uu->getFeBP();
    int needBP = skill->getNeedBP();
    std::string userBPStr = CommonUtils::IntToString(userBP);
    std::string needBPStr = CommonUtils::IntToString(needBP);
    GameSprite* spBP = (GameSprite*)DrawUtils::setImage("possession_sp.png", m_3a4, true, false, 0, 0, 0);
    GameSprite* spNeed = (GameSprite*)DrawUtils::setImage("need_sp.png", m_3a4, true, false, 0, 0, 0);
    if (spBP && spNeed) {
        ccColor3B col = userBP < needBP ? ccc3(255, 0, 0) : ccc3(255, 128, 64);
        int lblX = (int)lw;
        int lblY = (int)lh;
        StringLabelList* lbl1 = (StringLabelList*)DrawUtils::setLabel(m_3a4, userBPStr, 0, 0, lblX, lblY, 1, true, ccc3(255, 128, 64), 12, 5, false);
        StringLabelList* lbl2 = (StringLabelList*)DrawUtils::setLabel(m_3a4, needBPStr, 0, 0, lblX, lblY, 1, true, col, 12, 5, false);
        if (lbl1 && lbl2) {
            int py = (int)((float)(int)ly - 14.0f);
            spBP->setAnchorPoint(CCPoint(0, 1.0f));
            spNeed->setAnchorPoint(CCPoint(0, 1.0f));
            lbl1->setAnchorPoint(CCPoint(0, 0));
            lbl2->setAnchorPoint(CCPoint(0, 0));
            int wB = lbl1->getStringWidth();
            int wA = lbl2->getStringWidth();
            unsigned s1 = spBP->getTexture()->getPixelsWide();
            int w26 = (int)(float)(s1 / 2);
            unsigned s2 = spNeed->getTexture()->getPixelsWide();
            int h2 = (int)(float)(s2 / 2);
            int t = wB + wA + w26 + h2;
            int x27 = scrW / 2 - (t + 20) / 2;
            spBP->setPosition((float)x27, (float)py);
            int lx = w26 + x27 + 5;
            lbl1->setPosition((float)lx, (float)(py + 2));
            int nx = wB + lx + 10;
            spNeed->setPosition((float)nx, (float)py);
            lbl2->setPosition((float)(h2 + nx + 5), (float)(py + 2));
            lbl1->draw();
            lbl2->draw();
        }
    }
}
void UnitDetailVirtuallyInfoScene::skillDialogErr(int type) {
    LayoutCache* lc = m_208->getObject(std::string("textSp"));
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    std::string s = getText("UNIT_VIRTUALLY_GETERR_SP");
    if (type == 2) {
        s = getText("UNIT_VIRTUALLY_GETERR_TERM");
    }
    int ix = x;
    int iy = y;
    int iw = w;
    int ih = h;
    DrawUtils::setLabel(m_3a4, s, ix, iy + 5.0f, iw, ih, 2, true, cocos2d::ccc3(255, 0, 0), 12, 5, false);
}
std::string UnitDetailVirtuallyInfoScene::getTermComment(UnitFESkillMst* skill) {
    std::string result = "";
    if (skill->isTermSkill()) {
        std::string term = skill->getTermSkill();
        std::vector<std::string> parts = CommonUtils::split(term, "/");
        for (size_t i = 0; parts.size() > i; i++) {
            std::vector<std::string> kv = CommonUtils::split(parts[i], "@");
            if (kv.size() >= 2 && CommonUtils::StrToInt(kv[0]) == 1) {
                FESkillMst* f = (FESkillMst*)FESkillMstList::shared()->getObjectFeID(kv[1]);
                if (f) {
                    result.append(f->getFeSkillName());
                    result.append("<br>", 4);
                }
            }
        }
    }
    return result;
}
bool UnitDetailVirtuallyInfoScene::errorSkillGetCheck() {
    FESkillMst* skill = FESkillMstList::shared()->getObjectFeID(m_3c0);
    UnitFESkillMst* unitSkill = UnitFESkillMstList::shared()->getObjectFeID(m_340, m_3c0);
    int r = 0;
    if (skill && unitSkill) {
        r = skillTermCheck(unitSkill, skill);
        if (!r) return true;
    }
    std::string msg = getText("UNIT_VIRTUALLY_GETERR_SP");
    if (r == 2) msg = getText("UNIT_VIRTUALLY_GETERR_TERM");
    changeConfirmScene(-14008, "", msg, true, "ok_btn_label1.png", "ok_btn_label2.png", "", "", false);
    return false;
}
void UnitDetailVirtuallyInfoScene::mask(int v) {
    std::string tag = GameLayer::shared()->getNextMaskTag();
    float w = (float)BaseScene::getScreenWidth();
    float h = (float)BaseScene::getScreenHeight();
    GameScene::setMask(tag, v, 0.0f, 0.0f, w, h, cocos2d::_ccColor3B(), -1);
}
