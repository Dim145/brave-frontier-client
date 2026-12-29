#pragma once
// MissionScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <MissionBaseScene.hpp>
class BattleManager;
class BattleParty;
class BattleScript;
class BattleTreasure;
class BattleUnit;
class ChallengeBattleResultLabel;
class LayoutControl;
class MissionSuspendData;
class PlayerUnit;
class SpriteButton;
class StringLabelList;
class SuperAnimEx;
class MissionScene : public MissionBaseScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x280
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual void onBackPressedTutorial(); // 0x308
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void noticeOK(int); // 0x378
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void getBgEffect(); // 0x3f0
    virtual void getFieldRect(); // 0x3f8
    MissionScene();
    void setBattleOrder(int);
    ~MissionScene();
    void scheduleMissionInfo(float);
    void changeBgmOnScript(std::string);
    void changeBgEffectOnScript(std::string);
    void changeBgEffectOnScriptAdd(std::string, int);
    void checkTutorialState();
    void changeMissionResultScene(int);
    void initBattle();
    void readyLsChange();
    void returnLsChange();
    void readyBattle();
    void loopBattle();
    void exitBattle();
    void waitBattleResult();
    void initBattleResult();
    void loopBattleResult();
    void exitBattleResult();
    void initTreasure();
    void loopTreasure();
    void initTreasureGet();
    void loopTreasureGet();
    void exitTreasure();
    void waitMimicOpen();
    void initMimicBattle();
    void initMimicAppear();
    void loopMimicAppear();
    void exitMimicAppear();
    void initTreasureErase();
    void loopTreasureErase();
    void initWipein();
    void loopWipein();
    void initWipeout();
    void loopWipeout();
    void initInterval();
    void loopInterval();
    void fadeOutInterval();
    void exitInterval();
    void initMissionClear();
    void loopMissionClear();
    void exitMissionClear();
    void initBossAppear();
    void loopBossAppear();
    void exitBossAppear();
    void initContinue();
    void loopContinue();
    void initTutorial();
    void loopTutorial();
    void initChallengeMissionResult();
    void loopChallengeMissionResult();
    void waitChallengeMissionResult();
    void exitChallengeMissionResult();
    void initBattleScript();
    void loopBattleScript();
    void exitBattleScript();
    void initTrialPartyChange();
    void loopTrialPartyChange();
    void exitTrialPartyChange();
    void initNewTrialMemberChange();
    void loopNewTrialMemberChange();
    void exitNewTrialMemberChange();
    void initNewTrialLeaderChangeVer2();
    void initNewTrialLeaderChange();
    void loopNewTrialLeaderChange();
    void pushNewTrialLeaderChange();
    void initNewTrialFriendChange();
    void loopNewTrialFriendChange();
    void pushNewTrialFriendChange();
    void waitNewTrialLeaderChange();
    void exitNewTrialLeaderChange();
    void animNewTrialLeaderChange();
    void initCampaignPartyChange();
    void loopCampaignPartyChange();
    void exitCampaignPartyChange();
    void initCampaignMessage();
    void loopCampaignMessage();
    void exitCampaignMessage();
    void initCampaignScriptEngine();
    void loopCampaignScriptEngine();
    void exitCampaignScriptEngine();
    void initRaidBossEscape();
    void loopRaidBossEscape();
    void exitRaidBossEscape();
    void bbSkillNameUpData();
    void clearFirstAttackNotice();
    void clearMonsterSkillName();
    void setMonsterSkillName();
    void reinComment();
    void reinGuildComment();
    bool isRestart();
    int getBattleOrder();
    void parseSuspendData(std::string);
    void loadSuspendTreasureData();
    bool isLsChange();
    void loadSuspendData();
    bool isLastBattle();
    void setNextBtnVisible(bool);
    void encodeSuspendData();
    void updateRaidUnitStatus();
    void updateRaidBossMonsterStatus();
    void updateGuildRaidUnitStatus();
    void updateGuildRaidBossMonsterStatus();
    void updateFrontierGateUnitStatus();
    void updateFGPlusUnitStatus();
    void updateCampaignUnitStatus();
    void setFirstAttackNotice();
    int checkPurchaseFix();
    void changeBattleScriptState(BattleScript*);
    bool playCampaignEvent();
    bool isBossBattle();
    void changeTurn();
    void checkCheat();
    void updateFrontierGattPartyDeckInfoList();
    void updateFGPlusPartyDeckInfoList();
    void updateCampaignPartyDeckInfoList();
    void updateRaidUserPartyDeckInfoList(int);
    void updateGuildRaidUserPartyDeckInfoList(int);
    float checkUnitStatusBonus();
    void setStatusUpAnime(PlayerUnit*, std::string, float);
    void openTreasureBox(BattleTreasure*);
    bool isNextBossBattle();
    int getMaxBattleCnt();
    int getNowBattleCnt();
    void exitTreasureErase();
    void requestContinue();
    void restartBgm();
    void exitWipein();
    void exitWipeout();
    void setMissionInfo(int, float, int, bool);
    void setMissionInfo(int, float);
    void exitMIssionInfoCursorMove();
    bool isActiveCmdScriptEnging();
    void createChallengeMissionResultLabel(int, std::string, int);
    void setPartyVisible(BattleParty*, bool);
    void setPartyAppear(BattleParty*);
    float getTutoDropHeartCrystalPer();
    float getTutoDropBattleCrystalPer();
    void* getTutoTarget();
    bool isActiveCmdBgMoveChange();
    void fadeOutBattleBgm(float);
    std::string createSuspendData(bool);
    void loadSuspendBadStateData(BattleUnit*, std::string);
    void loadSuspendBuffData(BattleUnit*, std::string);
    void loadUnitDropData(BattleUnit*, std::string);
    void loadSuspendFieldAIData(MissionSuspendData*);
    void setMonsterSkillName(BattleUnit*);
    void clearReinComment();
    bool isTutoTargetEnanble();
    int getMaxRewardZel();
    int getMaxRewardKarma();
    void pushDebugUnitChangeScene(std::string);
    void changeDebugUnit(std::string);
    bool onBackPressed();
    void setBgEffectOnTimer(int);
    void setBgEffectOffTimer(int);
    void requestRaidUpdateProgress();
    void* myRoomInfo();
    void requestGuildRaidUpdateProgress();
    void requestRaidChatLog();
    void pushRaidCutinScene(std::string);
    void checkBattleScript(BattleUnit*);
    void toggleRecIcon(bool);
    void skipTutorialRequest();
    void clearBbSkillName();
    void bbSkillNameSet(BattleUnit*);
    void recordStopCallback(cocos2d::CCObject*);
    bool isBattleLooping();
    bool isStateCampaignScriptEngineLoop();
    bool isStateBattleScriptLoop();
    void setIgnoreTrigger(bool);
    // members
    BattleManager* m_340;
    char _p348[0x18];
    float m_360;
    float m_364;
    bool m_368;
    char _p369[0x3];
    int m_36c;
    char _p370[0x10];
    BattleTreasure* m_380;
    int m_388;
    int m_38c;
    char _p390[0x8];
    void* m_398;
    bool m_3a0;
    char _p3a1[0x7];
    void* m_3a8;
    void* m_3b0;
    bool m_3b8;
    char _p3b9[0x7];
    SpriteButton* m_3c0;
    bool m_3c8;
    char _p3c9[0x7];
    SuperAnimEx* m_3d0;
    int m_3d8;
    char _p3dc[0x4];
    bool m_3e0;
    char _p3e1[0xf];
    void* m_3f0;
    bool m_3f8;
    char _p3f9[0x7];
    void* m_400;
    void* m_408;
    int m_410;
    bool m_414;
    bool m_415;
    char _p416[0x2];
    SpriteButton* m_418;
    void* m_420;
    void* m_428;
    SpriteButton* m_430;
    bool m_438;
    char _p439[0x7];
    void* m_440;
    bool m_448;
    char _p449[0x7];
    void* m_450;
    void* m_458;
    void* m_460;
    float m_468;
    float m_46c;
    float m_470;
    bool m_474;
    char _p475[0x3];
    void* m_478;
    StringLabelList* m_480;
    int m_488;
    char _p48c[0x4];
    void* m_490;
    void* m_498;
    void* m_4a0;
    void* m_4a8;
    int m_4b0;
    char _p4b4[0x4];
    StringLabelList* m_4b8;
    void* m_4c0;
    int m_4c8;
    char _p4cc[0x4];
    StringLabelList* m_4d0;
    bool m_4d8;
    char _p4d9[0x7];
    void* m_4e0;
    std::string m_4e8;
    bool m_500;
    char _p501[0x7];
    void* m_508;
    void* m_510;
    void* m_518;
    void* m_520;
    ChallengeBattleResultLabel* m_528;
    bool m_530;
    char _p531[0x7];
    void* m_538;
    bool m_540;
    char _p541[0x7];
    void* m_548;
    void* m_550;
    int m_558;
    int m_55c;
    void* m_560;
    BattleScript* m_568;
    int m_570;
    int m_574;
    int m_578;
    int m_57c;
    int m_580;
    char _p584[0x4];
    void* m_588;
    void* m_590;
    bool m_598;
    char _p599[0x7];
    std::string m_5a0;
    std::string m_5b8;
    bool m_5d0;
    char _p5d1[0x7];
    void* m_5d8;
    void* m_5e0;
    int m_5e8;
    char _p5ec[0x4];
    std::string m_5f0;
    int m_608;
    int m_60c;
    bool m_610;
    char _p611[0x7];
    bool m_618;
    char _p619[0x7];
    void* m_620;
    void* m_628;
    void* m_630;
    int m_638;
    char _p63c[0x4];
    StringLabelList* m_640;
    bool m_648;
    char _p649[0x7];
    void* m_650;
    short m_658;
    bool m_65a;
    char _p65b[0x1];
    bool m_65c;
    char _p65d[0x3];
    void* m_660;
};
