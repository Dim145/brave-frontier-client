#pragma once
// DailyLoginScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SpriteButton;
class StringLabelList;
class DailyLoginScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void completeViewVideoAds(int, int); // 0x3e0
    DailyLoginScene();
    ~DailyLoginScene();
    void setMainWindow();
    void setupSpinWheel();
    void setupSpinWheelRewards();
    void wheelSpin();
    void wheelStopCallback();
    void setWinWidth(float);
    void setWinHeight(float);
    GameSprite* getThumbnail(int, std::string);
    GameSprite* getFrame(int, std::string);
    std::string getName(int, std::string);
    std::string getCountLabel(int, std::string, int);
    bool isBetween(float, float, float);
    void setEnteredFromShortcut(bool);
    // members
    float m_338;
    float m_33c;
    int m_340;
    char _p344[0x14];
    int m_358;
    char _p35c[0x24];
    GameSprite* m_380;
    SpriteButton* m_388;
    SpriteButton* m_390;
    StringLabelList* m_398;
    int m_3a0;
    char _p3a4[0x4];
    StringLabelList* m_3a8;
    StringLabelList* m_3b0;
    std::map<int, float> m_3b8;
    bool m_3d0;
    char _p3d1[0x3];
    float m_3d4;
    float m_3d8;
    float m_3dc;
};
