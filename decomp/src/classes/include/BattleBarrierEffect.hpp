#pragma once
// BattleBarrierEffect: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleBarrierEffect {
public:
    BattleBarrierEffect();
    ~BattleBarrierEffect();
    static void createGuard(int, BattleUnit*, int, int);
    static void createBreak(int, BattleUnit*, int, int);
    void initialize();
    void update();
    // members
};
