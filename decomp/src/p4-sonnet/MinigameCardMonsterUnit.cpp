#include "cocos2d.h"

class EnemyUnit : public cocos2d::CCNode
{
public:
    EnemyUnit();
    virtual ~EnemyUnit();

protected:
    char m_pad[0xbc8 - sizeof(cocos2d::CCNode)];
};

class MinigameCardMonsterUnit : public EnemyUnit
{
public:
    MinigameCardMonsterUnit();
    virtual ~MinigameCardMonsterUnit();

private:
    void *m_ptr; // 0xbc8
};

MinigameCardMonsterUnit::MinigameCardMonsterUnit()
{
    m_ptr = 0;
}
