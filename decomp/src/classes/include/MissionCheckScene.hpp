#pragma once
// MissionCheckScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignMissionMst;
class DungeonMst;
class FrontierGateMst;
class GameSprite;
class LayoutControl;
class MissionMst;
class ReinforcementInfo;
class ScrlObjectList;
class SpriteButton;
class UserPartyDeck;
class UserUnitInfo;
class MissionCheckScene : public GameScene {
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
    virtual void onBackPressedTutorial(); // 0x308
    virtual void updateSlideOut(); // 0x338
    virtual void confirmAnswerYes(int); // 0x350
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    MissionCheckScene();
    ~MissionCheckScene();
    bool isFrogate();
    bool challengCheck();
    bool spChallengCheck();
    bool isCampaign();
    bool isMissionFixPt();
    std::string getMissionFixPt();
    bool isTrial();
    bool isDiscloseFixPt();
    bool isChallengeFixPt();
    void challengeFixPtSet();
    void missionFixPtSet();
    void slideInit();
    void setEventTokenInfo();
    void setPartyInfo2();
    void setSupportInfo();
    void setItemInfo();
    void positionMark();
    void positionMarkPos();
    void resetSlideText();
    int checkUnitRequirement();
    void setParams(DungeonMst*, MissionMst*, ReinforcementInfo*, int, bool);
    void setParams(DungeonMst*, MissionMst*, ReinforcementInfo*, int, bool, FrontierGateMst*);
    void setCampaignParams(DungeonMst*, CampaignMissionMst*, ReinforcementInfo*, int, bool);
    void callBack();
    int getDeckMaxCount();
    void updateEventTokenLabel();
    bool isGateFixPt();
    std::string getChallengeFixPtFriend();
    std::string getMissionFixPtFriend();
    bool isNormalQuestGuestExist();
    void arrowAnimeSet(std::string, int, int, int, int);
    std::string getUnitCacheKey(std::string);
    std::string getMarkPoint(int, int);
    void challengeItemScene(bool);
    void spChallengeItemScene(bool);
    void setPreparation();
    void touchLongMyUnit(UserPartyDeck*, int);
    void touchLongReinUnit(UserPartyDeck*);
    void pushUnitDetailScene(UserPartyDeck*, UserUnitInfo*, int);
    void pushUnitDetailScene(UserPartyDeck*, UserUnitInfo*);
    void pushUnitDetailScene(UserPartyDeck*, UserUnitInfo*, bool, int, int);
    void* getFriendUnitInfo(UserPartyDeck*);
    void* getPartyUnitList(UserPartyDeck*);
    void isNormalQuestFriendBlank();
    std::string getChallengeFixPt();
    // members
    int m_338;
    char _p33c[0x4];
    DungeonMst* m_340;
    MissionMst* m_348;
    void* m_350;
    CampaignMissionMst* m_358;
    ReinforcementInfo* m_360;
    int m_368;
    char _p36c[0x4];
    ScrlObjectList* m_370;
    char _p378[0x18];
    float m_390;
    char _p394[0x4];
    bool m_398;
    bool m_399;
    char _p39a[0x2];
    int m_39c;
    bool m_3a0;
    char _p3a1[0x3];
    float m_3a4;
    float m_3a8;
    bool m_3ac;
    char _p3ad[0x3];
    GameSprite* m_3b0;
    int m_3b8;
    char _p3bc[0x4];
    bool m_3c0;
    char _p3c1[0x7];
    SpriteButton* m_3c8;
    SpriteButton* m_3d0;
    SpriteButton* m_3d8;
    UserPartyDeck* m_3e0;
    UserPartyDeck* m_3e8;
    bool m_3f0;
    char _p3f1[0x7];
    void* m_3f8;
    void* m_400;
    void* m_408;
    bool m_410;
};
