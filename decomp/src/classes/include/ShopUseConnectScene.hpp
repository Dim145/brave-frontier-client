#pragma once
// ShopUseConnectScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ShopUseRequest;
class ShopUseConnectScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual bool checkConnectResult(); // 0x310
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    ShopUseConnectScene();
    ~ShopUseConnectScene();
    void setParam(int);
    void setRaidFlg(int);
    void setResultFlg(int);
    void setRequest(ShopUseRequest*);
    // members
    int m_338;
    bool m_33c;
    char _p33d[0x3];
    int m_340;
    bool m_344;
    char _p345[0x3];
    int m_348;
    char _p34c[0x4];
    void* m_350;
};
