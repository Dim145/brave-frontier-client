#pragma once
// UserPartyDeck: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BasePartyInfoList.hpp>
class UserPartyDeck : public BasePartyInfoList {
public:
    UserPartyDeck();
    ~UserPartyDeck();
    int getDeckType();
    void setDeckType(int);
    int getDeckNum();
    void setDeckNum(int);
    void copy(UserPartyDeck*);
    void copyWithoutSummoner(UserPartyDeck*);
    bool isUserUnitExists();
    // members
    int m_20;
    int m_24;
};
