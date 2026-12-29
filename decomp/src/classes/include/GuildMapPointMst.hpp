#pragma once
// GuildMapPointMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildMapPointMst : public cocos2d::CCObject {
public:
    virtual int getNameFrameHeight() const; // 0x28
    virtual void setNameFrameHeight(int); // 0x30
    virtual int getNameFrameWidth() const; // 0x38
    virtual void setNameFrameWidth(int); // 0x40
    int getMapID();
    GuildMapPointMst();
    ~GuildMapPointMst();
    void setMapPointId(int);
    void setMapID(int);
    void setPointTypeID(int);
    void setName(std::string);
    void setPosX(int);
    void setPosY(int);
    int getMapPointId();
    int getPointTypeId();
    std::string getName();
    int getPosX();
    int getPosY();
    int getPointType();
    std::string getBattleImg();
    void setBattleImg(std::string);
    std::string getBattleEffect();
    void setBattleEffect(std::string);
    std::string getBattleBgm();
    void setBattleBgm(std::string);
    std::string getBattleBossBgm();
    void setBattleBossBgm(std::string);
    void setMapPointType(std::string);
    std::string getMapPointType();
    bool isCamp();
    bool isNormal();
    bool isTeleport();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    char _p34[0x4];
    std::string m_38;
    std::string m_50;
    std::string m_68;
    std::string m_80;
    std::string m_98;
    std::string m_b0;
};
