#pragma once
// GuildGuardianSkillLevelMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildGuardianSkillLevelMst : public cocos2d::CCObject {
public:
    GuildGuardianSkillLevelMst();
    ~GuildGuardianSkillLevelMst();
    int getGuardianSkillLevelID();
    void setGuardianSkillLevelID(int);
    int getGuardianSkillID();
    void setGuardianSkillID(int);
    int getSkillLevel();
    void setSkillLevel(int);
    std::string getParams();
    void setParams(std::string);
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    char _p24[0x4];
    std::string m_28;
};
