#pragma once
// DailyLoginResultScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DailyLoginRewardsMst;
class LayoutControl;
class SuperAnimEx;
class DailyLoginResultScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    void setLayerID(int);
    DailyLoginResultScene() : GameScene(nullptr) {}
    ~DailyLoginResultScene();
    void setPrizeData();
    void endPrizeImage();
    long long createPrizeDrawInfo(DailyLoginRewardsMst*);
    // members
    int m_338;
    int m_33c;
    int m_340;
    char _p344[0x4];
    SuperAnimEx* m_348;
    SuperAnimEx* m_350;
    void* m_358;
    int m_360;
};
