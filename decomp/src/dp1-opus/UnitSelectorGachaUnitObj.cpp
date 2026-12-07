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
    long addChild(int z, cocos2d::CCNode *node);
};

class UnitSelectorGachaUnitObj
{
public:
    int setIcon(int x, int y, int z);

    void *vtbl;
    char pad0[0x10];
    GameSprite *m_icon;
    char pad1[0x04];
    int m_zOrder;
    char pad2[0x10];
    int m_tag;
};

// The original calls addChild with bl + ret, not a tail call: the result is returned through a
// narrowing conversion (64-bit callee result, 32-bit caller result), which LLVM's AArch64 backend
// does not look through when checking tail position. A void caller always tail-calls.
int UnitSelectorGachaUnitObj::setIcon(int x, int y, int z)
{
    m_zOrder = z;
    m_icon->setPosition((float)x, (float)y);
    m_icon->setZOrderV(m_tag);
    return GameLayer::shared()->addChild(m_zOrder, reinterpret_cast<cocos2d::CCNode *>(m_icon));
}
