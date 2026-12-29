#pragma once
// ChallengeBattleResultList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MissionBattleManager;
class ChallengeBattleResultList : public cocos2d::CCObject {
public:
    static ChallengeBattleResultList* shared();
    ChallengeBattleResultList();
    void clear();
    ~ChallengeBattleResultList();
    void setClearBattleOrder(int);
    void addObject(int);
    void* getObject(int);
    void removeAllObjects();
    void* getCount();
    void setMissionID(std::string);
    void setAllClearFlg(bool);
    std::string getNote();
    int getClearBattleOrder();
    int getTotalSparkCnt();
    int getTotalOverKillCnt();
    int getTotalMultiKillCnt();
    int getTotalBbKillCnt();
    int getTotalWeakAtkCnt();
    void* getTotalDmg();
    int getTotalOneTurnWinCnt();
    int getTotalThreeTurnWinCnt();
    int getTotalHeartCrystalCnt();
    int getTotalBattleCrystalCnt();
    int getTotalScoreCrystalCnt();
    int getTotalItemUseCnt();
    int getTotalDeadCnt();
    int getTotalTurnCnt();
    void* getSgTotalOverkillScore();
    void* getSgTotalEnemyHp();
    std::string getSgBossFlg();
    void* getTotalSgSparkDmg();
    void* getTotalSgWeakAtkDmg();
    int getTotalRevDmg();
    long long getTotalScore();
    int getTotalWinBonusScore();
    int getDeadNoneBonusScore();
    int getTotalSparkBonsusScore();
    int getTotalOverKillBonsusScore();
    int getTotalMultiKillBonusScore();
    int getTotalWeakAtkBonusScore();
    int getTotalSgSparkDmgScore();
    int getTotalSgWeakAtkDmgScore();
    long long getTotalScore(int);
    bool getSparkScore(int);
    bool getOverKillScore(int);
    bool getMultiKillScore(int);
    bool getBbKillScore(int);
    bool getWeakAtkScore(int);
    void* getTotalDmgScore(int);
    bool getOneTurnWinScore(int);
    bool getThreeTurnWinScore(int);
    bool getHeartCrystalScore(int);
    bool getBattleCrystalScore(int);
    bool getScoreCrystalScore(int);
    int getSparkCnt(int);
    void setSparkCnt(int, int);
    void incSparkCnt(int, int);
    int getOverKillCnt(int);
    void setOverKillCnt(int, int);
    void incOverKillCnt(int, int);
    int getMultiKillCnt(int);
    void setMultiKillCnt(int, int);
    void incMultiKillCnt(int, int);
    int getBbKillCnt(int);
    void setBbKillCnt(int, int);
    void incBbKillCnt(int, int);
    int getWeakAtkCnt(int);
    void setWeakAtkCnt(int, int);
    void incWeakAtkCnt(int, int);
    long long getTotalDmg(int);
    void setTotalDmg(int, long long);
    void incTotalDmg(int, long long);
    bool getOneTurnWin(int);
    void setOneTurnWin(int, bool);
    bool getThreeTurnWin(int);
    void setThreeTurnWin(int, bool);
    int getHeartCrystalCnt(int);
    void setHeartCrystalCnt(int, int);
    void incHeartCrystalCnt(int, int);
    int getBattleCrystalCnt(int);
    void setBattleCrystalCnt(int, int);
    void incBattleCrystalCnt(int, int);
    int getScoreCrystalCnt(int);
    void setScoreCrystalCnt(int, int);
    void incScoreCrystalCnt(int, int);
    int getWinCnt(int);
    void setWinCnt(int, int);
    void incWinCnt(int, int);
    int getItemUseCnt(int);
    void setItemUseCnt(int, int);
    void incItemUseCnt(int, int);
    int getDeadCnt(int);
    void setDeadCnt(int, int);
    void incDeadCnt(int, int);
    void incTurnCnt(int, int);
    void incTotalRevDmg(int, long long);
    void* getTotalWinCnt();
    void setEndFlg(bool);
    std::string createSuspendData();
    void loadSuspendData(std::string);
    void setBattleManager(MissionBattleManager*);
    void setSgTotalEnemyHp(int, int);
    void setSgBossFlg(int, bool);
    void incSgSparkDmg(int, long long);
    void incSgWeakAtkDmg(int, long long);
    // members
    char _p15[0x3];
    void* m_18;
    bool m_20;
    char _p21[0x7];
    void* m_28;
    char _p30[0x8];
    void* m_38;
    bool m_40;
    char _p41[0x7];
    bool m_48;
    char _p49[0x7];
    void* m_50;
    void* m_58;
    int m_60;
    char _p64[0x4];
    void* m_68;
};
