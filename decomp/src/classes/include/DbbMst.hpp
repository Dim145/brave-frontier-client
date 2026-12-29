#pragma once
// DbbMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DbbMst : public cocos2d::CCObject {
public:
    virtual ~DbbMst();
    DbbMst();
    std::string getId();
    void setId(std::string);
    void setUnit1Id(std::string);
    void setUnit2Id(std::string);
    void setUnit3Id(std::string);
    void setUnit4Id(std::string);
    void setUnit5Id(std::string);
    void setUnit6Id(std::string);
    std::string getUnit1Id();
    std::string getUnit2Id();
    std::string getUnit3Id();
    std::string getUnit4Id();
    std::string getUnit5Id();
    std::string getUnit6Id();
    std::string getDbbAnimeSpriteSheet();
    void setDbbAnimeSpriteSheet(std::string);
    std::string getDbbCgg();
    void setDbbCgg(std::string);
    std::string getDbbCgs();
    void setDbbCgs(std::string);
    std::string getDbbName();
    std::string getDbbDescription();
    void setSkillId(std::string);
    std::string getSkillId();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
    std::string m_78;
    std::string m_90;
    std::string m_a8;
    std::string m_c0;
    std::string m_d8;
    std::string m_f0;
    std::string m_108;
};
