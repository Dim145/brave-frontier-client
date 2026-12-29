#pragma once
// UnitConfirmScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DungeonMst;
class LayoutControl;
class MissionMst;
class ReinforcementInfo;
class UnitStatusInfo;
class UnitConfirmScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void onBackPressedTutorial(); // 0x308
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    UnitConfirmScene();
    void setLayerID();
    ~UnitConfirmScene();
    void setStatusInfo();
    void setParams(GameScene*, UnitStatusInfo*, int);
    void setParams(DungeonMst*, MissionMst*, ReinforcementInfo*, int);
    void setParams(bool);
    int isGuestUnit(UnitStatusInfo*);
    int isUnkownUnit(UnitStatusInfo*);
    // members
    int m_338;
    int m_33c[4];
    char _p34c[0x4];
    DungeonMst* m_350;
    MissionMst* m_358;
    ReinforcementInfo* m_360;
    int m_368;
    bool m_36c;
    char _p36d[0x3];
    GameScene* m_370;
    UnitStatusInfo* m_378;
    int m_380;
    bool m_384;
};
