#pragma once
// RaidBossPartsMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBossPartsMst;
class RaidBossPartsMstList : public cocos2d::CCObject {
public:
    static RaidBossPartsMstList* shared();
    RaidBossPartsMstList();
    ~RaidBossPartsMstList();
    void addObject(RaidBossPartsMst*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    void* getObject(std::string, std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
