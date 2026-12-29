#pragma once
// UserTrialFriendInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FriendInfo;
class UserTrialFriendInfo : public cocos2d::CCObject {
public:
    UserTrialFriendInfo();
    ~UserTrialFriendInfo();
    void setData(FriendInfo*, int);
    int getDeckNum();
    void setDeckNum(int);
    FriendInfo* getFriendInfo();
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    void* m_20;
};
