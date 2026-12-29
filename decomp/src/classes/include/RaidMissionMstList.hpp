#pragma once
// RaidMissionMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidMissionMst;
class RaidMissionMstList : public cocos2d::CCObject {
public:
    static RaidMissionMstList* shared();
    RaidMissionMstList();
    ~RaidMissionMstList();
    void removeAllObjects();
    int getCount();
    void addObject(RaidMissionMst*);
    RaidMissionMst* getObject(int);
    RaidMissionMst* getObjectID(std::string);
    void* getList();
    void* getList(int);
    // members
    char _p15[0x3];
    void* m_18;
};
