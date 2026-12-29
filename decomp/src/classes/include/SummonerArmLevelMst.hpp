#pragma once
// SummonerArmLevelMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerArmLevelMst : public cocos2d::CCObject {
public:
    SummonerArmLevelMst();
    ~SummonerArmLevelMst();
    void setSummonerArmID(std::string);
    std::string getSummonerArmID();
    void setLevel(int);
    int getLevel();
    void setExp(int);
    int getExp();
    void setSlotCnt(int);
    int getSlotCnt();
    void setHp(int);
    int getHp();
    void setAtk(int);
    int getAtk();
    void setDef(int);
    int getDef();
    void setHel(int);
    int getHel();
    void setBbLevel(int);
    int getBbLv();
    void setSbbLevel(int);
    int getSbbLv();
    void setUbbLevel(int);
    int getUbbLv();
    void setPassiveID(std::string);
    std::string getPassiveID();
    void setExtraPassiveSkillID(std::string);
    std::string getExtraPassiveSkillID();
    void setDescription(std::string);
    std::string getDescription();
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int m_50;
    int m_54;
    std::string m_58;
    std::string m_70;
    bool m_88;
    char _p89[0xf];
    void* m_98;
};
