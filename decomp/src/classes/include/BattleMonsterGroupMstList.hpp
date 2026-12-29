#pragma once
// BattleMonsterGroupMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleMonsterGroupMst;
class BattleMonsterGroupMstList : public cocos2d::CCObject {
public:
    static BattleMonsterGroupMstList* shared();
    BattleMonsterGroupMstList();
    ~BattleMonsterGroupMstList();
    void addObject(BattleMonsterGroupMst*);
    void removeAllObjects();
    void* getCount();
    void* getObject(int);
    cocos2d::CCMutableArray<BattleMonsterGroupMst*>* getList(std::string);
    int contains(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
