#pragma once
// SummonerArmElementMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerArmElementMst;
class SummonerArmElementMstList : public cocos2d::CCObject {
public:
    static SummonerArmElementMstList* shared();
    SummonerArmElementMstList();
    ~SummonerArmElementMstList();
    void addObject(SummonerArmElementMst*);
    void removeAllObjects();
    int getCount();
    void* getObjectAtIndex(int);
    SummonerArmElementMst* getObjectAtArmID(std::string, int);
    SummonerArmElementMst* getObjectAtArmID(std::string, int, int);
    // members
    char _p15[0x3];
    void* m_18;
};
