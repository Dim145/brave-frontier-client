#pragma once
// MonsterMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MonsterMst;
class MonsterMstList : public cocos2d::CCObject {
public:
    static MonsterMstList* shared();
    MonsterMstList();
    ~MonsterMstList();
    void addObject(MonsterMst*);
    void removeAllObjects();
    int getCount();
    MonsterMst* getObject(std::string);
    std::string allKeys();
    // members
    char _p15[0x3];
    void* m_18;
};
