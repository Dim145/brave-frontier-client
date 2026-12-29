#pragma once
// RaidMapPointMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidMapPointMst : public cocos2d::CCObject {
public:
    RaidMapPointMst();
    ~RaidMapPointMst();
    std::string getMapID();
    void setMapID(std::string);
    int getPointNum();
    void setPointNum(int);
    int getPointType();
    void setPointType(int);
    std::string getPointName();
    void setPointName(std::string);
    int getPointX();
    void setPointX(int);
    int getPointY();
    void setPointY(int);
    int getPickTime();
    void setPickTime(int);
    std::string getBattleImg();
    void setBattleImg(std::string);
    std::string getBattleEffect();
    void setBattleEffect(std::string);
    std::string getBattleBgm();
    void setBattleBgm(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
    bool m_38;
    char _p39[0xf];
    void* m_48;
    int m_50;
    int m_54;
    int m_58;
    char _p5c[0x4];
    std::string m_60;
    std::string m_78;
    std::string m_90;
};
