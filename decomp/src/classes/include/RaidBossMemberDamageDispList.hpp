#pragma once
// RaidBossMemberDamageDispList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBossMemberDamageDisp;
class RaidBossMemberDamageDispList : public cocos2d::CCObject {
public:
    static RaidBossMemberDamageDispList* shared();
    RaidBossMemberDamageDispList();
    ~RaidBossMemberDamageDispList();
    void addObject(RaidBossMemberDamageDisp*);
    void removeAllObjects();
    void removeObjects(cocos2d::CCMutableArray<RaidBossMemberDamageDisp*>*);
    int getCount();
    void* getObject(int);
    void add(std::string, std::string, long long);
    cocos2d::CCMutableArray<RaidBossMemberDamageDisp*>* getList(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
