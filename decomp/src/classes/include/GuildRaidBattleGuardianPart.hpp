#pragma once
// GuildRaidBattleGuardianPart: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
#include <string>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include "cocos2d.h"
#include "CCMutableArray.h"
#include "CCMutableDictionary.h"
#include <SafeInt.hpp>
class GuildRaidBattleGuardianPart : public cocos2d::CCObject {
public:
    int getRoomGuardPartID();
    void* getCurrentHP();
    GuildRaidBattleGuardianPart();
    ~GuildRaidBattleGuardianPart();
    int getBattleGuardPartID();
    void setBattleGuardPartID(int);
    int getBattleGuardID();
    void setBattleGuardID(int);
    void setRoomGuardPartID(int);
    void* getMaxHP();
    void setMaxHP(long long);
    void setCurrentHP(long long);
    int getATK();
    void setATK(int);
    int getDEF();
    void setDEF(int);
    int getHEL();
    void setHEL(int);
    int getRoomGuaradGroupID();
    long long getIncrementRespawnId();
    void setIncrementRespawnId(long long);
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    char _p24[0x4];
    void* m_28;
    void* m_30;
    int m_38;
    int m_3c;
    int m_40;
    char _p44[0x4];
    void* m_48;
};
