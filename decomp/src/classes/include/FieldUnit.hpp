#pragma once
// FieldUnit: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleParty;
class MonsterMst;
class FieldUnit : public BattleUnit {
public:
    virtual float getSortY(); // 0x238
    virtual void restartMission(); // 0x278
    virtual void setPassiveList(); // 0x290
    virtual void exitAction(); // 0x2a0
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
    virtual cocos2d::CCRect getEffectDispRect(); // 0x3e0
    virtual void onDead(); // 0x468
    virtual int getActionMoveType(); // 0x498
    virtual int getBackMoveType(); // 0x4a0
    virtual int getMoveSpeed(); // 0x4a8
    virtual void updateChild(); // 0x4b0
    virtual void checkCmdInput(); // 0x4b8
    virtual void initTurnChild(); // 0x4c0
    virtual void exitTurnChild(); // 0x4c8
    virtual std::string getDamageFrame(); // 0x4d0
    virtual std::string getEffectFrame(); // 0x4d8
    FieldUnit();
    ~FieldUnit();
    std::string getFieldAI();
    void setFieldAIID(std::string);
    void* getBaseMst();
    void initialize();
    void initialize(bool);
    void setPassiveList(std::string, std::string);
    void setEffective(bool);
    bool isEffective();
    int getEnemyType();
    void addCgs(int, int);
    // members
    std::string m_bc0;
    MonsterMst* m_bd8;
    bool m_be0;
};
