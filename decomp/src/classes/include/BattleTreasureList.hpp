#pragma once
// BattleTreasureList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleTreasure;
class BattleTreasureList : public cocos2d::CCObject {
public:
    static BattleTreasureList* shared();
    BattleTreasureList();
    ~BattleTreasureList();
    void* getList();
    void addObject(BattleTreasure*);
    BattleTreasure* getObject(int);
    void removeAllObjects();
    void removeObject(BattleTreasure*);
    int getCount();
    int getNotOpenCount();
    int getRestCount();
    // members
    char _p15[0x3];
    void* m_18;
};
