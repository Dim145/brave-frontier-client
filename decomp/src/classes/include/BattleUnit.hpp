#pragma once
#include <SafeFloat.hpp>
#include "SafeFloat.hpp"
// BattleUnit: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BattleObject.hpp>
class BattleUnitRaidBuffList;
class ActiveLimitData;
class BattleUnitState;
class GuildExtraSkillMst;
class AIMst;
class BattleActionStatus;
class BattleCommandSkill;
class BattleDropUnit;
class BattleManager;
class BattleParty;
class BattlePassiveParam;
class BattleScriptCmd;
class BattleTreasure;
class BattleUnitBadStateList;
class BattleUnitBuffList;
class BattleUnitDropMaterial;
class BattleUnitPassive;
class BattleUnitSkill;
class BattleUnitStatusCheck;
class DamageParam;
class EdgeAnime;
class ExtraPassiveSkillMst;
class GameSprite;
class ItemMst;
class MonsterMst;
class NewTrialPartyEditScene;
class ProgressBar;
class StringLabelList;
class SummonerExSkillMst;
class SummonerImageMst;
class SummonerReinforcementInfo;
class SuperAnimEx;
class UnitMst;
class UserUnitInfoBase;
class BattleUnit : public BattleObject {
public:
    class AIExecute : public cocos2d::CCObject { public: AIMst* m_18; int m_20; int m_24; int m_28; int m_2c; };  // 0x30 bytes
    class AIDamageLog;
    class AIFlgChange;
    class BattleEventData;
    class CrystalLog;
    class DamageDivData;
    class DamageLog;
    class PassiveLimitData;
    class SparkLog;
    class AIDamageLog : public cocos2d::CCObject {
    public:
    AIDamageLog() : m_20(0), m_28(0), m_30(0), m_38(0), m_40(0), m_48(0), m_50(0) {}
        virtual int getFlgID() const; // 0x28
        virtual void setFlgID(int); // 0x30
        std::string getSuspendCsv(std::string);
        void loadSuspendCsv(std::string, std::string);
        // members
        char _p15[0x3];
        int m_18;
        char _p1c[0x4];
        long long m_20;
        long long m_28;
        long long m_30;
        long long m_38;
        long long m_40;
        long long m_48;
        long long m_50;
    };
    class AIFlgChange : public cocos2d::CCObject {
    public:
        virtual int getFlgIndex() const; // 0x28
        virtual void setFlgIndex(int); // 0x30
        virtual int getEnable() const; // 0x38
        virtual void setEnable(bool); // 0x40
        // members
        char _p15[0x3];
        int m_18;
        bool m_1c;
    };
    class BattleEventData : public cocos2d::CCObject {
    public:
        virtual ~BattleEventData();
        virtual const long long getTargetUnit() const; // 0x28
        virtual void setTargetUnit(BattleUnit*); // 0x30
        virtual int getEventID() const; // 0x38
        virtual void setEventID(int); // 0x40
        virtual int getWaitFrame() const; // 0x48
        virtual void setWaitFrame(int); // 0x50
        virtual std::string getParams() const; // 0x58
        virtual void setParams(std::string); // 0x60
        // members
        char _p15[0x3];
        long long m_18;
        int m_20;
        int m_24;
        std::string m_28;
    };
    class CrystalLog : public cocos2d::CCObject {
    public:
        virtual int getBattleCrystalLog() const; // 0x28
        virtual void setBattleCrystalLog(int); // 0x30
        virtual int getHeartCrystalLog() const; // 0x38
        virtual void setHeartCrystalLog(int); // 0x40
        std::string getSuspendCsv(std::string);
        void loadSuspendCsv(std::string, std::string);
        // members
        char _p15[0x3];
        int m_18;
        int m_1c;
        CrystalLog() : m_18(0), m_1c(0) {}
    };
    class DamageDivData : public cocos2d::CCObject {
    public:
    DamageDivData() { m_18 = 0; m_20 = 0; m_24 = 0; m_28 = 0; m_2c = 0; }
    virtual long long getDamage() const; // 0x28
        virtual void setDamage(long long); // 0x30
        virtual int getFrame() const; // 0x38
        virtual void setFrame(int); // 0x40
        virtual int getPos() const; // 0x48
        virtual void setPos(int); // 0x50
        virtual int getType() const; // 0x58
        virtual void setType(int); // 0x60
        virtual int getPercentage() const; // 0x68
        virtual void setPercentage(int); // 0x70
        // members
        char _p15[0x3];
        long long m_18;
        int m_20;
        int m_24;
        int m_28;
        int m_2c;
    };
    class DamageLog : public cocos2d::CCObject {
    public:
        virtual long long getActDamageLog() const; // 0x28
        virtual void setActDamageLog(long long); // 0x30
        virtual long long getDefDamageLog() const; // 0x38
        virtual void setDefDamageLog(long long); // 0x40
        std::string getSuspendCsv(std::string);
        void loadSuspendCsv(std::string, std::string);
        // members
        char _p15[0x3];
        long long m_18;
        long long m_20;
        DamageLog() : m_18(0), m_20(0) {}
    };
    class PassiveLimitData : public cocos2d::CCObject {
    public:
    PassiveLimitData() {}
        virtual int getPassiveID() const; // 0x28
        virtual void setPassiveID(int); // 0x30
        virtual int getBuffID() const; // 0x38
        virtual void setBuffID(int); // 0x40
        virtual int getCount() const; // 0x48
        virtual void setCount(int); // 0x50
        virtual int getEnable() const; // 0x58
        virtual void setEnable(int); // 0x60
    virtual long long getLastParam() const; // 0x68
        virtual void setLastParam(long long); // 0x70
        virtual int getNextTurn() const; // 0x78
        virtual void setNextTurn(int); // 0x80
        virtual int getPassiveIndex() const; // 0x88
        virtual void setPassiveIndex(int); // 0x90
        // members
        char _p15[0x3];
        int m_18;
        int m_1c;
        int m_20;
        int m_24;
        long long m_28;
        int m_30;
        int m_34;
        PassiveLimitData(int id, int index) : m_18(id), m_1c(0), m_20(0), m_24(0), m_28(0), m_30(0), m_34(index) {}
    };
    class SparkLog : public cocos2d::CCObject {
    public:
        virtual int getSparkLog() const; // 0x28
        virtual void setSparkLog(int); // 0x30
        std::string getSuspendCsv(std::string);
        // members
        char _p15[0x3];
        int m_18;
        SparkLog() : m_18(0) {}
    };
    virtual void stopAction(); // 0x228
    virtual void reStartAction(); // 0x230
    virtual float getSortY(); // 0x238
    virtual void setZorder(int); // 0x240
    virtual bool isEndAction(); // 0x248
    virtual bool isTargetSelect(); // 0x250
    virtual void initBattle(); // 0x258
    virtual void startBuffSet(); // 0x260
    virtual void exitBattle(); // 0x268
    virtual void decHp(int, long long); // 0x270
    virtual void restartMission(); // 0x278
    virtual void recoverParalysis(); // 0x280
    virtual void initParam(); // 0x288
    virtual void setPassiveList(); // 0x290
    virtual void exitAttack(); // 0x298
    virtual void exitAction(); // 0x2a0
    virtual void initDeadChild(); // 0x2a8
    virtual void revive(int, bool); // 0x2b0
    virtual void revive(); // 0x2b8
    virtual BattleParty* getMyParty() = 0; // 0x2c0
    virtual BattleParty* getOtherParty() = 0; // 0x2c8
    virtual cocos2d::CCPoint getTargetedMovePosition() = 0; // 0x2d0
    virtual std::string getUnitName() = 0; // 0x2d8
    virtual int getType() = 0; // 0x2e0
    virtual int getElement() = 0; // 0x2e8
    virtual int getDropCheckCnt() = 0; // 0x2f0
    virtual void updateSkillGage() = 0; // 0x2f8
    virtual void decSkillGageEffect() = 0; // 0x300
    virtual std::string getMstID() = 0; // 0x308
    virtual int getUnitTypeID() = 0; // 0x310
    virtual std::string getUnitID(); // 0x318
    virtual std::string getSkillCutinImgPos() = 0; // 0x320
    virtual long long getMaxHp() = 0; // 0x328
    virtual long long getAtk() = 0; // 0x330
    virtual long long getDef() = 0; // 0x338
    virtual long long getHeal() = 0; // 0x340
    virtual cocos2d::CCPoint getHpBarPoint() = 0; // 0x348
    virtual bool isSkillCutin() = 0; // 0x350
    virtual bool isMyTurn() = 0; // 0x358
    virtual bool isDropHeartCrystal() = 0; // 0x360
    virtual bool isDropBattleCrystal() = 0; // 0x368
    virtual std::string getAiId() = 0; // 0x370
    virtual bool isSkillFree() = 0; // 0x378
    virtual void updateHp() = 0; // 0x380
    virtual void updateHpSubUnit() = 0; // 0x388
    virtual cocos2d::CCPoint getMoveOffset() = 0; // 0x390
    virtual int getSex() = 0; // 0x398
    virtual void updateStateIcon(); // 0x3a0
    virtual void updateFeBonusAnim(); // 0x3a8
    virtual cocos2d::CCPoint getStateIconPoint(); // 0x3b0
    virtual std::string getAtkStartVoiceFile(); // 0x3b8
    virtual std::string getAtkVoiceFile(); // 0x3c0
    virtual std::string getDamageVoiceFile(); // 0x3c8
    virtual std::string getBbCutinVoiceFile(); // 0x3d0
    virtual std::string getBbVoiceFile(); // 0x3d8
    virtual cocos2d::CCRect getEffectDispRect(); // 0x3e0
    virtual cocos2d::CCPoint getTargetCursorDispOffset(); // 0x3e8
    virtual cocos2d::CCPoint getTargetCursorDispPos(); // 0x3f0
    virtual void updateUnitStatus(); // 0x3f8
    virtual void onGiveDamge(long long); // 0x400
    virtual void onReceiveDamge(long long); // 0x408
    virtual void onSpark(); // 0x410
    virtual void onGetBattleCrystal(); // 0x418
    virtual void onGetHeartCrystal(); // 0x420
    virtual void onGuard(); // 0x428
    virtual bool onDamageEvent(BattleUnit*, std::string); // 0x430
    virtual void arenaDeadInfoDel(BattleUnit*); // 0x438
    virtual void incScore(int); // 0x440
    virtual bool isSparkEnable(); // 0x448
    virtual bool isCriticalEnable(); // 0x450
    virtual bool isReserve(); // 0x458
    virtual bool isReserveStatusDisp(); // 0x460
    virtual void onDead(); // 0x468
    virtual void readySkill(); // 0x470
    virtual int getOverDriveUpAtk(); // 0x478
    virtual int getOverDriveUpDef(); // 0x480
    virtual int getOverDriveUpHeal(); // 0x488
    virtual int getOverDriveIncCost(); // 0x490
    virtual int getActionMoveType() = 0; // 0x498
    virtual int getBackMoveType() = 0; // 0x4a0
    virtual int getMoveSpeed() = 0; // 0x4a8
    virtual void updateChild() = 0; // 0x4b0
    virtual void checkCmdInput() = 0; // 0x4b8
    virtual void initTurnChild() = 0; // 0x4c0
    virtual void exitTurnChild() = 0; // 0x4c8
    virtual std::string getDamageFrame() = 0; // 0x4d0
    virtual std::string getEffectFrame() = 0; // 0x4d8
    virtual bool getReraiseJudgeFlg() const; // 0x4e0
    virtual void setReraiseJudgeFlg(bool); // 0x4e8
    virtual int getReraiseRecoverPer() const; // 0x4f0
    virtual void setReraiseRecoverPer(int); // 0x4f8
    virtual void* getExtraPassiveSkillList() const; // 0x500
    virtual void setExtraPassiveSkillList(cocos2d::CCMutableArray<ExtraPassiveSkillMst*>*); // 0x508
    virtual void* getSphereList() const; // 0x510
    virtual void setSphereList(cocos2d::CCMutableArray<ItemMst*>*); // 0x518
    virtual void* getSummonerExSkillList() const; // 0x520
    virtual void setSummonerExSkillList(cocos2d::CCMutableArray<SummonerExSkillMst*>*); // 0x528
    virtual int getDeckNum() const; // 0x530
    virtual void setDeckNum(int); // 0x538
    virtual int getLevel() const; // 0x540
    virtual void setLevel(int); // 0x548
    virtual int getAmnesiaTriggerTotal() const; // 0x550
    virtual void setAmnesiaTriggerTotal(int); // 0x558
    virtual bool getDeathByMartyr() const; // 0x560
    virtual void setDeathByMartyr(bool); // 0x568
    virtual bool getDeathByFinalCharge() const; // 0x570
    virtual void setDeathByFinalCharge(bool); // 0x578
    virtual bool getIsPVPSkillLeaderEnabled() const; // 0x580
    virtual void setIsPVPSkillLeaderEnabled(bool); // 0x588
    virtual bool getIsPVPSkillExNormalEnabled() const; // 0x590
    virtual void setIsPVPSkillExNormalEnabled(bool); // 0x598
    virtual bool getIsPVPSkillExAddEnabled() const; // 0x5a0
    virtual void setIsPVPSkillExAddEnabled(bool); // 0x5a8
    virtual bool getIsPVPSphereEnabled() const; // 0x5b0
    virtual void setIsPVPSphereEnabled(bool); // 0x5b8
    virtual bool getIsPVPBBEnabled() const; // 0x5c0
    virtual void setIsPVPBBEnabled(bool); // 0x5c8
    virtual bool getIsPVPSBBEnabled() const; // 0x5d0
    virtual void setIsPVPSBBEnabled(bool); // 0x5d8
    virtual int getItemRefreshTriggerTotal() const; // 0x5e0
    virtual void setItemRefreshTriggerTotal(int); // 0x5e8
    virtual std::string getExtraPassiveSkillID3() const; // 0x5f0
    virtual void setExtraPassiveSkillID3(std::string); // 0x5f8
    BattleUnit();
    void turnSkillUsedListClear();
    void raidSharingBuffListClear();
    void passiveCounTerBuffKeyClear();
    void setFeBonusClean();
    std::map<int, int>* getBuffManipMap();
    ~BattleUnit();
    void initializeBaseStatus(UserUnitInfoBase*, bool, bool, bool, int);
    void clearSkill();
    void setBadStateResists(std::string);
    void setStateIconPoint(std::string);
    void setUnitSkill(UnitMst*, std::string, int);
    void setUnitExtraSkill(UnitMst*, std::string, int);
    void setUnitUltimateSkill(UnitMst*, std::string, int);
    void setBaseHp(long long);
    void setBaseAtk(long long);
    void setBaseDef(long long);
    void setBaseHeal(long long);
    void setAddHp(long long);
    void setAddAtk(long long);
    void setAddDef(long long);
    void setAddHeal(long long);
    void setExtHp(long long);
    void setExtAtk(long long);
    void setExtDef(long long);
    void setExtHeal(long long);
    void setEquipItemID(std::string);
    void setEquipItemID2(std::string);
    void setHp(long long);
    long long getTotalMaxHp();
    void setUnitImgType(int);
    void setExtraPassiveSkillID(std::string);
    void setExtraPassiveSkillID2(std::string);
    bool isPlayerUnit();
    void setFeSkillParams(std::string);
    void initializeBaseStatusLimit(UserUnitInfoBase*, bool, bool, bool, int);
    void initializeSummonerStatus(SummonerReinforcementInfo*, bool, bool, bool);
    void setSummonerArmPassiveID(std::string);
    void setLsSphereID(std::string);
    void setSummonerAbilitySkillParams(std::string);
    void setSummonerExSkillID1(std::string);
    void setSummonerExSkillID2(std::string);
    void removeSkillList();
    void setOverDriveFlg(bool);
    long long getHp();
    void setReadyReAction();
    void setDefaultPosition();
    void setStatusChangeBuff(BattleUnit*, int, int, int, float, int, int, bool, bool);
    bool isDead();
    bool isFieldAI();
    void setBuffFromPassive(int, std::string, std::string, std::string, int, int);
    float getX();
    float getY();
    float getAnimeHeight();
    void incSkillGage(int);
    bool isStartOverDrive();
    void endOverDrive();
    void initTurn();
    void setReraiseHpRecover(int);
    bool isTurnRecoverHpOnStart();
    void turnRecoverHp(int);
    int isTurnRecoverSkillGageOnStart();
    void turnRecoverSkillGage();
    void setPassiveStateIcon();
    std::string getUserUnitID();
    void resetAIExecuteTurnCount();
    void resetCheckStatus();
    void checkCheat();
    BattleUnitPassive* getBattleUnitPassive();
    void setBuffFromPassive(int, int, std::string, int, int, int);
    void setMultiFieldBuffIcon();
    BattleUnit* getBattleUnitWithGroupOrder(int);
    void exitTurn();
    int getCriCnt();
    bool setPassiveLimitBuff(int, int, int, int, std::string, std::string, std::string);
    BattleUnitBuffList* getUnitBuffList();
    void forceDeath();
    void turnDownSkillGage();
    bool multiFieldRecoverHp();
    bool getMultiFieldBuffParamTotal(int, int);
    int getSkillCost(bool);
    bool isHaveExtraSkill();
    int getExtraSkillCost(bool);
    bool isEnableUltimateSkill();
    int getUltimateSkillCost(bool);
    int getSkillTotalNowCost();
    int getStatusDebuffResist(int);
    float getDefaultDebuffResist(int);
    bool judgeStatusDebuff(int, int);
    void clearSkillGage();
    void decStateTurn();
    void changeTurn();
    void setFieldHpBarVisible(bool);
    void changeState(int);
    void setUserDisID(std::string);
    std::string getUserDisID();
    std::string getUserUnitDisID();
    void setMonsterDisID(std::string);
    std::string getMonsterDisID();
    void setX(float);
    void setY(float);
    EdgeAnime* getAnime();
    void setAnime(EdgeAnime*);
    float getAnimeWidth();
    cocos2d::CCSize getAnimeSize();
    EdgeAnime* getDeadAnime();
    float getDefaultX();
    void setDefaultX(float);
    float getDefaultY();
    void setDefaultY(float);
    void setPosition(float, float);
    void movePosition(float, float);
    void setDestPositon(float, float);
    void setMoveTime(float);
    float getStockX();
    void setStockX(float);
    float getStockY();
    void setStockY(float);
    void setOpacity(float);
    void update();
    void changeZorder();
    void loopWait();
    void loopMoveWait();
    void loopMove();
    void loopAction();
    void loopBack();
    void loopEndWait();
    void loopOverDriveWait();
    void procSkill(bool);
    void loopErase();
    bool isPartsEnemy();
    bool isRaidBoss();
    void updateTotalHeal();
    bool isTargeted();
    bool isBodyMain();
    bool isMonsterUnit();
    void updateBattleEvent();
    void checkPassiveBuff();
    void updateMultiMyTurn();
    void loopMultiMyUnitEndCheck();
    void loopMultiWait();
    void loopMultiInputEnemy();
    bool isMultiUnitInput();
    int getMultiInputOutTime();
    void setMultiInputOutTime(int);
    void setMultiUnitInput(bool);
    void playerUpdateUnitFrame();
    void updateFieldAI();
    void loopFieldAIWait();
    void loopFieldAIMove();
    void loopFieldAIAction();
    void loopFieldAIBack();
    void loopFieldAIEndWait();
    void multiUpdateMonster();
    bool updateMove();
    int getZorder();
    void changeAnime(int);
    void initMove();
    void initAction();
    void initBack();
    void initWait();
    void initErase();
    void initDead();
    void multiInitWait();
    bool isMonsterActiveBreak();
    void autoCmdInput();
    bool isActionEnable();
    void setActionType(int);
    bool setAiTargetList();
    void multiAutoCmdInput();
    void autoCmdInputField();
    BattleUnitSkill* getSelectSkill();
    bool existUnitBuff(int);
    bool existUnitPassive(int);
    void turnSkillUsedListAdd(std::string);
    float getAttackMoveDt();
    cocos2d::CCPoint getAttackMovePosition();
    float getAttackMoveSpeed();
    void calcAttackReserveDamage();
    void calcSkillReserveDamage();
    void* getTargetParty(int);
    void startOverDrive();
    void changeDeadAnime(bool);
    void deadFadeOut(float);
    void incDropCntUpPer(float);
    bool isMissionLastEnemy();
    bool isCampaignBoss();
    void setVibe(float, float, int);
    void exitErase();
    bool isElemBarrier();
    bool isElemBarrierBreak();
    void changeEdgeAnime();
    void BodyDeadPartsDead(int);
    void unitVisible();
    void unitInvisible();
    void setCriCnt(int);
    void setHitCnt(int);
    void setDamageCnt(long long);
    void setSparkCnt(int);
    void procAttack(BattleUnit*, BattleUnit*, bool);
    void initSkill();
    void* getPassiveLimitData(int, int);
    bool setPassiveCondLimitBuff(BattleUnit::PassiveLimitData*, int, int, int, long long, std::string, std::string, std::string, int, int);
    bool setPassiveCounTerBuff(BattleUnit*, std::string, int, int, int, std::string, std::string, std::string);
    bool passiveCounTerBuffKeyCheck(std::string);
    void passiveCounTerBuffKeyAdd(std::string);
    bool judgeBadCondition(int, float, BattleUnit*);
    static void setBadStateList(BattleUnit*, BattleUnit*, int);
    int getFeBonusOD();
    float getBackMoveDt();
    float getBackMoveSpeed();
    bool initBackMultiBreak();
    float getTotalCriticalPer(BattleUnit*);
    int getSkillGagePer();
    void decSkillGage(int);
    void* calcAttack(BattleUnit*, BattleUnit*, bool, bool);
    static void setDamage(int, BattleUnit*, BattleUnit*, std::string, DamageParam*, int, bool, int, bool, bool, bool, bool, bool, float, int, bool);
    void playBattleEffect(BattleUnit*, BattleUnit*, std::string);
    bool isStrongElement(int);
    void setSelectSkill(BattleUnitSkill*);
    void feSkillCommandParamAdd(BattleUnitSkill*, BattleCommandSkill*);
    bool isSummonerFlg();
    void summonerSkillCommandParamAdd(BattleUnitSkill*, BattleCommandSkill*);
    std::vector<std::string> getCommandParams(std::string);
    void setRandomTargetWait(int, int);
    std::string getFeSkillParams();
    std::string getSummonerAbilityParams();
    void commonSkillCommandParamAdd(BattleUnitSkill*, BattleCommandSkill*, std::vector<std::string, std::allocator<std::string > >);
    std::string getSummonerArmPassiveID();
    std::string getSummonerExSkillID1();
    std::string getSummonerExSkillID2();
    void decRandomTargetWait(int);
    int getRandomTargetWait(int);
    void procCommand(int, int, std::string, BattleUnit*, BattleUnit*, bool, int, std::string);
    int getActiveSkillElement(BattleUnit*);
    DamageParam* calcAttack(BattleUnit*, BattleUnit*, int, bool, bool);
    long long getTotalHeal();
    void incSkillGage(int, bool, bool);
    bool isBadState(int);
    float getDamageResist(int);
    float elemBarrierTargetDamage(BattleUnit*, float, bool);
    float feElementGuard(int, float);
    float calcDecDamagePer(BattleUnit*, BattleUnit*, float, bool);
    int getRecoverSkillCost();
    void clearUpBuffList();
    void resetSkillGage();
    void clearBuff(int);
    int getPartyIndex();
    void setBattleEvent(BattleUnit*, int, int, std::string);
    void clearUpBuffList(std::vector<std::string, std::allocator<std::string > >);
    void setStatusMyChangeBuff(BattleUnit*, int, int, int, float, int, int, bool, bool);
    bool isStrongElement(int, int);
    int getActiveElement(BattleUnit*);
    std::string getBadStateResists();
    BattleUnitPassive* getUnitPassive();
    bool isBadState();
    long long getTotalAtk();
    long long getTotalDef();
    float getElementRevise(int, int);
    int getWeakResistState();
    void incAICriticalCntUp(int);
    int getCriticalResistState();
    BattleActionStatus* getActionStatus();
    float getDamageUpPer();
    int feElementRevise(int);
    float elemBarrierRevise(BattleUnit*, int);
    float elemBarrierDamage(float, float, float, float, float, bool);
    int calcSlipDamage(BattleUnit*, BattleUnit*, bool, int, int, int);
    int calcRecover(BattleUnit*, float, float);
    static int calcRecover(float, float, float, float);
    int calcBuffRecover(BattleUnit*, float, int);
    int atkSlipDamageCat(int, BattleUnit*);
    bool isGuard();
    int getRecoverSkillGage(int);
    std::string getGuestID();
    static cocos2d::CCArray* getDamageList(long long, std::string);
    void incReserveDamage(long long);
    float getBuffParam(int, int);
    void setCriInc();
    void onCounter(BattleUnit*);
    void isArenaBattle();
    int getDamageDispCnt(std::string);
    int getSkillMoveType();
    int getUnitImgType();
    void* decode(long long);
    void* encode(long long);
    void setHpSubUnit(long long);
    bool incHp(long long);
    void updateFieldHpBar();
    void incHpSubUnit(long long);
    float damageBossRiseAdd();
    void decReserveDamage(long long);
    bool multSubIncHp(int);
    bool multSubDecHp(int, int);
    long long getHitDamage();
    void setHitDamage(long long);
    void incHitDamage(long long);
    bool isAction();
    bool isDefaultPosition();
    bool isDispSkillAura();
    bool isUseSkill();
    bool isStartAction();
    bool isWaitAction();
    bool isBehaviorFlg();
    bool isReAction();
    void forcedEndAction();
    bool isGuradEnable();
    std::string getTargetDisIDList();
    void setBehaviorFlg(bool);
    bool isHpActive();
    void debugSlow(int);
    int getPartyPosition();
    void setPartyPosition(int);
    long getTotalMaxHp(bool, bool);
    long long getTotalAtk(bool, bool, bool);
    int getFeBonusStatusAtk();
    long long getTotalDef(bool, bool, bool);
    int getFeBonusStatusDef();
    long long getTotalHeal(bool, bool, bool);
    int getFeBonusStatusHel();
    float getTotalCriticalPer();
    bool isDropItem();
    float getDropBattleCrystalPer(BattleUnit*, bool);
    int getDropCrystalState();
    float getDropHeartCrystalPer(BattleUnit*, bool);
    float getDropMaterialPer(BattleUnit*, int, bool);
    int getMaterialDropRest(int);
    float getMaterialDropPer(int);
    std::string getDropMaterialID(int);
    float getDropZelPer(BattleUnit*, bool);
    float getDropKarmaPer(BattleUnit*, bool);
    int getHeartCrystalRecover();
    float getSparkBreakPer();
    int getSparkBaseResistPer();
    int getSparkBuffResistPer();
    void* getReraisePassiveData();
    bool isPassiveReraise(BattlePassiveParam*);
    int getPassiveReraisePer(BattlePassiveParam*);
    int getPassiveReraiseRecoverPer(BattlePassiveParam*);
    bool isPassiveReraise();
    int getPassiveReraiseCnt();
    void* getPassiveLimitData(int);
    void incPassiveReraiseCnt();
    int getActionType();
    void setChangeElement(int);
    int getChangeElement();
    void setSkillParam(BattleUnitSkill*, std::string, int);
    void addSkill(BattleUnitSkill*);
    void setActiveSkill();
    void setUnitSkill(MonsterMst*);
    void setGuildGuardianUnitSkill(MonsterMst*);
    void setGuildGuardianSkillParam(BattleUnitSkill*, int, int);
    void setFieldAISkill(MonsterMst*);
    bool isHaveSkill();
    bool isUseExtraSkill();
    bool isUseUltimateSkill();
    bool isGuest();
    bool isHaveUltimateSkill();
    bool isExtraSkill(BattleUnitSkill*);
    BattleUnitSkill* getBattleUnitSkill();
    BattleUnitSkill* getBattleUnitExtraSkill();
    BattleUnitSkill* getBattleUnitUltimateSkill();
    int getDefaultSkillCost(BattleUnitSkill*);
    int getSkillCost(BattleUnitSkill*, bool);
    float getPassiveParam(int, int);
    int getSkillType(BattleUnitSkill*);
    int getDefaultSkillCost();
    bool isHaveAttackSkill();
    bool isHaveHealSkill();
    bool isHaveSupportSkill();
    bool isBeforeTurnUseItem();
    bool isBeforeTurnUseSkill();
    bool isBeforeTurnUseSkill(int);
    bool isBeforeTurnNormalAttack();
    bool isBeforeTurnGuard();
    bool isBeforeTurnOverDrive();
    void reserveSkill();
    void cancelReserveSkill();
    bool isReserveSkill();
    void reserveAttack();
    bool isReserveAttack();
    void cancelReserveAttack();
    void multiReserveBreakOD();
    bool isMultiReserveBreakOD();
    void cancelMultiReserveBreakOD();
    int getReservePartyIndex();
    int getEventZorderPosY();
    bool isUseItem(ItemMst*);
    void procItem(ItemMst*, BattleUnit*);
    void procItem(ItemMst*, BattleUnit*, bool);
    void itemEffect(ItemMst*, BattleUnit*);
    void multiUpdateItemArea();
    void fullSkillGage();
    void fullExtraSkillGage();
    void fullUltimateSkillGage();
    void incSkillGage(int, bool);
    void incSkillGageSubUnit(int);
    int getNowExtraSkillGage();
    int getNowSkillGage();
    void setNowSkillGage(int);
    void setNowExtraSkillGage(int);
    void refreshSkillGage();
    bool multSubIncSkillGage(int);
    bool multSubDecSkillGage(int);
    int getSkillTotalCost();
    int getSkillValurPer(int);
    int getSpecificDamagePerOnCrirical();
    int getSpecificDamagePerOnSpark();
    int getSpecificDamagePerOnCriricalAndSpark();
    int getNowUltimateSkillGage();
    int getMaxSkillGage();
    int getMaxExtraSkillGage();
    void setMultiSkillGage(int, int, int);
    void decMaterialDropRest(int, int);
    int getZelDropRest();
    void setZelDropRest(int);
    void decZelDropRest(int);
    int getZelDropCnt();
    void setZelDropCnt(int);
    void decZelDropCnt(int);
    int getKarmaDropRest();
    void setKarmaDropRest(int);
    void decKarmaDropRest(int);
    int getKarmaDropCnt();
    void setKarmaDropCnt(int);
    void decKarmaDropCnt(int);
    int getZelDropValue();
    void setZelDropValue(int);
    int getKarmaDropValue();
    void setKarmaDropValue(int);
    void addDropUnit(BattleDropUnit*);
    void setBattleTreasure(BattleTreasure*);
    BattleTreasure* getBattleTreasure();
    std::string getEquipItemID();
    std::string getEquipItemID2();
    std::string getLsShpereID();
    void clearPassiveParam();
    void setEquipPassive();
    void setExtraPassive();
    void buffManipParser(std::string const&, std::map<int, int, std::less<int>, std::allocator<std::pair<int const, int> > >&);
    void splitStrByDelim(std::string const&, char, std::vector<std::string, std::allocator<std::string > >&);
    void setEquipPassive(bool);
    void setFeSkillPassive(std::string, bool);
    void setSummonerArmPassive(std::string, bool);
    void setSummonerPassive(std::string, bool);
    void setSummonerExSkill(std::string, bool);
    void setEquipPassive(std::string, bool);
    void setEquipPassive(std::string);
    bool unitStatusCheck(std::string);
    void setPassiveParam(int, std::string, int, std::string);
    void updateUnitStatusInfo();
    void setExtraPassive(std::vector<std::string, std::allocator<std::string > >, bool);
    void setExtraPassive(std::vector<std::string, std::allocator<std::string > >);
    std::vector<std::string> getExtraPassiveSkillIDList();
    bool isEnableExtraPassive(ExtraPassiveSkillMst*, std::vector<std::string, std::allocator<std::string > >, std::string);
    std::string getFormationParam();
    bool isEnableExtraPassive(ExtraPassiveSkillMst*, std::string);
    int getExtraSkillLv();
    void setPassiveParam(int, std::string, bool, bool, int, std::string, bool);
    void setIsLeader(bool);
    bool getIsLeader();
    void setIsReinforcement(bool);
    bool getIsReinforcement();
    void setDefeatUnit(BattleUnit*);
    void setTargetedPer(float);
    float getTargetedPer();
    void* getUnitSkill();
    BattleUnitBuffList* getRaidUnitBuffList();
    BattleUnitBadStateList* getUnitBadSateList();
    bool isBuffReraise();
    bool isBuffReraisePer();
    int getReraisePerSuccessPer();
    void setReraiseExeFlg(bool);
    bool getReraiseExeFlg();
    int getReraiseHpRecover();
    int getElemBarrierElem();
    float elemBarrierDamage(float, bool);
    void setFieldHpBar(ProgressBar*);
    void turnSkillDeadListAdd(std::string);
    bool turnSkillUsedCheck(std::string);
    bool turnSkillDeadCheck(std::string);
    void raidSharingBuffListAdd(std::string, std::string);
    std::vector<std::string> getRaidSharingBuffList();
    void updateRedTargetMark();
    cocos2d::CCMutableArray<BattleUnitState*>* getStateIconList();
    void changeStateIconLayer(int);
    long long getAddHp();
    long long getExtHp();
    long long getAddAtk();
    long long getExtAtk();
    long long getAddDef();
    long long getExtDef();
    long long getAddHeal();
    long long getExtHeal();
    void setMimicFlg(bool);
    bool isMimic();
    void addDropMaterial(BattleUnitDropMaterial*);
    int getDropMaretialCnt();
    void incGuardPer(float);
    float getGuardPer();
    long long getReserveDamage();
    bool isErase();
    bool isEraseState();
    void initPartsDeadSet();
    void setDeathAnimOff(bool);
    void reviveWithHp(long long, bool);
    void summonUnit();
    bool checkAiActionTerm(int, std::string, std::string, std::string, AIMst*);
    BattleUnit* searchAiTarget(int, std::string, std::string);
    void reserveAIFlgChange(int, bool);
    void clearAIDamageLog(int);
    void addAIExecuteList(AIMst*);
    bool multitActionRegistration(std::string, std::string, int, BattleUnit*);
    bool multitActionRandAtk();
    bool multitActionTurnEnd();
    void setActiveSkill(int);
    bool isSkillUsed();
    bool isNormalSkillUsed();
    bool isExtraSkilllUsed();
    bool isUltimateSkillUsed();
    long long getAIDamageLog(int, int);
    int getAIExecuteCount(AIMst*);
    int getAIExecuteTurnCount(AIMst*);
    int getAIExecuteLastTurn(AIMst*);
    bool isStUpBuff();
    bool isStDownBuff();
    int getRaidBossEncountNum();
    int getRaidBossBattleNum();
    int getAiFlg(int);
    void setAIExecuteLastTurn(AIMst*, int);
    void incAIExecuteCount(AIMst*);
    void upTargetedPer(BattleUnit*, cocos2d::CCMutableArray<BattleUnit*>*, float);
    void downTargetedPer(BattleUnit*, cocos2d::CCMutableArray<BattleUnit*>*, float);
    void setActionOrder(int);
    void setUnitLevel(int);
    int getUnitLevel();
    int getBadStateCount();
    bool isWeakElement(int, int);
    bool isWeakElement(int);
    bool setActiveSkill_ID(std::string);
    int getAttackElement();
    int getSkillDropCheckCnt();
    bool isFriend();
    void setFriendFLg(bool);
    bool isSubFriend();
    void setSubFriendFLg(bool);
    bool isMyFriendFlg();
    void setSummonerFlg(bool);
    void setMyFriendFlg(bool);
    void addBattleCrystal();
    void addMultiSpCrystal();
    bool isMultiParent();
    void multitSendAllUserParamOn();
    std::string getBuffSuspendData();
    std::string getBadStateSuspendData();
    std::string getUnitDropSuspendData();
    std::string getAiFlgsSuspendData();
    void loadAiFlgs(std::string);
    std::string getAiExecuteSuspendData();
    void loadAiExecute(std::string);
    std::string getAiEtcSuspendData();
    void loadAiEtc(std::string);
    std::string getAiDamageLogSuspendData();
    void loadAiDamageLogSuspendData(std::string);
    std::string getLogSuspendData();
    void loadLogSuspendData(std::string);
    std::string getOverDriveSuspendData();
    void loadOverDriveSuspendData(std::string);
    std::string getDropSuspendData();
    void loadDropSuspendData(std::string);
    std::string getPassiveLimitSuspendData();
    void loadPassiveLimitSuspendData(std::string);
    void clearUnitDropList();
    void loadUnitDrop(std::string, int, float, std::string, int, int, int, int, std::string);
    void clearBuffList();
    void clearRaidBuffList();
    void loadBuff(int, int, int, std::string, int, bool);
    void clearBadStateList();
    void loadBadState(int, int);
    bool isBattleStart();
    void setSkillDamageFlg(bool);
    long long getBaseHp();
    long long getBaseAtk();
    long long getBaseDef();
    long long getBaseHeal();
    float getSparkDamageUpPer();
    float getSparkDamageDecPer();
    float getSparkCriticalDamageUpPer();
    int getActionCount();
    int getReActionCount();
    int getPartyElementNum();
    void setPartyElementNum(int);
    bool isElement(int, bool);
    int getElementBit(bool);
    void statusCheckUp();
    void setInsensitiveFlg(bool);
    bool getInsensitiveFlg();
    bool getDeathAnimOff();
    void* getRecoverTargetSkill();
    void setTouchNaviAnime(SuperAnimEx*);
    SuperAnimEx* getTouchNaviAnime();
    void createTouchNaviAnime(int, float, float, int);
    void* getMultitouchBreakNaviAnim(int);
    void createMultitouchBreakNaviAnim(int, float, float, int);
    void multitouchBreakNaviAnimOff();
    void multitouchBreakImgVisible(bool);
    void createMultitouchBreakImg(int, float, float, int);
    void multitouchBreakImgUpdate();
    void raidBossEscape();
    void enemyEscape();
    void endEnemyEscape();
    std::string getRaidBossID();
    std::string getRaidBossMonsterID();
    bool isRaidBossBodyMain();
    void* getStatusCheck();
    void setDebuffResist(std::string);
    void setDamageResist(std::string);
    cocos2d::CCRect getTargetTouchRect();
    cocos2d::CCRect& setTargetTouchRect(cocos2d::CCRect);
    void updateTargetTouchRect();
    cocos2d::CCRect getDefaultTargetTouchRect();
    void setBadStateList(int);
    void setBadStateList(int, int, int);
    bool multiEnemyBadStateTime(int);
    void setMultiRecvStatus(int, bool);
    void setMultiEnemyStatus(int, int);
    void setMultiEffectAnim(int);
    bool isMultiEnemyStatusTimeRenewalCheck(int, int);
    bool isSubEnemyStatusEffectCheck(int, int);
    void initDropCntUpPer();
    float getDropCntUpPer();
    bool isGuestFriend();
    void setGuestID(std::string);
    void setGuestLeaderSkillID(std::string);
    std::string getGuestLeaderSkillID();
    bool judgePassiveBuff(long long, long long, BattleUnit::PassiveLimitData*);
    void setPassiveLimitDataEnalabel(int, int);
    void multitPassiveLimitDataSet(BattleUnit::PassiveLimitData*);
    std::string getExtraPassiveSkillID();
    std::string getExtraPassiveSkillID2();
    void setFormationParam(std::string);
    void incAIDamageLog(int, long long);
    void incAIDamageLog(int, int, long long);
    void incAISparkCntUp(int);
    bool getArenaDeadFlg();
    void setArenaDeadFlg(bool);
    void initRecoverHp();
    void initRecoverSkillGage();
    int setSharingBossBuff(int, int, int, std::string, int, int, bool, int, bool);
    int setSharingBossStatus(int, int, int);
    void incActDamageLog(long long);
    void incDefDamageLog(long long);
    long long getActDamageLog();
    long long getDefDamageLog();
    void incHeartCrystalLog(int);
    void getHeartCrystalLog();
    void incBattleCrystalLog(int);
    void getBattleCrystalLog();
    void incSparkLog(int);
    void getSparkLog();
    void setEventZorderPosY(int);
    void FeElementRelease(int);
    void setFeBonusOD(int);
    void setFeBonusStatusPer(int, int, int);
    void setFeBonusElementGuard(int, int);
    bool isFeBonusStatus();
    bool getFeBonusElementGuard(int);
    void setDropCrystalState(int);
    void setCriticalResistState(int);
    void setWeakResistState(int);
    void setHitInc();
    int getHitCnt();
    void setSparkInc();
    int getSparkCnt();
    void setDamageInc(long long);
    long long getDamageCnt();
    void initMultiTurn();
    void initMultiParamWait();
    void endMultiTurn();
    void multiFixedPlay();
    void overDriveNormalcyCheck();
    void overDriveSetTime(int);
    void overDriveBuffDel();
    int getMultiBehaviorCount();
    void setMultiBehaviorCount(int);
    void incMultiBehaviorCount();
    int getMultiRandomSeed();
    void setMultiRandomSeed(int);
    bool isMultiStateMyUnitEndCheck();
    bool isMultiStateMyUnitWaitCheck();
    void setMultiWaitTime();
    bool getPassiveMultiWaitTimeReduction();
    bool isMultiStateWait();
    double getMultiWait();
    void setMultiWait(double);
    void incMultiWait();
    int getMultiWaitPer();
    int getMultiBreakTouchCount();
    void incMultiBreakTouchCount(int);
    float getMultiBreakTouchPer();
    bool isMultiUbbPlayTurn();
    void setMultiUbbPlayTurn(bool);
    bool isMultiSkillCutinOneOff();
    void setMultiSkillCutinOneOff(bool);
    void setMultiBreakTouchCount(int);
    bool isMultiResultFlg();
    void setMultiResultFlg(bool);
    void multitTargetListReservationReg(std::string, bool);
    void multitEnemyActionPlay(int, AIMst*, std::string);
    void multitIsInputEnemyEnd();
    void multiActionEnd();
    void multiActionEndTarget();
    void multiRecoverChangeUnit();
    bool isFieldBuff(int);
    int multiFieldDamageCut(int);
    void multitBadStateClear(int, BattleUnit*);
    void multitBuffSetup(bool);
    void multitOverDriveBufferCheck(bool, bool);
    bool isMultiBreakMode();
    void multiBreakEffectPlay(int);
    bool isMonsterActiveBreak(int);
    bool getMonsterActiveBreakParam(int);
    void getMonsterActiveBreakReset();
    void multiBreakInitPassive(std::string, int);
    void nonUserTargetDel(BattleUnit*);
    void damageAndTargetListDel();
    bool isMultiBreakVibeFlag();
    void multiBreakVibeSet(int, int, int);
    void multiBreakVibePlay();
    bool isMultiEnemyErasePlay();
    void setMultiEnemyErasePlay(bool);
    int getMultiAnimIDBack();
    void setUserUnitID(std::string);
    bool isDamageSoloTarget(int, BattleUnit*);
    void isColosseumBattle();
    void copyMenuUnit(BattleUnit*);
    bool isTaunting();
    bool isStealth();
    bool isShielded();
    bool isAnimatingSkill();
    bool isScreened();
    bool isSkillTargetAllOrRandom(BattleUnitSkill*, bool);
    long long getShieldDefense();
    long long getShieldHP();
    int getShieldElement();
    int getShieldMaxHp();
    void decShield(int, long long);
    long long getScreenDefense();
    long long getScreenHP();
    int getScreenElement();
    int getScreenMaxHP();
    void decScreen(int, long long);
    float elemScreenRevise(BattleUnit*, int);
    float damageToScreen(float, float, float, float, float, bool);
    int calcAttackNoShield(BattleUnit*, BattleUnit*, bool, int, bool);
    bool isEventSkillActive();
    void setEventSkillPassive();
    void setPartyPassive();
    void checkBuffManipulation();
    bool isUnitStateWait();
    bool isImmuneToDamageType(int, int);
    void setActiveSkillLimitData(int, int);
    void* getActiveSkillLimitData(int);
    void removeActiveSkillLimitData(int);
    GuildExtraSkillMst* getGRExtraPassiveSkillMst();
    long long getTurnHealCap(int);
    void incTurnHealCap(int, long long);
    void resetTurnHealCap();
    int getOmniLevel();
    void setVortexArenaReraiseCount(int);
    int getVortexArenaReraiseCount();
    void setTurnCountFromDoom(int);
    int getTurnCountFromDoom();
    void procCommand_SG(int, int, std::string, BattleUnit*, BattleUnit*, bool, int, std::string, int, int, bool, bool);
    int getBattleUnitDbbBondLevel();
    void setUnitDbbSkill(UnitMst*, std::string, int);
    void setUnitBondedSkillForDbb(UnitMst*, std::string, int);
    void setUnitBondedExtraSkillForDbb(UnitMst*, std::string, int);
    BattleUnitSkill* getBattleUnitDbbSkills();
    void exitDbbFadeOut();
    bool isUseDbbSkill();
    void setStateIconVisibilityOn();
    void setStateIconVisibilityOff();
    BattleUnitSkill* getBattleUnitDbbBondedSkill();
    BattleUnitSkill* getBattleUnitDbbBondedExtraSkill();
    bool isDbbEligible();
    bool isDbbFused();
    bool isDbbBonded();
    void battleFadeOutForDbb();
    void battleFadeInForDbb();
    void onBattleFadeInForDbbFinish();
    void initTurn_SG();
    bool isUseSkillIgnoreAmnesia();
    bool isUseExtraSkillIgnoreAmnesia();
    bool isUseUltimateSkillIgnoreAmnesia();
    std::string getProcessParams(std::vector<std::string, std::allocator<std::string > >&, std::vector<std::string, std::allocator<std::string > >&, int);
    bool isUseDbbSkillEnabled();
    int getHpPercentage();
    void exitAction_SG();
    // members
    int m_15c;
    int m_160;
    int m_164;
    int m_168;
    int m_16c;
    int m_170;
    char _p174[0x4];
    long long m_178;
    bool m_180;
    char _p181[0x7];
    EdgeAnime* m_188;
    float m_190;
    float m_194;
    int m_198;
    int m_19c;
    float m_1a0;
    float m_1a4;
    float m_1a8;
    float m_1ac;
    float m_1b0;
    float m_1b4;
    bool m_1b8;
    char _p1b9[0x3];
    int m_1bc;
    int m_1c0;
    char _p1c4[0x4];
    cocos2d::CCMutableArray<BattleUnit*>* m_1c8;
    int m_1d0;
    int m_1d4;
    int m_1d8;
    int m_1dc;
    int m_1e0;
    char _p1e4[0x4];
    BattleUnitBuffList* m_1e8;
    BattleUnitRaidBuffList* m_1f0;
    BattleUnitBadStateList* m_1f8;
    SafeInt m_200;
    SafeInt m_20c;
    int m_218;
    char _p21c[0x4];
    BattleUnitSkill* m_220;
    BattleUnitSkill* m_228;
    BattleUnitSkill* m_230;
    BattleUnitSkill* m_238;
    BattleUnitSkill* m_240;
    BattleUnitSkill* m_248;
    BattleUnitSkill* m_250;
    BattleUnitSkill* m_258;
    std::string m_260;
    std::string m_278;
    std::string m_290;
    std::string m_2a8;
    std::string m_2c0;
    std::string m_2d8;
    bool m_2f0;
    bool m_2f1;
    char _p2f2[0x6];
    std::string m_2f8;
    std::string m_310;
    SafeInt m_328;
    bool m_334;
    bool m_335;
    bool m_336;
    char _p337[0x1];
    std::string m_338;
    int m_350;
    bool m_354;
    char _p355[0x3];
    int m_358;
    bool m_35c;
    char _p35d[0x3];
    std::string m_360;
    std::string m_378;
    bool m_390;
    bool m_391;
    bool m_392;
    bool m_393;
    char _p394[0x4];
    EdgeAnime* m_398;
    int m_3a0;
    char _p3a4[0x4];
    cocos2d::CCRect m_3a8;
    BattleManager* m_400;
    bool m_408;
    char _p409[0x7];
    UnitMst* m_410;
    SummonerImageMst* m_418;
    int m_420;
    bool m_424;
    char _p425[0x3];
    std::map<int, int> m_428;
    std::string m_440;
    std::string m_458;
    int m_470;
    char _p474[0x4];
    long long m_478;
    long long m_480;
    long long m_488;
    long long m_490;
    long long m_498;
    long long m_4a0;
    long long m_4a8;
    int m_4b0;
    float m_4b4;
    float m_4b8;
    float m_4bc;
    float m_4c0;
    char _p4c4[0x5];
    bool m_4c9;
    bool m_4ca;
    char _p4cb[0x1];
    int m_4cc;
    int m_4d0;
    float m_4d4;
    float m_4d8;
    int m_4dc;
    char _p4e0[0x4];
    int m_4e4;
    BattleActionStatus* m_4e8;
    bool m_4f0;
    bool m_4f1;
    bool m_4f2;
    bool m_4f3;
    char _p4f4[0x4];
    BattleUnitPassive* m_4f8;
    std::string m_500;
    SafeInt m_518;
    SafeInt m_524;
    SafeInt m_530;
    SafeInt m_53c;
    SafeInt m_548;
    SafeInt m_554;
    cocos2d::CCMutableArray<BattleDropUnit*>* m_560;
    cocos2d::CCMutableArray<BattleCommandSkill*>* m_568;
    cocos2d::CCMutableArray<BattleUnitDropMaterial*>* m_570;
    cocos2d::CCMutableArray<BattleUnitSkill*>* m_578;
    cocos2d::CCMutableArray<GameSprite*>* m_580;
    cocos2d::CCMutableArray<cocos2d::CCInteger*>* m_588;
    cocos2d::CCMutableArray<BattleUnit::AIExecute*>* m_590;
    BattleTreasure* m_598;
    BattleUnit* m_5a0;
    SafeFloat m_5a8;
    SafeInt m_5b4;
    SafeFloat m_5c0;
    bool m_5cc;
    char _p5cd[0x3];
    int m_5d0;
    bool m_5d4;
    char _p5d5[0x3];
    int m_5d8;
    int m_5dc;
    float m_5e0;
    char _p5e4[0x4];
    GameSprite* m_5e8;
    StringLabelList* m_5f0;
    GameSprite* m_5f8;
    GameSprite* m_600;
    GameSprite* m_608;
    int m_610;
    int m_614;
    bool m_618;
    char _p619[0x3];
    SafeFloat m_61c;
    char _p628[0x8];
    long long m_630;
    int m_638;
    char _p63c[0x2];
    bool m_63e;
    char _p63f[0x1];
    int m_640;
    float m_644;
    float m_648;
    float m_64c;
    int m_650;
    bool m_654;
    char _p655[0x3];
    int m_658;
    char _p65c[0x4];
    long long m_660;
    long long m_668;
    long long m_670;
    long long m_678;
    long long m_680;
    long long m_688;
    long long m_690;
    long long m_698;
    char _p6a0[0x14];
    bool m_6b4;
    bool m_6b5;
    char _p6b6[0xd2];
    std::list<int> m_788;
    long m_7a0;
    BattleUnitStatusCheck* m_7a8;
    int m_7b0[50];
    SuperAnimEx* m_878;
    BattleUnit* m_880;
    SuperAnimEx* m_888;
    SuperAnimEx* m_890;
    SuperAnimEx* m_898;
    SuperAnimEx* m_8a0;
    void* m_8a8;
    void* m_8b0;
    int m_8b8;
    bool m_8bc;
    char _p8bd[0x3];
    int m_8c0;
    int m_8c4;
    std::string m_8c8;
    std::string m_8e0;
    float m_8f8;
    bool m_8fc;
    char _p8fd[0x3];
    std::string m_900;
    std::string m_918;
    int m_930;
    char _p934[0x4];
    std::string m_938;
    std::string m_950;
    std::string m_968;
    cocos2d::CCMutableArray<BattleUnit::BattleEventData*>* m_980;
    cocos2d::CCMutableArray<BattleUnit::PassiveLimitData*>* m_988;
    BattleCommandSkill* m_990;
    bool m_998;
    bool m_999;
    char _p99a[0x2];
    int m_99c;
    int m_9a0;
    bool m_9a4;
    char _p9a5[0x3];
    int m_9a8;
    int m_9ac;
    std::vector<int> m_9b0;
    int m_9c8;
    char _p9cc[0x4];
    long long m_9d0;
    float m_9d8;
    int m_9dc;
    std::vector<std::string> m_9e0;
    std::vector<std::string> m_9f8;
    std::vector<std::string> m_a10;
    std::vector<std::string> m_a28;
    cocos2d::CCMutableArray<ExtraPassiveSkillMst*>* m_a40;
    cocos2d::CCMutableArray<ItemMst*>* m_a48;
    cocos2d::CCMutableArray<SummonerExSkillMst*>* m_a50;
    cocos2d::CCMutableArray<BattleUnit::AIDamageLog*>* m_a58;
    cocos2d::CCMutableArray<BattleUnit::AIFlgChange*>* m_a60;
    BattleUnit::DamageLog* m_a68;
    BattleUnit::CrystalLog* m_a70;
    BattleUnit::SparkLog* m_a78;
    bool m_a80;
    char _pa81[0x3];
    int m_a84;
    int m_a88;
    int m_a8c;
    std::string m_a90;
    std::string m_aa8;
    bool m_ac0;
    char _pac1[0x3];
    int m_ac4;
    int m_ac8;
    bool m_acc;
    char _pacd[0x3];
    int m_ad0[10];
    bool m_af8;
    bool m_af9;
    char _pafa[0x2];
    int m_afc;
    bool m_b00;
    char _pb01[0x3];
    int m_b04;
    int m_b08;
    char _pb0c[0x4];
    double m_b10;
    int m_b18;
    char _pb1c[0xc];
    int m_b28;
    int m_b2c;
    int m_b30;
    int m_b34;
    int m_b38;
    int m_b3c;
    bool m_b40;
    bool m_b41;
    char _pb42[0x2];
    int m_b44;
    int m_b48;
    int m_b4c;
    int m_b50;
    int m_b54;
    int m_b58;
    bool m_b5c;
    bool m_b5d;
    bool m_b5e;
    bool m_b5f;
    bool m_b60;
    char _pb61[0x7];
    cocos2d::CCMutableArray<ActiveLimitData*>* m_b68;
    bool m_b70;
    char _pb71[0x3];
    int m_b74;
    long long m_b78[2];
    int m_b88;
    int m_b8c;
    bool m_b90;
    bool m_b91;
    bool m_b92;
    bool m_b93;
    int m_b94;
    bool m_b98;
    bool m_b99;
    bool m_b9a;
    bool m_b9b;
    bool m_b9c;
    bool m_b9d;
    bool m_b9e;
    bool m_b9f;
    int m_ba0;
    char _pba4[0x4];
    std::string m_ba8;
    void setS500(std::string v) { m_500 = v; }
    void setS338(std::string v) { m_338 = v; }
    void setS2a8(std::string v) { m_2a8 = v; }
    void setS290(std::string v) { m_290 = v; }
    void setS260(std::string v) { m_260 = v; }
    void setS278(std::string v) { m_278 = v; }
    void setS310(std::string v) { m_310 = v; }
    void setS2c0(std::string v) { m_2c0 = v; }
    void setS2d8(std::string v) { m_2d8 = v; }
};
