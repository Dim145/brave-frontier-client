#pragma once
// BattleUnitBadState: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BattleUnitState.hpp>
#include "GameSprite.hpp"
class GameSprite;
class BattleUnit;
class BattleUnitBadState : public BattleUnitState {
public:
    virtual GameSprite* getIcon(); // 0x28
    virtual int getIconIndex(); // 0x30
    virtual int getIconType(); // 0x38
    virtual std::string getDesc(); // 0x40
    virtual std::string getShortDesc(); // 0x48
    virtual cocos2d::CCNode* createIcon(); // 0x50
    virtual bool isDispIcon(); // 0x58
    virtual void update(); // 0x60
    virtual void clearIcon(); // 0x68
    BattleUnitBadState(BattleUnit*);
    ~BattleUnitBadState();
    int getBadStateID();
    void setBadStateID(int);
    int getRestTurn();
    void setRestTurn(int);
    void decRestTurn(int);
    void upDateMultiEnemyTime(double);
    void setMultiEnemyTime(int);
    int getMultiEnemyLastTime();
    // members
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    char _p44[0x4];
    void* m_48;
    double m_50;
};
