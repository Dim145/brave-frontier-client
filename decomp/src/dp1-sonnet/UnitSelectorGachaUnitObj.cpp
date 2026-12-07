#include "cocos2d.h"

#include "Slots34.hpp"
class GameSprite : public Slots34
{
public:
    virtual void setZOrderV(int z);
    void setPosition(float x, float y);
};

class GameLayer
{
public:
    static GameLayer *shared();
    float addChild(int z, GameSprite *node);
};

class UnitSelectorGachaUnitObj
{
public:
    void setIcon(int x, int y, int z);

    void *vtbl;
    char pad0[0x10];
    GameSprite *m_icon;
    char pad1[0x04];
    int m_zOrder;
    char pad2[0x10];
    int m_tag;
};

void UnitSelectorGachaUnitObj::setIcon(int x, int y, int z)
{
    m_zOrder = z;
    m_icon->setPosition((float)x, (float)y);
    m_icon->setZOrderV(m_tag);
    GameLayer::shared()->addChild(m_zOrder, m_icon);
}
