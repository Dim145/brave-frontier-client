#pragma once
// UnitFESkillMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitFESkillMst : public cocos2d::CCObject {
public:
    UnitFESkillMst();
    ~UnitFESkillMst();
    std::string getUnitID();
    void setUnitID(std::string);
    std::string getCategoryID();
    void setCategoryID(std::string);
    int getDisporder();
    void setDisporder(int);
    std::string getFeSkillID();
    void setFeSkillID(std::string);
    std::string getTermSkill();
    void setTermSkill(std::string);
    std::string getTermComment();
    void setTermComment(std::string);
    bool isTermSkill();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
    char _p4c[0x4];
    std::string m_50;
    std::string m_68;
    bool m_80;
    char _p81[0xf];
    void* m_90;
};
