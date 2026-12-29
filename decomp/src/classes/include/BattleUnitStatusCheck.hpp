#pragma once
// BattleUnitStatusCheck: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleUnit;
class BattleUnitStatusCheck : public cocos2d::CCObject {
public:
    BattleUnitStatusCheck();
    ~BattleUnitStatusCheck();
    void reset(BattleUnit*);
    void copy(BattleUnit*);
    void setBaseHp(long long);
    void setAddHp(long long);
    void setExtHp(long long);
    void setBaseAtk(long long);
    void setAddAtk(long long);
    void setExtAtk(long long);
    void setBaseDef(long long);
    void setAddDef(long long);
    void setExtDef(long long);
    void setBaseHeal(long long);
    void setAddHeal(long long);
    void setExtHeal(long long);
    long long getBaseHp();
    long long getAddHp();
    long long getExtHp();
    long long getBaseAtk();
    long long getAddAtk();
    long long getExtAtk();
    long long getBaseDef();
    long long getAddDef();
    long long getExtDef();
    long long getBaseHeal();
    long long getAddHeal();
    long long getExtHeal();
    void check(BattleUnit*);
    void* decode(long long);
    void* encode(long long);
    bool isCheat();
    std::string getCheatLog();
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    std::string m_20;
    std::string m_38;
    long long m_50;
    long long m_58;
    long long m_60;
    long long m_68;
    long long m_70;
    long long m_78;
    long long m_80;
    long long m_88;
    long long m_90;
    long long m_98;
    long long m_a0;
    long long m_a8;
    long long m_b0;
    long long m_b8;
    long long m_c0;
    long long m_c8;
    long long m_d0;
    long long m_d8;
    long long m_e0;
    long long m_e8;
    long long m_f0;
    long long m_f8;
    long long m_100;
    long long m_108;
    long long m_110;
    long long m_118;
    long long m_120;
    long long m_128;
    long long m_130;
    long long m_138;
    long long m_140;
    long long m_148;
    long long m_150;
    long long m_158;
    long long m_160;
    long long m_168;
    bool m_170;
    bool m_171;
};
