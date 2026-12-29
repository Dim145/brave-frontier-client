#pragma once
// DamageParam: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattlePassiveParam;
class DamageParam : public cocos2d::CCObject {
public:
    virtual long long getDamage() const; // 0x28
    virtual void setDamage(long long); // 0x30
    virtual float getStrongResistRate() const; // 0x38
    virtual void setStrongResistRate(float); // 0x40
    virtual void* getPassiveParam() const; // 0x48
    virtual void setPassiveParam(BattlePassiveParam*); // 0x50
    DamageParam();
    ~DamageParam();
    static DamageParam* create(int);
    static DamageParam* create(long long);
    // members
    char _p15[0x3];
    void* m_18;
    float m_20;
    char _p24[0x4];
    void* m_28;
};
