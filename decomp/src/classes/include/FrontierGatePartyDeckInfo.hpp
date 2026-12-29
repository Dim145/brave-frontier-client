#pragma once
// FrontierGatePartyDeckInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FrontierGatePartyDeckInfo : public PartyDeckInfoBase {
public:
    FrontierGatePartyDeckInfo();
    ~FrontierGatePartyDeckInfo();
    int getDeckNum();
    void setDeckNum(int);
    void setFriendID(std::string);
    std::string getFriendID();
    int getMemberType();
    void setMemberType(int);
    void* getNowHp();
    void setNowHp(long long);
    void* getMaxHp();
    void setMaxHp(long long);
    int getDisporder();
    void setDisporder(int);
    int getBbGauge();
    void setBbGauge(int);
    int getSbGauge();
    void setSbGauge(int);
    bool isFriend();
    bool isMyFriend();
    bool isLeader();
    float getPercentHp();
    void setPercentHp(float);
    void* clone();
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
};
