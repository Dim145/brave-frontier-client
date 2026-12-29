#pragma once
// BattleEffectList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleBaseEffect;
class BattleEffectList : public cocos2d::CCObject {
public:
    static BattleEffectList* shared();
    BattleEffectList();
    ~BattleEffectList();
    void addObject(BattleBaseEffect*);
    void removeAllObjects();
    void* getCount();
    void* getObject(int);
    void update();
    void pause();
    void resume();
    // members
    char _p15[0x3];
    void* m_18;
    bool m_20;
};
