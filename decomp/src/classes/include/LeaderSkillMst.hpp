#pragma once
// LeaderSkillMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LeaderSkillMst : public cocos2d::CCObject {
public:
    LeaderSkillMst();
    ~LeaderSkillMst();
    std::string getLeaderSkillID();
    void setLeaderSkillID(std::string);
    std::string getLeaderSkillName();
    void setLeaderSkillName(std::string);
    std::string getProcessID();
    void setProcessID(std::string);
    std::string getProcessParam();
    void setProcessParam(std::string);
    std::string getDescription();
    void setDescription(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    std::string m_48;
    std::string m_60;
    bool m_78;
    char _p79[0xf];
    void* m_88;
};
