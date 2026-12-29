#pragma once
// AreaMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AreaMst;
class AreaMstList : public cocos2d::CCObject {
public:
    static AreaMstList* shared();
    AreaMstList();
    ~AreaMstList();
    void addObject(AreaMst*);
    void removeAllObjects();
    int getCount();
    AreaMst* getObject(int);
    AreaMst* getAreaMstWithAreaID(std::string);
    std::string getNewestAreaID(int, std::string);
    std::string getFirstAreaID(int, std::string);
    void* getActiveList(int, std::string);
    std::string getAreaLand(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
