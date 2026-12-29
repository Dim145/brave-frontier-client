#pragma once
// GuildGuardianPartMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildGuardianPartMst;
class GuildGuardianPartMstList : public cocos2d::CCObject {
public:
    static GuildGuardianPartMstList* shared();
    GuildGuardianPartMstList();
    ~GuildGuardianPartMstList();
    void removeAllObjects();
    void addObject(GuildGuardianPartMst*);
    int getCount();
    void* getList();
    void* getListForGuardianGroup(int);
    GuildGuardianPartMst* getObject(int);
    // members
    char _p15[0x3];
    void* m_18;
};
