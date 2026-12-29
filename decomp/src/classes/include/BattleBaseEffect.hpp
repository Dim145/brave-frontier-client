#pragma once
// BattleBaseEffect: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BattleObject.hpp>
class BattleBaseEffect : public BattleObject {
public:
    virtual void stopAction(); // 0x228
    virtual void reStartAction(); // 0x230
    virtual void setZorder(int); // 0x240
    virtual void initialize(); // 0x248
    virtual void update(); // 0x250
    BattleBaseEffect();
    ~BattleBaseEffect();
    float getEffectX();
    void setEffectX(float);
    float getEffectY();
    void setEffectY(float);
    bool getIsEnable();
    void setIsEnable(bool);
    int getLayerID();
    void setLayerID(int);
    int getWaitCount();
    void setWaitCount(int);
    void decWaitCount();
    bool isInit();
    int getZorder();
    bool isPause();
    // members
    float m_15c;
    float m_160;
    bool m_164;
    char _p165[0x3];
    int m_168;
    int m_16c;
    bool m_170;
    char _p171[0x3];
    int m_174;
    bool m_178;
};
