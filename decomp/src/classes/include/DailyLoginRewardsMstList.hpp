#pragma once
// DailyLoginRewardsMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DailyLoginRewardsMst;
class DailyLoginRewardsMstList : public cocos2d::CCObject {
public:
    static DailyLoginRewardsMstList* shared();
    DailyLoginRewardsMstList();
    ~DailyLoginRewardsMstList();
    void addObject(DailyLoginRewardsMst*);
    void removeAllObjects();
    int getCount();
    DailyLoginRewardsMst* getObject(int);
    std::vector<DailyLoginRewardsMst*> getRewardGroupViaGroupType(int);
    std::vector<int> getKeys();
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    void* m_28;
    void* m_30;
};
