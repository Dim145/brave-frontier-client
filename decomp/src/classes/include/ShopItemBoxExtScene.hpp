#pragma once
// ShopItemBoxExtScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class Slider;
class ShopItemBoxExtScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x280
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    ShopItemBoxExtScene();
    ~ShopItemBoxExtScene();
    void sliderSet(int, int, int, int);
    void setParamsRaid(int);
    void setBackScene(int);
    bool touchSliderUpDown(cocos2d::CCTouch*);
    void sliderUpdateSelectCnt(bool);
    void SetNeedDiaNum();
    bool sliderCntSet(bool);
    // members
    float m_338;
    bool m_33c;
    char _p33d[0x3];
    int m_340;
    int m_344;
    Slider* m_348;
    int m_350;
    bool m_354;
    bool m_355;
    bool m_356;
    char _p357[0x1];
    int m_358;
    bool m_35c;
    char _p35d[0x3];
    int m_360;
    bool m_364;
    char _p365[0x3];
    void* m_368;
};
