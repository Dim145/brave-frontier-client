#pragma once
// UserTrialPartyDeckList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserTrialPartyDeckList : public cocos2d::CCObject {
public:
    static UserTrialPartyDeckList* shared();
    UserTrialPartyDeckList();
    ~UserTrialPartyDeckList();
    void addObject(UserPartyDeck*);
    BasePartyInfoList* getObject(int);
    void* getObjectAtIndex(int);
    void* getObjectForNewTrial();
    int getCount();
    int getCountForNewTrial();
    int getCountForEp3Trial();
    void removeAllObjects();
    void removeObject(int);
    int getCost();
    int getCostForNewTrial();
    int getCostForEp3Trial();
    int getMinDeckNum();
    void setActiveDeckNum();
    void setActiveDeckNum(int);
    int getActiveDeckNum();
    void resetActiveDeckNum();
    bool nextDeckNum();
    // members
    char _p15[0x3];
    void* m_18;
    int m_20;
};
