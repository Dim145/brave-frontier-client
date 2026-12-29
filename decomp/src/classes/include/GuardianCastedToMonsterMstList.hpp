#pragma once
// GuardianCastedToMonsterMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MonsterMst;
class GuardianCastedToMonsterMstList : public cocos2d::CCObject {
public:
    virtual ~GuardianCastedToMonsterMstList();
    static GuardianCastedToMonsterMstList* shared();
    void removeAllObjects();
    void addObject(MonsterMst*);
    GuardianCastedToMonsterMstList();
    int getCount();
    void* getObject(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
