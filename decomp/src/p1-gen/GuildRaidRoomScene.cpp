#include "cocos2d.h"

class GameLayer
{
public:
    static GameLayer *shared();
    void clear(int layerId);
    void clearWork();
};

class GameScene
{
public:
    virtual void onSceneVisible();
    void setHeader(int headerType);
    void removeMask();

protected:
    char m_pad8[0x170 - 8];
    bool m_isKeepLayer : 1;     // 0x170 bit 0
    char m_pad171[0x178 - 0x171];
    bool m_flg178_0 : 1;        // 0x178
    bool m_flg178_1 : 1;
    bool m_flg178_2 : 1;
    bool m_isSceneVisible : 1;  // 0x178 bit 3
    char m_pad179[0x230 - 0x179];
    bool m_isTouchEnable : 1;   // 0x230 bit 0
    bool m_isKeyEnable : 1;     // 0x230 bit 1
};

class GuildRaidRoomScene : public GameScene
{
public:
    virtual void onSceneVisible();
};

void GuildRaidRoomScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    setHeader(212);
    removeMask();
    m_isTouchEnable = true;
    m_isKeyEnable = true;
    if (!m_isKeepLayer) {
        GameLayer::shared()->clear(1);
        GameLayer::shared()->clearWork();
    }
    m_isSceneVisible = true;
}
