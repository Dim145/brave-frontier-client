#pragma once
// RaidBossPartsMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBossPartsMst : public cocos2d::CCObject {
public:
    RaidBossPartsMst();
    ~RaidBossPartsMst();
    std::string getBossID();
    void setBossID(std::string);
    std::string getMonsterID();
    void setMonsterID(std::string);
    int getMainBodyFlg();
    void setMainBodyFlg(int);
    int getZOrder();
    void setZOrder(int);
    std::string getImgAnime();
    void setImgAnime(std::string);
    std::string getImgCgg();
    void setImgCgg(std::string);
    std::string getImgCgs();
    void setImgCgs(std::string);
    std::string getBasicRewardInfo();
    void setBasicRewardInfo(std::string);
    int getSpRewardDrawCnt();
    void setSpRewardDrawCnt(int);
    std::string getSpRewardInfo();
    void setSpRewardInfo(std::string);
    void setTargetArea(std::string);
    std::string getTargetArea();
    std::string getPassiveProcessID();
    void setPassiveProcessID(std::string);
    std::string getPassiveProcessParam();
    void setPassiveProcessParam(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
    int m_4c;
    std::string m_50;
    std::string m_68;
    std::string m_80;
    std::string m_98;
    int m_b0;
    char _pb4[0x4];
    std::string m_b8;
    std::string m_d0;
    std::string m_e8;
    std::string m_100;
};
