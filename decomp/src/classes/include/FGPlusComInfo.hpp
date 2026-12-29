#pragma once
// FGPlusComInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserPartyDeck;
class FGPlusComInfo : public cocos2d::CCObject {
public:
    virtual std::string getFrogateAreaID() const; // 0x28
    virtual void setFrogateAreaID(std::string); // 0x30
    virtual std::string getFrogateID() const; // 0x38
    virtual void setFrogateID(std::string); // 0x40
    virtual int getPlayProgress() const; // 0x48
    virtual void setPlayProgress(int); // 0x50
    virtual int getDrawFrontierGatePoint() const; // 0x58
    virtual void setDrawFrontierGatePoint(int); // 0x60
    virtual std::string getSupportID() const; // 0x68
    virtual void setSupportID(std::string); // 0x70
    virtual void* getNowScore() const; // 0x78
    virtual void setNowScore(long long); // 0x80
    virtual long long getHighScore() const; // 0x88
    virtual void setHighScore(long long); // 0x90
    virtual std::string getODInfo() const; // 0x98
    virtual void setODInfo(std::string); // 0xa0
    virtual std::string getBonusInfo() const; // 0xa8
    virtual void setBonusInfo(std::string); // 0xb0
    virtual bool getFrogateUnitFlag() const; // 0xb8
    virtual void setFrogateUnitFlag(bool); // 0xc0
    virtual bool getResult() const; // 0xc8
    virtual void setResult(bool); // 0xd0
    virtual bool getRetry() const; // 0xd8
    virtual void setRetry(bool); // 0xe0
    virtual void* getPartyDeck() const; // 0xe8
    virtual void setPartyDeck(UserPartyDeck*); // 0xf0
    static FGPlusComInfo* shared();
    FGPlusComInfo();
    ~FGPlusComInfo();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
    int m_4c;
    std::string m_50;
    void* m_68;
    void* m_70;
    std::string m_78;
    std::string m_90;
    bool m_a8;
    bool m_a9;
    bool m_aa;
    char _pab[0x5];
    void* m_b0;
};
