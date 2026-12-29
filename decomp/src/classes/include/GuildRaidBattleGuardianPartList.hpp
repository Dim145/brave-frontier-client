#pragma once
// GuildRaidBattleGuardianPartList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildRaidBattleGuardianPart;
class GuildRaidBattleGuardianPartList : public cocos2d::CCObject {
public:
    static GuildRaidBattleGuardianPartList* shared();
    cocos2d::CCMutableArray<GuildRaidBattleGuardianPart*>* getGuildRaidBattleGuardianPartsByGuardianId(int a0);
    GuildRaidBattleGuardianPartList();
    ~GuildRaidBattleGuardianPartList();
    void* getList();
    void* getObject(int);
    long long getObjectByRoomGuardPartID(int);
    void addObject(GuildRaidBattleGuardianPart*);
    void removeAllObjects();
    int getCount();
    // members
    char _p15[0x3];
    void* m_18;
};
