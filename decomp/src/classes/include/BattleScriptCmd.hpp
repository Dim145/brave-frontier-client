#pragma once
// BattleScriptCmd: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameScene;
class BattleScript;
class BattleUnit;
class GameSprite;
class BattleScriptCmd : public cocos2d::CCObject {
public:
    BattleScriptCmd(BattleScript*);
    ~BattleScriptCmd();
    void init();
    std::string getCmdParam(int);
    void fadeIn(GameSprite*);
    void process();
    void fadeOut(GameSprite*);
    bool cmdBgMoveChange();
    bool cmdPlayerChange();
    int getCmdID();
    void setCmdID(int);
    void setCmdParams(std::string);
    void setDisabled();
    bool isEnabled();
    void iconUpData(BattleUnit*);
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    std::string m_20;
    bool m_38;
    bool m_39;
    char _p3a[0x2];
    int m_3c;
    int m_40;
    char _p44[0x4];
    GameSprite* m_48;
    GameScene* m_50;
    BattleScript* m_58;
    cocos2d::CCMutableArray<cocos2d::CCObject*>* m_60;
    int m_68;
    float m_6c;
    float m_70;
};
