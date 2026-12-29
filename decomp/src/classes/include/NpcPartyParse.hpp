#pragma once
// NpcPartyParse: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class NpcPartyParse : public cocos2d::CCObject {
public:
    NpcPartyParse();
    ~NpcPartyParse();
    std::string getUserUnitID();
    void setUserUnitID(std::string);
    int getMemberType();
    void setMemberType(int);
    int getDispOrder();
    void setDispOrder(int);
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
};
