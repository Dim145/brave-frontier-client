#pragma once
// UnitCgsMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitCgsMst;
class UnitCgsMstList : public cocos2d::CCObject {
public:
    static UnitCgsMstList* shared();
    UnitCgsMstList();
    ~UnitCgsMstList();
    void addObject(UnitCgsMst*);
    void removeAllObjects();
    UnitCgsMst* getObject(std::string, int);
    std::string getFileName(std::string, int);
    int getCount();
    // members
    char _p15[0x3];
    void* m_18;
};
