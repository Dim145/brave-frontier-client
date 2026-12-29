// UnitEvoConnectScene: functions in the order of the library
#include "UnitEvoConnectScene.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "UnitEvoRequest.hpp"
#include "Utils.hpp"
using namespace cocos2d;

UnitEvoConnectScene::UnitEvoConnectScene() : GameScene("UnitEvoConnectScene")
{
}
UnitEvoConnectScene::~UnitEvoConnectScene()
{
}
void UnitEvoConnectScene::initConnect()
{
    m_170 |= 0x1000;
    UnitEvoRequest* req = new UnitEvoRequest();
    accessPhp(req);
    Utils::trackEvent("Unit", "Evolve", 0);
}
void UnitEvoConnectScene::downloadFiles() { m_170 &= 4294959103; }
void UnitEvoConnectScene::loadFiles() { m_170 &= 4294950911; }
bool UnitEvoConnectScene::checkConnectResult()
{
    return !GameScene::checkResponseMessage();
}
void UnitEvoConnectScene::initialize() {  }
void UnitEvoConnectScene::setLayoutControl(LayoutControl* a0) {  }
void UnitEvoConnectScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    if (!(m_170 & 1)) {
        GameLayer::shared()->clearWork();
    }
}
void UnitEvoConnectScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void UnitEvoConnectScene::initSubHeader() {  }
void UnitEvoConnectScene::updateEvent() { GameScene::changeSceneWithSceneID(320); }
bool UnitEvoConnectScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchBegan(touch, event);
    return true;
}
void UnitEvoConnectScene::noticeOK(int v)
{
    GameScene::noticeOK(v);
    if (v == -4000) {
        changeSceneWithSceneID(317);
    }
}
