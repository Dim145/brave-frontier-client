#pragma once
// NewTrialPartyEditScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameScene;
class BattleManager;
class BattleUnit;
class GameSprite;
class LayoutControl;
class LeaderSkillMst;
class PlayerParty;
class PlayerUnit;
class SpriteButton;
class NewTrialPartyEditScene : public GameScene {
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
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    NewTrialPartyEditScene();
    ~NewTrialPartyEditScene();
    void createDidpUnitList();
    void setDefaultTab();
    void updateTab();
    void updatePage(int);
    int getPageMax();
    void setPageMark();
    void setArrowVisible();
    void setNotSummonImage();
    void isLeaderChange();
    void isFrinedChange();
    void setFriendIcon();
    bool checkMoveUnitCurrentToReserved(PlayerUnit*);
    void setChangeUnitAnime(PlayerUnit*);
    int getEmptyPosition();
    void changeTab(int);
    void updatePageMark();
    void setUnitMask();
    void* getDispUnit(int, int);
    void changeUnitParty(PlayerParty*, PlayerUnit*, PlayerUnit*);
    void changeSubUnit(PlayerUnit*, PlayerUnit*);
    void* getDispUnitList(int);
    void updateDidpUnitList();
    void setPageMarkOff();
    std::string getMarkPoint(int);
    void setLeaderSkillDesc(LeaderSkillMst*);
    void* getReserveFriendList();
    void* getReserveUnitList();
    bool isChangeEnable(PlayerUnit*);
    // members
    GameSprite* m_338;
    BattleUnit* m_340;
    BattleManager* m_348;
    GameSprite* m_350;
    void* m_358;
    void* m_360;
    void* m_368;
    void* m_370;
    int m_378;
    char _p37c[0x4];
    int m_380;
    int m_384;
    bool m_388;
    bool m_389;
    char _p38a[0x2];
    int m_38c;
    bool m_390;
    char _p391[0x3];
    int m_394;
    int m_398;
    char _p39c[0x4];
    void* m_3a0;
    void* m_3a8;
    void* m_3b0;
    SpriteButton* m_3b8;
    GameScene* m_3c0;
    void* m_3c8;
    void* m_3d0;
    int m_3d8;
    bool m_3dc;
    char _p3dd[0x3];
    int m_3e0;
    char _p3e4[0x1c];
    float m_400;
    float m_404;
};
