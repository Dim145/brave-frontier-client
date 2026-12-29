#pragma once
// ScrlLayer: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ScrollBar;
class ScrlLayer : public cocos2d::CCLayer {
public:
    // overrides a cocos2d method (use its return type): virtual ? visit(); // 0x200
    ScrlLayer();
    void setScrollAreaWithMinPosition(cocos2d::CCPoint, cocos2d::CCPoint);
    void setScrollPosition(cocos2d::CCPoint);
    void moveScroll(float);
    ~ScrlLayer();
    bool init();
    void clearClip();
    void initScrlArea();
    void setOffset(float, float);
    void setLayerPosition(cocos2d::CCPoint);
    cocos2d::CCPoint getGamePosition();
    cocos2d::CCPoint getScrollPosition();
    bool isActive();
    bool getIsMoveDest();
    float getScrlX();
    float getScrlY();
    void scrlLayer(cocos2d::CCPoint);
    void setVerticalScrollEnable(bool);
    void setHorizontalScrollEnable(bool);
    void setReverseScrollEnable(bool);
    void setScrollHeight(float);
    void setScrollHeight(float, float);
    void setScrollWidth(float);
    void setScrollWidth(float, float);
    bool touchBeganForScrlLayer(cocos2d::CCTouch*, cocos2d::CCEvent*);
    bool isScrlArea(cocos2d::CCTouch*);
    void addTouchPosition(cocos2d::CCPoint);
    void touchMovedForScrlLayer(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void touchEndedForScrlLayer(cocos2d::CCTouch*, cocos2d::CCEvent*);
    cocos2d::CCPoint getNewestSubOfTouchPositionsDuring(int);
    cocos2d::CCPoint getNewestAccelOfTouchPositions();
    void touchCancelledForScrlLayer(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void initTouchPositions(cocos2d::CCPoint);
    void setScrollBar(ScrollBar*);
    ScrollBar* getScrollBar();
    bool isScroll();
    bool isMoveFlg();
    void setClip(float, float, float, float);
    void setScrlArea(float, float, float, float);
    bool isScrlRight();
    bool isScrlLeft();
    bool isScrl();
    void setDestPosition(float, float, cocos2d::CCPoint);
    void lockDrug();
    bool isScrlEnableLeft();
    bool isScrlEnableRight();
    bool isScrlEnableUp();
    bool isScrlEnableDown();
    void lockScrl();
    void unlockScrl();
    void setActive(bool);
    float getLayerOffsetX();
    float getLayerOffsetY();
    float getMaxPositionY();
    cocos2d::CCPoint getMovePoint(cocos2d::CCPoint);
    void setSlideEnable(bool);
    bool getSlideEnable();
    void initScrl();
    cocos2d::CCRect getClipRect();
    // members
    char _p188[0x18];
    float m_1a0;
    float m_1a4;
    char _p1a8[0x38];
    float m_1e0;
    float m_1e4;
    char _p1e8[0x18];
    float m_200;
    float m_204;
    char _p208[0x18];
    float m_220;
    float m_224;
    char _p228[0x38];
    float m_260;
    float m_264;
    bool m_268;
    char _p269[0x3f];
    float m_2a8;
    float m_2ac;
    char _p2b0[0xd8];
    float m_388;
    float m_38c;
    char _p390[0x38];
    float m_3c8;
    float m_3cc;
    bool m_3d0;
    bool m_3d1;
    bool m_3d2;
    char _p3d3[0x1d];
    float m_3f0;
    float m_3f4;
    bool m_3f8;
    bool m_3f9;
    char _p3fa[0x6];
    ScrollBar* m_400;
    void* m_408;
    char _p410[0x28];
    float m_438;
    float m_43c;
    char _p440[0x18];
    float m_458;
    float m_45c;
    void* m_460;
    char _p468[0x28];
    float m_490;
    float m_494;
    char _p498[0x18];
    float m_4b0;
    float m_4b4;
    bool m_4b8;
    bool m_4b9;
    bool m_4ba;
    bool m_4bb;
    float m_4bc;
    float m_4c0;
    bool m_4c4;
    char _p4c5[0x3];
    int m_4c8;
};
