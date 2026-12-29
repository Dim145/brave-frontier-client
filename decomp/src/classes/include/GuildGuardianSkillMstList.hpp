#pragma once
// GuildGuardianSkillMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildGuardianSkillMst;
class GuildGuardianSkillMstList : public cocos2d::CCObject {
public:
    static GuildGuardianSkillMstList* shared();
    GuildGuardianSkillMstList();
    ~GuildGuardianSkillMstList();
    void removeAllObjects();
    void addObject(GuildGuardianSkillMst*);
    int getCount();
    void* getList();
    void* getObject(int);
    // members
    char _p15[0x3];
    void* m_18;
};
