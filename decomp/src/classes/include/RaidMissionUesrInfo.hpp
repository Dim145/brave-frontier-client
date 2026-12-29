#pragma once
// RaidMissionUesrInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidMissionUesrInfo : public cocos2d::CCObject {
public:
    RaidMissionUesrInfo();
    ~RaidMissionUesrInfo();
    std::string getUserID();
    void setUserID(std::string);
    int getNowPointNum();
    void setNowPointNum(int);
    int getDstPointNum();
    void setDstPointNum(int);
    int getPlayerRest();
    void setPlayerRest(int);
    int getPlayerRestMax();
    void setPlayerRestMax(int);
    std::string getUserName();
    void setUserName(std::string);
    std::string getLeaderUnitID();
    void setLeaderUnitID(std::string);
    int getCampFlg();
    void setCampFlg(int);
    std::string getSearchInfo();
    void setSearchInfo(std::string);
    cocos2d::CCPoint getDrawPos();
    const std::string& setDrawPos(cocos2d::CCPoint);
    int getBattleFlg();
    void setBattleFlg(int);
    int getBattleBossFlg();
    void setBattleBossFlg(int);
    int getBossEscapeLimit();
    void setBossEscapeLimit(int);
    void setBattleNum(int);
    int getBattleNum();
    void setBossEncountInfo(std::string);
    std::string getBossEncountInfo();
    int getBossEncountNum(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    std::string m_40;
    std::string m_58;
    int m_70;
    char _p74[0x4];
    std::string m_78;
    int m_90;
    int m_94;
    int m_98;
    int m_9c;
    void* m_a0;
    std::string m_a8;
    char _pc0[0x18];
    void* m_d8;
};
