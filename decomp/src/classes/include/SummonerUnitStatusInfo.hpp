#pragma once
// SummonerUnitStatusInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerFriendInfo;
class SummonerReinforcementInfo;
class UserSummonerArmsInfo;
class UserSummonerInfo;
class SummonerUnitStatusInfo : public cocos2d::CCObject {
public:
    SummonerUnitStatusInfo(UserSummonerInfo*);
    void initParam(SummonerReinforcementInfo*, bool);
    SummonerUnitStatusInfo(UserSummonerArmsInfo*);
    SummonerUnitStatusInfo(SummonerReinforcementInfo*, bool);
    SummonerUnitStatusInfo(SummonerFriendInfo*);
    ~SummonerUnitStatusInfo();
    void setUserHandleName(std::string);
    std::string getUserHandleName();
    void setUserUnitID(std::string);
    std::string getUserUnitID();
    void setLv(int);
    int getLv();
    void setExp(int);
    int getExp();
    void setSex(int);
    int getSex();
    void setHairID(std::string);
    std::string getHairID();
    void setElement(int);
    int getElement();
    void setArmInfo(UserSummonerArmsInfo*);
    UserSummonerArmsInfo* getArmInfo();
    void setSp(int);
    int getSp();
    void setHp(long long);
    long long getHp();
    void setAtk(long long);
    long long getAtk();
    void setDef(long long);
    long long getDef();
    void setHeal(long long);
    long long getHeal();
    void setBbSkillID(std::string);
    std::string getBbSkillID();
    void setBbSkillLv(int);
    int getBbSkillLv();
    void setSbbSkillID(std::string);
    std::string getSbbSkillID();
    void setSbbSkillLv(int);
    int getSbbSkillLv();
    void setUbbSkillID(std::string);
    std::string getUbbSkillID();
    void setExtraPassiveID(std::string);
    std::string getExtraPassivID();
    void setExtraPassiveID2(std::string);
    std::string getExtraPassiveID2();
    void setEquipItemFrameID(std::string);
    std::string getEquipItemFrameID();
    void setEquipItemID(std::string);
    std::string getEquipItemID();
    void setAbilityInfo(std::string);
    std::string getAbilityInfo();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
    int m_4c;
    int m_50;
    char _p54[0x4];
    std::string m_58;
    int m_70;
    char _p74[0x4];
    void* m_78;
    int m_80;
    char _p84[0x4];
    void* m_88;
    void* m_90;
    void* m_98;
    void* m_a0;
    std::string m_a8;
    int m_c0;
    char _pc4[0x4];
    std::string m_c8;
    int m_e0;
    char _pe4[0x4];
    std::string m_e8;
    std::string m_100;
    std::string m_118;
    std::string m_130;
    std::string m_148;
    std::string m_160;
};
