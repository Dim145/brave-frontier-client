#pragma once
#include "cocos2d.h"
class UnitOmniEvoCostMst : public cocos2d::CCObject {
public:
    virtual int getUnitCost() const; // 0x28
    virtual void setUnitCost(int);
    virtual int getOmniLevel() const; // 0x38
    virtual void setOmniLevel(int);
    virtual int getRecipeType() const; // 0x48
    virtual void setRecipeType(int);
    virtual int getRequiredZel() const; // 0x58
    virtual void setRequiredZel(int);
    virtual int getRequiredKarma() const; // 0x68
    virtual void setRequiredKarma(int);
};
