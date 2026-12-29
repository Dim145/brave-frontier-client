#pragma once
// DailyTaskBonusMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DailyTaskBonusMst;
class DailyTaskBonusMstList : public cocos2d::CCObject {
public:
    static DailyTaskBonusMstList* shared();
    DailyTaskBonusMstList();
    ~DailyTaskBonusMstList();
    void removeAllObjects();
    void getCount();
    void addObject(DailyTaskBonusMst*);
    DailyTaskBonusMst* getObject(int);
    // members
    char _p15[0x3];
    void* m_18;
};
