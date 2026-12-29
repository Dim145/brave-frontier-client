#pragma once
// CampaignMissionPartyDeckInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignFieldPartyScene;
class CampaignMissionPartyDeckInfo;
class CampaignMissionPartyDeckInfoList : public cocos2d::CCObject {
public:
    virtual ~CampaignMissionPartyDeckInfoList();
    static CampaignMissionPartyDeckInfoList* shared();
    CampaignMissionPartyDeckInfoList();
    void removeAllObjects();
    void removeObject(CampaignMissionPartyDeckInfo*);
    int getCount();
    void* getObjectIndex(int);
    void addObject(CampaignMissionPartyDeckInfo*);
    void* getObject(std::string);
    CampaignMissionPartyDeckInfo* getObjectDisp(int, int);
    void* getObjectFriendUnit(int);
    void* getObjectLeader(int);
    void* getObjectGuestID(std::string);
    void* getList(int);
    void exchangeObjectAtIndex(CampaignMissionPartyDeckInfo*, CampaignMissionPartyDeckInfo*);
    void objectMoveLast(CampaignMissionPartyDeckInfo*);
    void setPercentHp(int);
    void percentHpRenewal(int);
    std::string getDrawGuestUnitID(int);
    void deckUnitHpAll1(int);
    void sort();
    CampaignFieldPartyScene* changeDeck(CampaignMissionPartyDeckInfo*, int, int);
    void changeDeckExchange(CampaignMissionPartyDeckInfo*, CampaignMissionPartyDeckInfo*);
    std::string getSaveData();
    void setLoadData(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
