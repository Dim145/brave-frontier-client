#pragma once
// CampaignRewardBonusInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignRewardBonusInfo;
class CampaignRewardBonusInfoList : public cocos2d::CCObject {
public:
    static CampaignRewardBonusInfoList* shared();
    CampaignRewardBonusInfoList();
    ~CampaignRewardBonusInfoList();
    void removeAllObjects();
    int getCount();
    void addObject(CampaignRewardBonusInfo*);
    void* getObject(int);
    void* getList();
    // members
    char _p15[0x3];
    void* m_18;
};
