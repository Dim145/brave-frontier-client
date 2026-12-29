// UnitTopScene: functions in the order of the library
#include "UnitTopScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "DbbBondBoostTransitionHelper.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GeneralEventMstList.hpp"
#include "LayoutControl.hpp"
#include "ScriptEngine.hpp"
#include "ScrlLayer.hpp"
#include "SoundPlayer.hpp"
#include "SpriteButton.hpp"
#include "UserInfo.hpp"
#include "UserState.hpp"
#include "UserUnitInfoList.hpp"
#include "UserUnitResummonInfoSgList.hpp"
#include "UserWarehouseInfoList.hpp"
#include "Utils.hpp"
#include <string.h>
using namespace cocos2d;

UnitTopScene::UnitTopScene() : GameScene("UnitTopScene") {
    m_338 = false;
}
UnitTopScene::~UnitTopScene() {
}
void UnitTopScene::initConnect() { m_170 &= 4294963199; }
void UnitTopScene::downloadFiles() { m_170 &= 4294959103; }
void UnitTopScene::loadFiles() { m_170 &= 4294950911; }
void UnitTopScene::initialize()
{
    if (UserInfo::shared()->isTutoPlaying()) {
        m_338 = true;
    }
    setTickerMessage("UNIT_TOP");
    loadLayout("layout_unit_top.csv");
    std::string bgm = SoundPlayer::shared()->getBgmPath();
    if (!UserState::shared()->getEp3ModeFlg()) {
        std::string path = CommonUtils::getLocalPath() + "/" + "bf002_mypage.mp3";
        if (bgm != path) {
            SoundPlayer::shared()->playLocalBgm("bf002_mypage.mp3");
        }
    } else {
        std::string path = CommonUtils::getLocalPath() + "/" + "bf087_akras_mypage.mp3";
        if (bgm != path) {
            SoundPlayer::shared()->playLocalBgm("bf087_akras_mypage.mp3");
        }
    }
    UserState::shared()->setScrollPositionSave(2, cocos2d::CCPoint(0, 0));
    UserState::shared()->setUnitEvoPageNum(1);
    UserState::shared()->setScrollPositionSave(3, cocos2d::CCPoint(0, 0));
    UserState::shared()->setUnitMixBasePageNum(1);
    UserUnitInfoList::shared()->updateSphereEquipList();
    DbbBondBoostTransitionHelper::shared()->resetData();
}
void UnitTopScene::setLayoutControl(LayoutControl* lc)
{
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    std::string id = lc->getCustomID();

    if (id == "edit_btn") {
        SpriteButton::initForChangeSprite(2, x, y, 1,
            BaseScene::getTextureForResource(std::string("main_l_btn1.png")),
            BaseScene::getTextureForResource(std::string("unit_top_edit_btn1.png")),
            BaseScene::getTextureForResource(std::string("main_l_btn2.png")),
            BaseScene::getTextureForResource(std::string("unit_top_edit_btn2.png")));
    }
    if (id == "mix_btn") {
        SpriteButton::initForChangeSprite(2, x, y, 2,
            BaseScene::getTextureForResource(std::string("main_l_btn1.png")),
            BaseScene::getTextureForResource(std::string("unit_top_mix_btn1.png")),
            BaseScene::getTextureForResource(std::string("main_l_btn2.png")),
            BaseScene::getTextureForResource(std::string("unit_top_mix_btn2.png")));
        GameSprite* spr = nullptr;
        if (GeneralEventMstList::shared()->getObject(3)) {
            spr = GameSprite::init(CommonUtils::getTextureForResource(std::string("unit_top_campaign_succes.png")));
        } else if (GeneralEventMstList::shared()->getObject(4)) {
            spr = GameSprite::init(CommonUtils::getTextureForResource(std::string("unit_top_campaign_exp.png")));
        } else if (GeneralEventMstList::shared()->getObject(5)) {
            spr = GameSprite::init(CommonUtils::getTextureForResource(std::string("unit_top_campaign_zel.png")));
        }
        if (spr) {
            spr->cocos2d::CCNode::setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            spr->setPosition(x + w * 0.5f, y + h * 0.5f);
            GameLayer::shared()->addChild(2, spr);
        }
    }
    if (id == "evo_btn") {
        SpriteButton::initForChangeSprite(2, x, y, 3,
            BaseScene::getTextureForResource(std::string("main_l_btn1.png")),
            BaseScene::getTextureForResource(std::string("unit_top_evo_btn1.png")),
            BaseScene::getTextureForResource(std::string("main_l_btn2.png")),
            BaseScene::getTextureForResource(std::string("unit_top_evo_btn2.png")));
    }
    if (id == "sell_btn") {
        SpriteButton::initForChangeSprite(2, x, y, 4,
            BaseScene::getTextureForResource(std::string("main_l_btn1.png")),
            BaseScene::getTextureForResource(std::string("unit_top_sell_btn1.png")),
            BaseScene::getTextureForResource(std::string("main_l_btn2.png")),
            BaseScene::getTextureForResource(std::string("unit_top_sell_btn2.png")));
    }
    if (id == "box_btn") {
        SpriteButton::initForChangeSprite(2, x, y, 5,
            BaseScene::getTextureForResource(std::string("main_l_btn1.png")),
            BaseScene::getTextureForResource(std::string("unit_top_box_btn1.png")),
            BaseScene::getTextureForResource(std::string("main_l_btn2.png")),
            BaseScene::getTextureForResource(std::string("unit_top_box_btn2.png")));
    }
    if (id == "sphere_eqp") {
        SpriteButton* btn = SpriteButton::initForChangeSprite(2, x, y, 6,
            BaseScene::getTextureForResource(std::string("main_l_btn1.png")),
            BaseScene::getTextureForResource(std::string("sphere_eqp_btn1.png")),
            BaseScene::getTextureForResource(std::string("main_l_btn2.png")),
            BaseScene::getTextureForResource(std::string("sphere_eqp_btn2.png")));
        if (UserWarehouseInfoList::shared()->getSphereCount() == 0) {
            btn->setIsEnable(false);
        }
    }
}
void UnitTopScene::onSceneVisible() {
    GameScene::onSceneVisible();
    m_230 |= 3;
    ScriptEngine::shared()->setGameScene(this);
    slideInHeader();
    slideInFooter();
    if (!(m_170 & 1)) {
        GameLayer::shared()->clearWork();
        setBaseLayer();
        GameLayer::shared()->getLayer(0x41)->removeAllChildrenWithCleanup(true);
        setHeader();
        setFooter();
        m_178 &= ~8;
    }
}
void UnitTopScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void UnitTopScene::initSubHeader() {
    setSubHeader(getText("UNIT_TOP_PAGE_TITLE"));
}
extern bool FUNC_RESUMMON_GACHA;
void UnitTopScene::updateEvent() {
    if (FUNC_RESUMMON_GACHA) {
        if (UserUnitResummonInfoSgList::shared()->getCount() >= 1) changeSceneWithSceneID(0x18db2);
    }
    if (m_338) ScriptEngine::shared()->process();
}
bool UnitTopScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    GameScene::touchBegan(touch, event);
    if (m_338) {
        ScriptEngine::shared()->touchBegan(touch, event);
        return true;
    }
    if (isTouchObject(-2000, touch)) {
        playCancelSe();
        if (UserState::shared()->getBackSceneFromBoxMax()) {
            changeSceneWithSceneID(UserState::shared()->getBackSceneFromBoxMax());
            UserState::shared()->setBackSceneFromBoxMax(0);
        } else {
            changeSceneWithSceneID(getLastHomeSceneID());
        }
        return true;
    }
    if (isTouchObject(1, touch)) {
        playOkSe();
        if (getLastHomeSceneID() == 0x29) {
            changeSceneWithSceneID(0x5c);
        } else {
            changeSceneWithSceneID(0xfe6);
        }
        return true;
    }
    if (isTouchObject(2, touch)) {
        playOkSe();
        UserState::shared()->removeAllUserUnitList();
        changeSceneWithSceneID(0x82);
        return true;
    }
    if (isTouchObject(3, touch)) {
        playOkSe();
        Utils::point_3();
        changeSceneWithSceneID(0x13d);
        return true;
    }
    if (isTouchObject(4, touch)) {
        playOkSe();
        changeSceneWithSceneID(0x13c);
        return true;
    }
    if (isTouchObject(5, touch)) {
        playOkSe();
        changeSceneWithSceneID(0x141);
        return true;
    }
    if (isTouchObject(6, touch)) {
        playOkSe();
        changeSceneWithSceneID(0x142);
    }
    return true;
}
void UnitTopScene::scriptEvent(const std::string& ev, const std::string&) {
    if (ev.length() == 0x1a && memcmp(ev.data(), "change_unit_mix_base_scene", 0x1a) == 0) changeSceneWithSceneID(0x82);
    if (ev.length() == 0x17 && memcmp(ev.data(), "change_party_edit_scene", 0x17) == 0) changeSceneWithSceneID(0x5c);
}
bool UnitTopScene::isFinishedScriptEvent(const std::string& ev, const std::string&) {
    if (ev == "change_unit_top_scene") {
        return !isSlideOutLayer();
    } else if (ev == "change_unit_mix_base_scene") {
        isSlideOutLayer();
    } else if (ev == "change_party_edit_scene") {
        isSlideOutLayer();
    }
    return false;
}
void UnitTopScene::onBackPressedTutorial() {
    if (m_338) ScriptEngine::shared()->onBackButtonPressedTutorial();
}
