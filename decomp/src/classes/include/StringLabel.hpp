#pragma once
// StringLabel: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BaseScene;
class TitleScene;
class StringLabel : public cocos2d::CCLabelTTF {
public:
    virtual ~StringLabel();
    static void* init(char const*, cocos2d::_ccColor3B, int);
    static StringLabel* init(char const*, float, float, float, float, cocos2d::_ccColor3B, int, char const*, int);
    void* getFontName();
    void* init(char const*, cocos2d::_ccColor3B, int, int);
    static StringLabel* init(char const*, float, float, cocos2d::_ccColor3B, int, int);
    void* init(char const*, float, float, float, float, cocos2d::_ccColor3B, int, int);
    void* init(int, char const*, float, float, float, float, cocos2d::_ccColor3B, int, char const*, int);
    void* init(int, char const*, float, float, cocos2d::_ccColor3B, int, int);
    void init(int, char const*, float, float, float, float, cocos2d::_ccColor3B, int, int);
    void setAlign(int);
    void setFontSize(int);
    void setPosition(int, float, float);
    long long set(int, char const*, float, float, cocos2d::_ccColor3B, int, int);
    void set(int, char const*, float, float, float, float, cocos2d::_ccColor3B, int, int);
    void set(int, char const*, float, float, cocos2d::_ccColor3B, int, int, char const*);
    void set(int, char const*, float, float, float, float, cocos2d::_ccColor3B, int, int, char const*);
    StringLabel();
    float setPosition(float, float);
    cocos2d::CCPoint getAlignPosition(float, float);
    BaseScene* changeString(char const*);
    int getAlign();
    float getX();
    float getY();
    void setMngID(std::string);
    std::string getMngID();
    float getOffsetX();
    float getOffsetY();
    void setOffsetX(float);
    void setOffsetY(float);
    // members
    int m_320;
    float m_324;
    float m_328;
    float m_32c;
    int m_330;
    char _p334[0x4];
    std::string m_338;
    float m_350;
    float m_354;
};
