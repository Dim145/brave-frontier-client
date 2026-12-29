#pragma once
// RaidMissionDefeatMonsterList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidMissionDefeatMonster;
class RaidMissionDefeatMonsterList : public cocos2d::CCObject {
public:
    static RaidMissionDefeatMonsterList* shared();
    RaidMissionDefeatMonsterList();
    ~RaidMissionDefeatMonsterList();
    void addObject(RaidMissionDefeatMonster*);
    void removeAllObjects();
    void* getCount();
    void* getObject(int);
    void* getObject(std::string);
    void add(std::string);
    std::string getCsv();
    // members
    char _p15[0x3];
    void* m_18;
};
