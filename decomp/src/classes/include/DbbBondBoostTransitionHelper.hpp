#pragma once
// DbbBondBoostTransitionHelper: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DbbBondBoostTransitionHelper : public cocos2d::CCObject {
public:
    static DbbBondBoostTransitionHelper* shared();
    DbbBondBoostTransitionHelper();
    ~DbbBondBoostTransitionHelper();
    void setOriginScene(int);
    int getOriginScene();
    void setLastUserUnitId(std::string);
    std::string getLastUserUnitId();
    void resetData();
    bool isTransitionable();
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    std::string m_20;
};
