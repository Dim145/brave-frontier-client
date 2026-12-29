#pragma once
// RaidRoomMissionUserPerformanceInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidRoomMissionUserPerformanceInfo;
class RaidRoomMissionUserPerformanceInfoList : public cocos2d::CCObject {
public:
    virtual ~RaidRoomMissionUserPerformanceInfoList();
    static RaidRoomMissionUserPerformanceInfoList* shared();
    RaidRoomMissionUserPerformanceInfoList();
    void addObject(RaidRoomMissionUserPerformanceInfo*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    int getPorposeCnt(std::string, int);
    int getBossDamage(std::string, std::string, std::string);
    void removeObject(std::string, std::string, std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
