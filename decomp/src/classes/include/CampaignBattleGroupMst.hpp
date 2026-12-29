#pragma once
// CampaignBattleGroupMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignBattleGroupMst : public cocos2d::CCObject {
public:
    CampaignBattleGroupMst();
    ~CampaignBattleGroupMst();
    std::string getBattleGroupID();
    void setBattleGroupID(std::string);
    int getBattleOrder();
    void setBattleOrder(int);
    int getRate();
    void setRate(int);
    std::string getMonsterGroupID();
    void setMonsterGroupID(std::string);
    int getBossFlg();
    void setBossFlg(int);
    std::string getParam();
    void setParam(std::string);
    std::string getBossBgm();
    void setBossBgm(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
    std::string m_38;
    int m_50;
    char _p54[0x4];
    std::string m_58;
    std::string m_70;
};
