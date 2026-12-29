#pragma once
// UnitSkillMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitSkillMst;
class UnitSkillMstList : public cocos2d::CCObject {
public:
    static UnitSkillMstList* shared();
    UnitSkillMstList();
    ~UnitSkillMstList();
    void addObject(UnitSkillMst*);
    void addObjectTemporary(UnitSkillMst*);
    void removeAllObjects();
    void removeAllObjectsTemporary();
    int getCount();
    UnitSkillMst* getObject(std::string);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
};
