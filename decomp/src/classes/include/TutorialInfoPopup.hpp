#pragma once
// TutorialInfoPopup: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class TutorialInfoPopup : public GameScene {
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
    virtual bool checkConnectResult(); // 0x310
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    TutorialInfoPopup(int);
    ~TutorialInfoPopup();
    int getTotalPages();
    std::string getTypeString();
    void initScrollList();
    void setPage();
    void positionMark();
    void positionMarkPos();
    void updateArrow();
    void updateTitle();
    void onBackPressed();
    int getActivePageNum();
    std::string getMarkPoint(int, int);
    std::string getTitleName();
    // members
    bool m_338;
    char _p339[0x1f];
    float m_358;
    char _p35c[0x4];
    int m_360;
    int m_364;
    int m_368;
    char _p36c[0x4];
    void* m_370;
    ScrlObjectList* m_378;
    void* m_380;
    GameSprite* m_388;
    void* m_390;
    void* m_398;
};
