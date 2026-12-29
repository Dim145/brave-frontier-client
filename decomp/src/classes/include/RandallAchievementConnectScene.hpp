#pragma once
// RandallAchievementConnectScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BaseRequest;
class LayoutControl;
class RandallAchievementConnectScene : public GameScene {
public:
    class ConnectState;
    class ExitState;
    class ConnectState {
    public:
        virtual void enter(); // 0x0
        virtual void leave(); // 0x8
        virtual void updateEvent(); // 0x10
        // members
    };
    class ExitState {
    public:
        virtual void enter(); // 0x0
        virtual void leave(); // 0x8
        virtual void updateEvent(); // 0x10
        // members
        void* m_8;
    };
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual bool checkConnectResult(); // 0x310
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    RandallAchievementConnectScene();
    ~RandallAchievementConnectScene();
    void setParameter(BaseRequest*, char const*);
    // members
    void* m_338;
    bool m_340;
    char _p341[0x7];
    void* m_348;
    void* m_350;
    void* m_358;
    void* m_360;
    void* m_368;
    void* m_370;
    void* m_378;
    char _p380[0x8];
};
