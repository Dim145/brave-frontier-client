#pragma once
// UnitMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitMst;
class UnitMstList : public cocos2d::CCObject {
public:
    static UnitMstList* shared();
    UnitMstList();
    ~UnitMstList();
    void addObject(UnitMst*);
    void removeAllObjects();
    int getCount();
    void* getList();
    UnitMst* getObject(std::string);
    void* getObjectIDEf(std::string);
    void* getObjectAtIndex(int);
    void* getObjectAtDispOrder(int);
    void* getObjectWithCategory(int);
    int getMaxDispOrder();
    std::string getAllKeys();
    void updateSummonerMst();
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
};
