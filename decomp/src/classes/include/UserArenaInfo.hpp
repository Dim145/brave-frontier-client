#pragma once
// UserArenaInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserArenaInfo : public cocos2d::CCObject {
public:
    static UserArenaInfo* shared();
    UserArenaInfo();
    ~UserArenaInfo();
    std::string getUserID();
    void setUserID(std::string);
    std::string getArenaRankID();
    void setArenaRankID(std::string);
    int getRankingPoint();
    void setRankingPoint(int);
    int getBattleCnt();
    void setBattleCnt(int);
    int getWinCnt();
    void setWinCnt(int);
    int getBattleCntAccept();
    void setBattleCntAccept(int);
    int getWinCntAccept();
    void setWinCntAccept(int);
    std::string getMaxArenaRankID();
    void setMaxArenaRankID(std::string);
    int getCurrentPosition();
    void setCurrentPosition(int);
    int getBackRankPoint();
    void setBackRankPoint(int);
    std::string getBattleID();
    void setBattleID(std::string);
    bool isBattleID();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
    int m_4c;
    int m_50;
    int m_54;
    int m_58;
    char _p5c[0x4];
    std::string m_60;
    int m_78;
    int m_7c;
    std::string m_80;
};
