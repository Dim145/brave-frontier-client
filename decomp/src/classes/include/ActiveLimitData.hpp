#pragma once
// ActiveLimitData: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ActiveLimitData : public cocos2d::CCObject {
public:
    virtual int getActiveID() const; // 0x28
    virtual void setActiveID(int); // 0x30
    virtual int getBuffID() const; // 0x38
    virtual void setBuffID(int); // 0x40
    virtual int getCount() const; // 0x48
    virtual void setCount(int); // 0x50
    virtual int getEnable() const; // 0x58
    virtual void setEnable(int); // 0x60
    virtual int getLastParam() const; // 0x68
    virtual void setLastParam(int); // 0x70
    virtual int getNextTurn() const; // 0x78
    virtual void setNextTurn(int); // 0x80
    virtual int getActiveIndex() const; // 0x88
    virtual void setActiveIndex(int); // 0x90
    virtual int getBattleUnitId() const; // 0x98
    virtual void setBattleUnitId(int); // 0xa0
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
};
