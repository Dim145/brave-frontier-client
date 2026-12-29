#pragma once
// GuestUnitMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <UserUnitInfoBase.hpp>
class GuestUnitMst : public UserUnitInfoBase {
public:
    GuestUnitMst();
    ~GuestUnitMst();
    std::string getGuestID();
    void setGuestID(std::string);
    std::string getGuestName();
    void setGuestName(std::string);
    bool isHaveSuperBraveBurst();
    void setLeaderSkillID(std::string);
    std::string getLeaderSkillID();
    std::string getUltimateSkillID();
    void setUltimateSkillID(std::string);
    void* clone();
    // members
    std::string m_250;
    bool m_268;
    char _p269[0xf];
    void* m_278;
    std::string m_280;
    std::string m_298;
};
