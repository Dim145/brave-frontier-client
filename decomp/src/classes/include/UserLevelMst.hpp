#pragma once
// UserLevelMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserLevelMst : public cocos2d::CCObject {
public:
    UserLevelMst();
    ~UserLevelMst();
    int getLevel();
    void setLevel(int);
    int getExp();
    void setExp(int);
    int getActionP();
    void setActionP(int);
    int getDeckCost();
    void setDeckCost(int);
    int getFriendCnt();
    void setFriendCnt(int);
    int getAddFriendCnt();
    void setAddFriendCnt(int);
    int getSumFriendCnt();
    // members
    char _p15[0x3];
    SafeInt m_18;
    SafeInt m_24;
    SafeInt m_30;
    SafeInt m_3c;
    int m_48;
    int m_4c;
};
