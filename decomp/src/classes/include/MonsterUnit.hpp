#pragma once
// MonsterUnit: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <EnemyUnit.hpp>
class MonsterMst;
class MonsterUnit : public EnemyUnit {
public:
    virtual float getSortY(); // 0x238
    virtual void restartMission(); // 0x278
    virtual void setPassiveList(); // 0x290
    virtual std::string getUnitName(); // 0x2d8
    virtual int getElement(); // 0x2e8
    virtual int getDropCheckCnt(); // 0x2f0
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
    virtual bool isDropHeartCrystal(); // 0x360
    virtual bool isDropBattleCrystal(); // 0x368
    virtual std::string getAiId(); // 0x370
    virtual bool isSkillFree(); // 0x378
    virtual void updateHp(); // 0x380
    virtual void updateHpSubUnit(); // 0x388
    virtual cocos2d::CCPoint getMoveOffset(); // 0x390
    virtual int getSex(); // 0x398
    virtual cocos2d::CCRect getEffectDispRect(); // 0x3e0
    virtual cocos2d::CCPoint getTargetCursorDispOffset(); // 0x3e8
    virtual void onDead(); // 0x468
    virtual int getActionMoveType(); // 0x498
    virtual int getBackMoveType(); // 0x4a0
    virtual int getMoveSpeed(); // 0x4a8
    virtual void initTurnChild(); // 0x4c0
    virtual std::string getDamageFrame(); // 0x4d0
    virtual std::string getEffectFrame(); // 0x4d8
    virtual bool isMoveBattlePosition(); // 0x600
    virtual int getEnemyType(); // 0x608
    virtual void addCgs(int, int); // 0x610
    MonsterUnit();
    ~MonsterUnit();
    std::string getMonsterID();
    void setMonsterID(std::string);
    void initialize();
    void initialize(bool);
    void initialize(bool, std::string);
    void setPartsEnemy();
    void endMoveBattlePosition();
    void moveBattlePosition();
    void addBreakCgs();
    cocos2d::CCPoint getHpBarOffset();
    void setPassiveList(std::string, std::string);
    void setMonsterName(std::string);
    std::string getMonsterName();
    MonsterMst* getMonsterMst();
    void setGroupOrder(int);
    int getGroupOrder();
    void setNameFlg(bool);
    bool getNameFlg();
    void setElement(int);
    int getMonsterIndex();
    void setMonsterIndex(int);
    bool getReinforcementFlg();
    void setReinforcementFlg(bool);
    void multiBreakInitialize(std::string);
    void setBreakCgsAnim(bool);
    void monsterBreakVibeEffect(bool, float, float, int);
    void setBreakEndAnim();
    bool isBreakDrawSetFlg();
    void setBreakDrawSetFlg(bool);
    void multiBreakGageSet();
    void multiBreakGageVisible();
    void multiBreakGageUpdate();
    // members
    std::string m_bc8;
    MonsterMst* m_be0;
    bool m_be8;
    char _pbe9[0x7];
    std::string m_bf0;
    int m_c08;
    bool m_c0c;
    char _pc0d[0x3];
    int m_c10;
    bool m_c14;
};
