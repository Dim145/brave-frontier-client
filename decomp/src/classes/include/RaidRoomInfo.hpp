#pragma once
// RaidRoomInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidRoomInfo : public cocos2d::CCObject {
public:
    RaidRoomInfo();
    ~RaidRoomInfo();
    std::string getRoomID();
    void setRoomID(std::string);
    std::string getWorldID();
    void setWorldID(std::string);
    std::string getMasterUserID();
    void setMasterUserID(std::string);
    std::string getMasterUserName();
    void setMasterUserName(std::string);
    int getMasterUserLv();
    void setMasterUserLv(int);
    std::string getMasterUserLeaderUnitID();
    void setMasterUserLeaderUnitID(std::string);
    int getMasterUnitImgType();
    void setMasterUnitImgType(int);
    int getMasterUserLeaderUnitLv();
    void setMasterUserLeaderUnitLv(int);
    std::string getPlaystyleID();
    void setPlaystyleID(std::string);
    std::string getTargetID();
    void setTargetID(std::string);
    int getKickFlg();
    void setKickFlg(int);
    int getMinRC();
    void setMinRC(int);
    std::string getComment();
    void setComment(std::string);
    std::string getPassword();
    void setPassword(std::string);
    int getDissolveTime();
    void setDissolveTime(int);
    int getQuickMatchingFlg();
    void setQuickMatchingFlg(int);
    int getMidwayJoinableFlg();
    void setMidwayJoinableFlg(int);
    std::string getMinLv();
    void setMinLv(std::string);
    int getSearchType();
    void setSearchType(int);
    std::string getMissionID();
    void setMissionID(std::string);
    int getMissionStartFlg();
    void setMissionStartFlg(int);
    int getRoomMemberNum();
    int getRoomMemberNum() const;
    void setRoomMemberNum(int);
    int getPasswordFlg();
    void setPasswordFlg(int);
    int getRoomMissionJoinableRestTime();
    void setRoomMissionJoinableRestTime(int);
    std::string getFriendUserID();
    void setFriendUserID(std::string);
    std::string getFriendUserName();
    void setFriendUserName(std::string);
    int getFriendUserLv();
    void setFriendUserLv(int);
    std::string getFriendUserLeaderUnitID();
    void setFriendUserLeaderUnitID(std::string);
    int getFriendUnitImgType();
    void setFriendUnitImgType(int);
    int getFriendUserLeaderUnitLv();
    void setFriendUserLeaderUnitLv(int);
    int getEnterableFlg();
    void setEnterableFlg(int);
    int getOpeType();
    void setOpeType(int);
    int getQuickStartFlg();
    void setQuickStartFlg(int);
    int sortAscendingNum() const;
    int sortDescendingNum() const;
    void setEp3Flg(int);
    int getEp3Flg() const;
    bool isSummoner() const;
    void setSex(int);
    int getSex() const;
    void setElement(int);
    int getElement() const;
    void setHairID(std::string const&);
    const std::string& getHairID() const;
    void setArmID(std::string const&);
    const std::string& getArmID() const;
    void* clone();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
    int m_78;
    char _p7c[0x4];
    std::string m_80;
    int m_98;
    int m_9c;
    std::string m_a0;
    std::string m_b8;
    int m_d0;
    int m_d4;
    std::string m_d8;
    std::string m_f0;
    int m_108;
    int m_10c;
    int m_110;
    int m_114;
    std::string m_118;
    int m_130;
    char _p134[0x4];
    std::string m_138;
    bool m_150;
    char _p151[0xf];
    void* m_160;
    char _p168[0x4];
    int m_16c;
    int m_170;
    int m_174;
    std::string m_178;
    std::string m_190;
    int m_1a8;
    char _p1ac[0x4];
    std::string m_1b0;
    int m_1c8;
    int m_1cc;
    int m_1d0;
    int m_1d4;
    int m_1d8;
    int m_1dc;
    int m_1e0;
    int m_1e4;
    bool m_1e8;
    char _p1e9[0xf];
    void* m_1f8;
    bool m_200;
    char _p201[0x7];
    void* m_208;
    void* m_210;
};
