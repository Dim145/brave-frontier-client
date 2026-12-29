#pragma once
// UnitFEGategoryMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitFEGategoryMst;
class UnitFEGategoryMstList : public cocos2d::CCObject {
public:
    static UnitFEGategoryMstList* shared();
    UnitFEGategoryMstList();
    ~UnitFEGategoryMstList();
    void removeAllObjects();
    int getCount();
    void addObject(UnitFEGategoryMst*);
    void* getObject(int);
    void* getList();
    cocos2d::CCMutableArray<UnitFEGategoryMst*>* getUnitIDList(std::string);
    void sort();
    // members
    char _p15[0x3];
    void* m_18;
};
