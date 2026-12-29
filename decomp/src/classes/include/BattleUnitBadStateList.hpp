#pragma once
// BattleUnitBadStateList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleUnitBadState;
class BattleUnitBadStateList : public cocos2d::CCObject {
public:
    BattleUnitBadStateList(BattleUnit*);
    ~BattleUnitBadStateList();
    void update();
    void load(int, int);
    bool set(int);
    bool set(int, int);
    bool set(int, int, int);
    bool set(int, int, int, bool);
    BattleUnitBadState* get(int);
    void raidSharingStatusListAdd(BattleUnitBadState*);
    void setEffectAnim(int, int);
    bool exist(int);
    void decTurn();
    int getTurnDecHp();
    void clear();
    void clear(int);
    cocos2d::CCMutableArray<BattleUnitBadState*>* getDispList();
    unsigned int getCount();
    cocos2d::CCMutableArray<BattleUnitBadState*>* getList();
    bool isBadState();
    bool isBadState(int);
    void exitTurn();
    bool updateMultiEnemy(bool, double);
    bool isMultiParent();
    // members
    char _p15[0x3];
    cocos2d::CCMutableArray<BattleUnitBadState*>* m_18;
    BattleUnit* m_20;
};
