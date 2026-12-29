#pragma once
// RaidRoomUserInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidRoomUserInfo;
class RaidRoomUserInfoList : public cocos2d::CCObject {
public:
    static RaidRoomUserInfoList* shared();
    RaidRoomUserInfoList();
    ~RaidRoomUserInfoList();
    void removeAllObjects();
    int getCount();
    void addObject(RaidRoomUserInfo*);
    RaidRoomUserInfo* getObject(int);
    void* getObjectUserID(std::string);
    void* getList();
    // members
    char _p15[0x3];
    void* m_18;
};
