#pragma once
// GuildRaidRoomInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildRaidRoomInfo : public cocos2d::CCObject {
public:
    virtual std::string getUpdaterName() const; // 0x28
    virtual void setUpdaterName(std::string); // 0x30
    GuildRaidRoomInfo();
    ~GuildRaidRoomInfo();
    void setRoomID(int);
    int getRoomID();
    void setDifficultyID(int);
    int getDifficultyID();
    void setSeasonID(int);
    int getSeasonID();
    void setMemberCount(int);
    int getMembercount();
    void setGuardianBossGroupID(int);
    int getGuardianBossGroupID();
    void setGuardianOutpostGroupID(int);
    int getGuardianOutpostGroupID();
    void setMasterUserID(std::string);
    std::string getMasterUserID();
    void setCampInterval(int);
    int getCampInterval();
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    int m_44;
    std::string m_48;
    int m_60;
};
