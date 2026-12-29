#pragma once
// SummonerFriendInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerFriendInfo;
class SummonerFriendInfoList : public cocos2d::CCObject {
public:
    static SummonerFriendInfoList* shared();
    SummonerFriendInfoList();
    ~SummonerFriendInfoList();
    void addObject(SummonerFriendInfo*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    SummonerFriendInfo* getObjectWithUserID(std::string);
    bool exist(std::string);
    void setObjectWithUserID(SummonerFriendInfo*);
    // members
    char _p15[0x3];
    void* m_18;
};
