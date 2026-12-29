// ShopFriendExtScene: functions in the order of the library
#include "ShopFriendExtScene.hpp"
#include "BaseScene.hpp"
#include "BitmapLabel.hpp"
#include "ColosseumResultFriendRequestScene.hpp"
#include "CommonUtils.hpp"
#include "DefineMst.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutControl.hpp"
#include "ParamList.hpp"
#include "ScrlLayer.hpp"
#include "ShopBuyCoinScene.hpp"
#include "ShopUseConnectScene.hpp"
#include "SpriteButton.hpp"
#include "UserFontSetting.hpp"
#include "UserLevelMst.hpp"
#include "UserLevelMstList.hpp"
#include "UserPaymentInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
using namespace cocos2d;

ShopFriendExtScene::ShopFriendExtScene() : GameScene("ShopFriendExtScene")
{
    m_33c = false;
    m_344 = false;
    m_338 = 0x40a00000;
    m_340 = 41;
    m_348 = 41;
    if (getLastHomeSceneID() == 42) {
        m_340 = 42;
        m_348 = 42;
    }
}
ShopFriendExtScene::~ShopFriendExtScene() {}
void ShopFriendExtScene::initConnect() { m_170 &= 4294963199; }
void ShopFriendExtScene::downloadFiles() { m_170 &= 4294959103; }
void ShopFriendExtScene::loadFiles() { m_170 &= 4294950911; }
void ShopFriendExtScene::initialize()
{
    m_230 |= 3;
    setTickerMessage("SHOP_FRIEND_LIST_EXT");
    loadLayout("layout_shop_friend_ext.csv");
}
void ShopFriendExtScene::setLayoutControl(LayoutControl* lc) {
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    int fs = lc->getFontSize();
    int maxW = UserTeamInfo::shared()->getMaxWarehouseCnt();
    std::string id = lc->getCustomID();
    float dy = 0.0f;
    if (maxW > 299) {
        dy = 28.0f;
        y -= 14.0f;
    }
    if (id.compare("window") == 0) {
        if (maxW > 299) h += 28.0f;
        GraphicUtils::drawSystemWindow(2, x, y, w, h);
    }
    float fsf = (float)fs;
    if (id == "description_area") {
        ParamList::shared()->setValue("coin", DefineMst::shared()->getFriendExtCnt());
        UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
        cocos2d::_ccColor3B white = {255, 255, 255};
        GraphicUtils::drawString(2, getText("SHOP_FRIEND_EXT_MESSAGE"), x, y, w, h, white, 2, (int)(fsf * 1.1f), 4);
        UserFontSetting::shared()->resetFont();
    }
    if (id == "item_max_cap") {
        std::string cur = getText("SHOP_FRIEND_EXT_CURRENT");
        cocos2d::_ccColor3B green = {0, 255, 0};
        GraphicUtils::drawString(2, cur.c_str(), x, y, w, h, green, 4, (int)(fsf * 1.1f));
    }
    if (id == "item_max_cnt") {
        std::string num = CommonUtils::IntToString(UserTeamInfo::shared()->getSumFrdCnt());
        BitmapLabel* lbl = (BitmapLabel*)GameUtils::getBitmapLabel(num);
        lbl->setPosition(x + w - 2.0f, y + 5.0f);
        lbl->setScale(0.8f);
        lbl->setAnchorPoint(cocos2d::CCPoint(1.0f, 0.0f));
        lbl->setColor(cocos2d::ccc3(0, 255, 0));
        GameLayer::shared()->addChild(2, lbl);
    }
    float ny = y + dy;
    if (id == "item_box_ext_do_btn") {
        std::string b1 = "sub_m_btn1.png";
        cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
        std::string l1 = "ext_action_label1.png";
        cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
        std::string b2 = "sub_m_btn2.png";
        cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
        std::string l2 = "ext_action_label2.png";
        cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource(l2);
        SpriteButton::initForChangeSprite(2, x, ny, 1, t1, t2, t3, t4);
    }
    if (id == "item_box_ext_no_btn") {
        std::string b1 = "sub_m_btn1.png";
        cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
        std::string l1 = "no_action_label1.png";
        cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
        std::string b2 = "sub_m_btn2.png";
        cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
        std::string l2 = "no_action_label2.png";
        cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource(l2);
        SpriteButton::initForChangeSprite(2, x, ny, 2, t1, t2, t3, t4);
    }
}
void ShopFriendExtScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    if (m_33c) {
        setHeader(0);
        removeMask();
        GameLayer::shared()->getLayer(0x41)->setActive(false);
        float w = (float)BaseScene::getScreenWidth();
        float h = (float)BaseScene::getScreenHeight();
        setMask(0x41, 0.0f, 423.0f, w, h);
    }
    if (m_344) {
        setHeader(0);
        removeMask();
        if (!(m_170 & 1)) {
            setHeader();
            setFooter();
        }
        GameLayer::shared()->getLayer(0x41)->setActive(false);
        float w = (float)BaseScene::getScreenWidth();
        float h = (float)BaseScene::getScreenHeight();
        setMask(0x41, 0.0f, 423.0f, w, h);
    }
    slideInHeader();
    slideInFooter();
    if (!(m_170 & 1)) {
        GameLayer::shared()->clearWork();
        if (!m_33c && !m_344) {
            setBaseLayer();
            setHeader();
            setFooter();
        }
    }
}
void ShopFriendExtScene::onSceneInvisible()
{
    GameScene::onSceneInvisible();
    if (m_33c) {
        GameLayer::shared()->getLayer(0x41)->setActive(true);
    }
    if (m_344) {
        GameLayer::shared()->getLayer(0x41)->setActive(true);
    }
}
void ShopFriendExtScene::initSubHeader()
{
    setSubHeader(getText("SHOP_FRIEND_EXT_TITLE"));
}
void ShopFriendExtScene::setParamsRaid(int a0) { m_33c = 1; m_340 = a0; }
void ShopFriendExtScene::setParamsResult(int a0) { m_344 = 1; m_348 = a0; }
void ShopFriendExtScene::updateEvent() {  }
bool ShopFriendExtScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchBegan(touch, event);
    if (isTouchObject(-2000, touch)) {
        playCancelSe();
        if (m_33c) {
            slideOutHeader();
            changeStepScene(m_340);
        } else if (!m_344) {
            changeSceneWithSceneID(0x2bc);
        } else if (m_348 == 0x72c) {
            ColosseumResultFriendRequestScene* s = new ColosseumResultFriendRequestScene();
            s->setParam(true);
            slideOutHeader();
            changeScene(s, false);
        } else {
            slideOutHeader();
            changeStepScene(m_348);
        }
    } else if (isTouchObject(1, touch)) {
        playOkSe();
        int lv = UserTeamInfo::shared()->getLv();
        int cnt = UserLevelMstList::shared()->getObject(lv)->getSumFriendCnt();
        if (cnt == UserTeamInfo::shared()->getSumFrdCnt()) {
            changeNoticeScene(3, getText("SHOP_FRIEND_EXT_MAX_CNT"), true, -1);
        } else {
            int coin = UserTeamInfo::shared()->getBraveCoin();
            if (coin < DefineMst::shared()->getFriendExtCnt()) {
                bool paying = UserPaymentInfo::shared()->getIsUserPaying();
                const std::string& title = getText("SHOP_SHORTAGE_BRAVECOIN_TITLE");
                const std::string& text = getText("SHOP_SHORTAGE_BRAVECOIN_TEXT");
                if (paying) {
                    std::string btn1 = "buy_coin_action_btn_label1.png";
                    std::string btn2 = "buy_coin_action_btn_label2.png";
                    std::string back1;
                    std::string back2;
                    changeConfirmScene(4, title, text, true, btn1, btn2, back1, back2);
                } else {
                    std::string btn1 = "buy_coin_action_btn_label1.png";
                    std::string btn2 = "buy_coin_action_btn_label2.png";
                    std::string back1 = "free_gem_btn_label1.png";
                    std::string back2 = "free_gem_btn_label2.png";
                    changeConfirmScene(4, title, text, true, btn1, btn2, back1, back2, true, true);
                }
            } else {
                UserState::shared()->setShopUseType(7);
                UserState* us = UserState::shared();
                us->setBravecoin(DefineMst::shared()->getFriendExtCnt());
                UserState::shared()->setExtCnt(5);
                if (m_33c) {
                    ShopUseConnectScene* s = new ShopUseConnectScene();
                    s->setRaidFlg(m_340);
                    changeScene(s);
                } else if (m_344) {
                    ShopUseConnectScene* s = new ShopUseConnectScene();
                    s->setResultFlg(m_348);
                    changeScene(s);
                } else {
                    changeSceneWithSceneID(0x2c0);
                }
            }
        }
    } else if (isTouchObject(2, touch)) {
        playCancelSe();
        if (m_33c) {
            slideOutHeader();
            changeStepScene(m_340);
        } else if (m_344) {
            slideOutHeader();
            changeStepScene(m_348);
        } else {
            changeSceneWithSceneID(0x2bc);
        }
    }
    return true;
}
void ShopFriendExtScene::confirmAnswerYes(int r)
{
    if (r == 4) {
        ShopBuyCoinScene* s = new ShopBuyCoinScene();
        if (m_33c) {
            s->setRaidFlg(m_340);
        } else if (m_344) {
            s->setResultFlg(m_348);
        } else {
            s->setParam(0x2c9);
        }
        changeScene(s);
    }
}
void ShopFriendExtScene::confirmAnswerNo(int r)
{
    if (r == 4) {
        if (!UserPaymentInfo::shared()->getIsUserPaying()) {
            ShopBuyCoinScene* s = new ShopBuyCoinScene();
            s->setAutoOfferWallPopUp(true);
            changeScene(s);
        }
    }
}
