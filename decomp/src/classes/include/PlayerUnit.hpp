#pragma once
#include "ArenaUnit.hpp"
// PlayerUnit: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BattleUnit.hpp>
class BattleUnit;
class BattleManager;
class BattleParty;
class CampaignMissionPartyDeckInfo;
class EdgeAnime;
class FGPlusPartyDeckInfo;
class FriendInfo;
class FrontierGatePartyDeckInfo;
class GameSprite;
class GuestUnitMst;
class NpcUnitParse;
class ProgressBar;
class ReinforcementInfo;
class StringLabel;
class StringLabelList;
class SummonerReinforcementInfo;
class SuperAnimEx;
class UnitMst;
class UserPartyInfo;
class UserUnitInfo;
class PlayerUnit : public BattleUnit, public ArenaUnit {
public:
    using BattleUnit::m_160;
    using BattleUnit::m_168;
    using BattleUnit::m_170;
    using BattleUnit::m_178;
    using BattleUnit::m_180;
    using BattleUnit::m_188;
    using BattleUnit::m_190;
    using BattleUnit::m_198;
    virtual void initBattle(); // 0x258
    virtual void exitBattle(); // 0x268
    virtual void decHp(int, long long); // 0x270
    virtual void restartMission(); // 0x278
    virtual void recoverParalysis(); // 0x280
    virtual void initParam(); // 0x288
    virtual void exitAction(); // 0x2a0
    virtual void initDeadChild(); // 0x2a8
    virtual void revive(); // 0x2b8
    virtual BattleParty* getMyParty(); // 0x2c0
    virtual BattleParty* getOtherParty(); // 0x2c8
    virtual cocos2d::CCPoint getTargetedMovePosition(); // 0x2d0
    virtual std::string getUnitName(); // 0x2d8
    virtual int getType(); // 0x2e0
    virtual int getElement(); // 0x2e8
    virtual int getDropCheckCnt(); // 0x2f0
    virtual void updateSkillGage(); // 0x2f8
    virtual void decSkillGageEffect(); // 0x300
    virtual std::string getMstID(); // 0x308
    virtual int getUnitTypeID(); // 0x310
    virtual std::string getUnitID(); // 0x318
    virtual std::string getSkillCutinImgPos(); // 0x320
    virtual long long getMaxHp(); // 0x328
    virtual long long getAtk(); // 0x330
    virtual long long getDef(); // 0x338
    virtual long long getHeal(); // 0x340
    virtual cocos2d::CCPoint getHpBarPoint(); // 0x348
    virtual bool isSkillCutin(); // 0x350
    virtual bool isMyTurn(); // 0x358
    virtual bool isDropHeartCrystal(); // 0x360
    virtual bool isDropBattleCrystal(); // 0x368
    virtual std::string getAiId(); // 0x370
    virtual bool isSkillFree(); // 0x378
    virtual void updateHp(); // 0x380
    virtual void updateHpSubUnit(); // 0x388
    virtual cocos2d::CCPoint getMoveOffset(); // 0x390
    virtual int getSex(); // 0x398
    virtual void updateStateIcon(); // 0x3a0
    virtual void updateFeBonusAnim(); // 0x3a8
    virtual std::string getAtkStartVoiceFile(); // 0x3b8
    virtual std::string getAtkVoiceFile(); // 0x3c0
    virtual std::string getDamageVoiceFile(); // 0x3c8
    virtual std::string getBbCutinVoiceFile(); // 0x3d0
    virtual std::string getBbVoiceFile(); // 0x3d8
    virtual cocos2d::CCPoint getTargetCursorDispOffset(); // 0x3e8
    virtual cocos2d::CCPoint getTargetCursorDispPos(); // 0x3f0
    virtual void updateUnitStatus(); // 0x3f8
    virtual void arenaDeadInfoDel(BattleUnit*); // 0x438
    virtual bool isReserve(); // 0x458
    virtual bool isReserveStatusDisp(); // 0x460
    virtual void readySkill(); // 0x470
    virtual int getOverDriveUpAtk(); // 0x478
    virtual int getOverDriveUpDef(); // 0x480
    virtual int getOverDriveUpHeal(); // 0x488
    virtual int getOverDriveIncCost(); // 0x490
    virtual int getActionMoveType(); // 0x498
    virtual int getBackMoveType(); // 0x4a0
    virtual int getMoveSpeed(); // 0x4a8
    virtual void updateChild(); // 0x4b0
    virtual void checkCmdInput(); // 0x4b8
    virtual void initTurnChild(); // 0x4c0
    virtual void exitTurnChild(); // 0x4c8
    virtual std::string getDamageFrame(); // 0x4d0
    virtual std::string getEffectFrame(); // 0x4d8
    virtual void initializeSummonerReinforcement(SummonerReinforcementInfo*); // 0x600
    virtual void updateUnitFrame(); // 0x608
    virtual std::string getUnitBattleThumName(); // 0x610
    virtual std::string getUnitThumName(); // 0x618
    virtual void setTargetList(); // 0x620
    virtual bool isControllUnit(); // 0x628
    virtual void addCgs(int, int); // 0x630
    virtual void initAnime(); // 0x638
    virtual void multiAutoInput(); // 0x640
    virtual void* getFGPlusUnitInfo() const; // 0x648
    virtual void setFGPlusUnitInfo(FGPlusPartyDeckInfo*); // 0x650
    PlayerUnit();
    ~PlayerUnit();
    void initialize(UserPartyInfo*, bool);
    void initializeStatusLimit(UserUnitInfo*);
    void initializeStatus(UserUnitInfo*);
    void initUIAnim();
    void initialize(UserUnitInfo*);
    void initializeMyUnitFriend(UserUnitInfo*);
    void initialize(FriendInfo*);
    void initializeStatus(FriendInfo*);
    void initialize(GuestUnitMst*);
    void initializeStatus(GuestUnitMst*);
    void initializeReinforcement(ReinforcementInfo*);
    void initializeStatus(ReinforcementInfo*);
    void initializeStatusSummoner(SummonerReinforcementInfo*);
    void initializeNpc(NpcUnitParse*);
    void initializeStatus(NpcUnitParse*);
    void clearSkill();
    void offElemMatchIcon();
    void unitDataClear();
    void edgeAnimeRemove();
    void unitChangeInit();
    void setRestChangeLimit(int);
    void* getUnitMst();
    void setUnitMst(UnitMst*);
    bool isTouchFlg();
    void touch(int);
    void touchAnime();
    void setTargetList(bool);
    void updateHp(bool);
    void refreshSkillGageVisible(bool);
    void setSkillRestTurnLabel(StringLabel*);
    void updateSkillGage(bool);
    void multiUpdateUnitFrame(BattleManager*);
    void setStatusPanelRect(cocos2d::CCRect);
    cocos2d::CCRect getStatusPanelRect();
    void setUnitTypeID(int);
    void setUnitOffFrame(GameSprite*);
    void* getUnitOffFrame();
    void setTurnOffFrame(GameSprite*);
    void* getTurnOffFrame();
    void setMultiUnitWaitFrame(GameSprite*);
    void isMultiUnitWaitFrameVisible();
    void* getMultiUnitWaitFrame();
    void MultiWaitTimeOff();
    void setSkillReserveEffect();
    void deleteSkillReserveEffect();
    void* getReinforcementInfo();
    void setDeadSprite(GameSprite*);
    GameSprite* getDeadSprite();
    void setDeadMaskSprite(GameSprite*);
    GameSprite* getDeadMaskSprite();
    void setMultiChangeSprite1(GameSprite*);
    void* getMultiChangeSprite1();
    void setMultiChangeSprite2(GameSprite*);
    void* getMultiChangeSprite2();
    void setMultiChangeNgLabel(StringLabelList*);
    void* getMultiChangeNgLabel();
    void revive(int);
    void continueRevive();
    void multiSubRevive(int);
    void setElemMatchIcon(int);
    void changePosition(float, float);
    void setUnitOffFrameVisible(bool);
    void setTurnOffFrameVisible(bool);
    void setMultiUnitWaitFrameVisible(bool);
    void setMultiUnitWaitFrameRectPercent(int);
    void multiStockAction();
    bool multitMyPartyWaitStateCheck();
    void setElemIcon(GameSprite*);
    GameSprite* getElemIcon();
    void setElemIconVisible(bool);
    int getRestChangeLimit();
    void decRestChangeLimit();
    void setElemOffIcon(GameSprite*);
    GameSprite* getElemOffIcon();
    void setElemOffIconVisible(bool);
    void setCampUnitInfo(CampaignMissionPartyDeckInfo*);
    void* getCampUnitInfo();
    void setFroGateUnitInfo(FrontierGatePartyDeckInfo*);
    void* getFroGateUnitInfo();
    void copyNpcParams(NpcUnitParse*);
    void multitTargetListReservationSet();
    void* createMenuUnit();
    bool getIsTouch();
    void multiMbbSkillGageDraw();
    void setGlowElemIcon(SuperAnimEx*);
    SuperAnimEx* getGlowElemIcon();
    void setGlowElemIconVisible(bool);
    void setEnableGlowElemIcon(bool);
    bool getEnableGlowElemIcon();
    void activateUnitDbb();
    std::string getDbbBondedUserUnitId();
    // members
    GameSprite* m_d60[2];
    GameSprite* m_d70;
    bool m_d78;
    char _pd79[0x7];
    GameSprite* m_d80[2];
    cocos2d::CCRect m_d90;
    void* m_de8;
    GameSprite* m_df0[2];
    GameSprite* m_e00;
    void* m_e08[3];
    GameSprite* m_e20[2];
    SuperAnimEx* m_e30[2];
    void* m_e40[2];
    void* m_e50;
    int m_e58;
    bool m_e5c;
    char _pe5d[0x1];
    bool m_e5e;
    char _pe5f[0x1];
    int m_e60;
};
