#pragma once
// ChallengeArenaBattleInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ChallengeArenaBattleInfo : public cocos2d::CCObject {
public:
    static ChallengeArenaBattleInfo* shared();
    ChallengeArenaBattleInfo();
    ~ChallengeArenaBattleInfo();
    void clearData();
    int getFirstStrike();
    int getTurnCnt();
    void* getHighestDmgDealtByPlayerUnit();
    void* getTotalDmgReceivedByPlayer();
    void* getTotalDmgDealtByOpponent();
    void setFirstStrike(int);
    void setTurnCnt(int);
    void setHighestDmgDealtByPlayerUnit(long long);
    void setTotalDmgReceivedByPlayer(long long);
    void setTotalDmgDealtByOpponent(long long);
    void increaseTurnCnt(int);
    void increaseTotalDmgReceivedByPlayer(long long);
    void increaseTotalDmgDealtByOpponent(long long);
    std::string getNote();
    int getPlayerUnitCnt();
    void* getCAPlayerInitUnitHPInfo();
    void* getCAPlayerEndUnitHPInfo();
    void addPlayerUnitCnt(int);
    void addCAPlayerInitUnitHPInfo(long long);
    void addCAPlayerEndUnitHPInfo(long long);
    void saveLocalCABattleInfoData();
    void loadLocalCABattleInfoData();
    void clearLocalCABattleInfoData();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    void* m_20;
    void* m_28;
    void* m_30;
    int m_38;
    char _p3c[0x4];
    void* m_40;
    void* m_48;
};
