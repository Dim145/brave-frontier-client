#pragma once
// GuildRaidRoomMemberList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AP_USE_TYPE;
class GuildRaidRoomMember;
class GuildRaidRoomMemberList : public cocos2d::CCObject {
public:
    static GuildRaidRoomMemberList* shared();
    GuildRaidRoomMemberList();
    ~GuildRaidRoomMemberList();
    void* getArray();
    GuildRaidRoomMember* getObjectAtIndex(int);
    GuildRaidRoomMember* getObjectWithUserID(std::string);
    void* getObjectWithFriendID(std::string);
    void addObject(GuildRaidRoomMember*);
    void sortArrayByRoomMemberID();
    void removeAllObjects();
    int getIndexOfObject(GuildRaidRoomMember*);
    int getCount();
    int isUserInRoom(std::string);
    GuildRaidRoomMember* getMyUser();
    void deductAp(AP_USE_TYPE);
    bool hasEnoughAP(AP_USE_TYPE);
    // members
    char _p15[0x3];
    void* m_18;
};
