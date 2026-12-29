#pragma once
// BattleScript: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MonsterUnit;
class BattleScript : public cocos2d::CCObject {
public:
    BattleScript();
    ~BattleScript();
    int getScriptID();
    void setScriptID(int);
    int getBattleOrder();
    void setBattleOrder(int);
    int getTermID();
    void setTermID(int);
    std::string getTermParam(int);
    void setTermParam(std::string);
    void addCmd(int, std::string);
    void* getCmdList();
    void* getActiveCmdList();
    bool isEnabled();
    void setEnabled(bool);
    bool isTouch();
    void setTouchFlg(bool);
    void setTargetUnit(MonsterUnit*);
    void* getTargetUnit();
    void touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*);
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    char _p24[0x4];
    void* m_28;
    char _p30[0x8];
    void* m_38;
    char _p40[0x8];
    void* m_48;
    char _p50[0x8];
    void* m_58;
    void* m_60;
    bool m_68;
    char _p69[0x7];
    void* m_70;
    bool m_78;
};
