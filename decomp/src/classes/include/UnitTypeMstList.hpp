#pragma once
// UnitTypeMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitTypeMst;
class UnitTypeMstList : public cocos2d::CCObject {
public:
    static UnitTypeMstList* shared();
    UnitTypeMstList();
    ~UnitTypeMstList();
    void addObject(UnitTypeMst*);
    void removeAllObjects();
    int getCount();
    UnitTypeMst* getObject(int);
    // members
    char _p15[0x3];
    void* m_18;
};
