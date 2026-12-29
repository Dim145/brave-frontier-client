#pragma once
// ChallengeMisUserInfoObj: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ChallengeMisUserInfoObj : public cocos2d::CCObject {
public:
    ChallengeMisUserInfoObj();
    ~ChallengeMisUserInfoObj();
    std::string getMissionID();
    void setMissionID(std::string);
    long long getScore();
    void setScore(long long);
    int getStartFlag();
    void setStartFlag(int);
    int getTryNum();
    void setTryNum(int);
    // members
    char _p15[0x3];
    std::string m_18;
    void* m_30;
    int m_38;
    SafeInt m_3c;
};
