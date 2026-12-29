#pragma once
// CampaignMapPointMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignMapPointMst;
class CampaignMapPointMstList : public cocos2d::CCObject {
public:
    static CampaignMapPointMstList* shared();
    CampaignMapPointMstList();
    ~CampaignMapPointMstList();
    void removeAllObjects();
    int getCount();
    void addObject(CampaignMapPointMst*);
    void* getObject(int);
    void* getObjectID(std::string, int);
    void* getList(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
