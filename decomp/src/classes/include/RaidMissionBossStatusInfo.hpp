#pragma once
// RaidMissionBossStatusInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidMissionBossStatusInfo : public cocos2d::CCNode {
public:
    RaidMissionBossStatusInfo();
    ~RaidMissionBossStatusInfo();
    std::string getMonsterID();
    void setMonsterID(std::string);
    int getStatus();
    void setStatus(int);
    int getEvaluate();
    void setEvaluate(int);
    std::string getParam();
    void setParam(std::string);
    // members
    char _p15c[0x4];
    std::string m_160;
    int m_178;
    int m_17c;
    std::string m_180;
};
