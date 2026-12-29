#pragma once
#include "GameSprite.hpp"
#include "SafeInt.hpp"
#include "SafeFloat.hpp"
// MissionBattleManager: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BattleManager.hpp>
class BitmapLabel;
class BattleMimicInfo;
class CCNode;
class AutobattleSettingsLabelsScrlObject;
class BattleTreasure;
class BattleUnit;
class BattleUnitSkill;
class BitmapLabelEx;
class EdgeAnime;
class GameSprite;
class LayoutCache;
class PlayerUnit;
class ProgressBar;
class ScrlObjectList;
class SpriteButton;
class StringLabel;
class StringLabelList;
class SuperAnimEx;
class UserChatLogInfo;
class MissionBattleManager : public BattleManager {
public:
    class UnitActCallback : public cocos2d::CCObject { public: BattleUnit* m_18; int m_20; };
    class DbbInterfaceController;
    class DbbInterfaceController {
    public:
        void initialise(ScrlObjectList*, GameSprite*, GameSprite*, GameSprite*, bool);
        void disableHideEntireDbbBar(bool);
        void initialiseItemMask(GameSprite*, GameSprite*);
        void update();
        void enableDbbBarMask(bool);
        bool isSelectItem();
        void showItemBarFooter(bool);
        void enableMenuBtn(bool);
        void enableItemBtn(bool);
        float getBattleMenuHeightOffset();
        void updateDbbProgressBar(int, bool);
        DbbInterfaceController(MissionBattleManager*);
        ~DbbInterfaceController();
        void offsetItemBarY(float);
        void initDbbBar();
        // members
        MissionBattleManager* m_0;
        ScrlObjectList* m_8;
        GameSprite* m_10;
        GameSprite* m_18;
        GameSprite* m_20;
        GameSprite* m_28;
        SpriteButton* m_30;
        SpriteButton* m_38;
        SpriteButton* m_40;
        SpriteButton* m_48;
        GameSprite* m_50;
        GameSprite* m_58;
        float m_60;
        bool m_64;
        char _p65[0x3];
        SuperAnimEx* m_68;
        SuperAnimEx* m_70[10];
        GameSprite* m_c0;
        GameSprite* m_c8[10];
        int m_118;
        bool m_11c;
        bool m_11d;
    };
    virtual void checkBattleScript(BattleUnit*); // 0x238
    virtual bool isDropBattleCrystal(); // 0x240
    virtual bool isDropHeartCrystal(); // 0x248
    virtual bool isDropMaterial(); // 0x250
    virtual bool isDropZel(); // 0x258
    virtual bool isDropKarma(); // 0x260
    virtual int getType(); // 0x268
    virtual bool judgeAppearMimic(); // 0x270
    virtual bool isDropPlayer(); // 0x278
    virtual bool isDropEnemy(); // 0x280
    virtual void setPlayerStatusVisible(PlayerUnit*, bool); // 0x288
    virtual void resetEnemyStatus(); // 0x290
    virtual void updateEnemyStatus(); // 0x298
    virtual void startAction(); // 0x2a0
    virtual bool isMission(); // 0x2a8
    virtual bool isArena(); // 0x2b0
    virtual bool isRaid(); // 0x2b8
    virtual bool isTutoPlaying(); // 0x2d0
    virtual float getTutoDropHeartCrystalPer(); // 0x2d8
    virtual float getTutoDropBattleCrystalPer(); // 0x2e0
    virtual void* getTutoTarget(); // 0x2e8
    virtual void sparkLog(BattleUnit*); // 0x2f0
    virtual bool isTargetEnable(); // 0x2f8
    virtual void setBgEffectOnTimer(int); // 0x300
    virtual void setBgEffectOffTimer(int); // 0x308
    virtual void offFlickNavi(); // 0x310
    virtual void deadPlayerStatusVisible(PlayerUnit*); // 0x318
    virtual void updateOverDriveBar(); // 0x320
    virtual void sparkDrawFlag(bool); // 0x340
    virtual void updateSparkDraw(); // 0x348
    virtual void allowToCalculateAutoBattleQueue(); // 0x350
    virtual void clearAutoBattlePlayerUnitQueued(); // 0x358
    virtual void actualAutoBattlePlayerUnitQueuedFired(); // 0x360
    virtual void initializeChild(); // 0x370
    virtual void initBattleChild(); // 0x378
    virtual void updateChild(); // 0x380
    virtual void exitBattleChild(); // 0x388
    virtual void changeTurn(); // 0x390
    virtual void requesSkillNameDisp(BattleUnit*); // 0x398
    virtual bool touchBeganChild(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x3a0
    virtual void touchMovedChild(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x3a8
    virtual void touchEndedChild(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x3b0
    virtual void touchLongChild(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x3b8
    virtual void updateDbbGauge(); // 0x3d0
    virtual void setMonsterParty(); // 0x3d8
    virtual void entryFieldAI(); // 0x3e0
    virtual void setBackGround(); // 0x3e8
    virtual bool isEnableAutoBattle(); // 0x3f0
    virtual bool isDispGetZel(); // 0x3f8
    virtual bool isDispGetKarma(); // 0x400
    virtual bool isDispGetUnit(); // 0x408
    virtual bool isDispMenuBtn(); // 0x410
    virtual bool isDispSparkAndCritical(); // 0x418
    virtual bool isGuardEnable(); // 0x420
    virtual void* getOverDriveBar() const; // 0x428
    virtual void setOverDriveBar(ProgressBar*); // 0x430
    virtual void* getOverDriveGrayBar() const; // 0x438
    virtual void setOverDriveGrayBar(ProgressBar*); // 0x440
    virtual void* getOverDriveLabel() const; // 0x448
    virtual void setOverDriveLabel(GameSprite*); // 0x450
    virtual void* getOverDriveGrayLabel() const; // 0x458
    virtual void setOverDriveGrayLabel(GameSprite*); // 0x460
    virtual void* getOverDriveBarFrame() const; // 0x468
    virtual void setOverDriveBarFrame(GameSprite*); // 0x470
    virtual bool getOverDriveBarDispFlg() const; // 0x478
    virtual void setOverDriveBarDispFlg(bool); // 0x480
    virtual void* getFlickNaviAnime() const; // 0x488
    virtual void setFlickNaviAnime(SuperAnimEx*); // 0x490
    virtual void* getExtraFlickNaviAnime() const; // 0x498
    virtual void setExtraFlickNaviAnime(SuperAnimEx*); // 0x4a0
    virtual void* getguardFlickNaviAnime() const; // 0x4a8
    virtual void setguardFlickNaviAnime(SuperAnimEx*); // 0x4b0
    virtual void* getOverDriveFlickNaviAnime2way() const; // 0x4b8
    virtual void setOverDriveFlickNaviAnime2way(SuperAnimEx*); // 0x4c0
    virtual void* getOverDriveFlickNaviAnime3way() const; // 0x4c8
    virtual void setOverDriveFlickNaviAnime3way(SuperAnimEx*); // 0x4d0
    virtual void* getOverDriveFlickNaviAnime4way() const; // 0x4d8
    virtual void setOverDriveFlickNaviAnime4way(SuperAnimEx*); // 0x4e0
    virtual void* getUltimateFlickNaviAnime() const; // 0x4e8
    virtual void setUltimateFlickNaviAnime(SuperAnimEx*); // 0x4f0
    virtual void* getOverDriveBarAnime() const; // 0x4f8
    virtual void setOverDriveBarAnime(EdgeAnime*); // 0x500
    virtual void* getOverDriveLabelAnime() const; // 0x508
    virtual void setOverDriveLabelAnime(EdgeAnime*); // 0x510
    virtual void* getDbbSkillAltBBFlickNaviAnime() const; // 0x518
    virtual void setDbbSkillAltBBFlickNaviAnime(SuperAnimEx*); // 0x520
    virtual void* getDbbSkillAltSBBFlickNaviAnime() const; // 0x528
    virtual void setDbbSkillAltSBBFlickNaviAnime(SuperAnimEx*); // 0x530
    virtual void* getDbbSkillFlickNaviAnime() const; // 0x538
    virtual void setDbbSkillFlickNaviAnime(SuperAnimEx*); // 0x540
    virtual void* getDbbSkillAltBBNonUBBFlickNaviAnime() const; // 0x548
    virtual void setDbbSkillAltBBNonUBBFlickNaviAnime(SuperAnimEx*); // 0x550
    virtual void* getDbbSkillAltSBBNonUBBFlickNaviAnime() const; // 0x558
    virtual void setDbbSkillAltSBBNonUBBFlickNaviAnime(SuperAnimEx*); // 0x560
    virtual void* getExtraFlickNaviAnimeNoBB() const; // 0x568
    virtual void setExtraFlickNaviAnimeNoBB(SuperAnimEx*); // 0x570
    virtual void* getOverDriveFlickNaviAnime3wayNoBB() const; // 0x578
    virtual void setOverDriveFlickNaviAnime3wayNoBB(SuperAnimEx*); // 0x580
    MissionBattleManager();
    ~MissionBattleManager();
    void setAutoOptionButtonDispFlg(bool);
    void setUnitPanelNothing(int);
    void setUnitPanel(PlayerUnit*);
    void updateChallengeHighScore();
    void updateChallengeScore();
    void drawRaidUserInfo();
    void initRaidPartyInfo();
    void updateRewardZel();
    void updateRewardKarma();
    void updateRewardUnit();
    void updateSparkCount();
    void updateTalkCnt();
    void addUserBattleItem(std::string, int, int, bool);
    void updateItemArrow();
    void updateItemIconList();
    void setTickerVisible(bool);
    void checkBattleSpeedButton();
    void updateAutoBattleBtn();
    void updateQuestRepeatBtn();
    void setGlowElemUnits();
    void setGlowIcon(PlayerUnit*);
    void updateRaidBattleCnt(int);
    void disableUnitPanel(PlayerUnit*);
    std::string getUnitCacheKey(PlayerUnit*);
    void setUnitPanelVisible(bool);
    void setUnitPanelVisible(PlayerUnit*, int, bool);
    void setUnitPanelVisible(PlayerUnit*, bool);
    void setUnitPanelNothingVisible(int, bool);
    bool existUnitPanelNothing(int);
    void setUnitPanelUIVisible(PlayerUnit*, bool);
    void setSubUnitPanelVisible(int, bool, bool);
    void setSubUnitPanelVisible(PlayerUnit*, int, bool, bool);
    void setSubUnitPanelVisible(PlayerUnit*, bool, bool);
    void setSubUnitPanelNothingVisible(int, LayoutCache*, bool);
    bool existSubUnitPanelNothing(int);
    void setSubUnitPanelNothing(int, LayoutCache*, bool);
    bool existUnitPanel(int);
    bool existSubUnitPanel(int);
    void setUnitPanelNothing(int, LayoutCache*, bool);
    void setUnitPanel(PlayerUnit*, LayoutCache*);
    void setSubUnitPanel(PlayerUnit*, int, LayoutCache*, bool);
    void setItemArrowLeftVisible(bool);
    void setItemArrowRightVisible(bool);
    void setAutoOptionButton();
    cocos2d::CCNode* getAutoOptionButtonSprite(int, bool);
    cocos2d::CCNode* getAutoOptionButtonLabel(int, bool);
    void updateAutoOptionButton();
    void updateAutoOptionButton(bool);
    bool getAutoOptionButtonDispFlg();
    void touchAutoOptionButton(int);
    void setEnemyStatusVisible(bool);
    void updateItemArea();
    void changeEnemyName(std::string);
    void clearSkillInfo();
    int getPlayerTurnCnt();
    bool isLastBattle();
    void updateUnitPanelPosition();
    void updateUnitPanelPosition(PlayerUnit*);
    void updateSubUnitPanelPosition();
    void updateSubUnitPanelPosition(PlayerUnit*, int);
    void cacheSubUnitPanelSetting(PlayerUnit*, int);
    void* getActiveMimicInfo();
    void setCurrentBossRespawnId();
    void setMimicParty(BattleTreasure*);
    void dispNewestStamp();
    int useItem();
    void updateMenuBtn();
    void updateUnitChangeBtn();
    void setSkillInfo(int, float, BattleUnitSkill*, BattleUnitSkill*);
    void refreshBattleSpeedBtn();
    void pickTarget();
    void actionCallBack(cocos2d::CCNode*, void*);
    bool isAutoBattleOn();
    void slideOutRaidPartyInfoLayer(float);
    void slideInRaidPartyInfoLayer(float);
    void slideOutRaidPartyInfoLayer();
    void slideInRaidPartyInfoLayer();
    void updateRaidInfo();
    void updateGuildRaidInfo();
    void onFlickNavi(PlayerUnit*);
    bool getChangeUnitFlg();
    bool isTouchItemArea(cocos2d::CCTouch*);
    bool isEnableItem(std::string);
    void clearAutoInfo();
    void setGiveupFlg(bool);
    bool getGiveupFlg();
    void setCampaignRetryFlg(bool);
    bool getCampaignRetryFlg();
    std::string getAreaName();
    std::string getDungeonName();
    std::string getDungeonID();
    std::string getMissionName();
    std::string getMissioID();
    void* getItemIcon(int);
    void setMenuIconMask(int);
    void refreshItems(int);
    void undoItemRefresh();
    void setEnemyNameVisible(bool);
    void requestUseItem();
    void updateCurrentTurnLabel();
    void setTickerMessage(std::string);
    void moveTickerMessage();
    long long getChallengeHighScore();
    void updateChallengeScoreLabel();
    void setChallengeHighScore(long long);
    void setDispChallengeScore(long long);
    long long getDispChallengeScore();
    cocos2d::CCPoint getRewardZelPoint();
    cocos2d::CCPoint getRewarKarmaPoint();
    cocos2d::CCPoint getRewarUnitPoint();
    void setUIVisible(bool);
    void playZelGetAnime();
    void playRewardGetAnime(GameSprite*, BitmapLabelEx*);
    void playKarmaGetAnime();
    void playUnitGetAnime();
    void fadeOutBattleBgm(float);
    void exitMission();
    void slideOutEscapeBtn();
    void slideOutTalkTab();
    void slideInEscapeBtn();
    void slideInTalkTab();
    void slideOutUnitChnageBtn();
    void slideInUnitChnageBtn();
    void setMenuBtnIsEnable(bool);
    void slideOutMenuBtn();
    void slideInMenuBtn();
    void* getBattleMimicInfo(std::string);
    void* getMonsterParty();
    void setItemUseEnable(bool);
    void setChangeUnitFlg(bool);
    bool isDispSkillnfo();
    void setBattleInfoLayer(int, int);
    void resetBattleInfoLayer();
    void refreshUnitPanel();
    void refreshUnitPanel(PlayerUnit*);
    void refreshUnitPanel(std::string, std::string);
    bool isRaidTimeup();
    void setEscapeBtn(bool);
    void setTalkCntVisible(bool);
    void setTalkVisible(bool);
    void setStampVisible(bool);
    void removeStampSprites();
    void dispStampUnitMark(UserChatLogInfo*);
    void deleteRecStatus();
    void changeFlickNaviLayer(int);
    bool skipPlayAnime();
    void showAllSkillsInfo(int, PlayerUnit*, int);
    void setTouchDebug();
    void setNewTrialUIVisible(bool);
    bool isLeaderChange();
    SpriteButton* initBattleSpeedBtn(unsigned int);
    void hideBattleSpeedBtn();
    void offFlickScheduler(float);
    void clearCurrentTurnLabel();
    void showTurnLabel(bool);
    void showHPLabel(bool);
    void disableEscapeButton();
    void disableHideEntireDbbBar(bool);
    long long getLastUpdateDamageFromTeamMemberTime();
    void guildRaidMissionSceneIgnoreTriggerForDbbActivation(bool);
    void updateAutoBattle();
    void overlayEventSkillEffects();
    void sgToggleAutoBattle();
    bool getAutoBattleEnableState();
    void refreshAutoBattleLabels();
    void setSkillDbbInfo(int, float, BattleUnit*);
    std::string getEdbbDescription(BattleUnit*);
    void setUnitPanel_SG(PlayerUnit*, LayoutCache*, std::string);
    // members
    BattleUnit* m_458;
    std::string m_460;
    SafeInt m_478;
    SafeInt m_484;
    SafeFloat m_490;
    char _p49c[0x4];
    void* m_4a0;
    cocos2d::CCMutableArray<BattleMimicInfo*>* m_4a8;
    bool m_4b0;
    char _p4b1[0x17];
    ProgressBar* m_4c8;
    StringLabel* m_4d0;
    StringLabel* m_4d8;
    char _p4e0[0x8];
    BitmapLabelEx* m_4e8;
    GameSprite* m_4f0;
    BitmapLabelEx* m_4f8;
    GameSprite* m_500;
    BitmapLabelEx* m_508;
    GameSprite* m_510;
    BitmapLabelEx* m_518;
    GameSprite* m_520;
    BitmapLabelEx* m_528;
    GameSprite* m_530;
    char _p538[0x20];
    void* m_558;
    SpriteButton* m_560;
    SpriteButton* m_568;
    SpriteButton* m_570;
    GameSprite* m_578;
    SpriteButton* m_580;
    bool m_588;
    char _p589[0x7];
    GameSprite* m_590;
    StringLabelList* m_598;
    bool m_5a0;
    char _p5a1[0x7];
    cocos2d::CCLabelTTF* m_5a8[6];
    cocos2d::CCObject* m_5d8;
    bool m_5e0;
    char _p5e1[0x7];
    SpriteButton* m_5e8;
    SpriteButton* m_5f0;
    SpriteButton* m_5f8;
    int m_600;
    char _p604[0x4];
    ScrlObjectList* m_608;
    cocos2d::CCSprite* m_610;
    bool m_618;
    char _p619[0x3];
    float m_61c;
    float m_620;
    float m_624;
    float m_628;
    float m_62c;
    GameSprite* m_630;
    GameSprite* m_638;
    unsigned char m_640;
    bool m_641;
    char _p642[0x2];
    int m_644;
    PlayerUnit* m_648;
    int m_650;
    bool m_654;
    char _p655[0xb];
    long long m_660;
    long long m_668;
    char _p670[0x8];
    long long m_678;
    char _p680[0x8];
    long long m_688;
    int m_690;
    char _p694[0x4];
    GameSprite* m_698;
    char _p6a0[0x1];
    bool m_6a1;
    char _p6a2[0x6];
    GameSprite* m_6a8;
    BitmapLabel* m_6b0;
    int m_6b8;
    char _p6bc[0x4];
    SpriteButton* m_6c0;
    cocos2d::CCNode* m_6c8[7];
    bool m_700;
    char _p701[0x7];
    void* m_708;
    bool m_710;
    bool m_711;
    char _p712[0x6];
    GameSprite* m_718;
    BitmapLabelEx* m_720;
    int m_728;
    int m_72c;
    GameSprite* m_730;
    BitmapLabelEx* m_738;
    int m_740;
    int m_744;
    GameSprite* m_748;
    GameSprite* m_750;
    ProgressBar* m_758[2];
    GameSprite* m_768;
    GameSprite* m_770;
    GameSprite* m_778;
    bool m_780;
    char _p781[0x7];
    SuperAnimEx* m_788;
    SuperAnimEx* m_790;
    SuperAnimEx* m_798;
    SuperAnimEx* m_7a0;
    SuperAnimEx* m_7a8;
    SuperAnimEx* m_7b0;
    SuperAnimEx* m_7b8;
    EdgeAnime* m_7c0;
    EdgeAnime* m_7c8;
    SuperAnimEx* m_7d0;
    SuperAnimEx* m_7d8;
    SuperAnimEx* m_7e0;
    SuperAnimEx* m_7e8;
    SuperAnimEx* m_7f0;
    SuperAnimEx* m_7f8;
    SuperAnimEx* m_800;
    bool m_808;
    char _p809[0x7];
    void* m_810;
    ProgressBar* m_818;
    ProgressBar* m_820;
    bool m_828;
    char _p829[0x7];
    StringLabelList* m_830;
    StringLabelList* m_838;
    bool m_840;
    char _p841[0x7];
    long long m_848;
    long long m_850;
    DbbInterfaceController m_858;
};
