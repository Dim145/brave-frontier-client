#pragma once
// UserPartyDeckList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserPartyDeckList : public cocos2d::CCObject {
public:
    static UserPartyDeckList* shared();
    UserPartyDeckList();
    ~UserPartyDeckList();
    void removeAllObjects();
    void clearMultiDeckList();
    void addObject(UserPartyDeck*);
    BasePartyInfoList* getObject(int);
    void* getTypeList();
    void* getObject(int, int);
    void* getObjectAtIndex(int);
    int getCount();
    void* getCount(std::string);
    void exchangePartyInfo(int, int);
    void* deckCheck(cocos2d::CCMutableArray<UserPartyDeck*>*, int);
    bool isRaid();
    bool isArenaPt();
    bool isEp3();
    bool isSgGuild();
    bool isMulti();
    void deckCopyRaid();
    void deckCopyArena();
    void deckCopyMulti();
    int isNormalDeckUnit(std::string);
    int isRaidDeckUnit(std::string);
    int isArenaDeckUnit(std::string);
    int isEp3DeckUnit(std::string);
    void isSgGuildDeckUnit(std::string);
    int isMultiDeckUnit(std::string);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    void* m_28;
    void* m_30;
    void* m_38;
    void* m_40;
};
