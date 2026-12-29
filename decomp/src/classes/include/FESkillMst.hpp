#pragma once
// FESkillMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FESkillMst : public cocos2d::CCObject {
public:
    FESkillMst();
    ~FESkillMst();
    std::string getFeSkillID();
    void setFeSkillID(std::string);
    std::string getFeSkillName();
    void setFeSkillName(std::string);
    int getSeries();
    void setSeries(int);
    int getLv();
    void setLv(int);
    int getNeedBP();
    void setNeedBP(int);
    std::string getEffectType();
    void setEffectType(std::string);
    std::string getProcessType();
    void setProcessType(std::string);
    std::string getProcessParam();
    void setProcessParam(std::string);
    std::string getDescription();
    void setDescription(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    int m_48;
    int m_4c;
    int m_50;
    char _p54[0x4];
    std::string m_58;
    std::string m_70;
    std::string m_88;
    bool m_a0;
    char _pa1[0xf];
    void* m_b0;
};
