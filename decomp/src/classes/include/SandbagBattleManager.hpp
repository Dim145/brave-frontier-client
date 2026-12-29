#pragma once
// SandbagBattleManager: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AutobattleSettingsLabelsScrlObject;
class BattleTreasure;
class BattleUnit;
class BattleUnitSkill;
class BitmapLabelEx;
class EdgeAnime;
class GameSprite;
class PlayerUnit;
class ProgressBar;
class ScrlObjectList;
class SpriteButton;
class StringLabel;
class StringLabelList;
class SuperAnimEx;
class UserChatLogInfo;
class SandbagBattleManager : public BattleManager {
public:
    class DbbInterfaceController;
    class DbbInterfaceController {
    public:
        void initialise(ScrlObjectList*, GameSprite*, GameSprite*, GameSprite*, bool);
        void* disableHideEntireDbbBar(bool);
        void initialiseItemMask(GameSprite*, GameSprite*);
        bool isSelectItem();
        void showItemBarFooter(bool);
        void enableMenuBtn(bool);
        void enableItemBtn(bool);
        float getBattleMenuHeightOffset();
        void updateDbbProgressBar(int, bool);
        DbbInterfaceController(SandbagBattleManager*);
        ~DbbInterfaceController();
        void offsetItemBarY(float);
        void initDbbBar();
        void update();
        void enableDbbBarMask(bool);
        // members
        char _p0[0x8];
        ScrlObjectList* m_8;
        void* m_10;
        void* m_18;
        void* m_20;
        GameSprite* m_28;
        SpriteButton* m_30;
        SpriteButton* m_38;
        SpriteButton* m_40;
        char _p48[0x10];
        void* m_58;
        float m_60;
        bool m_64;
        char _p65[0x3];
        SuperAnimEx* m_68;
        void* m_70;
        void* m_78;
        void* m_80;
        void* m_88;
        void* m_90;
        void* m_98;
        void* m_a0;
        void* m_a8;
        void* m_b0;
        void* m_b8;
        GameSprite* m_c0;
        void* m_c8;
        void* m_d0;
        void* m_d8;
        void* m_e0;
        void* m_e8;
        void* m_f0;
        void* m_f8;
        void* m_100;
        void* m_108;
        void* m_110;
        int m_118;
        bool m_11c;
        bool m_11d;
    };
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
    virtual bool isSandbag(); // 0x2c8
    virtual void sparkLog(BattleUnit*); // 0x2f0
    virtual void setBgEffectOnTimer(int); // 0x300
    virtual void setBgEffectOffTimer(int); // 0x308
    virtual void offFlickNavi(); // 0x310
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
    virtual bool getResetBattleFlg() const; // 0x3e0
    virtual void setResetBattleFlg(bool); // 0x3e8
    virtual void setBackGround(); // 0x3f0
    virtual void* getOverDriveBar() const; // 0x3f8
    virtual void setOverDriveBar(ProgressBar*); // 0x400
    virtual void* getOverDriveGrayBar() const; // 0x408
    virtual void setOverDriveGrayBar(ProgressBar*); // 0x410
    virtual void* getOverDriveLabel() const; // 0x418
    virtual void setOverDriveLabel(GameSprite*); // 0x420
    virtual void* getOverDriveGrayLabel() const; // 0x428
    virtual void setOverDriveGrayLabel(GameSprite*); // 0x430
    virtual void* getOverDriveBarFrame() const; // 0x438
    virtual void setOverDriveBarFrame(GameSprite*); // 0x440
    virtual bool getOverDriveBarDispFlg() const; // 0x448
    virtual void setOverDriveBarDispFlg(bool); // 0x450
    virtual void* getFlickNaviAnime() const; // 0x458
    virtual void setFlickNaviAnime(SuperAnimEx*); // 0x460
    virtual void* getExtraFlickNaviAnime() const; // 0x468
    virtual void setExtraFlickNaviAnime(SuperAnimEx*); // 0x470
    virtual void* getguardFlickNaviAnime() const; // 0x478
    virtual void setguardFlickNaviAnime(SuperAnimEx*); // 0x480
    virtual void* getOverDriveFlickNaviAnime2way() const; // 0x488
    virtual void setOverDriveFlickNaviAnime2way(SuperAnimEx*); // 0x490
    virtual void* getOverDriveFlickNaviAnime3way() const; // 0x498
    virtual void setOverDriveFlickNaviAnime3way(SuperAnimEx*); // 0x4a0
    virtual void* getOverDriveFlickNaviAnime4way() const; // 0x4a8
    virtual void setOverDriveFlickNaviAnime4way(SuperAnimEx*); // 0x4b0
    virtual void* getUltimateFlickNaviAnime() const; // 0x4b8
    virtual void setUltimateFlickNaviAnime(SuperAnimEx*); // 0x4c0
    virtual void* getOverDriveBarAnime() const; // 0x4c8
    virtual void setOverDriveBarAnime(EdgeAnime*); // 0x4d0
    virtual void* getOverDriveLabelAnime() const; // 0x4d8
    virtual void setOverDriveLabelAnime(EdgeAnime*); // 0x4e0
    virtual void* getDbbSkillAltBBFlickNaviAnime() const; // 0x4e8
    virtual void setDbbSkillAltBBFlickNaviAnime(SuperAnimEx*); // 0x4f0
    virtual void* getDbbSkillAltSBBFlickNaviAnime() const; // 0x4f8
    virtual void setDbbSkillAltSBBFlickNaviAnime(SuperAnimEx*); // 0x500
    virtual void* getDbbSkillFlickNaviAnime() const; // 0x508
    virtual void setDbbSkillFlickNaviAnime(SuperAnimEx*); // 0x510
    virtual void* getDbbSkillAltBBNonUBBFlickNaviAnime() const; // 0x518
    virtual void setDbbSkillAltBBNonUBBFlickNaviAnime(SuperAnimEx*); // 0x520
    virtual void* getDbbSkillAltSBBNonUBBFlickNaviAnime() const; // 0x528
    virtual void setDbbSkillAltSBBNonUBBFlickNaviAnime(SuperAnimEx*); // 0x530
    virtual void* getExtraFlickNaviAnimeNoBB() const; // 0x538
    virtual void setExtraFlickNaviAnimeNoBB(SuperAnimEx*); // 0x540
    virtual void* getOverDriveFlickNaviAnime3wayNoBB() const; // 0x548
    virtual void setOverDriveFlickNaviAnime3wayNoBB(SuperAnimEx*); // 0x550
    SandbagBattleManager();
    ~SandbagBattleManager();
    void setAutoOptionButtonDispFlg(bool);
    void setUnitPanelNothing(int);
    void setUnitPanel(PlayerUnit*);
    void updateSparkCount();
    void updateDamageCount();
    void addUserBattleItem(std::string, int, int, bool);
    void updateItemArrow();
    void updateItemIconList();
    void setTickerVisible(bool);
    void setLogWindow(int, int, float, float, float, float);
    void setVisivelLogWindow(bool);
    void updateAutoBattleBtn();
    void updateRaidBattleCnt(int);
    void setUnitPanelVisible(PlayerUnit*, bool);
    void setUnitPanelNothingVisible(int, bool);
    void existUnitPanelNothing(int);
    void existUnitPanel(int);
    void setItemArrowLeftVisible(bool);
    void setItemArrowRightVisible(bool);
    void setAutoOptionButton();
    void* getAutoOptionButtonSprite(int, bool);
    void* getAutoOptionButtonLabel(int, bool);
    void updateAutoOptionButton();
    void updateAutoOptionButton(bool);
    bool getAutoOptionButtonDispFlg();
    void touchAutoOptionButton(int);
    bool isEnableAutoBattle();
    void setEnemyStatusVisible(bool);
    void updateItemArea();
    void setGlowElemUnits();
    void changeEnemyName(std::string);
    void clearSkillInfo();
    int getPlayerTurnCnt();
    bool isLastBattle();
    void updateUnitPanelPosition();
    void* getActiveMimicInfo();
    void setMimicParty(BattleTreasure*);
    void dispNewestStamp();
    int useItem();
    void updateMenuBtn();
    void updateUnitLog();
    void setSkillInfo(int, float, BattleUnitSkill*, BattleUnitSkill*);
    void setSkillDbbInfo(int, float, BattleUnit*);
    void* actionCallBack(cocos2d::CCNode*, void*);
    bool isAutoBattleOn();
    void initRaidPartyInfo();
    void slideOutRaidPartyInfoLayer(float);
    void slideInRaidPartyInfoLayer(float);
    void drawRaidUserInfo();
    void slideOutRaidPartyInfoLayer();
    void slideInRaidPartyInfoLayer();
    void updateRaidInfo();
    void onFlickNavi(PlayerUnit*);
    void drawUnitLog(bool);
    void loadBuffList();
    bool isTouchItemArea(cocos2d::CCTouch*);
    int isEnableItem(std::string);
    void setGiveupFlg(bool);
    bool getGiveupFlg();
    void setCampaignRetryFlg(bool);
    bool getCampaignRetryFlg();
    std::string getAreaName();
    std::string getDungeonName();
    std::string getDungeonID();
    std::string getMissionName();
    std::string getMissioID();
    AutobattleSettingsLabelsScrlObject* getItemIcon(int);
    void setMenuIconMask(int);
    void setEnemyNameVisible(bool);
    void requestUseItem();
    void setTickerMessage(std::string);
    void moveTickerMessage();
    void setUIVisible(bool);
    void playZelGetAnime();
    void playRewardGetAnime(GameSprite*, BitmapLabelEx*);
    void playKarmaGetAnime();
    void playUnitGetAnime();
    void fadeOutBattleBgm(float);
    void exitMission();
    void slideOutMenuBtn();
    void slideOutEscapeBtn();
    void slideOutTalkTab();
    void slideInMenuBtn();
    void slideInEscapeBtn();
    void slideInTalkTab();
    void setMenuBtnIsEnable(bool);
    void* getBattleMimicInfo(std::string);
    void* getMonsterParty();
    void setItemUseEnable(bool);
    bool isDispSkillnfo();
    void setBattleInfoLayer(int, int);
    void resetBattleInfoLayer();
    void refreshUnitPanel();
    void refreshUnitPanel(PlayerUnit*);
    void refreshUnitPanel(std::string, std::string);
    bool isRaidTimeup();
    void setEscapeBtn(bool);
    void updateTalkCnt();
    void setTalkCntVisible(bool);
    void setTalkVisible(bool);
    void setStampVisible(bool);
    void removeStampSprites();
    void dispStampUnitMark(UserChatLogInfo*);
    void deleteRecStatus();
    void changeFlickNaviLayer(int);
    void saveBuffList();
    void loadBuffList(BattleUnit*, std::string);
    void updateUnitLog(bool);
    bool getDrawLogFlg();
    void resetLog();
    void offFlickScheduler(float);
    void setGlowIcon(PlayerUnit*);
    std::string getEdbbDescription(BattleUnit*);
    void* disableHideEntireDbbBar(bool);
    void updateAutoBattle();
    void overlayEventSkillEffects();
    void sgToggleAutoBattle();
    bool getAutoBattleEnableState();
    void setUnitPanel_SG(PlayerUnit*, std::string, std::string);
    // members
    bool m_458;
    char _p459[0x7];
    void* m_460;
    std::string m_468;
    int m_480;
    int m_484;
    float m_488;
    char _p48c[0x4];
    void* m_490;
    void* m_498;
    bool m_4a0;
    char _p4a1[0x17];
    ProgressBar* m_4b8;
    StringLabel* m_4c0;
    StringLabel* m_4c8;
    char _p4d0[0x8];
    void* m_4d8;
    void* m_4e0;
    void* m_4e8;
    void* m_4f0;
    void* m_4f8;
    void* m_500;
    void* m_508;
    char _p510[0x38];
    void* m_548;
    SpriteButton* m_550;
    void* m_558;
    void* m_560;
    void* m_568;
    SpriteButton* m_570;
    void* m_578;
    SpriteButton* m_580;
    bool m_588;
    char _p589[0x7];
    void* m_590;
    StringLabelList* m_598;
    bool m_5a0;
    char _p5a1[0x7];
    void* m_5a8;
    void* m_5b0;
    void* m_5b8;
    void* m_5c0;
    void* m_5c8;
    void* m_5d0;
    void* m_5d8;
    char _p5e0[0x10];
    void* m_5f0;
    void* m_5f8;
    char _p600[0x8];
    void* m_608;
    bool m_610;
    char _p611[0x1f];
    int m_630;
    char _p634[0x4];
    ScrlObjectList* m_638;
    void* m_640;
    bool m_648;
    char _p649[0x3];
    float m_64c;
    float m_650;
    float m_654;
    float m_658;
    char _p65c[0x4];
    void* m_660;
    void* m_668;
    bool m_670;
    char _p671[0x3];
    int m_674;
    BattleUnit* m_678;
    char _p680[0x10];
    void* m_690;
    int m_698;
    char _p69c[0x4];
    GameSprite* m_6a0;
    char _p6a8[0x1];
    bool m_6a9;
    char _p6aa[0x6];
    void* m_6b0;
    void* m_6b8;
    int m_6c0;
    char _p6c4[0x4];
    void* m_6c8;
    void* m_6d0;
    void* m_6d8;
    void* m_6e0;
    SpriteButton* m_6e8;
    SpriteButton* m_6f0;
    char _p6f8[0x8];
    bool m_700;
    char _p701[0xf];
    int m_710;
    int m_714;
    void* m_718;
    void* m_720;
    char _p728[0x8];
    void* m_730;
    char _p738[0x8];
    void* m_740;
    bool m_748;
    char _p749[0x7];
    ProgressBar* m_750;
    ProgressBar* m_758;
    void* m_760;
    void* m_768;
    void* m_770;
    bool m_778;
    char _p779[0x7];
    void* m_780;
    void* m_788;
    void* m_790;
    void* m_798;
    void* m_7a0;
    void* m_7a8;
    void* m_7b0;
    EdgeAnime* m_7b8;
    EdgeAnime* m_7c0;
    void* m_7c8;
    void* m_7d0;
    void* m_7d8;
    void* m_7e0;
    void* m_7e8;
    void* m_7f0;
    void* m_7f8;
    bool m_800;
    char _p801[0x7];
    ProgressBar* m_808;
    ProgressBar* m_810;
    void* m_818;
    char _p820[0x28];
    SpriteButton* m_848;
    SpriteButton* m_850;
    char _p858[0x20];
    float m_878;
    bool m_87c;
    char _p87d[0x3];
    void* m_880;
    char _p888[0x50];
    void* m_8d8;
    char _p8e0[0x55];
    bool m_935;
};
