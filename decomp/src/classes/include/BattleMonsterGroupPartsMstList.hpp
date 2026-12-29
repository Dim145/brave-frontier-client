#pragma once
// BattleMonsterGroupPartsMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleMonsterGroupPartsMst;
class BattleMonsterGroupPartsMstList : public cocos2d::CCObject {
public:
    static BattleMonsterGroupPartsMstList* shared();
    BattleMonsterGroupPartsMstList();
    ~BattleMonsterGroupPartsMstList();
    void removeAllObjects();
    int getCount();
    void addObject(BattleMonsterGroupPartsMst*);
    void* getObject(int);
    void* getObjectID(std::string, std::string);
    void* getList();
    // members
    char _p15[0x3];
    void* m_18;
};
