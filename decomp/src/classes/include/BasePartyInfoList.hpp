#pragma once
// BasePartyInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitInfoBase;
class CampaignPartyScene;
class UserPartyInfo;
class BasePartyInfoList : public cocos2d::CCObject {
public:
    BasePartyInfoList();
    ~BasePartyInfoList();
    void sort();
    void trialSort();
    void campaignSort();
    CampaignPartyScene* addObject(UserPartyInfo*);
    void removeAllObjects();
    int getCount();
    UserPartyInfo* getObject(int);
    void* getObjectWithType(int, int);
    UserPartyInfo* getObjectWithOrder(int);
    void* getObjectWithUserUnitID(std::string);
    bool exist(std::string);
    bool existWithType(int, int);
    std::string getLeaderUserUnitID();
    UserPartyInfo* getLeaderInfo();
    void setObject(std::string, int, int);
    void removeObject(int, int);
    void removeObjectWithOrder(int);
    bool removeObjectUnitID(std::string);
    bool removeObjectWithUserUnitID(std::string);
    void changeObject(std::string, int);
    void changeObjectForNewTrial(std::string, int);
    int getCost();
    void* getLeaderPartyInfo();
    UserUnitInfoBase* getLeaderUserUnitInfo();
    void* getInfoList();
    // members
    char _p15[0x3];
    void* m_18;
};
