#pragma once
// UnitExSkillGiveListDedicateScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <UnitExSkillGiveListBaseScene.hpp>
class GameSprite;
class BaseScene;
class LayoutControl;
class UserUnitInfo;
class UserAchievementSubjectInfo;
class UnitExSkillGiveListDedicateScene : public UnitExSkillGiveListBaseScene {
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
    virtual void setCountBadge(); // 0x410
    virtual bool getMaskFlg(int); // 0x418
    virtual int getMaxSellUnit(); // 0x420
    UnitExSkillGiveListDedicateScene();
    ~UnitExSkillGiveListDedicateScene();
    void createSubjectMstList();
    void setSellInfo();
    void sellUnit();
    void createCanNotSellMessage(int);
    void removeSellUnit(UserUnitInfo*);
    void setSellUnit(UserUnitInfo*);
    void setInfoFrame();
    void raidRoomFlag(int, bool);
    // members
    int m_408;
    bool m_40c;
    char _p40d[0x3];
    int m_410;
    bool m_414;
    char _p415[0x3];
    std::vector<void*> m_418;
    UserAchievementSubjectInfo* m_430;
    cocos2d::CCMutableArray<UserUnitInfo*>* m_438;
    cocos2d::CCMutableArray<GameSprite*>* m_440;
    char _p448[0x8];
    bool m_450;
    char _p451[0x3];
    int m_454;
    bool m_458;
};
