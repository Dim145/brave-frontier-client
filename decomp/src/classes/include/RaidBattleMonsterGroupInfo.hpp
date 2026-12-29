#pragma once
// RaidBattleMonsterGroupInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBattleMonsterGroupInfo : public cocos2d::CCObject {
public:
    RaidBattleMonsterGroupInfo();
    ~RaidBattleMonsterGroupInfo();
    std::string getMonsterID();
    void setMonsterID(std::string);
    int getBodyFlg();
    void setBodyFlg(int);
    int getNowHp();
    void setNowHp(int);
    int getTotalRecover();
    void setTotalRecover(int);
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
    int m_38;
};
