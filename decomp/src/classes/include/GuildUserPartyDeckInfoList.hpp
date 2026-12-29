#pragma once
// GuildUserPartyDeckInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildUserPartyDeckInfo;
class GuildUserPartyDeckInfoList : public cocos2d::CCObject {
public:
    static GuildUserPartyDeckInfoList* shared();
    GuildUserPartyDeckInfoList();
    ~GuildUserPartyDeckInfoList();
    void removeAllObjects();
    void* getCount();
    void addObject(GuildUserPartyDeckInfo*);
    cocos2d::CCMutableArray<GuildUserPartyDeckInfo*>* getActiveParty();
    void* getParty(int);
    void* getObjectFriendID(std::string, std::string);
    void* getFriendObject(std::string);
    void* getObjectWithUserUnitId(std::string);
    void* getList();
    bool isDeckDead(int);
    bool isDeckLowHP(int);
    // members
    char _p15[0x3];
    void* m_18;
};
