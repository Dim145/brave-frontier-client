#include "GameScene.hpp"

class BattleBuffListScene : public GameScene
{
public:
    virtual void onSceneVisible();

private:
    char m_pad[0x338 - sizeof(GameScene)];
    int m_layer0; // 0x338
    int m_layer1; // 0x33c
    int m_layer2; // 0x340
    int m_layer3; // 0x344
};

void BattleBuffListScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    if (!m_flag0) {
        GameLayer::shared()->clear(m_layer0);
        GameLayer::shared()->clear(m_layer1);
        GameLayer::shared()->clear(m_layer2);
        GameLayer::shared()->clear(m_layer3);
    }
}
