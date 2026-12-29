#pragma once
#include "PlayerParty.hpp"
#include "FieldParty.hpp"
// BattleManager: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameSprite;
class FieldParty;
class StringLabel;
class BaseScene;
class BattleParty;
class BattleTreasure;
class BattleUnit;
class EnemyParty;
class GameScene;
class LayoutControl;
class PlayerParty;
class PlayerUnit;
class BattleManager : public cocos2d::CCNode {
public:
    virtual void setLayoutControl(LayoutControl*); // 0x228
    virtual bool isBattleEnd(); // 0x230
    virtual void checkBattleScript(BattleUnit*); // 0x238
    virtual bool isDropBattleCrystal() = 0; // 0x240
    virtual bool isDropHeartCrystal() = 0; // 0x248
    virtual bool isDropMaterial() = 0; // 0x250
    virtual bool isDropZel() = 0; // 0x258
    virtual bool isDropKarma() = 0; // 0x260
    virtual int getType() = 0; // 0x268
    virtual bool judgeAppearMimic() = 0; // 0x270
    virtual bool isDropPlayer() = 0; // 0x278
    virtual bool isDropEnemy() = 0; // 0x280
    virtual void setPlayerStatusVisible(PlayerUnit*, bool) = 0; // 0x288
    virtual void resetEnemyStatus() = 0; // 0x290
    virtual void updateEnemyStatus() = 0; // 0x298
    virtual void startAction() = 0; // 0x2a0
    virtual bool isMission() = 0; // 0x2a8
    virtual bool isArena() = 0; // 0x2b0
    virtual bool isRaid() = 0; // 0x2b8
    virtual bool isChallengeArena(); // 0x2c0
    virtual bool isSandbag(); // 0x2c8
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
    virtual bool isExitBattle(); // 0x328
    virtual bool isArenaBattle(); // 0x330
    virtual bool isColosseumBattle(); // 0x338
    virtual void sparkDrawFlag(bool) = 0; // 0x340
    virtual void updateSparkDraw(); // 0x348
    virtual void allowToCalculateAutoBattleQueue(); // 0x350
    virtual void clearAutoBattlePlayerUnitQueued(); // 0x358
    virtual void actualAutoBattlePlayerUnitQueuedFired(); // 0x360
    virtual bool isVortexArena(); // 0x368
    virtual void initializeChild() = 0; // 0x370
    virtual void initBattleChild() = 0; // 0x378
    virtual void updateChild() = 0; // 0x380
    virtual void exitBattleChild() = 0; // 0x388
    virtual void changeTurn() = 0; // 0x390
    virtual void requesSkillNameDisp(BattleUnit*); // 0x398
    virtual bool touchBeganChild(cocos2d::CCTouch*, cocos2d::CCEvent*) = 0; // 0x3a0
    virtual void touchMovedChild(cocos2d::CCTouch*, cocos2d::CCEvent*) = 0; // 0x3a8
    virtual void touchEndedChild(cocos2d::CCTouch*, cocos2d::CCEvent*) = 0; // 0x3b0
    virtual void touchLongChild(cocos2d::CCTouch*, cocos2d::CCEvent*) = 0; // 0x3b8
    virtual cocos2d::CCRect getSubPartyPanelRect() const; // 0x3c0
    virtual void setSubPartyPanelRect(cocos2d::CCRect); // 0x3c8
    virtual void updateDbbGauge(); // 0x3d0
    BattleManager();
    ~BattleManager();
    void setBattleScene(GameScene*);
    std::string getLayoutFile();
    void initialize(GameScene*);
    void cacheBatchNode(std::string, std::string, int, int);
    void changeEnemyFocus();
    long long setBackGround(cocos2d::CCTexture2D*, float, float, float);
    void update();
    void sort();
    void checkTurn();
    void checkFieldTurn();
    int getTurnCnt();
    void fieldTurnSet();
    void checkMultiTurn();
    void setBattleResult(int);
    void turnChangeWaitTimerReset();
    bool isTurnEndwait();
    bool isTurnChangeReady();
    int touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void touchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*);
    PlayerParty* getPlayerParty();
    void setPlayerParty(PlayerParty*);
    BattleParty* getEnemyParty();
    void setEnemyParty(EnemyParty*);
    BattleParty* getFieldParty();
    int getNowTurn();
    void setNowTurn(int);
    bool getBattleCompEnd();
    void initBattle();
    void exitBattle();
    void exitBattle(bool);
    void sparkDrawFlagCal(bool);
    void updateSparkDrawCal();
    void removePlayerParty();
    void removeEnemyParty(bool);
    void removeFieldAI();
    bool isPlayerAlive();
    bool isSubPlayerAlive();
    bool isSubPlayerAvailableChange();
    int friendUnitCount();
    cocos2d::CCRect getFieldRect();
    cocos2d::CCRect getItemRect();
    cocos2d::CCRect getItemRectMinimum();
    cocos2d::CCRect getPartyPanelRect();
    bool isTurnInterval();
    bool isActionEnable();
    bool isItemUse();
    bool isWaitActionCheck();
    bool isPlayerErase();
    void requestSkillCutin(BattleUnit*);
    void multiRequestSkillCutin(BattleUnit*);
    void* getSkillCutinUnit();
    void requestOverDriveCutin(BattleUnit*);
    bool getOverDriveCutinRequestFlg();
    void* getElementIcon(int);
    void* getElementBg(int);
    bool isStartBattle();
    void changePlayerUnitLayer(int);
    void changeUnitLayer(int, BattleParty*);
    void changeEnemyUnitLayer(int);
    void changeUnitLayer(int, BattleUnit*);
    void changeEnemyUnitDeadLayer(int);
    void updatePlayerPartyStatus();
    GameScene* getBattleScene();
    void pause();
    void resume();
    void setTurnCnt(int);
    BattleParty* getAtkParty();
    void addTreasureInfo(BattleTreasure*);
    bool isReadySkillCutin();
    bool isSkillCutin();
    int getDebugState();
    int getColosseumStatus();
    void setColosseumStatus(int);
    int getColosseumResult();
    void setColosseumResult(int);
    void setBattleCompEnd(bool);
    void setTurnCountSG(int);
    int getTurnCountSG();
    int getCurrentTurnSG();
    int getPlayerDamage() const;
    int getPlayerHealth() const;
    int getEnemyDamage() const;
    int getEnemyHealth() const;
    void setPlayerDamage(int);
    void setPlayerHealth(int);
    void setEnemyDamage(int);
    void setEnemyHealth(int);
    void* getDbbCutinUnit();
    void requestDbbCutin();
    std::string getActivatedDbbId();
    void resetActivatedDbbId();
    bool isSelectDbbMode();
    void setIsSelectDbbMode(bool);
    // members
    bool m_15c;
    char _p15d[0x3];
    GameScene* m_160;
    PlayerParty* m_168;
    BattleParty* m_170;
    FieldParty* m_178;
    cocos2d::CCRect m_180;
    cocos2d::CCRect m_1d8;
    cocos2d::CCRect m_230;
    cocos2d::CCRect m_288;
    GameSprite* m_2e0;
    StringLabel* m_2e8;
    bool m_2f0;
    char _p2f1[0x3];
    int m_2f4;
    char _p2f8[0x8];
    cocos2d::CCPoint m_300;
    cocos2d::CCPoint m_320;
    long m_340;
    bool m_348;
    bool m_349;
    bool m_34a;
    char _p34b[0x1];
    int m_34c;
    int m_350;
    int m_354;
    int m_358;
    bool m_35c;
    char _p35d[0x3];
    int m_360;
    int m_364;
    SafeInt m_368;
    char _p374[0x4];
    void* m_378;
    bool m_380;
    bool m_381;
    char _p382[0xe];
    int m_390;
    int m_394;
    cocos2d::CCMutableArray<BattleTreasure*>* m_398;
    void* m_3a0;
    bool m_3a8;
    char _p3a9[0x3];
    int m_3ac;
    std::vector<void*> m_3b0;
    char _p3c8[0x4];
    int m_3cc;
    int m_3d0;
    bool m_3d4;
    char _p3d5[0x3];
    cocos2d::CCRect m_3d8;
    bool m_430;
    char _p431[0x7];
    BattleParty* m_438;
    bool m_440;
    char _p441[0x7];
    BattleParty* m_448;
    bool m_450;
    char _p451[0x3];
    int m_454;
};
