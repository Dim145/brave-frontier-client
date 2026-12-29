#pragma once
// BattlePartyPassiveList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattlePartyPassive;
class BattlePartyPassiveList : public cocos2d::CCObject {
public:
    BattlePartyPassiveList();
    ~BattlePartyPassiveList();
    void addObject(BattlePartyPassive*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    void checkPassiveList();
    // members
    char _p15[0x3];
    void* m_18;
};
