#pragma once
// DamageLogList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleUnit;
class DamageLogList : public cocos2d::CCObject {
public:
    static DamageLogList* shared();
    DamageLogList();
    ~DamageLogList();
    void add(BattleUnit*, BattleUnit*, long long);
    void removeAllObjects();
    void removeObjects(BattleUnit*);
    void* getCount();
    void* getObject(int);
    int getGiveDamage(BattleUnit*);
    int getGiveDamage(BattleUnit*, BattleUnit*);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    void* m_28;
};
