#pragma once
// UnitCommentMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitCommentMst : public cocos2d::CCObject {
public:
    UnitCommentMst();
    ~UnitCommentMst();
    std::string getUnitID();
    void setUnitID(std::string);
    std::string getDescription();
    void setDescription(std::string);
    std::string getCommentMix();
    void setCommentMix(std::string);
    std::string getCommentEvo();
    void setCommentEvo(std::string);
    std::string getCommentSkill();
    void setCommentSkill(std::string);
    std::string getCommentSummon();
    void setCommentSummon(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    bool m_48;
    char _p49[0xf];
    void* m_58;
    bool m_60;
    char _p61[0xf];
    void* m_70;
    bool m_78;
    char _p79[0xf];
    void* m_88;
    bool m_90;
    char _p91[0xf];
    void* m_a0;
};
