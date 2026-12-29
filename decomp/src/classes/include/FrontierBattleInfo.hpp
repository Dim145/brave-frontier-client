#pragma once
// FrontierBattleInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FrontierBattleInfo : public cocos2d::CCObject {
public:
    static FrontierBattleInfo* shared();
    FrontierBattleInfo();
    ~FrontierBattleInfo();
    int getScore();
    void setScore(int);
    std::string getNote();
    void setNote(std::string);
    int getProgress();
    void setProgress(int);
    std::string getSupportID();
    void setSupportID(std::string);
    std::string getOdInfo();
    void setOdInfo(std::string);
    int getNowScore();
    void setNowScore(int);
    int getLastBonusAddScore();
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    std::string m_20;
    int m_38;
    char _p3c[0x4];
    std::string m_40;
    std::string m_58;
    int m_70;
};
