#pragma once
// BattleLog: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CountData;
class BattleLog : public cocos2d::CCObject {
public:
    virtual int getUBBKoCnt() const; // 0x28
    virtual void setUBBKoCnt(int); // 0x30
    virtual int getDefeatedWaveCount() const; // 0x38
    virtual void setDefeatedWaveCount(int); // 0x40
    virtual const long long getReceivedDamage() const; // 0x48
    virtual void setReceivedDamage(long long); // 0x50
    virtual int getWeakElementalAttackCount() const; // 0x58
    virtual void setWeakElementalAttackCount(int); // 0x60
    static BattleLog* shared();
    BattleLog();
    void clear();
    ~BattleLog();
    int getBattleCrystalNum();
    void setBattleCrystalNum(int);
    void incBattleCrystalNum(int);
    int getHeartCrystalNum();
    void setHeartCrystalNum(int);
    void incHeartCrystalNum(int);
    int getMaxTurnDamage();
    long long getMaxTurnDamageLong();
    void setMaxTurnDamage(long long);
    void resetMaxTurnDamage();
    int getMaxTurnSparkCnt();
    void setMaxTurnSparkCnt(int);
    void resetMaxTurnSparkCnt();
    int getTurnSparkCnt();
    void setTurnSparkCnt(int);
    int getSparkCnt();
    void setSparkCnt(int);
    void incSparkCnt(int);
    int getSkillUseCnt();
    void setSkillUseCnt(int);
    void incSkillUseCnt(int);
    int getBBUseCnt();
    void incBBUseCnt(int);
    int getSBBUseCnt();
    void incSBBUseCnt(int);
    int getUBBUseCnt();
    void incUBBUseCnt(int);
    int getMimicCnt();
    void setMimicCnt(int);
    void incMimicCnt(int);
    int getDefeatUnitCnt();
    void setDefeatUnitCnt(int);
    void incDefeatUnitCnt(int);
    std::string getDefeatUnitsInfo();
    void setDefeatUnitsInfo(std::string);
    int getAllKnockDown();
    void setAllKnockDown(int);
    int getTimeOut();
    void setTimeOut(int);
    int getPerfect();
    void setPerfect(int);
    int getBbKnockDownCnt();
    void setBbKnockDownCnt(int);
    void incBbKnockDownCnt(int);
    long long getSumDamage();
    void setSumDamage(long long);
    void incSumDamage(long long);
    long long getTurnDamage();
    void setTurnDamage(long long);
    void incTurnDamage(long long);
    long long getOneAttackDamage();
    void setOneAttackDamage(long long);
    long long getSummonerOneAttackDamage();
    void setSummonerOneAttackDamage(long long);
    long long getSumHeal();
    void setSumHeal(long long);
    void incSumHeal(long long);
    int getOverKillAttackCnt();
    void setOverKillAttackCnt(int);
    void incOverKillAttackCnt(int);
    int getEscapeCnt();
    void setEscapeCnt(int);
    void incEscapeCnt(int);
    void setMaxTurnBattleCrystalNum(int);
    int getMaxTurnBattleCrystalNum();
    void resetMaxTurnBattleCrystalNum();
    void setMaxTurnHeartCrystalNum(int);
    int getMaxTurnHeartCrystalNum();
    void resetMaxTurnHeartCrystalNum();
    void setMaxTurnOverKill(int);
    int getMaxTurnOverKill();
    int getMaxTurnCriticalCnt();
    void setMaxTurnCriticalCnt(int);
    void incMaxTurnCriticalCnt(int);
    int getTurnStrongElemDamage();
    void incTurnStrongElemDamage(int);
    void setMaxTurnStrongElemDamage(int);
    void setTurnStrongElemDamage(int);
    int getMaxTurnStrongElemDamage();
    void resetMaxTurnStrongElemDamage();
    long long getTurnSparkUpDamage();
    void incTurnSparkUpDamage(long long);
    void setMaxTurnSparkUpDamage(long long);
    void setTurnSparkUpDamage(long long);
    long long getMaxTurnSparkUpDamage();
    void resetMaxTurnSparkUpDamage();
    int getBBKoCnt();
    void setBBKoCnt(int);
    void incBBKoCnt(int);
    int getSBBKoCnt();
    void setSBBKoCnt(int);
    void incSBBKoCnt(int);
    void incUBBKoCnt(int);
    std::string getKoMonsterInfo();
    void setKoMonsterInfo(std::string);
    std::string getClearTurnInfo();
    void setClearTurnInfo(int, bool);
    int getMultiKillCnt();
    void setMultiKillCnt(int);
    void incMultiKillCnt(int);
    void setKoMonster(std::string);
    std::string getKoMonsterCsv();
    void parseKoMonster(std::string);
    void setKoUnit(std::string);
    std::string getKoUnitCsv();
    void parseKoUnit(std::string);
    void setKoElemMonster(int);
    std::string getKoElemMonsterCsv();
    void parseKoElemMonster(std::string);
    void setUnitKoMonsterCnt(std::string);
    std::string getUnitKoMonsterCntCsv();
    void parseUnitKoMonsterCnt(std::string);
    void setUnitBBKoMonsterCnt(std::string);
    std::string getUnitBBKoMonsterCntCsv();
    void parseUnitBBKoMonsterCnt(std::string);
    void setUnitSBBKoMonsterCnt(std::string);
    std::string getUnitSBBKoMonsterCntCsv();
    void parseUnitSBBKoMonsterCnt(std::string);
    void setUnitUBBKoMonsterCnt(std::string);
    std::string getUnitUBBKoMonsterCntCsv();
    void parseUnitUBBKoMonsterCnt(std::string);
    int getCriticalCnt();
    void setCriticalCnt(int);
    void incCriticalCnt(int);
    int getBadStateCnt();
    void setBadStateCnt(int);
    void incBadStateCnt(int);
    long long getStrongElemDamage();
    void setStrongElemDamage(long long);
    void incStrongElemDamage(long long);
    long long getWeakElemDamage();
    void setWeakElemDamage(long long);
    void incWeakElemDamage(long long);
    int getGuardCnt();
    void setGuardCnt(int);
    void incGuardCnt(int);
    void setUBBDefeatMonsterElem(int);
    std::string getUBBDefeatMonsterElemCsv();
    void parseUBBDefeatMonsterElem(std::string);
    void setSBBDefeatMonsterElem(int);
    std::string getSBBDefeatMonsterElemCsv();
    void parseSBBDefeatMonsterElem(std::string);
    void setBBDefeatMonsterElem(int);
    std::string getBBDefeatMonsterElemCsv();
    void parseBBDefeatMonsterElem(std::string);
    std::string createSuspendData(std::string);
    std::string getSuspendStr(std::string, std::string);
    void loadSuspendData(std::string, std::string);
    std::string checkSuspendStr(std::string);
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    long long m_20;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    int m_44;
    int m_48;
    char _p4c[0x4];
    std::string m_50;
    int m_68;
    int m_6c;
    int m_70;
    int m_74;
    long long m_78;
    long long m_80;
    long long m_88;
    long long m_90;
    long long m_98;
    int m_a0;
    int m_a4;
    int m_a8;
    int m_ac;
    int m_b0;
    int m_b4;
    int m_b8;
    char _pbc[0x4];
    long long m_c0;
    long long m_c8;
    int m_d0;
    int m_d4;
    std::string m_d8;
    std::string m_f0;
    int m_108;
    int m_10c;
    int m_110;
    int m_114;
    long long m_118;
    long long m_120;
    int m_128;
    char _p12c[0x4];
    cocos2d::CCMutableArray<CountData*>* m_130;
    cocos2d::CCMutableArray<CountData*>* m_138;
    cocos2d::CCMutableArray<CountData*>* m_140;
    cocos2d::CCMutableArray<CountData*>* m_148;
    cocos2d::CCMutableArray<CountData*>* m_150;
    cocos2d::CCMutableArray<CountData*>* m_158;
    cocos2d::CCMutableArray<CountData*>* m_160;
    cocos2d::CCMutableArray<CountData*>* m_168;
    cocos2d::CCMutableArray<CountData*>* m_170;
    cocos2d::CCMutableArray<CountData*>* m_178;
    int m_180;
    int m_184;
    long long m_188;
    int m_190;
};
