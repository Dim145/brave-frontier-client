#pragma once
// ScrollablePopupScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <GameScene.hpp>
class LayoutControl;
class ScrollablePopupScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    ScrollablePopupScene();
    ~ScrollablePopupScene();
    void setParam(GameScene*, int, std::string, std::string, std::string, std::string, int, int);
    // members
    void* m_338;
    int m_340;
    int m_344;
    int m_348;
    int m_34c;
    char _p350[0x10];
    bool m_360;
    char _p361[0xf];
    void* m_370;
    bool m_378;
    char _p379[0xf];
    void* m_388;
    bool m_390;
    char _p391[0xf];
    void* m_3a0;
    bool m_3a8;
    char _p3a9[0xf];
    void* m_3b8;
    int m_3c0;
    int m_3c4;
};
