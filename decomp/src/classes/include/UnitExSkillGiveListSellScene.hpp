#pragma once
// UnitExSkillGiveListSellScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LayoutControl;
class SpriteButton;
class UserUnitInfo;
class UnitExSkillGiveListSellScene : public UnitExSkillGiveListBaseScene {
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
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void setCountBadge(); // 0x410
    virtual bool getMaskFlg(int); // 0x418
    virtual int getMaxSellUnit(); // 0x420
    UnitExSkillGiveListSellScene();
    ~UnitExSkillGiveListSellScene();
    void updateClearBtn();
    void setSellInfo();
    static void createConnectRequestList();
    void setInfoFrame();
    bool sellUnitRareCheck();
    void setSellUnitConfirm();
    void updateZellDisplay();
    void allUnitMskClear();
    void setSellListMax();
    void createCanNotSellMessage(int);
    void removeSellUnit(UserUnitInfo*);
    void setSellUnit(UserUnitInfo*);
    void sellUnit();
    // members
    int m_408;
    int m_40c;
    bool m_410;
    char _p411[0x7];
    cocos2d::CCMutableArray<UserUnitInfo*>* m_418;
    char _p420[0x8];
    SpriteButton* m_428;
    SpriteButton* m_430;
    int m_438;
};
