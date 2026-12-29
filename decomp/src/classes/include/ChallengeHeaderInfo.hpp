#pragma once
// ChallengeHeaderInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ChallengeHeaderInfo : public cocos2d::CCObject {
public:
    virtual std::string getFrogateID() const; // 0x28
    virtual void setFrogateID(std::string); // 0x30
    static ChallengeHeaderInfo* shared();
    ChallengeHeaderInfo();
    ~ChallengeHeaderInfo();
    int getHR();
    void setHR(int);
    void* getSearch();
    BaseScene* setSearc(long long);
    int getAube();
    void setAube(int);
    int getAubeMax();
    int getAubeTimer();
    void setAubeTimer(int);
    int getAubeRestTimer();
    void setAubeRestTimer(int);
    int getFrogateScore();
    void setFrogateScore(int);
    int getOrder();
    void setOrder(int);
    int getFightRecoveryTime();
    void decFightRestTimer();
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    char _p34[0x4];
    void* m_38;
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int m_50;
    char _p54[0x4];
    void* m_58;
};
