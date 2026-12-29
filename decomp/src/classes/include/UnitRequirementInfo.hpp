#pragma once
// UnitRequirementInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitRequirementInfo : public cocos2d::CCObject {
public:
    UnitRequirementInfo();
    ~UnitRequirementInfo();
    void setUnitID(std::string);
    std::string getUnitID();
    void setMissionID(std::string);
    std::string getmissionID();
    void setHint(std::string);
    std::string getHint();
    void setRequirementFlag(int);
    int getRequirementFlag();
    std::string getSeries();
    void setSeries(std::string);
    void setOptionalCount(int);
    int getOptionalCount();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
    int m_78;
    int m_7c;
};
