#pragma once
#include "SafeFloat.hpp"
// BattleTreasureItem: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleTreasureItem : public cocos2d::CCObject {
public:
    virtual ~BattleTreasureItem();
    __attribute__((noinline)) BattleTreasureItem() : m_18(0.0f), m_24(0), m_40(0) {}
    // members
    char _p15[0x3];
    SafeFloat m_18;
    int m_24;
    std::string m_28;
    SafeInt m_40;
    void setName(std::string v) { m_28 = v; }
};
