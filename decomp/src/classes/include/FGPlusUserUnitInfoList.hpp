#pragma once
// FGPlusUserUnitInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitInfoList;
class FGPlusUserUnitInfoList : public UserUnitInfoList {
public:
    static FGPlusUserUnitInfoList* shared();
    FGPlusUserUnitInfoList();
    ~FGPlusUserUnitInfoList();
    void removeObjectWithFriend();
    void removeObjectByID(std::string, std::string);
    void* getObjectByUserUnitIDAndFriendID(std::string, std::string);
    // members
};
