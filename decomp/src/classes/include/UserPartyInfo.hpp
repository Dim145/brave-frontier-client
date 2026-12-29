#pragma once
// UserPartyInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserPartyInfo : public cocos2d::CCNode {
public:
    UserPartyInfo();
    ~UserPartyInfo();
    bool isLeader();
    bool isReserve();
    std::string getUserID();
    void setUserID(std::string);
    std::string getUserUnitID();
    void setUserUnitID(std::string);
    int getMemberType();
    void setMemberType(int);
    int getDispOrder();
    void setDispOrder(int);
    std::string getGuestID();
    void setGuestID(std::string);
    bool isGuest();
    bool isSummoner();
    void* clone();
    // members
    char _p15c[0x4];
    std::string m_160;
    std::string m_178;
    int m_190;
    int m_194;
    std::string m_198;
};
