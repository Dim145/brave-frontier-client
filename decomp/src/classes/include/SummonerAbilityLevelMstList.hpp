#pragma once
// SummonerAbilityLevelMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerAbilityLevelMst;
class SummonerAbilityLevelMstList : public cocos2d::CCObject {
public:
    static SummonerAbilityLevelMstList* shared();
    SummonerAbilityLevelMstList();
    ~SummonerAbilityLevelMstList();
    void addObject(SummonerAbilityLevelMst*);
    void removeAllObjects();
    int getCount();
    void* getList();
    void* getObjectAtIndex(int);
    void* getObjectAtAbilityID(std::string);
    void* getObjectAtIDAndLevel(std::string, int);
    int getLimitLevel(std::string);
    std::vector<std::string> getAbilityUpMstList(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
