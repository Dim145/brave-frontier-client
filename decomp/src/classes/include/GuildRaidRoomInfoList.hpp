#pragma once
// GuildRaidRoomInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildRaidRoomInfo;
class GuildRaidRoomInfoList : public cocos2d::CCObject {
public:
    static GuildRaidRoomInfoList* shared();
    GuildRaidRoomInfoList();
    ~GuildRaidRoomInfoList();
    void* getList();
    GuildRaidRoomInfo* getObject(int);
    void addObject(GuildRaidRoomInfo*);
    void removeAllObjects();
    int getCount();
    // members
    char _p15[0x3];
    void* m_18;
};
