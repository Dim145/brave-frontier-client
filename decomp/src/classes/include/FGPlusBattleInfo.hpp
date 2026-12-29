#pragma once
// FGPlusBattleInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <FrontierBattleInfo.hpp>
class FGPlusBattleInfo : public FrontierBattleInfo {
public:
    virtual int getScore() const; // 0x28
    virtual void setScore(int); // 0x30
    virtual std::string getNote() const; // 0x38
    virtual void setNote(std::string); // 0x40
    virtual int getProgress() const; // 0x48
    virtual void setProgress(int); // 0x50
    virtual std::string getSupportID() const; // 0x58
    virtual void setSupportID(std::string); // 0x60
    virtual std::string getODInfo() const; // 0x68
    virtual void setODInfo(std::string); // 0x70
    virtual int getNowScore() const; // 0x78
    virtual void setNowScore(int); // 0x80
    static FGPlusBattleInfo* shared();
    FGPlusBattleInfo();
    ~FGPlusBattleInfo();
    int getLastBonusAddScore();
    // members
    int m_74;
    std::string m_78;
    int m_90;
    char _p94[0x4];
    std::string m_98;
    std::string m_b0;
    int m_c8;
};
