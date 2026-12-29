#pragma once
// CommonCacheUnit: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <SummonerUnit.hpp>
class FriendInfo;
class GuestUnitMst;
class ReinforcementInfo;
class SummonerReinforcementInfo;
class UserPartyInfo;
class UserUnitInfo;
class CommonCacheUnit : public SummonerUnit {
public:
    virtual void initBattle(); // 0x258
    virtual void exitBattle(); // 0x268
    virtual void decHp(int, long long); // 0x270
    virtual void restartMission(); // 0x278
    virtual void initParam(); // 0x288
    virtual void exitAction(); // 0x2a0
    virtual void revive(); // 0x2b8
    virtual cocos2d::CCPoint getTargetedMovePosition(); // 0x2d0
    virtual std::string getUnitName(); // 0x2d8
    virtual int getType(); // 0x2e0
    virtual int getElement(); // 0x2e8
    virtual int getDropCheckCnt(); // 0x2f0
    virtual void updateSkillGage(); // 0x2f8
    virtual void decSkillGageEffect(); // 0x300
    virtual std::string getMstID(); // 0x308
    virtual std::string getUnitID(); // 0x318
    virtual std::string getSkillCutinImgPos(); // 0x320
    virtual long long getMaxHp(); // 0x328
    virtual long long getAtk(); // 0x330
    virtual long long getDef(); // 0x338
    virtual long long getHeal(); // 0x340
    virtual bool isSkillCutin(); // 0x350
    virtual bool isMyTurn(); // 0x358
    virtual bool isDropHeartCrystal(); // 0x360
    virtual bool isDropBattleCrystal(); // 0x368
    virtual std::string getAiId(); // 0x370
    virtual bool isSkillFree(); // 0x378
    virtual void updateHp(); // 0x380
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
    virtual void updateUnitStatus(); // 0x3f8
    virtual void readySkill(); // 0x470
    virtual int getOverDriveUpAtk(); // 0x478
    virtual int getOverDriveUpDef(); // 0x480
    virtual int getOverDriveUpHeal(); // 0x488
    virtual int getOverDriveIncCost(); // 0x490
    virtual int getActionMoveType(); // 0x498
    virtual int getBackMoveType(); // 0x4a0
    virtual int getMoveSpeed(); // 0x4a8
    virtual std::string getDamageFrame(); // 0x4d0
    virtual std::string getEffectFrame(); // 0x4d8
    virtual void initializeSummonerReinforcement(SummonerReinforcementInfo*); // 0x600
    virtual std::string getUnitBattleThumName(); // 0x610
    virtual std::string getUnitThumName(); // 0x618
    virtual void initAnime(); // 0x638
    CommonCacheUnit();
    ~CommonCacheUnit();
    void summonerCheckSet(UserPartyInfo*);
    void setSummonerUnit(bool);
    void summonerCheckSet(ReinforcementInfo*);
    void summonerCheckSet(UserUnitInfo*);
    void summonerCheckSet(FriendInfo*);
    void summonerCheckSet(GuestUnitMst*);
    bool isSummonerUnit();
    void initialize(UserPartyInfo*, bool);
    void initialize(UserUnitInfo*);
    void initializeMyUnitFriend(UserUnitInfo*);
    void initializeReinforcement(ReinforcementInfo*);
    void initialize(FriendInfo*);
    void initialize(GuestUnitMst*);
    void initializeStatusSummoner(SummonerReinforcementInfo*);
    void clearSkill();
    void setSkillReserveEffect();
    void continueRevive();
    void revive(int);
    void setElemMatchIcon(int);
    void offElemMatchIcon();
    void changePosition(float, float);
    // members
    bool m_e78;
    char _pe79[0x7];
    std::string m_e80;
};
