#pragma once
// ColosseumPartySetScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LayoutCache;
class LayoutControl;
class ColosseumPartySetScene : public GameScene {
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
    virtual bool touchBackPressed(); // 0x2d0
    virtual void confirmAnswerYes(int); // 0x350
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    ColosseumPartySetScene();
    ~ColosseumPartySetScene();
    void drawBtn();
    void drawThum();
    void colosseumPartySelectSceneMove();
    void setParam1(int, bool);
    void setParam2(int, int);
    void backScene();
    void setChangeConfirm(std::string, std::string, int);
    void* getSelectUnitList();
    void btnMSet(LayoutCache*, std::string, int, int, float);
    void setupMask(int, std::string, float, float, bool);
    // members
    bool m_338;
    char _p339[0x3];
    int m_33c;
    int m_340;
    char _p344[0x4];
    void* m_348;
    void* m_350;
    void* m_358;
    bool m_360;
};
