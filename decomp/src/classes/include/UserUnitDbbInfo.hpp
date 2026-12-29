#pragma once
// UserUnitDbbInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitDbbInfo : public cocos2d::CCObject {
public:
    UserUnitDbbInfo();
    ~UserUnitDbbInfo();
    std::string getDbbBondedUserUnitId();
    void setDbbBondedUserUnitId(std::string);
    std::string getUserUnitId();
    void setUserUnitId(std::string);
    int getBondLevel();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
};
