#pragma once
// ScrollBar: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameLayer;
class GameSprite;
class ScrollBar : public cocos2d::CCNode {
public:
    void* create(int, cocos2d::CCTexture2D*);
    ScrollBar(cocos2d::CCTexture2D*, int);
    void* getSprite(cocos2d::CCSpriteBatchNode*, cocos2d::CCRect);
    ~ScrollBar();
    float getBarHeight();
    void update();
    void setBarHeight(float);
    void setBarPosition(float, float);
    float getValueByPosition(float);
    GameLayer* setIsVisible(bool);
    void getPosition(float*, float*);
    void setPosition(float, float);
    void setBasePosition(float, float);
    void setPositionForHighlight(float, float);
    float getBaseHeight() const;
    void setBaseHeight(float);
    float getMinValue();
    void setMinValue(float);
    float getMaxValue();
    void setMaxValue(float);
    float getNowValue();
    void setNowValue(float);
    void setIsReverse(bool);
    void setHighlight(bool);
    bool isHighlight() const;
    bool isTouchObject(cocos2d::CCTouch*);
    void setScrollBarTouchFlag(bool);
    // members
    char _p15c[0x4];
    GameSprite* m_160;
    GameSprite* m_168;
    void* m_170;
    GameSprite* m_178;
    GameSprite* m_180;
    void* m_188;
    float m_190;
    float m_194;
    float m_198;
    char _p19c[0x44];
    float m_1e0;
    float m_1e4;
    float m_1e8;
    float m_1ec;
    float m_1f0;
    float m_1f4;
    bool m_1f8;
    bool m_1f9;
    char _p1fa[0x1e];
    float m_218;
    float m_21c;
    bool m_220;
};
