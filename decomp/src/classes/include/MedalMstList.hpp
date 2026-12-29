#pragma once
// MedalMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MedalMst;
class MedalMstList : public cocos2d::CCObject {
public:
    static MedalMstList* shared();
    MedalMstList();
    ~MedalMstList();
    void addObject(MedalMst*);
    void removeAllObjects();
    int getCount();
    MedalMst* getObject(std::string);
    void* getObjectAtIndex(int);
    void* getObjectList();
    // members
    char _p15[0x3];
    void* m_18;
};
