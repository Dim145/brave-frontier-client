#pragma once
// MissionBreakInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MissionBreakInfo : public cocos2d::CCObject {
public:
    static MissionBreakInfo* shared();
    MissionBreakInfo();
    ~MissionBreakInfo();
    std::string getMissionSerialID();
    void setMissionSerialID(std::string);
    std::string getMissionBreakInfo();
    void setMissionBreakInfo(std::string);
    int getState();
    double setState(int);
    bool isMissionBreak();
    bool isEnableBreakInfo();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
};
