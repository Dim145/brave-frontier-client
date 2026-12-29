#pragma once
// GuildUserPartyDeckInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <PartyDeckInfoBase.hpp>
class GuildUserPartyDeckInfo : public PartyDeckInfoBase {
public:
    GuildUserPartyDeckInfo();
    ~GuildUserPartyDeckInfo();
    int getPartyDeckInfoID();
    void setPartyDeckInfoID(int);
    std::string getUserID();
    void setUserID(std::string);
    int getMemberType();
    void setMemberType(int);
    int getUnitImgType();
    void setUnitImgType(int);
    void* getMaxHp();
    void setMaxHp(long long);
    void* getNowHp();
    void setNowHp(long long);
    int getBbGauge();
    void setBbGauge(int);
    int getSbGauge();
    void setSbGauge(int);
    int getHel();
    void setHel(int);
    void setFriendID(std::string);
    std::string getFriendID();
    std::string getUnitTypeID();
    void setUnitTypeID(std::string);
    int getDisporder();
    void setDisporder(int);
    int getSendDisporder();
    void setSendDisporder(int);
    bool isFriend();
    int isMyUnit();
    bool isLeader();
    int getDeckNum();
    void setDeckNum(int);
    // members
    int m_c0;
    char _pc4[0x4];
    std::string m_c8;
    int m_e0;
    int m_e4;
    void* m_e8;
    void* m_f0;
    int m_f8;
    int m_fc;
    int m_100;
    char _p104[0x4];
    std::string m_108;
    std::string m_120;
    int m_138;
    int m_13c;
    int m_140;
};
