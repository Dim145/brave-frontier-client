#pragma once
// Slider: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameSprite;
class TouchObject;
class Slider : public cocos2d::CCNode {
public:
    Slider();
    ~Slider();
    void initWithTexture(int, float, float, float, float, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*, TouchObject*);
    void updateNobPosition();
    float getNobX(int);
    void nobOpacity(int);
    void updateBarSize();
    bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*);
    float getValueFromX(float);
    void touchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*);
    float getMaxValue();
    void setMaxValue(float);
    float getMinValue();
    void setMinValue(float);
    float getNowValue();
    void setNowValue(float);
    // members
    char _p15c[0x4];
    GameSprite* m_160;
    GameSprite* m_168;
    GameSprite* m_170;
    GameSprite* m_178;
    float m_180;
    bool m_184;
    char _p185[0x3];
    float m_188;
    float m_18c;
    bool m_190;
    char _p191[0x3];
    float m_194;
    float m_198;
    bool m_19c;
    char _p19d[0x3];
    float m_1a0;
    char _p1a4[0x4];
    void* m_1a8;
};
