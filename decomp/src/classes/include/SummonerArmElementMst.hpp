#pragma once
// SummonerArmElementMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerArmElementMst : public cocos2d::CCObject {
public:
    virtual int getOverDriveUpAtk() const; // 0x28
    virtual void setOverDriveUpAtk(int); // 0x30
    virtual int getOverDriveUpDef() const; // 0x38
    virtual void setOverDriveUpDef(int); // 0x40
    virtual int getOverDriveUpHeal() const; // 0x48
    virtual void setOverDriveUpHeal(int); // 0x50
    virtual int getOverDriveIncCost() const; // 0x58
    virtual void setOverDriveIncCost(int); // 0x60
    SummonerArmElementMst();
    ~SummonerArmElementMst();
    void setSummonerArmID(std::string);
    std::string getSummonerArmID();
    void setElement(int);
    int getElement();
    void setSex(int);
    int getSex();
    void setSkillID(std::string);
    std::string getSkillID();
    void setExtraSkillID(std::string);
    std::string getExtraSkillID();
    void setUltimateSkillID(std::string);
    std::string getUltimateSkillID();
    void setEffectFrame(std::string);
    std::string getEffectFrame();
    void setDamageFrame(std::string);
    std::string getDamageFrame();
    void setDropRepeatCnt(int);
    int getDropRepeatCnt();
    void setMoveSpeed(int);
    int getMoveSpeed();
    void setMoveType1(int);
    int getMoveType1();
    void setMoveType2(int);
    int getMoveType2();
    void setMoveOffset(std::string);
    std::string getMoveOffset();
    void setMoveTypeSkill(int);
    int getMoveTypeSkill();
    void setAfterImage(int);
    int getAfterImage();
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
    std::string m_38;
    std::string m_50;
    std::string m_68;
    std::string m_80;
    std::string m_98;
    int m_b0;
    int m_b4;
    int m_b8;
    int m_bc;
    int m_c0;
    char _pc4[0x4];
    bool m_c8;
    char _pc9[0xf];
    void* m_d8;
    int m_e0;
    int m_e4;
    int m_e8;
    int m_ec;
    int m_f0;
};
