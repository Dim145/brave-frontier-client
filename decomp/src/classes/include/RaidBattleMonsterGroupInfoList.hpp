#pragma once
// RaidBattleMonsterGroupInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBattleMonsterGroupInfo;
class RaidBattleMonsterGroupInfoList : public cocos2d::CCObject {
public:
    static RaidBattleMonsterGroupInfoList* shared();
    RaidBattleMonsterGroupInfoList();
    ~RaidBattleMonsterGroupInfoList();
    void removeAllObjects();
    int getCount();
    void addObject(RaidBattleMonsterGroupInfo*);
    RaidBattleMonsterGroupInfo* getObject(int);
    void* getObjectWithMonsterID(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
