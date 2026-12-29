#pragma once
// UserFixPartyDeckList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserPartyDeck;
class UserFixPartyDeckList : public cocos2d::CCObject {
public:
    static UserFixPartyDeckList* shared();
    UserFixPartyDeckList();
    ~UserFixPartyDeckList();
    void addObject(UserPartyDeck*);
    void* getObject(int);
    void* getObjectAtIndex(int);
    int getCount();
    void removeAllObjects();
    void resetDeckInfo();
    void saveDeckData();
    void loadDeckData();
    // members
    char _p15[0x3];
    void* m_18;
};
