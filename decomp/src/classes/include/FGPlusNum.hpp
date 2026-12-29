#pragma once
// FGPlusNum: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FGPlusNum : public cocos2d::CCObject {
public:
    virtual std::string getFrogateNum() const; // 0x28
    virtual void setFrogateNum(std::string); // 0x30
    virtual int getMissionStatus() const; // 0x38
    virtual void setMissionStatus(int); // 0x40
    virtual std::string getFrogateID() const; // 0x48
    virtual void setFrogateID(std::string); // 0x50
    virtual std::string getSelSupportID() const; // 0x58
    virtual void setSelSupportID(std::string); // 0x60
    virtual float getPowerUpRateHP() const; // 0x68
    virtual void setPowerUpRateHP(float); // 0x70
    virtual float getPowerUpRateATK() const; // 0x78
    virtual void setPowerUpRateATK(float); // 0x80
    virtual float getPowerUpRateDEF() const; // 0x88
    virtual void setPowerUpRateDEF(float); // 0x90
    static FGPlusNum* shared();
    FGPlusNum();
    void clean();
    ~FGPlusNum();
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
