#pragma once
// MissionInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MissionInfo : public cocos2d::CCObject {
public:
    virtual bool getUnitDeadFlg() const; // 0x28
    virtual void setUnitDeadFlg(bool); // 0x30
    static MissionInfo* shared();
    MissionInfo();
    ~MissionInfo();
    void clear();
    bool isBonusZel();
    bool isBonusKarma();
    bool isBonusUnitDrop();
    bool isBonusMaterialDrop();
    std::string getMissionSerialID();
    void setMissionSerialID(std::string);
    int getBonusType();
    void setBonusType(int);
    float getBonusRate();
    void setBonusRate(float);
    int getIncUnitDeadCnt();
    void incUnitDeadCnt(int);
    void unitDeadCntClear();
    void setCheatLog(std::string);
    std::string getCheatLog();
    bool isCheat();
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    float m_34;
    std::string m_38;
    bool m_50;
    char _p51[0x3];
    int m_54;
};
