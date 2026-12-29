#pragma once
// GuildGuardianSkillGroupMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildGuardianSkillGroupMst : public cocos2d::CCObject {
public:
    GuildGuardianSkillGroupMst();
    ~GuildGuardianSkillGroupMst();
    int getGuardianSkillGroupID();
    void setGuardianSkillGroupID(int);
    std::string getParams();
    void setParams(std::string);
    int getGroupAiId();
    void setGroupAiId(int);
    int getPower();
    void setPower(int);
    std::string getSkillName();
    std::string getSkillDescription();
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    std::string m_20;
    int m_38;
    int m_3c;
};
