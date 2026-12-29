#pragma once
// ArenaBattleLog: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ArenaBattleLog : public cocos2d::CCObject {
public:
    static ArenaBattleLog* shared();
    ArenaBattleLog();
    void clear();
    ~ArenaBattleLog();
    int getSkillUseCnt();
    void setSkillUseCnt(int);
    void incSkillUseCnt(int);
    int getExtraSkillUseCnt();
    void setExtraSkillUseCnt(int);
    void incExtraSkillUseCnt(int);
    int getFirstTurnPlayerCnt();
    void setFirstTurnPlayerCnt(int);
    int getFirstTurnRivalCnt();
    void setFirstTurnRivalCnt(int);
    int getLastTurnPlayerCnt();
    void setLastTurnPlayerCnt(int);
    int getLastTurnRivalCnt();
    void setLastTurnRivalCnt(int);
    int getWeakElemKillCnt();
    void setWeakElemKillCnt(int);
    void incWeakElemKillCnt(int);
    void setHpMaxCnt(int);
    int getHpMaxCnt();
    void setSkillGageMaxCnt(int);
    int getSkillGageMaxCnt();
    void setMaxMultiKillCnt(int);
    int getMaxMultiKillCnt();
    std::string getHpPartyRest();
    void setHpPartyRest(std::string);
    std::string getHpEnemyRest();
    void setHpEnemyRest(std::string);
    std::string getBBPartyRest();
    void setBBPartyRest(std::string);
    std::string getBBEnemyRest();
    void setBBEnemyRest(std::string);
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    std::string m_40;
    std::string m_58;
    std::string m_70;
    std::string m_88;
};
