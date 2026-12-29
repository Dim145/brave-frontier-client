#pragma once
// BattleGroupMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleGroupMst : public cocos2d::CCObject {
public:
    virtual bool getFirstAttackMsgFlg() const; // 0x28
    virtual void setFirstAttackMsgFlg(bool); // 0x30
    BattleGroupMst();
    ~BattleGroupMst();
    std::string getBattleGroupID();
    void setBattleGroupID(std::string);
    std::string getMissionID();
    void setMissionID(std::string);
    int getBattleOrder();
    void setBattleOrder(int);
    void setBattleMonsterGroupID(std::string);
    std::string getBattleMonsterGroupID();
    void setBossFlg(bool);
    bool getBossFlg();
    void setFirstAttackRate(float);
    float getFirstAttackRate();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    int m_60;
    bool m_64;
    char _p65[0x3];
    float m_68;
    bool m_6c;
};
