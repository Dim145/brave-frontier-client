#pragma once
// FrontierGateUserUnitInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <UserUnitInfoList.hpp>
class FrontierGateUserUnitInfoList : public UserUnitInfoList {
public:
    static FrontierGateUserUnitInfoList* shared();
    FrontierGateUserUnitInfoList();
    ~FrontierGateUserUnitInfoList();
    void removeObjectWithFriend();
    // members
};
