#pragma once
// SummonerAbilityUpMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerAbilityUpMst;
class SummonerAbilityUpMstList : public cocos2d::CCObject {
public:
    static SummonerAbilityUpMstList* shared();
    SummonerAbilityUpMstList();
    ~SummonerAbilityUpMstList();
    void addObject(SummonerAbilityUpMst*);
    void removeAllObjects();
    int getCount();
    void* getObjectAtIndex(int);
    void* getObjectAtAbilityID(std::string);
    std::vector<std::string> getSummonerSkillParams(std::string, int);
    // members
    char _p15[0x3];
    void* m_18;
};
