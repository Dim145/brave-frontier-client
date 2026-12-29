#pragma once
// UserSummonerArmsInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserSummonerArmsInfo : public cocos2d::CCObject {
public:
    UserSummonerArmsInfo();
    ~UserSummonerArmsInfo();
    void setUserID(std::string);
    std::string getUserID();
    void setSummonerArmID(std::string);
    std::string getSummonerArmID();
    void setExp(int);
    int getExp();
    void setLevel(int);
    int getLevel();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
    int m_4c;
};
