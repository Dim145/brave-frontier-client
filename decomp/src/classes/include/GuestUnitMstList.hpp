#pragma once
// GuestUnitMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuestUnitMst;
class GuestUnitMstList : public cocos2d::CCObject {
public:
    static GuestUnitMstList* shared();
    GuestUnitMstList();
    ~GuestUnitMstList();
    void removeAllObjects();
    int getCount();
    void addObject(GuestUnitMst*);
    void* getObject(int);
    GuestUnitMst* getObjectID(std::string);
    void* getList();
    // members
    char _p15[0x3];
    void* m_18;
};
