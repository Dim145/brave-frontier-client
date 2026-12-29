#pragma once
// RaidBossMemberDamageLogList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBossMemberDamageLog;
class RaidBossMemberDamageLogList : public cocos2d::CCObject {
public:
    static RaidBossMemberDamageLogList* shared();
    RaidBossMemberDamageLogList();
    ~RaidBossMemberDamageLogList();
    void addObject(RaidBossMemberDamageLog*);
    void removeAllObjects();
    void* getCount();
    void* getObject(std::string, std::string);
    void set(std::string, std::string, long long, bool);
    long long getDispDamage(std::string, std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
