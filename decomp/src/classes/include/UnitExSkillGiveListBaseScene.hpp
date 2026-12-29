#pragma once
// UnitExSkillGiveListBaseScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitInfo;
class UnitExSkillGiveListBaseScene : public UnitListBaseScene {
public:
    virtual void setLayoutControl(LayoutControl*) = 0; // 0x3b8
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual void updateEvent(); // 0x3a8
    virtual void initSubHeader(); // 0x3d0
    virtual void updateUnitVisible(int, bool); // 0x3f0
    virtual void setUnitList(int, int); // 0x400
    virtual void setCountBadge() = 0; // 0x410
    virtual bool getMaskFlg(int); // 0x418
    virtual int getMaxSellUnit() = 0; // 0x420
    UnitExSkillGiveListBaseScene();
    ~UnitExSkillGiveListBaseScene();
    void initialize(int, std::string);
    void initialize(int, std::string, bool);
    void resetUnitList();
    void setLineNum();
    void setScrlH();
    void setPageChangeButton(int, int, int);
    void setCountBadge(float, float, float, float, int);
    void clearCountBadge(int);
    void onSceneVisibleResetUnit();
    void onSceneVisibleResetParam();
    void onSceneVisibleResetScroll();
    void onSceneVisibleLoadUnit();
    void onSceneVisibleEnd();
    void createSkillText(UserUnitInfo*, int);
    void setupMask(int, std::string, float, float, bool);
    void setupRemoveFilterButton(int, int, int);
    void updateUnitVisible(int);
    int isUnitVisible(int);
    void removeSkillText(UserUnitInfo*);
    void setLineNum(int);
    void setupMask(int, std::string, float, float);
    int checkPermitSell(UserUnitInfo*);
    bool checkFilterElgifDetail();
    // members
    int m_3e8;
    int m_3ec;
    int m_3f0;
    char _p3f4[0xc];
    bool m_400;
    char _p401[0x3];
    int m_404;
};
