#include <string>

#include "cocos2d.h"

class CommonUtils
{
public:
    static std::string IntToString(int conv);
    static std::string LongLongToString(long long conv);
};

// Common base of the units (fields read by getCsv; provisional names after their offset).
class UserUnitInfoBase : public cocos2d::CCObject
{
public:
    UserUnitInfoBase();
    virtual ~UserUnitInfoBase();

protected:
    char m_pad18[0x30 - 0x18];
    int m_unitID;              // 0x30
    int m_lv;                  // 0x34
    char m_pad38[0x40 - 0x38];
    std::string m_userUnitID;  // 0x40
    int m_unitTypeID;          // 0x58
    int m_userID;              // 0x5c
    std::string m_str60;       // 0x60
    std::string m_str78;       // 0x78
    char m_pad90[0xd8 - 0x90];
    long long m_exp;           // 0xd8
    long long m_totalExp;      // 0xe0
    long long m_nextExp;       // 0xe8
    long long m_ll0f0;         // 0xf0
    int m_hp;                  // 0xf8
    int m_atk;                 // 0xfc
    int m_def;                 // 0x100
    int m_heal;                // 0x104
    int m_addHp;               // 0x108
    int m_addAtk;              // 0x10c
    int m_addDef;              // 0x110
    int m_addHeal;             // 0x114
    char m_pad118[0x130 - 0x118];
    std::string m_str130;      // 0x130
    char m_pad148[0x250 - 0x148];
};

class FixedReinforcementInfo : public UserUnitInfoBase
{
public:
    FixedReinforcementInfo();
    virtual ~FixedReinforcementInfo();

    std::string getCsv();

private:
    std::string m_handleName;  // 0x250
    std::string m_missionID;   // 0x268
    int m_unitImgType;         // 0x280
};

std::string FixedReinforcementInfo::getCsv()
{
    std::string sep = ",";
    std::string csv = "";
    csv += m_handleName + sep;
    csv += CommonUtils::IntToString(m_userID) + sep;
    csv += m_userUnitID + sep;
    csv += m_str60 + sep;
    csv += CommonUtils::IntToString(m_unitID) + sep;
    csv += CommonUtils::IntToString(m_unitTypeID) + sep;
    csv += CommonUtils::LongLongToString(m_exp) + sep;
    csv += CommonUtils::LongLongToString(m_totalExp) + sep;
    csv += CommonUtils::LongLongToString(m_nextExp) + sep;
    csv += CommonUtils::LongLongToString(m_ll0f0) + sep;
    csv += CommonUtils::IntToString(m_hp) + sep;
    csv += CommonUtils::IntToString(m_atk) + sep;
    csv += CommonUtils::IntToString(m_def) + sep;
    csv += CommonUtils::IntToString(m_heal) + sep;
    csv += CommonUtils::IntToString(m_addHp) + sep;
    csv += CommonUtils::IntToString(m_addAtk) + sep;
    csv += CommonUtils::IntToString(m_addDef) + sep;
    csv += CommonUtils::IntToString(m_addHeal) + sep;
    csv += m_str130 + sep;
    csv += m_str78 + sep;
    csv += CommonUtils::IntToString(m_lv) + sep;
    csv += m_missionID + sep;
    return csv;
}
