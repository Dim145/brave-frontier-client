#pragma once
// EnemyParty: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleUnit;
class EnemyParty : public BattleParty {
public:
    virtual void updateChild(); // 0x30
    virtual void touchPlayer(BattleUnit*, int); // 0x38
    virtual void touchMonster(BattleUnit*); // 0x40
    virtual bool isMyTurn(); // 0x48
    virtual bool isPlayer(); // 0x50
    virtual void* getMyUnitList(); // 0x78
    virtual void* getOtherUnitList(); // 0x80
    virtual void initTurnChild(); // 0xf8
    virtual void exitTurnChild(); // 0x100
    virtual void initialize(); // 0x108
    EnemyParty();
    ~EnemyParty();
    BattleUnit* getEnemyUnit(int);
    bool isMultiMyTurn();
    void escape();
    bool isFirstAttack();
    bool isFirstAttackMsg();
    // members
    float m_158;
    bool m_15c;
    bool m_15d;
};
