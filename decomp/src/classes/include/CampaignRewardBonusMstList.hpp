#pragma once
// CampaignRewardBonusMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignRewardBonusMst;
class CampaignRewardBonusMstList : public cocos2d::CCObject {
public:
    static CampaignRewardBonusMstList* shared();
    CampaignRewardBonusMstList();
    ~CampaignRewardBonusMstList();
    void removeAllObjects();
    int getCount();
    void addObject(CampaignRewardBonusMst*);
    void* getObject(int);
    void* getObjectRewardID(std::string);
    void* getList();
    // members
    char _p15[0x3];
    void* m_18;
};
