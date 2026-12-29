#pragma once
// AutobattleSettingsScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameSprite;
class LayoutControl;
class ScrlObjectList;
class AutobattleSettingsScene : public GameScene {
public:
    virtual void onExit(); // 0x198
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x280
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void touchEnded2(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x290
    virtual void touchCancelled(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x298
    virtual bool touchBackPressed(); // 0x2d0
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    AutobattleSettingsScene();
    ~AutobattleSettingsScene();
    long long arrowAnimeSet(std::string, int, int, int, int);
    void positionMark();
    void positionMarkPos();
    std::string getMarkPoint(int, int);
    // members
    int m_338;
    int m_33c;
    int m_340;
    char _p344[0x4];
    GameSprite* m_348;
    void* m_350;
    ScrlObjectList* m_358;
    char _p360[0x18];
    float m_378;
    char _p37c[0x4];
    bool m_380;
    char _p381[0x3];
    int m_384;
    bool m_388;
    char _p389[0x7];
    void* m_390;
    void* m_398;
    void* m_3a0;
    char _p3a8[0x8];
    void* m_3b0;
    char _p3b8[0x8];
    void* m_3c0;
    char _p3c8[0x8];
    void* m_3d0;
    char _p3d8[0x8];
    void* m_3e0;
    char _p3e8[0x8];
    void* m_3f0;
    char _p3f8[0x8];
    void* m_400;
    char _p408[0x8];
    void* m_410;
    char _p418[0x8];
    void* m_420;
    char _p428[0x8];
    void* m_430;
    char _p438[0x8];
    void* m_440;
    char _p448[0x8];
    void* m_450;
    char _p458[0x8];
    void* m_460;
    char _p468[0x8];
    void* m_470;
    char _p478[0x8];
    void* m_480;
    char _p488[0x8];
    void* m_490;
    char _p498[0x8];
    void* m_4a0;
    char _p4a8[0x8];
    void* m_4b0;
    void* m_4b8;
};
