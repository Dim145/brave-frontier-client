#pragma once
// ReinforcementInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <UserUnitSummonerInfoBase.hpp>
class ReinforcementInfo : public UserUnitSummonerInfoBase {
public:
    ReinforcementInfo();
    ~ReinforcementInfo();
    std::string getUserID();
    void setUserID(std::string);
    int getTeamLv();
    int getGuildID();
    void setGuildID(int);
    void setTeamLv(int);
    int getFriendType();
    void setFriendType(int);
    int getLastLoginDate();
    void setLastLoginDate(int);
    std::string getHandleName();
    void setHandleName(std::string);
    int getFriendPoint();
    void setFriendPoint(int);
    void setNormalFriendPoint(int);
    int getNormalFriendPoint();
    std::string getFriendMessage();
    void setFriendMessage(std::string);
    std::string getArenaRankID();
    void setArenaRankID(std::string);
    void setFriendID(std::string);
    std::string getFriendID();
    int getUnitImgType();
    void setUnitImgType(int);
    int getDeckNo();
    void setDeckNo(int);
    int getPriority();
    void setPriority(int);
    std::string getCsv();
    void load(std::string);
    void setQuestRepeatUsed(bool);
    bool getQuestRepeatUsed();
    // members
    std::string m_2c8;
    std::string m_2e0;
    int m_2f8;
    int m_2fc;
    int m_300;
    int m_304;
    SafeInt m_308;
    int m_314;
    std::string m_318;
    std::string m_330;
    std::string m_348;
    int m_360;
    int m_364;
    int m_368;
    bool m_36c;
};
