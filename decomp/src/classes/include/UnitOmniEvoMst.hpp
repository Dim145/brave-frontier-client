#pragma once
// UnitOmniEvoMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitOmniEvoRecipeMstList;
class UnitOmniEvoRecipeMst;
class UnitOmniEvoMst : public cocos2d::CCObject {
public:
    virtual int getUnitCost() const; // 0x28
    virtual void setUnitCost(int); // 0x30
    virtual int getOmniLevel() const; // 0x38
    virtual void setOmniLevel(int); // 0x40
    virtual int getMaxSPIncrement() const; // 0x48
    virtual void setMaxSPIncrement(int); // 0x50
    virtual std::string getMaxImpStatIncrement() const; // 0x58
    virtual void setMaxImpStatIncrement(std::string); // 0x60
    virtual int getMaxImpHPIncrement() const; // 0x68
    virtual void setMaxImpHPIncrement(int); // 0x70
    virtual int getMaxImpATKIncrement() const; // 0x78
    virtual void setMaxImpATKIncrement(int); // 0x80
    virtual int getMaxImpDEFIncrement() const; // 0x88
    virtual void setMaxImpDEFIncrement(int); // 0x90
    virtual int getMaxImpRECIncrement() const; // 0x98
    virtual void setMaxImpRECIncrement(int); // 0xa0
    UnitOmniEvoMst();
    ~UnitOmniEvoMst();
    cocos2d::CCMutableArray<UnitOmniEvoRecipeMst*>* getMaterialRecipe(int);
    void* getDuplicateMaterialRecipe();
    void* getStandardMaterialRecipe();
    void parseMaxImpStatIncrement(std::string);
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    char _p24[0x4];
    std::string m_28;
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
};
