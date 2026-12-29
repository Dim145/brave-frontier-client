// UnitOmniEvoConnectScene: functions in the order of the library
#include "UnitOmniEvoConnectScene.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "UnitOmniEvoPlayScene.hpp"
#include "UnitOmniEvoRequest.hpp"
using namespace cocos2d;

UnitOmniEvoConnectScene::UnitOmniEvoConnectScene(int v) : GameScene("UnitOmniEvoConnectScene")
{
    m_338 = v;
}
UnitOmniEvoConnectScene::~UnitOmniEvoConnectScene()
{
}
void UnitOmniEvoConnectScene::initConnect()
{
    m_170 |= 0x1000;
    UnitOmniEvoRequest* r = new UnitOmniEvoRequest();
    r->setRecipeType(m_338);
    accessPhp(r);
}
void UnitOmniEvoConnectScene::downloadFiles() { m_170 &= 4294959103; }
void UnitOmniEvoConnectScene::loadFiles() { m_170 &= 4294950911; }
bool UnitOmniEvoConnectScene::checkConnectResult()
{
    return !GameScene::checkResponseMessage();
}
void UnitOmniEvoConnectScene::initialize() {  }
void UnitOmniEvoConnectScene::setLayoutControl(LayoutControl* a0) {  }
void UnitOmniEvoConnectScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    if (!(m_170 & 1))
        GameLayer::shared()->clearWork();
}
void UnitOmniEvoConnectScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void UnitOmniEvoConnectScene::initSubHeader() {  }
void UnitOmniEvoConnectScene::updateEvent()
{
    changeScene(new UnitOmniEvoPlayScene());
}
bool UnitOmniEvoConnectScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchBegan(t, e);
    return true;
}
void UnitOmniEvoConnectScene::noticeOK(int v)
{
    GameScene::noticeOK(v);
    if (v == -4000)
        changeSceneWithSceneID(0x13d);
}
