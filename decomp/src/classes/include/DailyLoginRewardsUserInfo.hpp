#pragma once
// DailyLoginRewardsUserInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DailyLoginRewardsUserInfo : public cocos2d::CCObject {
public:
    static DailyLoginRewardsUserInfo* shared();
    DailyLoginRewardsUserInfo();
    ~DailyLoginRewardsUserInfo();
    void setId(int);
    int getId();
    void setUserCurrentCount(int);
    int getUserCurrentCount();
    void setUserLimitCount(int);
    int getUserLimitCount();
    bool isDailyLoginAvailable();
    void setCurrentDay(int);
    int getCurrentDay();
    void setDay(std::string);
    std::string getDay();
    void setMessage(std::string);
    std::string getMessage();
    void setNextRewardId(int);
    int getNextRewardId();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    bool m_24;
    char _p25[0x3];
    int m_28;
    char _p2c[0x4];
    std::string m_30;
    std::string m_48;
    int m_60;
};
