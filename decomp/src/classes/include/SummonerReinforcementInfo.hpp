#pragma once
// SummonerReinforcementInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <UserUnitInfoBase.hpp>
class ReinforcementInfo;
class SummonerReinforcementInfo : public UserUnitInfoBase {
public:
    SummonerReinforcementInfo();
    SummonerReinforcementInfo(ReinforcementInfo*);
    ~SummonerReinforcementInfo();
    std::string getUserID();
    void setUserID(std::string);
    void setHandleName(std::string);
    std::string getHandleName();
    void setFriendType(int);
    int getFriendType();
    void setLastLoginDate(int);
    int getLastLoginDate();
    void setSex(int);
    int getSex();
    void setElement(int);
    int getElement();
    void setArmID(std::string);
    std::string getArmID();
    void setHairID(std::string);
    std::string getHairID();
    void setAbilityInfo(std::string);
    std::string getAbilityInfo();
    void setArmLevel(int);
    int getArmLevel();
    void setArmExp(int);
    int getArmExp();
    void setEqpExSkillID1(std::string);
    std::string getEqpExSkillID1();
    void setEqpExSkillID2(std::string);
    std::string getEqpExSkillID2();
    void setFriendPoint(int);
    int getFriendPoint();
    void setNormalFriendPoint(int);
    int getNormalFriendPoint();
    void setTeamLevel(int);
    int getTeamLevel();
    void setFriendMessage(std::string);
    std::string getFriendMessage();
    void setArenaRankID(std::string);
    std::string getArenaRankID();
    std::string getCsv();
    void load(std::string);
    // members
    std::string m_250;
    std::string m_268;
    int m_280;
    int m_284;
    int m_288;
    int m_28c;
    std::string m_290;
    std::string m_2a8;
    std::string m_2c0;
    int m_2d8;
    int m_2dc;
    std::string m_2e0;
    std::string m_2f8;
    int m_310;
    int m_314;
    int m_318;
    char _p31c[0x4];
    std::string m_320;
    std::string m_338;
};
