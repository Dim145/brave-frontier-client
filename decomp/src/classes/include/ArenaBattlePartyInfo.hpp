#pragma once
// ArenaBattlePartyInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <ArenaBattleBaseInfo.hpp>
class ArenaBattleBaseInfo;
class ArenaBattlePartyInfo : public ArenaBattleBaseInfo {
public:
    static ArenaBattleBaseInfo* shared();
    ArenaBattlePartyInfo();
    void clear();
    ~ArenaBattlePartyInfo();
    // members
};
