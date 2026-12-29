#pragma once
// UnitDetailImageScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitMst;
class UnitDetailImageScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual void touchesBegan(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x2a0
    virtual void touchesMoved(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x2a8
    virtual void touchesEnded(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x2b0
    virtual void touchesCancelled(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x2c0
    virtual bool touchBackPressed(); // 0x2d0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    UnitDetailImageScene();
    void setLayerID();
    ~UnitDetailImageScene();
    void setUnitInfo();
    void setParam(UnitMst*, bool, int);
    void resetParams();
    GameSprite* getUnitSprite(UnitMst*, int, int, int);
    void animUnit(GameSprite*, std::vector<std::string, std::allocator<std::string > >, int, int, bool);
    void setPinch(cocos2d::CCPoint const&, cocos2d::CCPoint const&);
    void unitImgTypeChange();
    bool commnetTypeChange();
    long long millisecondNow();
    void unitImgUp();
    // members
    int m_338;
    int m_33c;
    int m_340;
    int m_344;
    int m_348;
    char _p34c[0x4];
    UnitMst* m_350;
    GameSprite* m_358;
    GameSprite* m_360;
    GameSprite* m_368;
    GameSprite* m_370;
    bool m_378;
    char _p379[0x3];
    int m_37c;
    int m_380;
    int m_384;
    bool m_388;
    bool m_389;
    char _p38a[0x2];
    int m_38c;
    bool m_390;
    bool m_391;
    bool m_392;
    bool m_393;
    bool m_394;
    bool m_395;
    bool m_396;
    char _p397[0x1];
    int m_398;
    float m_39c;
    float m_3a0;
    char _p3a4[0x4];
    cocos2d::CCPoint m_3a8;
    cocos2d::CCPoint m_3c8;
    int m_3e8;
    int m_3ec;
    long m_3f0;
    float m_3f8;
    float m_3fc;
    int m_400;
    bool m_404;
    char _p405[0x3];
    int m_408;
};
