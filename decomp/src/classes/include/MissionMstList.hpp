#pragma once
// MissionMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MissionMst;
class MissionMstList : public cocos2d::CCObject {
public:
    static MissionMstList* shared();
    MissionMstList();
    ~MissionMstList();
    void addObject(MissionMst*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    MissionMst* getObjectWithMissionID(std::string);
    void* getMissionListWithDungeonID(std::string);
    void* getMissionListWithDungeonIDAll(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
