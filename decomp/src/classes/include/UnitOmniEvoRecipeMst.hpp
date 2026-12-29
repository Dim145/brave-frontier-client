#pragma once
// UnitOmniEvoRecipeMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitOmniEvoRecipeMst : public cocos2d::CCObject {
public:
    virtual int getUnitCost() const; // 0x28
    virtual void setUnitCost(int); // 0x30
    virtual int getOmniLevel() const; // 0x38
    virtual void setOmniLevel(int); // 0x40
    virtual int getRecipeType() const; // 0x48
    virtual void setRecipeType(int); // 0x50
    virtual std::string getMaterialID() const; // 0x58
    virtual void setMaterialID(std::string); // 0x60
    virtual int getCount() const; // 0x68
    virtual void setCount(int); // 0x70
    UnitOmniEvoRecipeMst();
    ~UnitOmniEvoRecipeMst();
    int getMaterialType();
    void setMaterialType(std::string);
    std::string getElementalShardID(int);
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    char _p24[0x4];
    std::string m_28;
    int m_40;
    int m_44;
};
