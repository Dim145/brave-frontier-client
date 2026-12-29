#pragma once
// UnitOmniEvoRecipeMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitOmniEvoRecipeMst;
class UnitOmniEvoRecipeMstList : public cocos2d::CCObject {
public:
    static UnitOmniEvoRecipeMstList* shared();
    UnitOmniEvoRecipeMstList();
    ~UnitOmniEvoRecipeMstList();
    void addObject(UnitOmniEvoRecipeMst*);
    void removeAllObjects();
    void* getArray();
    void* getCount();
    cocos2d::CCMutableArray<UnitOmniEvoRecipeMst*>* getArray(int, int, int);
    // members
    char _p15[0x3];
    std::vector<UnitOmniEvoRecipeMst*> m_18;
};
