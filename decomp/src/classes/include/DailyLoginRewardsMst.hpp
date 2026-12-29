#pragma once
// DailyLoginRewardsMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DailyLoginRewardsMst : public cocos2d::CCObject {
public:
    DailyLoginRewardsMst();
    ~DailyLoginRewardsMst();
    void setId(int);
    int getId();
    void setGroupType(int);
    int getGroupType();
    void setPresentType(int);
    int getPresentType();
    void setTargetId(std::string);
    std::string getTargetId();
    void setTargetCount(int);
    int getTargetCount();
    void setTargetParam(std::string);
    std::string getTargetParam();
    void setRate(std::string);
    std::string getRate();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    char _p24[0x4];
    std::string m_28;
    int m_40;
    char _p44[0x4];
    std::string m_48;
    std::string m_60;
};
