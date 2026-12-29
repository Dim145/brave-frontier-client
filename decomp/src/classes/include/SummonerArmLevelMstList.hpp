#pragma once
// SummonerArmLevelMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerArmLevelMst;
class SummonerArmLevelMstList : public cocos2d::CCObject {
public:
    static SummonerArmLevelMstList* shared();
    SummonerArmLevelMstList();
    ~SummonerArmLevelMstList();
    void addObject(SummonerArmLevelMst*);
    void removeAllObjects();
    int getCount();
    void* getObjectAtIndex(int);
    SummonerArmLevelMst* getObjectAtArmID(std::string, int);
    int getMaxLevel(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
