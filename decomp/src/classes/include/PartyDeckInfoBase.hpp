#pragma once
// PartyDeckInfoBase: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class PartyDeckInfoBase : public cocos2d::CCObject {
public:
    virtual std::string getUnitID() const; // 0x28
    virtual void setUnitID(std::string); // 0x30
    virtual std::string getUserUnitID() const; // 0x38
    virtual void setUserUnitID(std::string); // 0x40
    virtual int getUnitLv() const; // 0x48
    virtual void setUnitLv(int); // 0x50
    virtual std::string getSkillID() const; // 0x58
    virtual void setSkillID(std::string); // 0x60
    virtual int getSkillLv() const; // 0x68
    virtual void setSkillLv(int); // 0x70
    virtual std::string getExtraSkillID() const; // 0x78
    virtual void setExtraSkillID(std::string); // 0x80
    virtual int getExtraSkillLv() const; // 0x88
    virtual void setExtraSkillLv(int); // 0x90
    virtual std::string getExtraPassiveSkillID() const; // 0x98
    virtual void setExtraPassiveSkillID(std::string); // 0xa0
    virtual std::string getExtraPassiveSkillID2() const; // 0xa8
    virtual void setExtraPassiveSkillID2(std::string); // 0xb0
    PartyDeckInfoBase();
    ~PartyDeckInfoBase();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
    char _p4c[0x4];
    std::string m_50;
    int m_68;
    char _p6c[0x4];
    std::string m_70;
    int m_88;
    char _p8c[0x4];
    std::string m_90;
    std::string m_a8;
};
