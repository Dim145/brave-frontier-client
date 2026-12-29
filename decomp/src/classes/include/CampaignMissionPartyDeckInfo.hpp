#pragma once
// CampaignMissionPartyDeckInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignFieldItemUseScene;
class CampaignMissionPartyDeckInfo : public PartyDeckInfoBase {
public:
    CampaignMissionPartyDeckInfo();
    ~CampaignMissionPartyDeckInfo();
    int getDeckNum();
    void setDeckNum(int);
    void setFriendID(std::string);
    std::string getFriendID();
    void setGuestID(std::string);
    std::string getGuestID();
    int getMemberType();
    void setMemberType(int);
    void* getNowHp();
    void setNowHp(long long);
    void* getMaxHp();
    void setMaxHp(long long);
    int getDisporder();
    void setDisporder(int);
    int getBbGauge();
    CampaignFieldItemUseScene* setBbGauge(int);
    int getSbGauge();
    void setSbGauge(int);
    int getMapDrawFlg();
    void setMapDrawFlg(int);
    void* getAtk();
    void setAtk(long long);
    void* getDef();
    void setDef(long long);
    void* getHeal();
    void setHeal(long long);
    void setGuestFriendFlg(bool);
    int getGuestFriendFlg();
    bool isFriend();
    bool isGuest();
    bool isDummyGuest();
    bool isGuestFriend();
    bool isLeader();
    bool isHaveSkill();
    bool isHaveSuperBraveBurst();
    std::string drawName();
    float getPercentHp();
    void setPercentHp(float);
    void* clone();
    // members
    int m_c0;
    char _pc4[0x4];
    std::string m_c8;
    std::string m_e0;
    int m_f8;
    int m_fc;
    void* m_100;
    void* m_108;
    int m_110;
    int m_114;
    int m_118;
    char _p11c[0x4];
    void* m_120;
    void* m_128;
    void* m_130;
    int m_138;
    float m_13c;
};
