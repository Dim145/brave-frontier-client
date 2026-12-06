#include "cocos2d.h"

class ScrlLayer : public cocos2d::CCLayer
{
public:
    void lockScrl();
};

class GameLayer
{
public:
    static GameLayer *shared();
    ScrlLayer *getLayer(int layerId);
};

class GameScene
{
public:
    virtual void touchLong(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);

protected:
    char m_pad8[0x344 - 8];
};

class ItemLSSphereSortScene : public GameScene
{
public:
    virtual void touchLong(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);

private:
    int m_scrlLayerId;   // 0x344
    char m_pad348[0x351 - 0x348];
    bool m_isTouchLong;  // 0x351
};

void ItemLSSphereSortScene::touchLong(cocos2d::CCTouch *touch, cocos2d::CCEvent *event)
{
    GameScene::touchLong(touch, event);
    m_isTouchLong = true;
    GameLayer::shared()->getLayer(m_scrlLayerId)->lockScrl();
}
