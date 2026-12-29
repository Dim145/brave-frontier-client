#pragma once
// RaidBossMemberDamageDisp: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBossMemberDamageDisp : public cocos2d::CCObject {
public:
    RaidBossMemberDamageDisp();
    ~RaidBossMemberDamageDisp();
    std::string getUserID();
    void setUserID(std::string);
    std::string getMonsterID();
    void setMonsterID(std::string);
    long long getDamage();
    void setDamage(long long);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    void* m_48;
};
