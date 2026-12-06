#include "cocos2d.h"

class MissionTreasureBoxDropInfo : public cocos2d::CCObject
{
public:
    int getTreasureBoxType();

private:
    int m_pad;            // 0x18
    int m_treasureBoxType; // 0x1c
};

int MissionTreasureBoxDropInfo::getTreasureBoxType()
{
    return m_treasureBoxType;
}
