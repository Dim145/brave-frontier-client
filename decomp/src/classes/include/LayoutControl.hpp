#pragma once
// LayoutControl: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LayoutControl : public cocos2d::CCObject {
public:
    LayoutControl();
    ~LayoutControl();
    float getX();
    void setX(float);
    float getY();
    void setY(float);
    float getWidth();
    void setWidth(float);
    float getHeight();
    void setHeight(float);
    int getFontSize();
    void setFontSize(int);
    const char* getCustomID();
    void setCustomID(char const*);
    // members
    char _p15[0x3];
    float m_18;
    float m_1c;
    float m_20;
    float m_24;
    int m_28;
    char _p2c[0x4];
    void* m_30;
};
