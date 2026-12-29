#pragma once
// UnitExtMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitExtMst;
class UnitExtMstList : public cocos2d::CCObject {
public:
    static UnitExtMstList* shared();
    UnitExtMstList();
    ~UnitExtMstList();
    void addObject(UnitExtMst*);
    void removeAllObjects();
    int getCount();
    cocos2d::CCMutableArray<UnitExtMst*>* getList();
    UnitExtMst* getObject(std::string);
    void* getObjectAtIndex(int);
    std::string getAllKeys();
    bool isExtraSkillAbsUnit(std::string);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
};
