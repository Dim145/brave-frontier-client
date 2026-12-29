#pragma once
// GuildRaidDifficultyMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildRaidDifficultyMst : public cocos2d::CCObject {
public:
    GuildRaidDifficultyMst();
    ~GuildRaidDifficultyMst();
    int getDifficultyID();
    void setDifficultyID(int);
    int getSquadCost();
    void setSquadCost(int);
    float getOutpostHpMod();
    void setOutpostHpMod(float);
    float getOutpostAtkMod();
    void setOutpostAtkMod(float);
    float getOutpostDefMod();
    void setOutpostDefMod(float);
    float getOutpostHelMod();
    void setOutpostHelMod(float);
    float getBossHpMod();
    void setBossHpMod(float);
    float getBossAtkMod();
    void setBossAtkMod(float);
    float getBossDefMod();
    void setBossDefMod(float);
    float getBossHelMod();
    void setBossHelMod(float);
    std::string getName();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    float m_20;
    float m_24;
    float m_28;
    float m_2c;
    float m_30;
    float m_34;
    float m_38;
    float m_3c;
};
