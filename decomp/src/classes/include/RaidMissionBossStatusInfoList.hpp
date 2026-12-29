#pragma once
// RaidMissionBossStatusInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidMissionBossStatusInfo;
class RaidMissionBossStatusInfoList : public cocos2d::CCObject {
public:
    static RaidMissionBossStatusInfoList* shared();
    RaidMissionBossStatusInfoList();
    ~RaidMissionBossStatusInfoList();
    void removeAllObjects();
    int getCount();
    void addObject(RaidMissionBossStatusInfo*);
    RaidMissionBossStatusInfo* getObject(int);
    // members
    char _p15[0x3];
    void* m_18;
};
