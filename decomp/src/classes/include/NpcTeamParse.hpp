#pragma once
// NpcTeamParse: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class NpcTeamParse : public cocos2d::CCObject {
public:
    NpcTeamParse(std::string);
    void parse(std::string);
    ~NpcTeamParse();
    std::string getUserID();
    void setUserID(std::string);
    std::string getFriendMessage();
    void setFriendMessage(std::string);
    int getTeamLevel();
    int getGuildID();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
    int m_4c;
};
