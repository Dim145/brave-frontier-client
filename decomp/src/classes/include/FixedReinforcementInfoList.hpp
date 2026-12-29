#pragma once
// FixedReinforcementInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FixedReinforcementInfo;
class FixedReinforcementInfoList : public cocos2d::CCObject {
public:
    static FixedReinforcementInfoList* shared();
    FixedReinforcementInfoList();
    ~FixedReinforcementInfoList();
    void addObject(FixedReinforcementInfo*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    void* getObjectWithHandleID(std::string);
    void useNoDLCList(bool);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
};
