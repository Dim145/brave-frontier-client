#pragma once
// GuildGuardianSkillLevelMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildGuardianSkillLevelMst;
class GuildGuardianSkillLevelMstList : public cocos2d::CCObject {
public:
    static GuildGuardianSkillLevelMstList* shared();
    GuildGuardianSkillLevelMstList();
    ~GuildGuardianSkillLevelMstList();
    void removeAllObjects();
    void addObject(GuildGuardianSkillLevelMst*);
    std::string getKey(int, int);
    int getCount();
    void* getList();
    void* getObject(int, int);
    // members
    char _p15[0x3];
    void* m_18;
};
