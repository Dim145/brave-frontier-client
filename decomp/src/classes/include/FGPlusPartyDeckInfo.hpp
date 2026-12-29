#pragma once
// FGPlusPartyDeckInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitInfo;
class FGPlusPartyDeckInfo : public PartyDeckInfoBase {
public:
    virtual int getDeckNum() const; // 0xb8
    virtual void setDeckNum(int); // 0xc0
    virtual std::string getFriendID() const; // 0xc8
    virtual void setFriendID(std::string); // 0xd0
    virtual int getMemberType() const; // 0xd8
    virtual void setMemberType(int); // 0xe0
    virtual int getDisplayOrder() const; // 0xe8
    virtual void setDisplayOrder(int); // 0xf0
    virtual void* getNowHP() const; // 0xf8
    virtual void setNowHP(long long); // 0x100
    virtual void* getMaxHP() const; // 0x108
    virtual void setMaxHP(long long); // 0x110
    virtual int getBBGauge() const; // 0x118
    virtual void setBBGauge(int); // 0x120
    virtual int getSBGauge() const; // 0x128
    virtual void setSBGauge(int); // 0x130
    virtual float getPercentHP() const; // 0x138
    virtual void setPercentHP(float); // 0x140
    virtual bool getIsActiveFriend() const; // 0x148
    virtual void setIsActiveFriend(bool); // 0x150
    virtual bool getisNewAddFriend() const; // 0x158
    virtual void setisNewAddFriend(bool); // 0x160
    FGPlusPartyDeckInfo();
    ~FGPlusPartyDeckInfo();
    bool isFriend();
    bool isMyFriend();
    bool isLeader();
    void* clone();
    void updateInfo(UserUnitInfo*, bool);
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
    float m_100;
    bool m_104;
    bool m_105;
};
