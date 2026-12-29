#pragma once
// PlayerParty: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BattleParty.hpp>
class ReinforcementInfo;
class SummonerReinforcementInfo;
class BattleUnit;
class EdgeAnime;
class GameScene;
class GameSprite;
class PlayerUnit;
class UserUnitInfo;
class PlayerParty : public BattleParty {
public:
    virtual void entry(); // 0x28
    virtual void updateChild(); // 0x30
    virtual void touchPlayer(BattleUnit*, int); // 0x38
    virtual void touchMonster(BattleUnit*); // 0x40
    virtual bool isMyTurn(); // 0x48
    virtual bool isPlayer(); // 0x50
    virtual void initBattle(); // 0x60
    virtual void exitBattle(); // 0x70
    virtual void* getMyUnitList(); // 0x78
    virtual void* getOtherUnitList(); // 0x80
    virtual bool isReady(); // 0x88
    virtual void sparkLog(); // 0x90
    virtual void damageLog(); // 0x98
    virtual bool isEscape(); // 0xa0
    virtual void initTurnChild(); // 0xf8
    virtual void exitTurnChild(); // 0x100
    virtual BattleUnit* getTarget(BattleUnit*); // 0x108
    virtual bool getReserveStatusDispFlg() const; // 0x110
    virtual void setReserveStatusDispFlg(bool); // 0x118
    virtual bool getLeaderSkillChangeFlg() const; // 0x120
    virtual void setLeaderSkillChangeFlg(bool); // 0x128
    PlayerParty();
    ~PlayerParty();
    void entryWithNpcID(std::string);
    void entryArena();
    PlayerUnit* getBattleUnitWithUserUnitID(std::string);
    void entryTrial();
    void entryTrial(int);
    void entryNewTrial();
    void entryEp3Trial();
    void entryRaid();
    void entryGuildRaid();
    void entryFroGate();
    void entryFGPlus();
    void entryCampaign();
    void entryCampaign(int);
    void entrySandbag();
    void entryMulti();
    void preliminaryEntryMulti(std::string);
    bool entryUnitChange(GameScene*, UserUnitInfo*, int, bool);
    void entryColosseumPlayer(int);
    void entryColosseumPlayerMy(int);
    void entryColosseumEnemyLater();
    void entryChange();
    void updateRaidBuff();
    PlayerUnit* getPlayerUnit(int);
    void sortBattleUnit();
    BattleUnit* getBattlPlayer(int);
    PlayerUnit* getPlayerSubUnit(int);
    void lockOff();
    void setLockMarkVisible(bool);
    void lockOn(BattleUnit*);
    bool checkRaidPartyDamage();
    void setRaidPartyDamage(bool);
    void setRaidBossRecover();
    void useRaidItem();
    bool checkGuildRaidPartyDamage();
    bool isTouchFlg();
    void multiTouchPlayer(BattleUnit*, int);
    void touchPlayerAnime(BattleUnit*);
    void changeNextTarget();
    void* getGuestBattlePlayer(std::string);
    bool isMultiMyTurn();
    BattleUnit* getHpDispEnemyUnit();
    bool setSharingBoss();
    void setGuildRaidPartyDamage(bool);
    void updateGuildPusherData();
    bool isTargetChange();
    void updateUnitFrame();
    void updateSubUnitFrame();
    void updateItemFrame();
    void incBattleCrystal(int);
    int getBattleCrystal();
    void exitMission();
    void* getReinforcementUnit();
    void setLockTarget(BattleUnit*);
    BattleUnit* getLockTarget();
    void* getLockMark();
    void setLockMark(GameSprite*);
    void continueRevive();
    void revive();
    void setTouchNaviVisible(bool);
    void setSubUnitTouchNaviVisible(bool);
    void touchNaviGuestOFf();
    ReinforcementInfo* getReinforcementInfo();
    SummonerReinforcementInfo* getSummonerReinforcementInfo();
    void setFocusTarget(BattleUnit*);
    BattleUnit* getFocusTarget();
    void* getReserveBattleUnitWithUserUnitID(std::string);
    BattleUnit* getBattleFriendUnit();
    void setEscapeFlg(bool);
    void setEscapeExecFlg(bool);
    bool isEscapeExec();
    bool isOverDriveReady();
    bool multiIsOverDriveReady(std::string);
    int getBadStateCount();
    void* getNewTrialUnitList();
    void* getNewTrialReserveList();
    bool isReserve(PlayerUnit*);
    bool isReserveStatusDisp();
    void activateDbbAnimation();
    void deactivateDbbAnimationStart();
    void deactivateDbbAnimationFinish();
    bool isDbbAnimationEnd();
    bool isDbbSequenceComplete();
    void chargingDbbActivation(BattleUnit*);
    void selectDbbUnit(BattleUnit*);
    void clearSelectDbbUnit();
    void* getSelectedDbbUnit();
    std::string getActivatedDbbId();
    void setActivatedDbbId(std::string);
    // members
    cocos2d::CCMutableDictionary<std::string, PlayerUnit*>* m_158;
    BattleUnit* m_160;
    BattleUnit* m_168;
    BattleUnit* m_170;
    SafeInt m_178;
    char _p184[0x4];
    GameSprite* m_188;
    ReinforcementInfo* m_190;
    SummonerReinforcementInfo* m_198;
    char _p1a0[0x8];
    BattleUnit* m_1a8;
    SafeInt m_1b0;
    bool m_1bc;
    bool m_1bd;
    bool m_1be;
    char _p1bf[0x1];
    int m_1c0;
    int m_1c4;
    int m_1c8;
    char _p1cc[0x1];
    bool m_1cd;
    bool m_1ce;
    char _p1cf[0x1];
    BattleUnit* m_1d0;
    EdgeAnime* m_1d8;
    EdgeAnime* m_1e0;
    std::string m_1e8;
    bool m_200;
};
