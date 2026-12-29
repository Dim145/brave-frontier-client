#pragma once
// GuildLeaderSkillMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildLeaderSkillMst : public cocos2d::CCObject {
public:
    virtual ~GuildLeaderSkillMst();
    GuildLeaderSkillMst();
    void setUnitId(std::string);
    void setLeaderSkillId(int);
    int getLeaderSkillId();
    std::string getUnitId();
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
};
