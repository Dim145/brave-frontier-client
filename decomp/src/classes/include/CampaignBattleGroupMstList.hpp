#pragma once
// CampaignBattleGroupMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignBattleGroupMst;
class CampaignBattleGroupMstList : public cocos2d::CCObject {
public:
    static CampaignBattleGroupMstList* shared();
    CampaignBattleGroupMstList();
    ~CampaignBattleGroupMstList();
    void removeAllObjects();
    int getCount();
    void addObject(CampaignBattleGroupMst*);
    CampaignBattleGroupMst* getObject(int);
    void* getObjectGroupID(std::string, int);
    void* getList();
    // members
    char _p15[0x3];
    void* m_18;
};
