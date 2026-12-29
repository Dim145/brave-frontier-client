#pragma once
// ArenaBattleBaseInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ArenaBattleBaseInfo : public cocos2d::CCObject {
public:
    ArenaBattleBaseInfo();
    ~ArenaBattleBaseInfo();
    std::string getUserID();
    void setUserID(std::string);
    int getBattleID();
    void setBattleID(int);
    std::string getUserTeamInfo();
    void setUserTeamInfo(std::string);
    std::string getUserPartyInfo();
    void setUserPartyInfo(std::string);
    std::string getUserUnitInfo();
    void setUserUnitInfo(std::string);
    void setFriendMessage(std::string);
    std::string getFriendMessage();
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    char _p34[0x4];
    std::string m_38;
    std::string m_50;
    std::string m_68;
    std::string m_80;
};
