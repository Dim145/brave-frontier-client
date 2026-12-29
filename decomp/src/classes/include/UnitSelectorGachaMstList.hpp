#pragma once
// UnitSelectorGachaMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitSelectorGachaMst;
class UnitSelectorGachaMstList : public cocos2d::CCObject {
public:
    static UnitSelectorGachaMstList* shared();
    UnitSelectorGachaMstList();
    ~UnitSelectorGachaMstList();
    void addObject(UnitSelectorGachaMst*);
    void removeAllObjects();
    int getCount();
    std::vector<std::string> getKeys();
    UnitSelectorGachaMst* getObject(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
