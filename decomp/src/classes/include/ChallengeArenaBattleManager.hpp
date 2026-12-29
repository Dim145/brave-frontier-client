#pragma once
// ChallengeArenaBattleManager: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleParty;
class BattleUnit;
class LayoutControl;
class PlayerUnit;
class SpriteButton;
class ChallengeArenaBattleManager : public BattleManager {
public:
    virtual void setLayoutControl(LayoutControl*); // 0x228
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
    virtual bool isChallengeArena(); // 0x2c0
    virtual void sparkLog(BattleUnit*); // 0x2f0
    virtual void sparkDrawFlag(bool); // 0x340
    virtual void updateSparkDraw(); // 0x348
    virtual void initializeChild(); // 0x370
    virtual void initBattleChild(); // 0x378
    virtual void updateChild(); // 0x380
    virtual void exitBattleChild(); // 0x388
    virtual void changeTurn(); // 0x390
    virtual bool touchBeganChild(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x3a0
    virtual void touchMovedChild(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x3a8
    virtual void touchEndedChild(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x3b0
    virtual void touchLongChild(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x3b8
    ChallengeArenaBattleManager();
    ~ChallengeArenaBattleManager();
    void downloadFiles();
    void* getPlayerLeaderUnit();
    std::string _getPlacingStr(int);
    void* getRivalLeaderUnit();
    void updateBattleTimer();
    void setPartyStatus_CA(cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, BattleParty*);
    void setPartyStatus_SG(cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, BattleParty*);
    void setPartyStatus(cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, BattleParty*);
    long long initBattleSpeedBtn(unsigned int);
    void refreshBattleSpeedBtn();
    std::string getLayoutCacheName(BattleParty*, std::string);
    void addDownUnit(BattleUnit*);
    int getDownUnitCount();
    void* getDownUnit(int);
    int judgeBattle();
    int getAliveNum(BattleParty*);
    int getRestHp(BattleParty*);
    bool isTimeUp();
    int getBattleTimer();
    void setBattleTimer(int);
    void requestNpcFiles(std::string);
    std::string getArenaTutorialPlayerNpcID();
    std::string getArenaTutorialEnemyNpcID();
    void updateChallengeArenaPartyDeckInfoList();
    void updateChallengeArenaUnitStatus();
    void hideBattleSpeedBtn();
    void delDownUnit(BattleUnit*);
    // members
    void* m_458;
    void* m_460;
    int m_468;
    char _p46c[0x4];
    SpriteButton* m_470;
    SpriteButton* m_478;
    SpriteButton* m_480;
    int m_488;
    bool m_48c;
};
