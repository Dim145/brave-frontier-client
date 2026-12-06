#include "cocos2d.h"
#include "CCMutableArray.h"

class BattleUnit;

class BattleParty : public cocos2d::CCObject
{
public:
    int getReserveUnitCount();

private:
    char m_pad18[0x38 - 0x18];
    cocos2d::CCMutableArray<BattleUnit *> *m_reserveUnits; // 0x38
};

int BattleParty::getReserveUnitCount()
{
    return m_reserveUnits->count();
}
