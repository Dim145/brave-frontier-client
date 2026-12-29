#pragma once
// UnitSkillLevelMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitSkillLevelMst : public cocos2d::CCObject {
public:
    UnitSkillLevelMst();
    ~UnitSkillLevelMst();
    std::string getSkillID();
    void setSkillID(std::string);
    int getLv();
    void setLv(int);
    int getActiveTurn();
    void setActiveTurn(int);
    std::string getProcessParam();
    void setProcessParam(std::string);
    int getBraveBurstCost();
    void setBraveBurstCost(int);
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
    std::string m_38;
    int m_50;
};
