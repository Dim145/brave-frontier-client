#pragma once
// BattleGroupMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleGroupMst;
class BattleGroupMstList : public cocos2d::CCObject {
public:
    static BattleGroupMstList* shared();
    BattleGroupMstList();
    ~BattleGroupMstList();
    void addObject(BattleGroupMst*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    BattleGroupMst* getObjectWithMissionID(std::string, int);
    void* getObjectWithBattleGroupID(std::string);
    void* getList(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
