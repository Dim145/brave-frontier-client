#pragma once
// EnemyUnit: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class EnemyUnit : public BattleUnit {
public:
    virtual void exitAction(); // 0x2a0
    virtual BattleParty* getMyParty(); // 0x2c0
    virtual BattleParty* getOtherParty(); // 0x2c8
    virtual cocos2d::CCPoint getTargetedMovePosition(); // 0x2d0
    virtual int getType(); // 0x2e0
    virtual void updateSkillGage(); // 0x2f8
    virtual void decSkillGageEffect(); // 0x300
    virtual std::string getSkillCutinImgPos(); // 0x320
    virtual bool isMyTurn(); // 0x358
    virtual void updateHpSubUnit(); // 0x388
    virtual void updateChild(); // 0x4b0
    virtual void checkCmdInput(); // 0x4b8
    virtual void initTurnChild(); // 0x4c0
    virtual void exitTurnChild(); // 0x4c8
    virtual bool isMoveBattlePosition(); // 0x600
    virtual int getEnemyType() = 0; // 0x608
    virtual void addCgs(int, int); // 0x610
    EnemyUnit();
    ~EnemyUnit();
    // members
    int m_bc0;
    int m_bc4;
};
