#include <string>
#include <vector>

#include "cocos2d.h"

using namespace cocos2d;

class CommonUtils
{
public:
    static std::vector<std::string> parseList(const std::string &str, const std::string &delim);
    static int StrToInt(const std::string &str);
};

// Just the members that load() fills directly (protected fields of the base).
class UserUnitInfoBase : public CCObject
{
protected:
    char m_pad18[0x5c - 0x18];
    int m_unitLv;              // 0x5c
    char m_pad60[0xd8 - 0x60];
    long long m_baseHp;        // 0xd8
    long long m_baseAtk;       // 0xe0
    long long m_baseDef;       // 0xe8
    long long m_baseHeal;      // 0xf0
    char m_padf8[0x130 - 0xf8];
    std::string m_equipItemID; // 0x130
};

class SummonerReinforcementInfo : public UserUnitInfoBase
{
public:
    void load(std::string csv);

private:
    char m_pad148[0x250 - 0x148];
    std::string m_userID;        // 0x250
    std::string m_handleName;    // 0x268
    int m_friendType;            // 0x280
    int m_lastLoginDate;         // 0x284
    int m_sex;                   // 0x288
    int m_element;               // 0x28c
    std::string m_armID;         // 0x290
    std::string m_hairID;        // 0x2a8
    std::string m_abilityInfo;   // 0x2c0
    int m_armLevel;              // 0x2d8
    int m_armExp;                // 0x2dc
    std::string m_eqpExSkillID1; // 0x2e0
    std::string m_eqpExSkillID2; // 0x2f8
    int m_friendPoint;           // 0x310
    int m_normalFriendPoint;     // 0x314
    int m_teamLevel;             // 0x318
    std::string m_friendMessage; // 0x320
    std::string m_arenaRankID;   // 0x338
};

void SummonerReinforcementInfo::load(std::string csv)
{
    std::string delim = ",";
    std::vector<std::string> list = CommonUtils::parseList(csv, delim);
    unsigned int i = 0;
    if (i < list.size())
        m_userID = list[i++];
    if (i < list.size())
        m_handleName = list[i++];
    if (i < list.size())
        m_friendType = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_lastLoginDate = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_sex = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_element = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_armID = list[i++];
    if (i < list.size())
        m_hairID = list[i++];
    if (i < list.size())
        m_unitLv = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_baseHp = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_baseAtk = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_baseDef = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_baseHeal = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_abilityInfo = list[i++];
    if (i < list.size())
        m_armLevel = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_equipItemID = list[i++];
    if (i < list.size())
        m_eqpExSkillID1 = list[i++];
    if (i < list.size())
        m_eqpExSkillID2 = list[i++];
    if (i < list.size())
        m_friendPoint = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_normalFriendPoint = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_teamLevel = CommonUtils::StrToInt(list[i++]);
    if (i < list.size())
        m_friendMessage = list[i++];
    if (i < list.size())
        m_arenaRankID = list[i++];
    if (i < list.size())
        m_armExp = CommonUtils::StrToInt(list[i++]);
}
