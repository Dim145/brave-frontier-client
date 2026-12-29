// UnitDetailDescScene: functions in the order of the library
#include "UnitDetailDescScene.hpp"
#include "BaseScene.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GraphicUtils.hpp"
#include "StringLabelList.hpp"
#include "UserState.hpp"
using namespace cocos2d;

UnitDetailDescScene::UnitDetailDescScene() : GameScene("UnitDetailDescScene")
{
}
UnitDetailDescScene::~UnitDetailDescScene()
{
    m_340->removeLayer();
    m_340->release();
    removeMask(std::string());
}
void UnitDetailDescScene::initConnect() { m_170 &= 4294963199; }
void UnitDetailDescScene::downloadFiles() { m_170 &= 4294959103; }
void UnitDetailDescScene::loadFiles() { m_170 &= 4294950911; }
void UnitDetailDescScene::initialize()
{
    m_338 = UserState::shared()->getLayerID();
    float sw = (float)BaseScene::getScreenWidth();
    float sh = (float)BaseScene::getScreenHeight();
    {
        std::string mask = "mask";
        int layer = m_338;
        float oy = GameLayer::getOffsetY();
        GameScene::setMask(mask, layer, 0.0f, oy, sw, sh, cocos2d::ccc3(0, 0, 0), -1);
    }
    {
        m_340 = (StringLabelList*)GraphicUtils::drawString(m_338, UserState::shared()->getDescription(), 8.0f, 8.0f, sw - 16.0f, sh - 16.0f, cocos2d::ccc3(255, 255, 255), 1, 12, 4);
    }
    m_340->retain();
}
void UnitDetailDescScene::setLayoutControl(LayoutControl* a0) {  }
void UnitDetailDescScene::onSceneVisible() { GameScene::onSceneVisible(); }
void UnitDetailDescScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void UnitDetailDescScene::initSubHeader() {  }
void UnitDetailDescScene::updateEvent() {  }
bool UnitDetailDescScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchBegan(t, e);
    popScene();
    return true;
}
