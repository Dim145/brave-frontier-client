#pragma once
// UnitSkillLevelMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitSkillLevelMst;
class UnitSkillLevelMstList : public cocos2d::CCObject {
public:
    static UnitSkillLevelMstList* shared();
    UnitSkillLevelMstList();
    ~UnitSkillLevelMstList();
    void addObject(UnitSkillLevelMst*);
    std::string getKey(std::string, int);
    void addObjectTemporary(UnitSkillLevelMst*);
    void removeAllObjects();
    void removeAllObjectsTemporary();
    int getCount();
    UnitSkillLevelMst* getObject(int);
    UnitSkillLevelMst* getObject(std::string, int);
    int getMaxLevel(std::string);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
};
