#pragma once
// GuildMemberInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildMemberInfo : public UserUnitInfoBase {
public:
    GuildMemberInfo();
    ~GuildMemberInfo();
    void setGuildId(int);
    int getGuildId();
    void setUserID(std::string);
    std::string getUserID();
    void setHandleName(std::string);
    std::string getHandleName();
    void setTeamLv(int);
    int getTeamLv();
    void setFriendID(std::string);
    std::string getFriendID();
    void setFriendMessage(std::string);
    std::string getFriendMessage();
    void setUnitImgType(int);
    int getUnitImgType();
    void setMemberType(int);
    int getMemberType();
    void setCpPoints(int);
    int getCpPoints();
    void setLastOnline(long);
    void* getLastOnline();
    std::string getArenaRankID();
    void setArenaRankID(std::string);
    void setAddExtraPassiveSkillID(std::string);
    std::string getAddExtraPassiveSkillID();
    void setTokens(int);
    int getTokens();
    void setActiveGuildDeck(int);
    int getActiveGuildDeck();
    // members
    int m_250;
    char _p254[0x4];
    std::string m_258;
    std::string m_270;
    int m_288;
    char _p28c[0x4];
    std::string m_290;
    std::string m_2a8;
    int m_2c0;
    int m_2c4;
    int m_2c8;
    char _p2cc[0x4];
    void* m_2d0;
    std::string m_2d8;
    std::string m_2f0;
    int m_308;
    int m_30c;
};
