#pragma once
// SummonerReinforcementInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerReinforcementInfo;
class SummonerReinforcementInfoList : public cocos2d::CCObject {
public:
    static SummonerReinforcementInfoList* shared();
    SummonerReinforcementInfoList();
    ~SummonerReinforcementInfoList();
    void addObject(SummonerReinforcementInfo*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    void* getObjectWithUserID(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
