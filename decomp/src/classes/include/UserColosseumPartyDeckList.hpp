#pragma once
// UserColosseumPartyDeckList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserColosseumPartyDeckList : public cocos2d::CCObject {
public:
    static UserColosseumPartyDeckList* shared();
    UserColosseumPartyDeckList();
    ~UserColosseumPartyDeckList();
    void removeAllObjects();
    void setSetDeckClassID(std::string);
    void removeObject(int);
    int getCount();
    void addObject(UserPartyDeck*);
    class BasePartyInfoList* getObject(int);
    void* getObjectAtIndex(int);
    int getMinDeckNum();
    int getActiveDeckNum();
    void setActiveDeckNum();
    void setActiveDeckNum(int);
    void resetActiveDeckNum();
    bool nextDeckNum();
    int getCost();
    std::string getSetDeckClassID();
    void deckUnitCheck();
    // members
    char _p15[0x3];
    void* m_18;
    int m_20;
    char _p24[0x4];
    std::string m_28;
};
