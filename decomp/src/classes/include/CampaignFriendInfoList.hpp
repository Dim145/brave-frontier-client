#pragma once
// CampaignFriendInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignFriendInfo;
class FriendInfo;
class CampaignFriendInfoList : public cocos2d::CCObject {
public:
    static CampaignFriendInfoList* shared();
    CampaignFriendInfoList();
    ~CampaignFriendInfoList();
    void removeAllObjects();
    void removeObject(CampaignFriendInfo*);
    int getCount();
    void addObject(FriendInfo*, int);
    CampaignFriendInfo* getObjectAtIndex(int);
    void* getObjectAtDeckNum(int);
    void* getFriendInfoObjectAtIndex(int);
    FriendInfo* getFriendInfoObject(int);
    CampaignFriendInfo* getObjectFriendID(std::string);
    void getObjectFriendInfoAtFriendID(std::string);
    void* getList();
    std::string getSaveData();
    void setLoadData(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
