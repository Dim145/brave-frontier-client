#pragma once
// GameSprite: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameSprite : public cocos2d::CCSprite {
public:
    GameSprite();
    ~GameSprite();
    static GameSprite* init(cocos2d::CCTexture2D*, cocos2d::CCRect);
    void* initWithFrameName(std::string);
    static GameSprite* init(cocos2d::CCTexture2D*);
    static GameSprite* initWithSize(cocos2d::CCTexture2D*, float, float);
    int getWidth();
    int getHeight();
    float setWidth(float);
    float setHeight(float);
    void setSize(float, float);
    int getGlPositionX();
    int getGlPositionY();
    float getPositionX();
    float getPositionY();
    int getLeft();
    int getTop();
    void setPosition(float, float);
    void setPositionX(float);
    void setPositionY(float);
    void incPosition(float, float);
    void setLayerId(int);
    int getLayerId();
    void clearColor();
    void setMngID(std::string);
    std::string getMngID();
    void setMask();
    void clearMask();
    void setCachePos();
    float getCachePosX();
    float getCachePosY();
    void setAnimeSprite(GameSprite*);
    void* getAnimeSprite();
    void setFileName(std::string);
    std::string getFileName();
    float setDefaultOpacity(int);
    int getDefaultOpacity();
    // members
    char _p2c6[0x2];
    double m_2c8;
    void* m_2d0;
    char _p2d8[0x8];
    void* m_2e0;
    int m_2e8;
    float m_2ec;
    float m_2f0;
    char _p2f4[0x4];
    std::string m_2f8;
    char _p310[0x18];
    float m_328;
    float m_32c;
    void* m_330;
    std::string m_338;
    int m_350;
};
