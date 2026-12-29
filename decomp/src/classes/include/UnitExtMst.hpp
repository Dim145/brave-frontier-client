#pragma once
// UnitExtMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitExtMst : public cocos2d::CCObject {
public:
    UnitExtMst();
    ~UnitExtMst();
    std::string getUnitID();
    void setUnitID(std::string);
    std::string getParamUpExt();
    void setParamUpExt(std::string);
    void parseParamUpExt(std::string const&);
    bool getDoubleSphereTrigger();
    void setDoubleSphereTrigger(bool);
    int getExtraSkillFlg();
    void setExtraSkillFlg(int);
    bool isExtraSkillFlgUnit();
    bool isExtraSkillFlgGiveUnit();
    bool isExtraSkillFlgAbsUnit();
    std::string getLimitOver();
    void setLimitOver(std::string);
    void parseLimitOver(std::string);
    int getExtHp() const;
    int getExtAtk() const;
    int getExtDef() const;
    int getExtHeal() const;
    bool isParamUpUnit() const;
    int getLimitOverHp();
    int getLimitOverAtk();
    int getLimitOverDef();
    int getLimitOverHeal();
    bool isLimitOverUnit();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    bool m_48;
    char _p49[0x3];
    int m_4c;
    std::string m_50;
    int m_68;
    int m_6c;
    int m_70;
    int m_74;
    int m_78;
    int m_7c;
    int m_80;
    int m_84;
};
