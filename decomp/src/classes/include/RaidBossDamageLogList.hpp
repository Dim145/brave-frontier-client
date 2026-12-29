#pragma once
// RaidBossDamageLogList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBossDamageLog;
class RaidBossDamageLogList : public cocos2d::CCObject {
public:
    static RaidBossDamageLogList* shared();
    RaidBossDamageLogList();
    ~RaidBossDamageLogList();
    void addObject(RaidBossDamageLog*);
    void removeAllObjects();
    void* getCount();
    void* getObject(int);
    void* getObject(std::string);
    void incDamage(std::string, long long);
    std::string getCsv();
    std::string getGuildCsv();
    // members
    char _p15[0x3];
    void* m_18;
};
