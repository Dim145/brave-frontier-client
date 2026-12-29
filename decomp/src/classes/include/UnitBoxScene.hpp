#pragma once
// UnitBoxScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <UnitListBaseScene.hpp>
class RaidMissionMst;
class LayoutControl;
class UnitBoxScene : public UnitListBaseScene {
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
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void updateUnitVisible(int, bool); // 0x3f0
    virtual void setUnitList(int, int); // 0x400
    virtual bool isAddSummonerToUnitList(); // 0x408
    UnitBoxScene(int);
    ~UnitBoxScene();
    bool checkFilterElgifDetail();
    bool checkFilterExSkillDetail();
    void favUnitIconRenewal();
    void setParamsRaid(int);
    // members
    int m_3e8;
    bool m_3ec;
    char _p3ed[0x3];
    int m_3f0;
    char _p3f4[0x4];
    RaidMissionMst* m_3f8;
};
