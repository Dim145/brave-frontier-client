#pragma once
// TrialMissionMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class TrialMissionMst;
class TrialMissionMstList : public cocos2d::CCObject {
public:
    static TrialMissionMstList* shared();
    TrialMissionMstList();
    ~TrialMissionMstList();
    void addObject(TrialMissionMst*);
    void removeAllObjects();
    int getCount();
    TrialMissionMst* getObject(std::string);
    void* getObjectAtIndex(int);
    void* getObjectList();
    // members
    char _p15[0x3];
    void* m_18;
};
