#pragma once
// GuildRaidDifficultyMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildRaidDifficultyMst;
class GuildRaidDifficultyMstList : public cocos2d::CCObject {
public:
    static GuildRaidDifficultyMstList* shared();
    GuildRaidDifficultyMstList();
    ~GuildRaidDifficultyMstList();
    void* getList();
    GuildRaidDifficultyMst* getObject(int);
    void addObject(GuildRaidDifficultyMst*);
    void removeAllObjects();
    int getCount();
    // members
    char _p15[0x3];
    void* m_18;
};
