#pragma once
// FESkillMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FESkillMst;
class FESkillMstList : public cocos2d::CCObject {
public:
    static FESkillMstList* shared();
    FESkillMstList();
    ~FESkillMstList();
    void removeAllObjects();
    int getCount();
    void addObject(FESkillMst*);
    void* getObject(int);
    FESkillMst* getObjectFeID(std::string);
    void* getList();
    std::vector<std::string> getFeSkillParams(std::string, int);
    // members
    char _p15[0x3];
    void* m_18;
};
