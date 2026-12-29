#pragma once
// GuildRaidOutpostBuffMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildRaidOutpostBuffMst : public cocos2d::CCObject {
public:
    GuildRaidOutpostBuffMst();
    ~GuildRaidOutpostBuffMst();
    int getBuffID();
    void setBuffID(int);
    int getBuffGroup();
    void setBuffGroup(int);
    int getType();
    void setType(int);
    std::string getPosProcess();
    void setPosProcess(std::string);
    std::string getPosParam();
    void setPosParam(std::string);
    std::string getNegProcess();
    void setNegProcess(std::string);
    std::string getNegParam();
    void setNegParam(std::string);
    std::string getDefaultProcess();
    void setDefaultProcess(std::string);
    std::string getDefaultParam();
    void setDefaultParam(std::string);
    std::string getBuffIconIndex();
    void setBuffIconIndex(std::string);
    int getStatus();
    void setStatus(int);
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    char _p24[0x4];
    std::string m_28;
    std::string m_40;
    std::string m_58;
    std::string m_70;
    std::string m_88;
    std::string m_a0;
    std::string m_b8;
    int m_d0;
};
