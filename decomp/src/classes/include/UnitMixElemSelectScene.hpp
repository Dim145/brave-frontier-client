#pragma once
// UnitMixElemSelectScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SpriteButton;
class UserUnitInfo;
class UnitMixElemSelectScene : public UnitListBaseScene {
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
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void messageEvent(std::string const&); // 0x390
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void updateUnitVisible(int, bool); // 0x3f0
    virtual void setUnitList(int, int); // 0x400
    UnitMixElemSelectScene();
    ~UnitMixElemSelectScene();
    void sortUnitListNotParty();
    void checkMixAllSelectFlg();
    void setCountBadge();
    void setCountBadge(float, float, float, float, int);
    void clearCountBadge();
    bool checkFilterElgifDetail();
    void setInfoFrame();
    void updateClearBtn();
    void setMixInfo();
    int getMixPrice();
    int getMixExp();
    int isUseElemUnit(UserUnitInfo*);
    unsigned int getElemeCount();
    bool checkElemUnit(UserUnitInfo*, bool);
    void createCanNotUseElemMessage(int);
    bool checkElemUnit(UserUnitInfo*);
    bool containsElemList(UserUnitInfo*);
    void addElemList(UserUnitInfo*);
    void removeElemList(UserUnitInfo*);
    int getElemIndex(UserUnitInfo*);
    int getMaskFlg(UserUnitInfo*);
    bool mixStatusUpCheck(UserUnitInfo*);
    bool mixLimitoverUnitCheck(UserUnitInfo*);
    bool mixDoubleSphereCheck(UserUnitInfo*);
    bool mixExtraSkillGiveCheck(UserUnitInfo*);
    bool mixExtraSkillAbsCheck(UserUnitInfo*);
    bool mixStatusLimitOverCheck(int, int, int, int);
    void* getElemUnit(int);
    void removeElemList(int);
    // members
    bool m_3e8;
    char _p3e9[0x3];
    int m_3ec;
    int m_3f0;
    char _p3f4[0x4];
    SpriteButton* m_3f8;
    SpriteButton* m_400;
    UserUnitInfo* m_408;
    char _p410[0x8];
    UserUnitInfo* m_418;
    bool m_420;
    char _p421[0x3];
    int m_424;
    int m_428;
    bool m_42c;
    char _p42d[0x3];
    int m_430;
    int m_434;
    int m_438;
};
