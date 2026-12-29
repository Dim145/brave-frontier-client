#pragma once
// UnitExSkillHaveListMixBaseScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <UnitExSkillHaveListBaseScene.hpp>
class LayoutControl;
class UserUnitInfo;
class UnitExSkillHaveListMixBaseScene : public UnitExSkillHaveListBaseScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void setCountBadge(); // 0x410
    UnitExSkillHaveListMixBaseScene();
    ~UnitExSkillHaveListMixBaseScene();
    bool selectCheck(UserUnitInfo*);
    bool mixStatusUpCheck(UserUnitInfo*);
    bool mixStatusLimitOverCheck(UserUnitInfo*);
    bool mixRareCheck(UserUnitInfo*);
    // members
};
