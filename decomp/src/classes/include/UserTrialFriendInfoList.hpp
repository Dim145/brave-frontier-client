#pragma once
// UserTrialFriendInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserTrialFriendInfo;
class UserTrialFriendInfoList : public cocos2d::CCObject {
public:
    static UserTrialFriendInfoList* shared();
    UserTrialFriendInfoList();
    ~UserTrialFriendInfoList();
    void clear();
    void addFriend(FriendInfo*, int);
    int getCount();
    UserTrialFriendInfo* getObject(int);
    UserTrialFriendInfo* getObjectAtIndex(int);
    void* getFriendInfoObject(int);
    FriendInfo* getFriendInfoObjectAtIndex(int);
    void removeFriendObject(UserTrialFriendInfo*);
    std::string createSuspendData();
    void loadSuspendData(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
