#pragma once
// ScrlObject: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ScrlObjectList;
class ScrlObject : public cocos2d::CCNode {
public:
    // overrides a cocos2d method (use its return type): virtual ? setVisible(bool); // 0xc8
    virtual cocos2d::CCRect getObjRect() = 0; // 0x228
    virtual void updatePosition(float, float); // 0x230
    virtual void update(); // 0x238
    virtual void addObject(int, float, float); // 0x240
    virtual std::string getLog(); // 0x248
    ScrlObject();
    ~ScrlObject();
    void setParent(ScrlObjectList*);
    void setPosition(float, float);
    void setWidth(float);
    void setHeight(float);
    void setObjIndex(int);
    int getObjIndex();
    void addLayer(int);
    void scrlPosition(cocos2d::CCPoint, cocos2d::CCPoint);
    float getObjX();
    float getObjY();
    void setObjX(float);
    void setObjY(float);
    void setObjTag(int);
    float getDispX();
    float getDispY();
    void setDispX(float);
    void setDispY(float);
    // members
    int m_15c;
    int m_160;
    float m_164;
    float m_168;
    float m_16c;
    float m_170;
    char _p174[0x4];
    void* m_178;
    float m_180;
    float m_184;
    char _p188[0x8];
    GameSprite* m_190;
    void* m_198;
};
