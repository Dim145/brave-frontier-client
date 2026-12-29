#pragma once
// FGPlusMissionCheckScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ChallengeArenaUnitPortraitList;
class FGPlusPartyDeckInfo;
class LayoutControl;
class MissionMst;
class SpriteButton;
class UserUnitInfo;
class FGPlusMissionCheckScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x280
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual bool touchBackPressed(); // 0x2d0
    virtual bool checkConnectResult(); // 0x310
    virtual void confirmAnswerYes(int); // 0x350
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    FGPlusMissionCheckScene();
    ~FGPlusMissionCheckScene();
    void updatePartyDeckInfo();
    void checkAllUnitElementRestriction();
    void setupLayout();
    int isElementAllowed(int);
    void drawUnitPortrait(FGPlusPartyDeckInfo*, int);
    void setSupportInfo();
    void setupAllUnitsRestrictedPopup();
    void removeAllUnitsRestrictedPopup();
    void setPreparation();
    void exitMission();
    void removeScrollingText();
    void touchLongMyUnit(int);
    void touchLongReinforcement();
    void pushUnitDetailScene(UserUnitInfo*, int);
    void pushUnitDetailScene(UserUnitInfo*, bool, int, int);
    void pushUnitDetailScene(UserUnitInfo*);
    void checkUnitRequirement();
    // members
    void* m_338;
    MissionMst* m_340;
    void* m_348;
    void* m_350;
    void* m_358;
    SpriteButton* m_360;
    void* m_368;
    void* m_370;
    ChallengeArenaUnitPortraitList* m_378;
    bool m_380;
    bool m_381;
    char _p382[0x1];
    bool m_383;
    bool m_384;
};
