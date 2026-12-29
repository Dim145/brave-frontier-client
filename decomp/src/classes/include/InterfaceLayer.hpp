#pragma once
// InterfaceLayer: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class InterfaceLayer : public cocos2d::CCLayer {
public:
    virtual void ccTouchesBegan(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x248
    virtual void ccTouchesMoved(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x250
    virtual void ccTouchesEnded(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x258
    virtual void ccTouchesCancelled(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x260
    static InterfaceLayer* shared();
    InterfaceLayer();
    ~InterfaceLayer();
    void initialize(BaseScene*);
    void clear();
    bool isEnableTouchArea(cocos2d::CCTouch*);
    void clearTouchID();
    void setScrlEnable(bool);
    void lockScroll();
    void unlockScroll();
    bool getScrlLock();
    void setDragFlg(bool);
    bool isFlickLeft();
    bool isFlickRight();
    bool isFlickUp();
    bool isFlickDown();
    void setLongTouchEnable(bool);
    bool isMultiTouchEnable();
    void setMultiTouchEnable(bool);
    void remove();
    void onBackPressed();
    void initScrl();
    // members
    BaseScene* m_188;
    int m_190;
    char _p194[0x4];
    void* m_198;
    bool m_1a0;
    bool m_1a1;
    bool m_1a2;
    bool m_1a3;
    bool m_1a4;
    bool m_1a5;
    char _p1a6[0x1a];
    float m_1c0;
    float m_1c4;
    int m_1c8;
    char _p1cc[0x4];
    void* m_1d0;
    bool m_1d8;
    char _p1d9[0x27];
    bool m_200;
    char _p201[0x3];
    int m_204;
};
