#pragma once
// FriendInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FriendInfo : public UserUnitSummonerInfoBase {
public:
    virtual int getFriendRC() const; // 0x2a0
    virtual void setFriendRC(int); // 0x2a8
    virtual int getFriendHR() const; // 0x2b0
    virtual void setFriendHR(int); // 0x2b8
    FriendInfo();
    ~FriendInfo();
    std::string getCsv();
    void load(std::string);
    std::string getUserID();
    void setUserID(std::string);
    std::string getHandleName();
    void setHandleName(std::string);
    int getTeamLv();
    void setTeamLv(int);
    int getFriendType();
    void setFriendType(int);
    int getLastLoginDate();
    void setLastLoginDate(int);
    int getTodayYale();
    void setTodayYale(int);
    std::string getWantGift();
    void setWantGift(std::string);
    int getFavorite();
    void setFavorite(int);
    std::string getFriendID();
    void setFriendID(std::string);
    std::string getFriendMessage();
    void setFriendMessage(std::string);
    int getFriendMessageChangeTime();
    void setFriendMessageChangeTime(int);
    std::string getArenaRankID();
    void setArenaRankID(std::string);
    void setAddExtraPassiveSkillID(std::string);
    std::string getAddExtraPassiveSkillID();
    std::string getReqTime();
    void setReqTime(std::string);
    void setRankingPoint(int);
    int getRankingPoint();
    int getElapsedAgreeTime();
    void setElapsedAgreeTime(int);
    int getUnitImgType();
    void setUnitImgType(int);
    int getDeckNo();
    void setDeckNo(int);
    int getPriority();
    void setPriority(int);
    bool isHaveUltimateSkillCommon();
    void setGuildID(int);
    int getGuildID();
    void* clone();
    // members
    int m_2c8;
    int m_2cc;
    std::string m_2d0;
    std::string m_2e8;
    int m_300;
    int m_304;
    int m_308;
    int m_30c;
    std::string m_310;
    int m_328;
    char _p32c[0x4];
    std::string m_330;
    std::string m_348;
    std::string m_360;
    int m_378;
    char _p37c[0x4];
    std::string m_380;
    std::string m_398;
    SafeInt m_3b0;
    int m_3bc;
    int m_3c0;
    int m_3c4;
    int m_3c8;
    int m_3cc;
};
