#include "GameScene.hpp"

class LayoutCache
{
public:
    float getX();
    float getY();
};

class LayoutCacheList
{
public:
    LayoutCache *getObject(std::string name);
};

class CommonUtils
{
public:
    static cocos2d::CCTexture2D *getTextureForResource(const std::string &name);
};

class GameSprite : public cocos2d::CCSprite
{
public:
    static GameSprite *init(cocos2d::CCTexture2D *texture);
    void setPosition(float x, float y);
};

class UnitDetailUserUnitScene : public GameScene
{
public:
    void setDetailNormal();
    void setLeaderSkill();
    void setBraveBurst();

private:
    char m_pad[0x208 - sizeof(GameScene)];
    LayoutCacheList *m_layoutList; // 0x208
    char m_pad2[0x368 - 0x210];
    GameSprite *m_burstSuper;      // 0x368
    GameSprite *m_burstUltimate;   // 0x370
    GameSprite *m_burstExtra;      // 0x378
    GameSprite *m_burstExtra2;     // 0x380
    char m_pad3[0x398 - 0x388];
    int m_layer;                   // 0x398
    int m_clipLayer;               // 0x39c
    char m_pad4[0x3d0 - 0x3a0];
    int m_flag0;                   // 0x3d0
    int m_flag1;                   // 0x3d4
};

void UnitDetailUserUnitScene::setDetailNormal()
{
    LayoutCache *cache = m_layoutList->getObject("leader_skill_label");
    float x = cache->getX();
    float y = cache->getY() - GameLayer::getOffsetY() + 0;

    GameSprite *label = GameSprite::init(CommonUtils::getTextureForResource("leader_burst_label.png"));
    label->setPosition(x, y);
    GameLayer::shared()->addChild(m_layer, label);

    m_burstSuper = NULL;
    cache = m_layoutList->getObject("leader_skill_label");
    x = cache->getX();
    y = cache->getY() - GameLayer::getOffsetY() + 0;

    m_burstSuper = GameSprite::init(CommonUtils::getTextureForResource("leader_burst_label_super.png"));
    m_burstSuper->setPosition(x, y);
    GameLayer::shared()->addChild(m_layer, m_burstSuper);
    m_burstSuper->setVisible(false);

    m_burstUltimate = GameSprite::init(CommonUtils::getTextureForResource("leader_burst_label_ultimate.png"));
    m_burstUltimate->setPosition(x, y);
    GameLayer::shared()->addChild(m_layer, m_burstUltimate);
    m_burstUltimate->setVisible(false);

    m_burstExtra = GameSprite::init(CommonUtils::getTextureForResource("leader_burst_label_extra.png"));
    m_burstExtra->setPosition(x, y);
    GameLayer::shared()->addChild(m_layer, m_burstExtra);
    m_burstExtra->setVisible(false);

    m_burstExtra2 = GameSprite::init(CommonUtils::getTextureForResource("leader_burst_label_extra2.png"));
    m_burstExtra2->setPosition(x, y);
    GameLayer::shared()->addChild(m_layer, m_burstExtra2);
    m_burstExtra2->setVisible(false);

    removeCache("ls_sphere");

    m_flag1 = 0;
    setLeaderSkill();
    m_flag0 = 0;
    setBraveBurst();

    GameLayer::shared()->setClip(m_clipLayer, 4.0f, 0.0f, BaseScene::getScreenWidth() - 8.0f,
                                 BaseScene::getScreenHeight());
}
