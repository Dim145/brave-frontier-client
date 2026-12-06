#include "cocos2d.h"

class BattleUnitStatusBonusInfo : public cocos2d::CCObject
{
public:
    void setBattleOrder(int battleOrder);

private:
    int m_battleOrder; // 0x18
};

void BattleUnitStatusBonusInfo::setBattleOrder(int battleOrder)
{
    m_battleOrder = battleOrder;
}
