#pragma once
// UnitEvoMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitEvoMst;
class UnitEvoMstList : public cocos2d::CCObject {
public:
    virtual ~UnitEvoMstList();
    static UnitEvoMstList* shared();
    UnitEvoMstList();
    void addObject(UnitEvoMst*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    UnitEvoMst* getObjectWithUnitID(std::string);
    void isEvoUnit(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
