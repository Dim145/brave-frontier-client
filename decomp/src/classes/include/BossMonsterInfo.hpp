#pragma once
// BossMonsterInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MonsterUnit;
class BossMonsterInfo : public cocos2d::CCObject {
public:
    static BossMonsterInfo* shared();
    BossMonsterInfo();
    ~BossMonsterInfo();
    std::string getBossID();
    void setBossID(std::string);
    void clear();
    void addChildMonster(MonsterUnit*);
    int getChildMonsterCount();
    void* getMainMonster();
    BattleUnit* getChildMonster(int);
    // members
    char _p15[0x3];
    std::string m_18;
    void* m_30;
};
