#pragma once
// UserPartyInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BasePartyInfoList.hpp>
class BasePartyInfoList;
class UserPartyInfoList : public BasePartyInfoList {
public:
    static UserPartyInfoList* shared();
    void* getActiveDeck();
    UserPartyInfoList();
    ~UserPartyInfoList();
    bool isRaid();
    bool isArenaPt();
    bool isEp3();
    // members
};
