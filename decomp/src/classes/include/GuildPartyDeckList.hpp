#pragma once
// GuildPartyDeckList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BasePartyInfoList;
class UserPartyDeck;
class GuildPartyDeckList : public cocos2d::CCObject {
public:
    static GuildPartyDeckList* shared();
    GuildPartyDeckList();
    ~GuildPartyDeckList();
    void addObject(UserPartyDeck*);
    BasePartyInfoList* getObject(int);
    void* getObjectAtIndex(int);
    void* getObjectForNewGuild();
    int getCount();
    int getCountForNewGuild();
    int getCountForEp3Trial();
    void removeAllObjects();
    void removeObject(int);
    int getCost();
    int getCostForNewGuild();
    int getCostForEp3Trial();
    int getMinDeckNum();
    void setActiveDeckNum();
    void setActiveDeckNum(int);
    int getActiveDeckNum();
    void resetActiveDeckNum();
    bool nextDeckNum();
    int getMaxGuildPartyCost();
    int isSgGuildDeckUnit(std::string);
    // members
    char _p15[0x3];
    void* m_18;
    int m_20;
};
