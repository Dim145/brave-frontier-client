#pragma once
// RaidBossMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBossMst : public cocos2d::CCObject {
public:
    RaidBossMst();
    ~RaidBossMst();
    std::string getBossID();
    void setBossID(std::string);
    std::string getBossName();
    void setBossName(std::string);
    std::string getBossImg();
    void setBossImg(std::string);
    std::string getBossShadowImg();
    void setBossShadowImg(std::string);
    std::string getBgmBossBattle();
    void setBgmBossBattle(std::string);
    int getRecoverCompSec();
    void setRecoverCompSec(int);
    int getMoveTime();
    void setMoveTime(int);
    int getIntervalMoveTime();
    void setIntervalMoveTime(int);
    int getEscapeHpPer();
    void setEscapeHpPer(int);
    int getRestFlg();
    void setRestFlg(int);
    std::string getMonsterGroupID();
    void setMonsterGroupID(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
    std::string m_78;
    int m_90;
    int m_94;
    int m_98;
    int m_9c;
    int m_a0;
    char _pa4[0x4];
    std::string m_a8;
};
