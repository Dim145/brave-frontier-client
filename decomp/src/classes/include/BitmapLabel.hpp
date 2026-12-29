#pragma once
// BitmapLabel: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BitmapLabel : public cocos2d::CCLabelBMFont {
public:
    // overrides a cocos2d method (use its return type): virtual ? draw(); // 0x1f8
    // overrides a cocos2d method (use its return type): virtual ? setScale(float); // 0x2c0
    BitmapLabel();
    ~BitmapLabel();
    static BitmapLabel* init(char const*, char const*);
    void setPosition(float, float);
    bool isDrawed();
    float getWidth();
    // members
    bool m_208;
};
