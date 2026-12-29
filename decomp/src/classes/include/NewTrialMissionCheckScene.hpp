#pragma once
// NewTrialMissionCheckScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DungeonMst;
class FrontierGateMst;
class GameSprite;
class LayoutControl;
class MissionMst;
class ReinforcementInfo;
class ScrlObjectList;
class UserPartyDeck;
class UserUnitInfo;
class NewTrialMissionCheckScene : public GameScene {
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
    virtual void updateSlideOut(); // 0x338
    virtual void confirmAnswerYes(int); // 0x350
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    NewTrialMissionCheckScene();
    ~NewTrialMissionCheckScene();
    void slideInit();
    void setNotEntryUnitNum();
    void setPartyInfo2();
    void setItemInfo();
    void positionMark();
    void positionMarkPos();
    void resetSlideText();
    void setParams(DungeonMst*, MissionMst*, ReinforcementInfo*, int, bool);
    void setParams(DungeonMst*, MissionMst*, ReinforcementInfo*, int, bool, FrontierGateMst*);
    void callBack();
    int getScrollNumNewTrial();
    int getDeckMaxCount();
    bool isNewTrial();
    void arrowAnimeSet(std::string, int, int, int, int);
    std::string getUnitCacheKey(std::string);
    std::string getMarkPoint(int, int);
    void setPreparation();
    void touchLongMyUnit(UserPartyDeck*, int);
    void touchLongReinUnit(UserPartyDeck*);
    void pushUnitDetailScene(UserPartyDeck*, UserUnitInfo*, int, int);
    void* getFriendUnitInfo(int);
    void pushUnitDetailScene(UserPartyDeck*, UserUnitInfo*, bool, int, int, int, int);
    void pushUnitDetailScene(UserPartyDeck*, UserUnitInfo*);
    void pushUnitDetailScene(UserPartyDeck*, UserUnitInfo*, int);
    void* getPartyUnitList(UserPartyDeck*, int);
    void* getSubFriendList(int);
    int getScrollNumNewTrialExpectFriend();
    // members
    int m_338;
    char _p33c[0x4];
    DungeonMst* m_340;
    MissionMst* m_348;
    void* m_350;
    int m_358;
    char _p35c[0x4];
    ScrlObjectList* m_360;
    char _p368[0x18];
    float m_380;
    char _p384[0x4];
    bool m_388;
    bool m_389;
    char _p38a[0x2];
    int m_38c;
    bool m_390;
    char _p391[0x3];
    float m_394;
    float m_398;
    bool m_39c;
    char _p39d[0x3];
    GameSprite* m_3a0;
    int m_3a8;
    char _p3ac[0x4];
    bool m_3b0;
    char _p3b1[0x3];
    int m_3b4;
};
