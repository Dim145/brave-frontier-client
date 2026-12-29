#pragma once
// MixResultStatus: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MixResultStatus : public cocos2d::CCObject {
public:
    MixResultStatus();
    ~MixResultStatus();
    int getLv();
    void setLv(int);
    int getHp();
    void setHp(int);
    int getExtHp();
    void setExtHp(int);
    int getAtk();
    void setAtk(int);
    int getExtAtk();
    void setExtAtk(int);
    int getDef();
    void setDef(int);
    int getExtDef();
    void setExtDef(int);
    int getHeal();
    void setHeal(int);
    int getExtHeal();
    void setExtHeal(int);
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
};
