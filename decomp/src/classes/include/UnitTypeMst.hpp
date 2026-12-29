#pragma once
// UnitTypeMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitTypeMst : public cocos2d::CCObject {
public:
    UnitTypeMst();
    ~UnitTypeMst();
    int getUnitTypeID();
    void setUnitTypeID(int);
    std::string getUnitTypeName();
    void setUnitTypeName(std::string);
    float getReviseHp();
    void setReviseHp(float);
    float getReviseAtk();
    void setReviseAtk(float);
    float getReviseDef();
    void setReviseDef(float);
    float getReviseHeal();
    void setReviseHeal(float);
    float getReviseRate();
    void setReviseRate(float);
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    void* m_20;
    char _p28[0x8];
    void* m_30;
    float m_38;
    float m_3c;
    float m_40;
    float m_44;
    float m_48;
};
