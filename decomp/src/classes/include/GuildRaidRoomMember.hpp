#pragma once
// GuildRaidRoomMember: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildRaidRoomMember : public UserUnitInfoBase {
public:
    virtual bool getIsMoving() const; // 0x2a0
    virtual void setIsMoving(bool); // 0x2a8
    virtual int getRoomMemberID() const; // 0x2b0
    virtual void setRoomMemberID(int); // 0x2b8
    GuildRaidRoomMember();
    ~GuildRaidRoomMember();
    void setRoomID(int);
    int getRoomID();
    void setUserID(std::string);
    std::string getUserID();
    void setUserName(std::string);
    std::string getUserName();
    void setFriendID(std::string);
    std::string getFriendID();
    void setMemberID(std::string);
    std::string getMemberID();
    void setStartingPoint(int);
    int getStartingPoint();
    void setRoomRank(int);
    int getRoomRank();
    bool isRoomMaster();
    void setNowPoint(int);
    int getNowPoint();
    void setDstPoint(int);
    int getDstPoint();
    const std::string& setDrawPos(cocos2d::CCPoint);
    cocos2d::CCPoint getDrawPos();
    int getDrawId();
    void setDrawId(int);
    int getActionPoints();
    void setActionPoints(int);
    void setActionTimer(int);
    int getActionTimer();
    void setMaxActionPoints(int);
    int getMaxActionPoints();
    void decActionRestTimer();
    void setReviveDuration(std::string);
    long long getUpdateTime();
    std::string getReviveDuration();
    void* getReviveDurationByDeck(int);
    void setCurrentDeckNum(int);
    int getCurrentDeckNum();
    // members
    bool m_250;
    char _p251[0x3];
    int m_254;
    int m_258;
    char _p25c[0x4];
    std::string m_260;
    std::string m_278;
    std::string m_290;
    std::string m_2a8;
    int m_2c0;
    int m_2c4;
    char _p2c8[0x4];
    int m_2cc;
    int m_2d0;
    int m_2d4;
    char _p2d8[0x20];
    int m_2f8;
    int m_2fc;
    int m_300;
    char _p304[0x4];
    void* m_308;
    char _p310[0x8];
    int m_318;
    char _p31c[0x4];
    void* m_320;
    std::string m_328;
    int m_340;
    char _p344[0x4];
    void* m_348;
};
