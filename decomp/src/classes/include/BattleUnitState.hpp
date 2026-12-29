#pragma once
// BattleUnitState: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
#include <string>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include "cocos2d.h"
#include "GameSprite.hpp"
#include "CCMutableArray.h"
#include "CCMutableDictionary.h"
#include <SafeInt.hpp>
class GameSprite;
class BattleUnit;
class GameScene;
class BattleUnitState : public cocos2d::CCObject {
public:
    virtual GameSprite* getIcon() = 0; // 0x28
    virtual int getIconIndex() = 0; // 0x30
    virtual int getIconType() = 0; // 0x38
    virtual std::string getDesc() = 0; // 0x40
    virtual std::string getShortDesc() = 0; // 0x48
    virtual cocos2d::CCNode* createIcon() = 0; // 0x50
    virtual bool isDispIcon(); // 0x58
    virtual void update() = 0; // 0x60
    virtual void clearIcon() = 0; // 0x68
    virtual bool isUltimateSkill(); // 0x70
    virtual int isDBBSkill(); // 0x78
    BattleUnitState();
    ~BattleUnitState();
    void setDispIconTimer(int);
    int getDispIconTimer();
    void decDispIconTimer();
    bool isDecTurnEnable();
    void setLayerID(int);
    int getLayerID();
    void exitTurn();
    GameScene* getGameScene();
    void changeLayer(int);
    // members
    char _p15[0x3];
    int m_18;
    bool m_1c;
    char _p1d[0x3];
    BattleUnit* m_20;
    cocos2d::CCNode* m_28;
    int m_30;
};
