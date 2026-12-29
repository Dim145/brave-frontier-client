#pragma once
// FGPlusPartyDeckInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FGPlusPartyDeckInfo;
class FGPlusPartyDeckInfoList : public cocos2d::CCObject {
public:
    static FGPlusPartyDeckInfoList* shared();
    FGPlusPartyDeckInfoList();
    ~FGPlusPartyDeckInfoList();
    int getCount();
    void removeAllObjects(bool);
    void removeAllFromFullList(bool);
    void removeAllFromActiveList(bool);
    void removeAllFromReserveList(bool);
    void removeAllFromBattleList(bool);
    void removeObject(FGPlusPartyDeckInfo*, bool);
    void removeActiveObject(FGPlusPartyDeckInfo*, bool);
    void removeReserveObject(FGPlusPartyDeckInfo*, bool);
    void removeObjectWithFriend();
    void addObject(FGPlusPartyDeckInfo*);
    void addActiveObject(FGPlusPartyDeckInfo*);
    void addReserveObject(FGPlusPartyDeckInfo*);
    void addBattleObject(FGPlusPartyDeckInfo*);
    FGPlusPartyDeckInfo* getObject(int);
    void* getActiveObject(int);
    void* getReserveObject(int);
    void* getBattleObject(int);
    void* getObjectID(std::string);
    void* getObjectDisp(int);
    void* getActiveObjectDisp(int);
    void* getReserveObjectDisp(int);
    void* getObjectFriend();
    FGPlusPartyDeckInfo* getObjectFriendByID(std::string, std::string);
    FGPlusPartyDeckInfo* getObjectFriendNewAdd();
    void* getObjectLeader();
    void* getObjectWithUserUnitID(std::string);
    void* getActiveObjectLeader();
    void* getFullList();
    void* getActiveList();
    void* getReserveList();
    void* getBattleList();
    void setPercentHp();
    void percentHpRenewal();
    bool isDataInit();
    void reviving();
    void setMemberType(std::string, int);
    void changeDeckExchange(FGPlusPartyDeckInfo*, FGPlusPartyDeckInfo*);
    void changeDeck(FGPlusPartyDeckInfo*, int, int);
    void sortPartyDeckInfoList();
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    void* m_28;
    void* m_30;
};
