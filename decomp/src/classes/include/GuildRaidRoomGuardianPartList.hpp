#pragma once
// GuildRaidRoomGuardianPartList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildRaidRoomGuardianPart;
class GuildRaidRoomGuardianPartList : public cocos2d::CCObject {
public:
    static GuildRaidRoomGuardianPartList* shared();
    GuildRaidRoomGuardianPartList();
    ~GuildRaidRoomGuardianPartList();
    void* getList();
    void* getObject(int);
    void addObject(GuildRaidRoomGuardianPart*);
    void removeAllObjects();
    int getCount();
    void* getListByRoomGuardGroupID(int);
    void* getObjectByPartInfoID(int);
    // members
    char _p15[0x3];
    void* m_18;
};
