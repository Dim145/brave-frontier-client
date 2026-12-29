#pragma once
// UserArenaRuleInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BaseScene;
class BattleUnit;
class UserArenaRuleInfo : public cocos2d::CCObject {
public:
    static UserArenaRuleInfo* shared();
    UserArenaRuleInfo();
    ~UserArenaRuleInfo();
    bool isEnable();
    bool checkEnable(int);
    bool checkEnable(BattleUnit*, int);
    int getParam(int);
    void clear();
    BaseScene* setRule(int);
    std::string getImg();
    int getRuleID();
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    void* m_20;
    void* m_28;
    void* m_30;
    void* m_38;
};
