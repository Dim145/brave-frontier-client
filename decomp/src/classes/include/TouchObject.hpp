#pragma once
// TouchObject: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SpriteButton;
class TouchObject : public cocos2d::CCNode {
public:
    TouchObject();
    ~TouchObject();
    static GameLayer* setTouchPoint(int, float, float, float, float, int);
    void init(float, float, float, float, int);
    void setTouchPositon(float, float);
    void setSpriteBtn(SpriteButton*);
    SpriteButton* getSpriteBtn();
    void setName(std::string);
    // members
    char _p15c[0x4];
    void* m_160;
    char _p168[0x4];
    float m_16c;
    float m_170;
    char _p174[0xc];
    void* m_180;
    char _p188[0x8];
    void* m_190;
};
