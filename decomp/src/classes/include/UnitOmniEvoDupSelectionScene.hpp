#pragma once
class UserUnitInfoBase;
// UnitOmniEvoDupSelectionScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SpriteButton;
class UnitMst;
class LayoutControl;
class StringLabelList;
class UserUnitInfo;
class UnitOmniEvoDupSelectionScene : public UnitListBaseScene {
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
    virtual void messageEvent(std::string const&); // 0x390
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void updateUnitVisible(int, bool); // 0x3f0
    virtual void setUnitList(int, int); // 0x400
    UnitOmniEvoDupSelectionScene();
    ~UnitOmniEvoDupSelectionScene();
    void setCountBadge();
    void setInfoFrame();
    void setCountBadge(float, float, float, float, int);
    void clearCountBadge();
    void setUnitCountLabel();
    bool checkOmniBoostedUnits();
    void compileSelectedMaterial();
    void executeOmniBoost();
    int isUseElemUnit(UserUnitInfo*);
    bool containsElemList(UserUnitInfo*);
    void removeElemList(UserUnitInfo*);
    unsigned int getElemeCount();
    void addElemList(UserUnitInfo*);
    void createCanNotUseElemMessage(int);
    int getElemIndex(UserUnitInfo*);
    bool getMaskFlg(UserUnitInfo*);
    void sortUnitListNotParty();
    void* getElemUnit(int);
    void removeElemList(int);
    bool checkFilterElgifDetail();
    // members
    std::string m_3e8;
    UserUnitInfoBase* m_400;
    UnitMst* m_408;
    StringLabelList* m_410;
    SpriteButton* m_418;
    int m_420;
    bool m_424;
    char _p425[0x3];
    int m_428;
};
