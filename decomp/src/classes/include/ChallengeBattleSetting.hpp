#pragma once
// ChallengeBattleSetting: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ChallengeBattleSetting : public cocos2d::CCObject {
public:
    virtual int getSparkScoreLimit() const; // 0x28
    virtual void setSparkScoreLimit(int); // 0x30
    virtual int getWeakDmgScoreLimit() const; // 0x38
    virtual void setWeakDmgScoreLimit(int); // 0x40
    static ChallengeBattleSetting* shared();
    ChallengeBattleSetting();
    ~ChallengeBattleSetting();
    float getSparkScoreRate();
    void setSparkScoreRate(float);
    float getOverKillScoreRate();
    void setOverKillScoreRate(float);
    float getMultiKillScoreRate();
    void setMultiKillScoreRate(float);
    float getBbKillScoreRate();
    void setBbKillScoreRate(float);
    float getWeakDmgScoreRate();
    void setWeakDmgScoreRate(float);
    float getTotalDmgScoreRate();
    void setTotalDmgScoreRate(float);
    void setWinScoreRate(float);
    float getWinScoreRate();
    int getOneTurnWinScoreAdd();
    void setOneTurnWinScoreAdd(int);
    int getThreeTurnWinScoreAdd();
    void setThreeTurnWinScoreAdd(int);
    void setHeartCrystalRate(float);
    float getHeartCrystalRate();
    void setBattleCrystalRate(float);
    float getBattleCrystalRate();
    void setHeartCrystalDropPer(float);
    float getHeartCrystalDropPer();
    void setBattleCrystalDropPer(float);
    float getBattleCrystalDropPer();
    void setItemUseEnable(bool);
    bool isItemUseEnable();
    void setItemBonusScoreAdd(int);
    int getItemBonusScoreAdd();
    void setHeartCrystalBonusParam(std::string);
    std::string getHeartCrystalBonusParam();
    void setBattleCrystalBonusParam(std::string);
    std::string getBattleCrystalBonusParam();
    void setDeadNoneBonusScoreAdd(int);
    int getDeadNoneBonusScoreAdd();
    void setSgOverkillScoreRate(float);
    float getSgOverkillScoreRate();
    void setSgBossScoreRate(float);
    float getSgBossScoreRate();
    // members
    char _p15[0x3];
    float m_18;
    float m_1c;
    float m_20;
    float m_24;
    float m_28;
    float m_2c;
    float m_30;
    int m_34;
    int m_38;
    float m_3c;
    float m_40;
    float m_44;
    float m_48;
    bool m_4c;
    char _p4d[0x3];
    int m_50;
    char _p54[0x4];
    std::string m_58;
    std::string m_70;
    int m_88;
    int m_8c;
    int m_90;
    float m_94;
    float m_98;
};
