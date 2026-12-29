#pragma once
// GuildGuardianSkillMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildGuardianSkillMst : public cocos2d::CCObject {
public:
    GuildGuardianSkillMst();
    ~GuildGuardianSkillMst();
    int getGuardianSkillID();
    void setGuardianSkillID(int);
    int getGuardianSkillGroupID();
    void setGuardianSkillGroupID(int);
    std::string getProcessType();
    void setProcessType(std::string);
    std::string getTargetType();
    void setTargetType(std::string);
    std::string getTargetArea();
    void setTargetArea(std::string);
    int getMoveMotion();
    void setMoveMotion(int);
    int getAtkMotion();
    void setAtkMotion(int);
    int getNameDispFrame();
    void setNameDispFrame(int);
    std::string getEffectFrame();
    void setEffectFrame(std::string);
    std::string getDamageFrame();
    void setDamageFrame(std::string);
    std::string getStartFrame();
    void setStartFrame(std::string);
    int getWait();
    void setWait(int);
    int getElement();
    void setElement(int);
    std::string getSkillName();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    std::string m_20;
    std::string m_38;
    std::string m_50;
    bool m_68;
    bool m_69;
    char _p6a[0x2];
    int m_6c;
    std::string m_70;
    std::string m_88;
    std::string m_a0;
    int m_b8;
    int m_bc;
};
