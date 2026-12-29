#pragma once
// UnitFESkillMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitFESkillMst;
class UnitFESkillMstList : public cocos2d::CCObject {
public:
    static UnitFESkillMstList* shared();
    UnitFESkillMstList();
    ~UnitFESkillMstList();
    void removeAllObjects();
    int getCount();
    void addObject(UnitFESkillMst*);
    void* getObject(int);
    UnitFESkillMst* getObjectFeID(std::string, std::string);
    void* getList();
    cocos2d::CCMutableArray<UnitFESkillMst*>* getUnitCategoryIDList(std::string, std::string);
    void sort();
    // members
    char _p15[0x3];
    void* m_18;
};
