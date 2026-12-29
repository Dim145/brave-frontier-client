#pragma once
// RaidBossRecoverLogList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBossRecoverLog;
class RaidBossRecoverLogList : public cocos2d::CCObject {
public:
    static RaidBossRecoverLogList* shared();
    RaidBossRecoverLogList();
    ~RaidBossRecoverLogList();
    void addObject(RaidBossRecoverLog*);
    void removeAllObjects();
    void* getCount();
    void* getObject(int);
    void* getObject(std::string);
    void incRecover(std::string, long long);
    std::string getCsv();
    // members
    char _p15[0x3];
    void* m_18;
};
