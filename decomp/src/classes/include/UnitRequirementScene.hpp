#pragma once
// UnitRequirementScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitRequirementInfo;
class LayoutControl;
class UnitRequirementScene : public GameScene {
public:
    virtual ~UnitRequirementScene();
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    UnitRequirementScene();
    void setUnitsList();
    void setfakeReq();
    void setMissionID(std::string);
    // members
    int m_338;
    char _p33c[0x4];
    std::string m_340;
    void* m_358;
    void* m_360;
    cocos2d::CCMutableArray<UnitRequirementInfo*>* m_368;
    cocos2d::CCMutableArray<UnitRequirementInfo*>* m_370;
    cocos2d::CCMutableArray<UnitRequirementInfo*>* m_378;
};
