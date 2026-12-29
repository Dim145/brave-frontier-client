// UnitMixConnectScene: functions in the order of the library
#include "UnitMixConnectScene.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "UnitMixRequest.hpp"
#include "Utils.hpp"
using namespace cocos2d;

UnitMixConnectScene::UnitMixConnectScene() : GameScene("UnitMixConnectScene")
{
}
UnitMixConnectScene::~UnitMixConnectScene()
{
    updateHeader();
}
void UnitMixConnectScene::initConnect()
{
    m_170 |= 0x1000;
    UnitMixRequest* req = new UnitMixRequest();
    accessPhp(req);
    Utils::trackEvent("Unit", "Fuse", 0);
}
void UnitMixConnectScene::downloadFiles() { m_170 &= 4294959103; }
void UnitMixConnectScene::loadFiles() { m_170 &= 4294950911; }
bool UnitMixConnectScene::checkConnectResult()
{
    return !checkResponseMessage();
}
void UnitMixConnectScene::initialize() {  }
void UnitMixConnectScene::setLayoutControl(LayoutControl* a0) {  }
void UnitMixConnectScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    if (!(m_170 & 1)) {
        GameLayer::shared()->clearWork();
    }
    if (m_170 & 1) {
        return;
    }
}
void UnitMixConnectScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void UnitMixConnectScene::initSubHeader() {  }
void UnitMixConnectScene::updateEvent() { GameScene::changeSceneWithSceneID(135); }
bool UnitMixConnectScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchBegan(touch, event);
    return true;
}
void UnitMixConnectScene::noticeOK(int v)
{
    GameScene::noticeOK(v);
    if (v == -4000) {
        changeSceneWithSceneID(131);
    }
}
