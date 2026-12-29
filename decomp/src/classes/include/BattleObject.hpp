#pragma once
// BattleObject: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleObject : public cocos2d::CCNode {
public:
    virtual void stopAction() = 0; // 0x228
    virtual void reStartAction() = 0; // 0x230
    virtual float getSortY(); // 0x238
    virtual void setZorder(int); // 0x240
    BattleObject();
    ~BattleObject();
    // members
};
