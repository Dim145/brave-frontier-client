#pragma once
// ExtraPassiveSkillMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ExtraPassiveSkillMst;
class ExtraPassiveSkillMstList : public cocos2d::CCObject {
public:
    static ExtraPassiveSkillMstList* shared();
    ExtraPassiveSkillMstList();
    ~ExtraPassiveSkillMstList();
    void addObject(ExtraPassiveSkillMst*);
    void removeAllObjects();
    int getCount();
    ExtraPassiveSkillMst* getObject(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
