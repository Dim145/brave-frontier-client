#pragma once
// ChallengeMisUserInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ChallengeMisUserInfoObj;
class ChallengeMisUserInfoList : public cocos2d::CCObject {
public:
    static ChallengeMisUserInfoList* shared();
    ChallengeMisUserInfoList();
    ~ChallengeMisUserInfoList();
    void removeAllObjects();
    void* getCount();
    void addObject(ChallengeMisUserInfoObj*);
    void setObject(std::string, long long, int);
    ChallengeMisUserInfoObj* getChallengeMisUserInfoObj(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
