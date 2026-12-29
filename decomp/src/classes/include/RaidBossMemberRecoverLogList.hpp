#pragma once
// RaidBossMemberRecoverLogList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBossMemberRecoverLog;
class RaidBossMemberRecoverLogList : public cocos2d::CCObject {
public:
    static RaidBossMemberRecoverLogList* shared();
    RaidBossMemberRecoverLogList();
    ~RaidBossMemberRecoverLogList();
    void addObject(RaidBossMemberRecoverLog*);
    void removeAllObjects();
    void* getCount();
    void* getObject(std::string);
    void set(std::string, long long);
    long long getDispRecover(std::string);
    void incRecover(std::string, long long);
    // members
    char _p15[0x3];
    void* m_18;
};
