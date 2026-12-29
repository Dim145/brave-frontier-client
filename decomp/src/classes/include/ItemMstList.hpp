#pragma once
// ItemMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ItemMst;
class ItemMstList : public cocos2d::CCObject {
public:
    static ItemMstList* shared();
    ItemMstList();
    ~ItemMstList();
    void addObject(ItemMst*);
    void removeAllObjects();
    int getCount();
    void* getList();
    ItemMst* getObject(std::string);
    ItemMst* getObjectAtIndex(int);
    std::string allKeys();
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
};
