#pragma once
// UserUnitDbbInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitDbbInfo;
class UserUnitDbbInfoList : public cocos2d::CCObject {
public:
    static UserUnitDbbInfoList* shared();
    UserUnitDbbInfoList();
    ~UserUnitDbbInfoList();
    void addObject(UserUnitDbbInfo*);
    void removeAllObjects();
    int getCount();
    std::string allKeys();
    UserUnitDbbInfo* objectForKey(std::string);
    std::string isUnitBondedToAnotherUnit(std::string);
    int isUnitFree(std::string);
    void getBondLevelViaUserUnitId(std::string, std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    void* m_30;
};
