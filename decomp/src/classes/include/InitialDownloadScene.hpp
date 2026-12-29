#pragma once
// InitialDownloadScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ProgressBarEx;
class InitialDownloadScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneChange(); // 0x238
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void initSubHeader(); // 0x3d0
    InitialDownloadScene();
    ~InitialDownloadScene();
    void setParentScene(GameScene*);
    // members
    bool m_338;
    char _p339[0xf];
    void* m_348;
    char _p350[0x10];
    ProgressBarEx* m_360;
    int m_368;
    int m_36c;
    bool m_370;
    char _p371[0x3];
    int m_374;
    void* m_378;
    bool m_380;
    char _p381[0x7];
    void* m_388;
};
