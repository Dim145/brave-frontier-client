#pragma once
// BattleDropUnit: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleDropUnit : public cocos2d::CCObject {
public:
    BattleDropUnit();
    ~BattleDropUnit();
    std::string getUnitID();
    void setUnitID(std::string);
    void getPer();
    void setPer(float);
    void setLevel(int);
    int getLevel();
    void setUnitType(int);
    int getUnitType();
    std::string getExtraSkill();
    void setExtraSkill(std::string);
    std::string getBonusUnitID();
    void setBonusUnitID(std::string);
    float getBonusPer();
    void setBonusPer(float);
    void setBonusLevel(int);
    int getBonusLevel();
    void setBattleUnit(BattleUnit*);
    void* getBattleUnit();
    void setBonusFlg(bool);
    bool isBonus();
    void setBonusUnitType(int);
    int getBonusUnitType();
    // members
    char _p15[0x3];
    std::string m_18;
    float m_30;
    bool m_34;
    char _p35[0x2];
    bool m_37;
    void* m_38;
    int m_40;
    char _p44[0x4];
    std::string m_48;
    float m_60;
    bool m_64;
    char _p65[0x2];
    bool m_67;
    int m_68;
    SafeInt m_6c;
    std::string m_78;
    int m_90;
    char _p94[0x4];
    void* m_98;
    bool m_a0;
};
