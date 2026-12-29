#pragma once
// SummonerArmPassiveMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerArmPassiveMst;
class SummonerArmPassiveMstList : public cocos2d::CCObject {
public:
    static SummonerArmPassiveMstList* shared();
    SummonerArmPassiveMstList();
    ~SummonerArmPassiveMstList();
    void addObject(SummonerArmPassiveMst*);
    void removeAllObjects();
    int getCount();
    void* getObjectAtIndex(int);
    void* getObjectAtPassiveID(std::string);
    std::vector<std::string> getArmPassiveParams(std::string, int);
    // members
    char _p15[0x3];
    void* m_18;
};
