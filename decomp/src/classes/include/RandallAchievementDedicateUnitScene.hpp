#pragma once
// RandallAchievementDedicateUnitScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RandallAchievementDedicateUnitScene : public UnitListBaseScene {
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
    virtual bool touchBackPressed(); // 0x2d0
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void updateUnitVisible(int, bool); // 0x3f0
    virtual void sortUnitList(); // 0x3f8
    virtual void setUnitList(int, int); // 0x400
    RandallAchievementDedicateUnitScene();
    ~RandallAchievementDedicateUnitScene();
    void createSubjectMstList();
    int getMaxSellUnit();
    void setCountBadge();
    void setSellInfo();
    void setCountBadge(float, float, float, float, int);
    void clearCountBadge();
    void* checkFilterElgifDetail();
    void allUnitMskClear();
    void sellUnit();
    bool sellUnitRareCheck();
    bool sellUnitStatusUpCheck();
    bool sellUnitDoubleSphereCheck();
    void setSellUnitConfirm();
    bool sellUnitExSkillCheck();
    bool sellUnitNaviCheck();
    int checkPermitDedicate(UserUnitInfo*);
    void setSellUnit(UserUnitInfo*);
    void removeSellUnit(UserUnitInfo*);
    void createCanNotDedicateMessage(int);
    bool sellUnitDBBFuseCheck();
    void raidRoomFlag(int, bool);
    // members
    int m_3e8;
    int m_3ec;
    bool m_3f0;
    char _p3f1[0x7];
    void* m_3f8;
    void* m_400;
    char _p408[0x8];
    int m_410;
    short m_414;
    bool m_416;
    char _p417[0x1];
    void* m_418;
    bool m_420;
    char _p421[0x3];
    int m_424;
    bool m_428;
    bool m_429;
    char _p42a[0x6];
    void* m_430;
    void* m_438;
    void* m_440;
    void* m_448;
};
