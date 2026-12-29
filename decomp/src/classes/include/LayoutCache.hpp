#pragma once
// LayoutCache: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LayoutCache : public cocos2d::CCObject {
public:
    virtual ~LayoutCache();
    LayoutCache();
    cocos2d::CCPoint getPoint();
    const std::string& setPoint(cocos2d::CCPoint);
    cocos2d::CCSize getSize();
    const std::string& setSize(cocos2d::CCSize);
    float getX();
    float getY();
    float getWidth();
    float getHeight();
    int getFontSize();
    void setFontSize(int);
    // members
    char _p15[0x1b];
    float m_30;
    float m_34;
    char _p38[0x18];
    float m_50;
    float m_54;
    int m_58;
};
