#pragma once
// GuildRaidRoomGuardianPart: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildRaidRoomGuardianPart : public cocos2d::CCObject {
public:
    GuildRaidRoomGuardianPart();
    ~GuildRaidRoomGuardianPart();
    int getRoomGuardPartID();
    void setRoomGuardPartID(int);
    int getRoomGuardPartInfoID();
    void setRoomGuardPartInfoID(int);
    int getRoomGuardGroupID();
    void setRoomGuardGroupID(int);
    int getGuardPartID();
    void setGuardPartID(int);
    int getRoomID();
    void setRoomID(int);
    long long getMaxHP();
    void setMaxHP(long long);
    long long getCurrentHP();
    void setCurrentHP(long long);
    int getATK();
    void setATK(int);
    int getDEF();
    void setDEF(int);
    int getHEL();
    void setHEL(int);
    std::string getSkills();
    void setSkills(std::string);
    std::string getActiveSkillData();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    char _p2c[0x4];
    void* m_30;
    void* m_38;
    int m_40;
    int m_44;
    int m_48;
    char _p4c[0x4];
    std::string m_50;
};
