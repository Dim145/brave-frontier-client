#pragma once
// RaidMissionBossBuffInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidMissionBossBuffInfo;
class RaidMissionBossBuffInfoList : public cocos2d::CCObject {
public:
    static RaidMissionBossBuffInfoList* shared();
    RaidMissionBossBuffInfoList();
    ~RaidMissionBossBuffInfoList();
    void removeAllObjects();
    int getCount();
    void addObject(RaidMissionBossBuffInfo*);
    RaidMissionBossBuffInfo* getObject(int);
    // members
    char _p15[0x3];
    void* m_18;
};
