#pragma once
// FrontierGateComInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BaseScene;
class UserPartyDeck;
class FrontierGateComInfo : public cocos2d::CCObject {
public:
    virtual void* getPartyDeck() const; // 0x28
    virtual void setPartyDeck(UserPartyDeck*); // 0x30
    static FrontierGateComInfo* shared();
    FrontierGateComInfo();
    ~FrontierGateComInfo();
    std::string getFrogateGateAreaID();
    void setFrogateGateAreaID(std::string);
    std::string getFrogateGateID();
    void setFrogateGateID(std::string);
    int getPlayProgress();
    void setPlayProgress(int);
    std::string getSupportID();
    void setSupportID(std::string);
    int getDrawFrontierGatePoint();
    BaseScene* setDrawFrontierGatePoint(int);
    long long getNowScore();
    void setNowScore(long long);
    long long getHighScore();
    void setHighScore(long long);
    std::string getOdInfo();
    void setOdInfo(std::string);
    std::string getBonusInfo();
    void setBonusInfo(std::string);
    bool getFrogateUnitFlag();
    void setFrogateUnitFlag(bool);
    bool getResult();
    void setResult(bool);
    bool getRetry();
    void setRetry(bool);
    // members
    char _p15[0x3];
    void* m_18;
    std::string m_20;
    std::string m_38;
    int m_50;
    int m_54;
    std::string m_58;
    void* m_70;
    void* m_78;
    std::string m_80;
    std::string m_98;
    bool m_b0;
    bool m_b1;
    bool m_b2;
};
