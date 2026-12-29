#pragma once
// BattleCriticalEffect: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BattleBaseEffect.hpp>
class BattleCriticalEffect : public BattleBaseEffect {
public:
    virtual void initialize(); // 0x248
    virtual void update(); // 0x250
    BattleCriticalEffect();
    ~BattleCriticalEffect();
    static BattleCriticalEffect* create(int, float, float, int, int);
    // members
};
