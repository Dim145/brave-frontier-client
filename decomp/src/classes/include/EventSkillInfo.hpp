#pragma once
// EventSkillInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class EventSkillInfo : public cocos2d::CCObject {
public:
    EventSkillInfo();
    ~EventSkillInfo();
    void setEventSkillId(std::string);
    std::string getEventSkillId();
    void setUnitIdParams(std::string);
    std::string getUnitIdParams();
    void setMissionIdParams(std::string);
    std::string getMissionIdParams();
    void setMonsterIdParams(std::string);
    std::string getMonsterIdParams();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
};
