#pragma once
// UnitOmniEvoScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameSprite;
class LayoutControl;
class SpriteButton;
class StringLabelList;
class UnitMst;
class UnitOmniEvoRecipeMst;
class UserUnitInfo;
class UnitOmniEvoScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual bool touchBackPressed(); // 0x2d0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    UnitOmniEvoScene();
    ~UnitOmniEvoScene();
    void setLayout();
    void switchRecipeList(int);
    UnitOmniEvoRecipeMst* getTouchedMat(cocos2d::CCTouch*);
    void createInfoPopup(UnitOmniEvoRecipeMst*);
    void compileSelectedMaterial();
    bool checkIfEvolveOK();
    void setupUnitSpriteArea();
    void setupUnitStatsArea();
    void setupMatButtonArea();
    void setupMatArea();
    void setupBottomArea();
    bool checkIfSufficientMats(int);
    void setupMatArray(int);
    int getUnitTotalCount(std::string);
    int getItemTotalCount(std::string);
    int getDupUnitTotalCount();
    void updateBottomArea();
    // members
    std::string m_338;
    UserUnitInfo* m_350;
    UnitMst* m_358;
    int m_360;
    int m_364;
    char _p368[0x1];
    bool m_369;
    char _p36a[0x6];
    StringLabelList* m_370;
    StringLabelList* m_378;
    StringLabelList* m_380;
    SpriteButton* m_388;
    SpriteButton* m_390;
    SpriteButton* m_398;
    GameSprite* m_3a0;
    char _p3a8[0x10];
    bool m_3b8;
};
