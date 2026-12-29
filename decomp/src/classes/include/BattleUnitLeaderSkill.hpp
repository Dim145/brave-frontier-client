#pragma once
// BattleUnitLeaderSkill: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleUnitLeaderSkill : public cocos2d::CCObject {
public:
    BattleUnitLeaderSkill();
    ~BattleUnitLeaderSkill();
    std::string getSkillName();
    void setSkillName(std::string);
    std::string getDesc();
    void setDesc(std::string);
    std::string getUserDisID();
    void setUserDisID(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
};
