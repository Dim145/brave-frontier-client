#pragma once
// FGPlusFormationScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ChallengeArenaFooterPopup;
class ChallengeArenaUnitPortraitList;
class FGPlusPartyDeckInfo;
class FrontierGateMst;
class LayoutControl;
class SpriteButton;
class FGPlusFormationScene : public GameScene {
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
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    FGPlusFormationScene();
    ~FGPlusFormationScene();
    void _initFooterPopup();
    void updatePartyDeckList();
    void _initPlayerMainSquadUI();
    void _initPlayerReserveSquadUI();
    void _initReserveSquadExtensionPanel();
    void updateSquadCost();
    void setPlayerMainPortrait(FGPlusPartyDeckInfo*);
    void checkFormation();
    void setParams(int);
    void _swapMainToReserveUnitOrder(int, int, bool);
    double _swapMainToEmptyUnitOrder(int, int, bool);
    void _removeMainPartyUnit(int, bool);
    bool isElementAllowed(int);
    void setPlayerReservePortrait(FGPlusPartyDeckInfo*, int);
    void setScrollableArea(bool, bool);
    void setEmptyMainPortrait(int, bool);
    void setEmptyReservePortrait(int, bool);
    void _slideOutFooterPopup();
    void _deselectSlot();
    void _swapMainToMainUnitOrder(int, int);
    void _selectSlot(int);
    void _swapReserveToEmptyUnitOrder(int, int);
    void _slideInFooterPopup(std::string const&, std::string const&, std::string const&, std::string const&);
    void setParamUseClientUserUnitInfo(bool);
    void setParamUpdatePartyDeckInfoList(bool);
    int checkHRReq();
    int checkActiveListTotalCost();
    int checkOmniPlusReq();
    int checkTotalCost();
    // members
    bool m_338;
    bool m_339;
    char _p33a[0x6];
    bool m_340;
    char _p341[0x7];
    void* m_348;
    void* m_350;
    int m_358;
    char _p35c[0x4];
    void* m_360;
    void* m_368;
    SpriteButton* m_370;
    SpriteButton* m_378;
    ChallengeArenaUnitPortraitList* m_380;
    ChallengeArenaUnitPortraitList* m_388;
    void* m_390;
    void* m_398;
    void* m_3a0;
    char _p3a8[0x28];
    void* m_3d0;
    short m_3d8;
    char _p3da[0x2];
    int m_3dc;
    bool m_3e0;
    char _p3e1[0x7];
    void* m_3e8;
    ChallengeArenaFooterPopup* m_3f0;
    FrontierGateMst* m_3f8;
    short m_400;
    bool m_402;
    char _p403[0x1];
    int m_404;
    int m_408;
    int m_40c;
    bool m_410;
    char _p411[0x7];
    void* m_418;
    void* m_420;
    char _p428[0x8];
};
