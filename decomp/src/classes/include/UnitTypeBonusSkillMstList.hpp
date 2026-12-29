#pragma once
// UnitTypeBonusSkillMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitTypeBonusSkillMst;
class UnitTypeBonusSkillMstList : public cocos2d::CCObject {
public:
    static UnitTypeBonusSkillMstList* shared();
    UnitTypeBonusSkillMstList();
    ~UnitTypeBonusSkillMstList();
    void addObject(UnitTypeBonusSkillMst*);
    void removeAllObjects();
    void removeObject(UnitTypeBonusSkillMst*);
    int getCount();
    std::string getSkillID(int, int);
    void* getObject(int);
    void* getObject(int, int);
    void* getObjectWithSkillID(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
