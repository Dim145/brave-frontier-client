#pragma once
// UnitEvoPlayScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SuperAnimEx;
class LayoutControl;
class ParticleAnime;
class UnitEvoInfo;
class UnitEvoPlayScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void onBackPressedTutorial(); // 0x308
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    UnitEvoPlayScene();
    ~UnitEvoPlayScene();
    void setBaseUnit();
    void setElemUnit();
    void getEvoUnit();
    std::string getUnitKey(int);
    void evoEndCircle();
    void playCutin();
    void setEvoUnit();
    void setEvoStatus();
    void cutinExit();
    SuperAnimEx* setMagicCircle(float, float, float, float);
    void getElemUnit();
    // members
    cocos2d::CCMutableArray<cocos2d::CCString*>* m_338;
    cocos2d::CCMutableArray<cocos2d::CCString*>* m_340;
    UnitEvoInfo* m_348;
    std::string m_350;
    int m_368;
    int m_36c;
    int m_370;
    char _p374[0x4];
    GameSprite* m_378;
    GameSprite* m_380;
    bool m_388;
    char _p389[0x7];
    GameSprite* m_390;
    ParticleAnime* m_398;
    SuperAnimEx* m_3a0;
    int m_3a8;
    char _p3ac[0x4];
    SuperAnimEx* m_3b0;
    int m_3b8;
    char _p3bc[0x4];
    SuperAnimEx* m_3c0;
    SuperAnimEx* m_3c8[5];
};
