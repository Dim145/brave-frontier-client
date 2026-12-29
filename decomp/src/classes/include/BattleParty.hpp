#pragma once
// BattleParty: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildRaidOutpostBuffMst;
class GameScene;
class BattlePartyPassiveList;
class PlayerUnit;
class FieldUnit;
class BattleManager;
class BattleUnit;
class BattleUnitLeaderSkill;
class MissionScene;
class BattleParty : public cocos2d::CCObject {
public:
    virtual void entry() = 0; // 0x28
    virtual void updateChild() = 0; // 0x30
    virtual void touchPlayer(BattleUnit*, int) = 0; // 0x38
    virtual void touchMonster(BattleUnit*) = 0; // 0x40
    virtual bool isMyTurn() = 0; // 0x48
    virtual bool isPlayer() = 0; // 0x50
    virtual bool isDead(); // 0x58
    virtual void initBattle(); // 0x60
    virtual void initBattleChild(); // 0x68
    virtual void exitBattle(); // 0x70
    virtual void* getMyUnitList() = 0; // 0x78
    virtual void* getOtherUnitList() = 0; // 0x80
    virtual bool isReady() = 0; // 0x88
    virtual void sparkLog(); // 0x90
    virtual void damageLog(); // 0x98
    virtual bool isEscape(); // 0xa0
    virtual int getOverDriveGageLimit() const; // 0xa8
    virtual void setOverDriveGageLimit(int); // 0xb0
    virtual int getOverDriveGage() const; // 0xb8
    virtual void setOverDriveGage(int); // 0xc0
    virtual void* getLeaderSkillList() const; // 0xc8
    virtual void setLeaderSkillList(cocos2d::CCMutableArray<BattleUnitLeaderSkill*>*); // 0xd0
    virtual int getDeckNum() const; // 0xd8
    virtual void setDeckNum(int); // 0xe0
    virtual bool getStartPassiveEnable() const; // 0xe8
    virtual void setStartPassiveEnable(bool); // 0xf0
    virtual void initTurnChild() = 0; // 0xf8
    virtual void exitTurnChild() = 0; // 0x100
    BattleParty();
    void feElementBonusInit();
    ~BattleParty();
    cocos2d::CCMutableArray<BattleUnit*>* getBattleUnitList();
    void* getReserveBattleUnitList();
    BattleUnit* getBattleUnit(int);
    BattleUnit* getBattleUnitWithPosition(int);
    void* getBattleUnitWithUnitID(std::string);
    BattleUnit* getBattleUnitWithMonsterID(std::string);
    void* getBattleUnitWithMonsterID(std::string, float, float);
    void* getBattleUnitWithGroupOrder(int);
    void* getBattleUnitWithMonsterIDRev(std::string);
    BattleUnit* getBattleUserUnitDisID(std::string);
    void* getBattleUserDisUnitTop(std::string);
    void* getBattleUserDisUserUnitID(std::string, std::string);
    BattleUnit* getReserveBattleUnit(int);
    BattleUnit* getReserveBattleUnitWithPosition(int);
    BattleUnit* getBattleUnitWithfieldAI(std::string);
    BattleUnit* getBattleUnitWithfieldAIRev(std::string);
    void* getBattleUnitWithfieldAIIndex(int);
    int getCount();
    int getReserveUnitCount();
    void update();
    void updateFieldAI();
    void initTurn();
    void initTurnCritical();
    void exitTurn();
    void decStateTurn();
    int turnRecoverOverDriveGage(int, std::string);
    void incOverDriveGage(int);
    void exitFieldTurn();
    void changeTurn();
    void feElementSparkTurnEndCheck();
    void changeTurnField();
    bool isEndTurn();
    bool isMultiEndTurn();
    bool isAction();
    bool isActionEnable();
    void forcedEndAction();
    bool isSubUnitDead();
    void setPartyPassiveList();
    void setGuildUnitSkills();
    cocos2d::CCMutableArray<BattleUnit*>* getTargetUnitList();
    bool isHpActive();
    bool isChangeTurn();
    int getMaxPosition();
    void* getPositionUnit(int);
    void* getNextPositionUnit(int);
    int getTurnCount();
    void setTurnCount(int);
    void debugSlow(float);
    void* getHeartCrystalTarget();
    void* multiBattleCrystalTarget();
    long long getTotalTurnDamge();
    void incTotalTurnDamge(long long);
    void* getPartyPassiveList();
    void clearPartyPassiveList();
    bool existUnit(float, float);
    void setNewTrialPartyPassiveList();
    void setMultiPartyPassiveList();
    void setUnitPassiveList();
    void setNewTrialUnitPassiveList();
    void setUnitPosition(BattleUnit*, int, int);
    void setDefaultUnitPosition(BattleUnit*, int);
    cocos2d::CCRect getPositionRect(int);
    void addBattleUnit(BattleUnit*);
    void addReserveBattleUnit(BattleUnit*);
    void removeBattleUnit(BattleUnit*);
    void removeReserveBattleUnit(BattleUnit*);
    void removeAllBattleUnit();
    void removeAllReserveBattleUnit();
    void setPartyLevel(int);
    int getPartyLevel();
    void setPartyName(std::string);
    std::string getPartyName();
    void setArenaRankID(std::string);
    std::string getArenaRankID();
    void* getLeaderUnit();
    void setVisible(bool);
    int getTotalDamage();
    int getAliveCnt();
    bool isErase();
    int getDeadCnt();
    bool isStartAction();
    int getActiveIndex(BattleUnit*);
    void incTurnKoCnt(int);
    void replaceUnit(BattleUnit*, BattleUnit*);
    int getElementNum();
    int getAliveNum();
    int getCntByElement(int, bool, bool);
    int getCntByElementFull(int, bool, bool);
    GameScene* getBattleScene();
    BattleManager* getBattleManager();
    bool isUseActionCount(int);
    void setBossFlg(bool);
    bool getBossFlg();
    void incTurnBattleCrystalNum(int);
    int getTurnBattleCrystalNum();
    void incTurnHeartCrystalNum(int);
    int getTurnHeartCrystalNum();
    void incTurnOverKill(int);
    int getTurnOverKill();
    void incTurnCritical(int);
    int getTurnCritical();
    int getTurnCriticalStock();
    bool existUnitCategory(int);
    bool isEnableOverDrive();
    bool isStartOverDrive();
    bool isUseOverDriveGageIncItem();
    bool isFullOverDriveGage();
    void fullOverDriveGage();
    int getOverDriveGage();
    int get0verDriveGageLimit();
    void clearOverDriveGage();
    void incOverDriveGageLimit(int);
    void startOverDrive();
    void endOverDrive();
    int multiIsUseOverDriveGageIncItem(std::string);
    bool multiIsEnableOverDrive(std::string);
    bool multiIsFullOverDriveGage(std::string);
    bool multiIsStartOverDrive(std::string);
    bool multiIsAllUseOverDriveGageIncItem();
    void multiFullOverDriveGage(std::string);
    bool multiGetOverDriveGage(std::string);
    bool multiGetOverDriveGageLimit(std::string);
    void multiClearOverDriveGage(std::string);
    int multiIsUbbPlayTurn(std::string);
    void multiIncOverDriveGageAll(int);
    void multiIncOverDriveGage(std::string, int);
    void multiIncOverDriveGage(std::string, int, bool);
    void multiIncOverDriveGageLimit(std::string, int);
    void multiStartOverDrive(std::string);
    void multiEndOverDrive(std::string);
    void turnSkillUsedListClear();
    void raidSharingBuffListClear();
    void passiveCounTerBuffKeyClear();
    bool multiFieldRecoverOverDriveGage(int);
    int getFeElementSparkCnt(int);
    bool incFeElementSparkCnt(int, int);
    bool setFeElementSparkBonusCheck(int);
    void setFeElementSparkUnit(int);
    std::string feElementSaveData();
    void feElementLoadData(std::string);
    void multiPartyFixedPlay();
    void multiFeElementParamSet(int, int, bool);
    void multiFeElementSparkUp();
    bool multiFeElementOkTimeCheck(int);
    bool isMainUnitLifeCheck(std::string);
    int getArenaDeadFlgCount();
    bool isMultiParent();
    void stopEdgeActions();
    bool isActionTypeOverDrive();
    void* getBattleUnitWithUnitSeries(int);
    void decOverDriveGage(int);
    void resetTurnHealCap();
    void incrementUBBActivationCountPerTurn();
    int getUBBActivationCountPerTurn();
    void incrementUBBActivationCountTotalForODModifier();
    int getUBBActivationCountTotalForODModifier();
    void incrementBBSBBActivationCountTotalForODModifier();
    int getBBSBBActivationCountTotalForODModifier();
    bool isTargetSelect();
    bool isPartyTaunting();
    int getTauntUnitCount();
    bool isPartyUnitStealth();
    int getStealthUnitCount();
    BattleUnit* getActiveUnitForRandom();
    int checkOmniPlusConditions();
    void addOmniBuffs();
    int getOmniPardigmElement();
    int getOmniPardigmElementLvl();
    void incDbbGauge(int);
    bool isDbbBondedUnitAvailable();
    void setDbbGauge(int);
    int getDbbGauge();
    bool isUseDbb();
    void resetDbbGauge();
    bool isDbbAbleUnitStartOverDrive();
    bool isDbbFusedUnitAvailable();
    void battleFadeOutForDbb();
    void* getUnitWithLowestHp();
    void* getUnitWithLowestHpPercentage();
    bool isUseDbbSkillEnabled();
    int getShardBoostCoolDownActivationTurn();
    void setShardBoostCoolDownActivationTurn(int);
    int getShardBoostCoolDownTurns();
    void setShardBoostCoolDownTurns(int);
    void setPartyPassiveFromUnitType(BattleUnit*, std::vector<int, std::allocator<int> >&, int, std::string);
    // members
    char _p15[0x3];
    std::map<int, int> m_18;
    cocos2d::CCMutableArray<BattleUnit*>* m_30;
    cocos2d::CCMutableArray<BattleUnit*>* m_38;
    BattlePartyPassiveList* m_40;
    long long m_48;
    SafeInt m_50;
    char _p5c[0x4];
    std::string m_60;
    std::string m_78;
    int m_90;
    int m_94;
    int m_98;
    int m_9c;
    int m_a0;
    int m_a4[6];
    bool m_bc[6];
    char _pc2[0x2];
    int m_c4[6];
    bool m_dc[6];
    char _pe2[0x6];
    int m_e8;
    int m_ec;
    int m_f0;
    int m_f4;
    cocos2d::CCMutableArray<BattleUnitLeaderSkill*>* m_f8;
    int m_100;
    bool m_104;
    char _p105[0x3];
    SafeInt m_108;
    float m_114;
    SafeInt m_118;
    SafeInt m_124;
    bool m_130;
    char _p131[0x7];
    cocos2d::CCMutableArray<GuildRaidOutpostBuffMst*>* m_138;
    int m_140;
    int m_144;
    int m_148;
    int m_14c;
    int m_150;
    int m_154;
};
