#pragma once
#include "MissionUnitDropInfo.hpp"
#include "MissionTreasureBoxDropInfo.hpp"
// MissionDropInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MissionUnitDropInfo;
class MissionTreasureBoxDropInfo;
class MissionDropInfo : public cocos2d::CCObject {
public:
    MissionDropInfo();
    ~MissionDropInfo();
    int getBattleOrder();
    void setBattleOrder(int);
    void parseUnitDropInfo(std::string);
    MissionUnitDropInfo* getDropUnit(int);
    bool isDropUnit(int);
    void parseTreasureBoxDropInfo(std::string);
    bool isDropTreasureBox(int);
    MissionTreasureBoxDropInfo* getDropTreasureBox(int);
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    void* m_20;
    void* m_28;
};
