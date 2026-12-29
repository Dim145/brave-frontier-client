#pragma once
// FieldParty: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FieldParty : public BattleParty {
public:
    virtual void entry(); // 0x28
    virtual void updateChild(); // 0x30
    virtual void touchPlayer(BattleUnit*, int); // 0x38
    virtual void touchMonster(BattleUnit*); // 0x40
    virtual bool isMyTurn(); // 0x48
    virtual bool isPlayer(); // 0x50
    virtual void initBattleChild(); // 0x68
    virtual void* getMyUnitList(); // 0x78
    virtual void* getOtherUnitList(); // 0x80
    virtual bool isReady(); // 0x88
    virtual void initTurnChild(); // 0xf8
    virtual void exitTurnChild(); // 0x100
    FieldParty();
    ~FieldParty();
    void initialize();
    bool isFieldAIData();
    void entryField(bool);
    void effectiveFlgSet();
    void precedenceFrameLoop();
    bool isfieldAIEndTurn();
    std::string getMissionBgm();
    void setPrecedenceFrame(int);
    bool isPrecedenceFrame();
    // members
    bool m_158;
    char _p159[0x3];
    int m_15c;
};
