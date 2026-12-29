#pragma once
// UnitOmniEvoMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitOmniEvoMst;
class UnitOmniEvoMstList : public cocos2d::CCObject {
public:
    static UnitOmniEvoMstList* shared();
    UnitOmniEvoMstList();
    ~UnitOmniEvoMstList();
    void addObject(UnitOmniEvoMst*);
    void removeAllObjects();
    void* getArray();
    void* getCount();
    UnitOmniEvoMst* getObject(int, int);
    // members
    char _p15[0x3];
    void* m_18;
};
