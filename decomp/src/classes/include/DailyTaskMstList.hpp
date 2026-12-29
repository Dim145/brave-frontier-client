#pragma once
// DailyTaskMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DailyTaskMst;
class DailyTaskMstList : public cocos2d::CCObject {
public:
    static DailyTaskMstList* shared();
    DailyTaskMstList();
    ~DailyTaskMstList();
    void removeAllObjects();
    int getCount();
    void addObject(DailyTaskMst*);
    DailyTaskMst* getObject(int);
    int isListUpdated();
    bool isAllTaskCompleted();
    int getTaskCompleteCount();
    int getTaskIncompleteCount();
    void setPreviousItemCraftCount(float);
    float getPreviousItemCraftCount();
    void setPreviousPowerUpCount(float);
    float getPreviousPowerUpCount();
    void setPreviousArenaVictoryCount(float);
    float getPreviousArenaVictoryCount();
    void setPreviousMissionCompleteCount(float);
    float getPreviousMissionCompleteCount();
    void setPreviousVortexCompleteCount(float);
    float getPreviousVortexCompleteCount();
    // members
    char _p15[0x3];
    void* m_18;
    bool m_20;
    char _p21[0x3];
    float m_24;
    float m_28;
    float m_2c;
    float m_30;
    float m_34;
};
