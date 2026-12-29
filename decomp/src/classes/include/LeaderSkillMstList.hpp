#pragma once
// LeaderSkillMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LeaderSkillMst;
class LeaderSkillMstList : public cocos2d::CCObject {
public:
    static LeaderSkillMstList* shared();
    LeaderSkillMstList();
    ~LeaderSkillMstList();
    void addObject(LeaderSkillMst*);
    void removeAllObjects();
    int getCount();
    LeaderSkillMst* getObject(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
