#pragma once
// SummonerExSkillMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerExSkillMst : public cocos2d::CCObject {
public:
    SummonerExSkillMst();
    ~SummonerExSkillMst();
    void setSummonerExSkillID(std::string);
    std::string getSummonerExSkillID();
    void setName(std::string);
    std::string getName();
    void setKind(int);
    int getKind();
    void setRare(int);
    int getRare();
    void setEffectType(std::string);
    std::string getEffectType();
    void setProcessType(std::string);
    std::string getProcessType();
    void setProcessParam(std::string);
    std::string getProcessParam();
    void setDescription(std::string);
    std::string getDescription();
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    int m_48;
    int m_4c;
    std::string m_50;
    std::string m_68;
    std::string m_80;
    bool m_98;
    char _p99[0xf];
    void* m_a8;
};
