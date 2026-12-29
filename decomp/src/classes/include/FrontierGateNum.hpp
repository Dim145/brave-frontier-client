#pragma once
// FrontierGateNum: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FrontierGateNum : public cocos2d::CCObject {
public:
    static FrontierGateNum* shared();
    FrontierGateNum();
    void clean();
    ~FrontierGateNum();
    std::string getFrogateNum();
    void setFrogateNum(std::string);
    int getMissionStatus();
    void setMissionStatus(int);
    std::string getFrogateID();
    void setFrogateID(std::string);
    std::string getSelSupportID();
    void setSelSupportID(std::string);
    float getPowerUpRateHp();
    void setPowerUpRateHp(float);
    float getPowerUpRateAtk();
    void setPowerUpRateAtk(float);
    float getPowerUpRateDef();
    void setPowerUpRateDef(float);
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    char _p34[0x4];
    std::string m_38;
    std::string m_50;
    double m_68;
    int m_70;
};
