#pragma once
// UnitMixBaseSelectScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LayoutControl;
class UserUnitInfo;
class UnitMixBaseSelectScene : public UnitListBaseScene {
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
    virtual void onBackPressedTutorial(); // 0x308
    virtual void messageEvent(std::string const&); // 0x390
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void sortUnitList(); // 0x3f8
    virtual void setUnitList(int, int); // 0x400
    UnitMixBaseSelectScene();
    ~UnitMixBaseSelectScene();
    bool checkFilterExSkillDetail();
    bool selectCheck(UserUnitInfo*);
    bool mixStatusUpCheck(UserUnitInfo*);
    bool mixStatusLimitOverCheck(UserUnitInfo*);
    bool mixRareCheck(UserUnitInfo*);
    // members
    bool m_3e8;
    bool m_3e9;
};
