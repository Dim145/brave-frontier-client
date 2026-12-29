#pragma once
// ProgressBarEx: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ProgressBarEx : public cocos2d::CCNode {
public:
    ProgressBarEx();
    ~ProgressBarEx();
    void setBase(cocos2d::CCTexture2D*);
    void setBase(GameSprite*);
    void setBar(cocos2d::CCTexture2D*);
    void setBar(GameSprite*);
    void setBarOffset(float, float);
    void setSize(float, float);
    void setPosition(float, float);
    cocos2d::CCPoint getBasePosition();
    void setPercent(float);
    void addLayer(int);
    void addLayer(int, int);
    void addBar(int, int);
    void setIsVisible(bool);
    void setIsExtendLeft(bool);
    float getWidth();
    float getHeight();
    void setActiveColor(cocos2d::_ccColor3B);
    // members
    char _p15c[0x4];
    GameSprite* m_160;
    char _p168[0x20];
    float m_188;
    float m_18c;
    char _p190[0x38];
    float m_1c8;
    float m_1cc;
    char _p1d0[0x80];
    bool m_250;
    bool m_251;
    char _p252[0x6];
    void* m_258;
};
