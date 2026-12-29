#pragma once
// ProgressBar: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ProgressBar : public cocos2d::CCNode {
public:
    // overrides a cocos2d method (use its return type): virtual ? setTag(int); // 0x110
    // overrides a cocos2d method (use its return type): virtual ? draw(); // 0x1f8
    ProgressBar();
    ~ProgressBar();
    void setBase(cocos2d::CCTexture2D*);
    void setBase(GameSprite*);
    void setBar(cocos2d::CCTexture2D*);
    void setBar(GameSprite*);
    void setType(int);
    void setBarOffset(float, float);
    void setSize(float, float);
    void setPosition(float, float);
    cocos2d::CCPoint getBasePosition();
    void setPercent(float);
    void setOpacity(float);
    void addLayer(int);
    void addLayer(int, int);
    void setIsVisible(bool);
    void setIsExtendLeft(bool);
    float getWidth();
    float getHeight();
    void setActiveColor(cocos2d::_ccColor3B);
    void runBarAction(cocos2d::CCAction*);
    void setVibe(float, float, int);
    void setPercentByRect(float);
    // members
    char _p15c[0x4];
    GameSprite* m_160;
    GameSprite* m_168;
    float m_170;
    float m_174;
    char _p178[0x18];
    float m_190;
    float m_194;
    char _p198[0x18];
    float m_1b0;
    float m_1b4;
    char _p1b8[0x18];
    float m_1d0;
    float m_1d4;
    char _p1d8[0x18];
    float m_1f0;
    float m_1f4;
    char _p1f8[0x18];
    float m_210;
    float m_214;
    char _p218[0x18];
    float m_230;
    float m_234;
    bool m_238;
    bool m_239;
    char _p23a[0x2];
    int m_23c;
    int m_240;
    int m_244;
    bool m_248;
};
