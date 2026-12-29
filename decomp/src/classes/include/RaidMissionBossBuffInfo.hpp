#pragma once
// RaidMissionBossBuffInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidMissionBossBuffInfo : public cocos2d::CCNode {
public:
    RaidMissionBossBuffInfo();
    ~RaidMissionBossBuffInfo();
    std::string getMonsterID();
    void setMonsterID(std::string);
    int getBuffID();
    void setBuffID(int);
    int getEvaluate();
    void setEvaluate(int);
    std::string getParam();
    void setParam(std::string);
    int getUbbFlg();
    void setUbbFlg(int);
    int getDbbFlg();
    void setDbbFlg(int);
    // members
    char _p15c[0x4];
    std::string m_160;
    int m_178;
    int m_17c;
    std::string m_180;
    int m_198;
    int m_19c;
};
