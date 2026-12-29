#pragma once
// PartyEditTopScene2: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SuperAnimEx;
class CampaignMissionMst;
class ColosseumClassInfo;
class DungeonMst;
class EdgeAnime;
class FriendInfo;
class GameSprite;
class LayoutControl;
class MissionMst;
class ReinforcementInfo;
class ScrlObjectList;
class SpriteButton;
class StringLabelList;
class UserPartyDeck;
class UserUnitInfo;
class PartyEditTopScene2 : public GameScene {
public:
    virtual void onExit(); // 0x198
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneChange(); // 0x238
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
    virtual void noticeOK(int); // 0x378
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    PartyEditTopScene2();
    void moveDataInit();
    ~PartyEditTopScene2();
    void removeUnitAnime();
    void setParams(DungeonMst*, MissionMst*, ReinforcementInfo*, int);
    void setParams(bool);
    void setParamsMulti(int);
    void setParamsChallenge();
    void setParamsChallengeCheck(DungeonMst*, MissionMst*, ReinforcementInfo*, int);
    void setParamsSPChallenge();
    void setParamsFrontierGate();
    void setParamsFGPlus();
    void setParamsColosseum(int, int, int, bool);
    void setParamsRaid(int);
    void setParamsVortexArena();
    void setParamTrial(int, int);
    void setParamNewTrial(int, int);
    void setParamCampaign(int, int, CampaignMissionMst*);
    void setParamsBack(int);
    void setParamsGuildRaid(int, int);
    void setParamsSandbag(FriendInfo*, std::string, int);
    int saveActiveDeckNum();
    void setLayerSlideEnable();
    void setPartyDeck(int);
    void setPartyCost();
    void setPartyCostCampaign();
    void resetSlideText();
    void positionMark();
    void positionMarkPos();
    void* addImg(std::string, int, int, int, float, int);
    void setColosseumBtn();
    bool colosseumSettingCheck();
    void createPopupLsf();
    void colosseumFormationMove();
    void colosseumGivingMove();
    void ColosseumPartySetSceneMove();
    bool isLoadFinished(int);
    std::string getDeckCacheKey(int);
    void setLeaderSkillName(UserPartyDeck*);
    void setLeaderSkillDesc(UserPartyDeck*);
    std::string getUnitLayoutKey(int);
    cocos2d::CCPoint imgSize(std::string, bool);
    int getCircleTouchTag(int, int);
    void formationIcon(int, int, int, int, std::string);
    void setMultiIcon(int, int, int, int);
    void setUnitAnime(int, UserPartyDeck*);
    void partyName(int, int);
    void setUnitStatus(int, UserPartyDeck*, int);
    void setPartyCost(int, UserPartyDeck*, int);
    void colosseumSettingDraw(int, int);
    bool updatePopUpLsf();
    int getActiveDeckNum();
    void hidePopupLsf();
    void showPopupLsf();
    void setSlideText(StringLabelList*, bool);
    void setSlideTextForMulti(std::vector<StringLabelList*, std::allocator<StringLabelList*> >*, bool);
    std::string getUnitAnimeCacheKey(int, int, std::string);
    int getUnitTouchTag(int, int);
    void setReservedIcon(UserPartyDeck*, int);
    void setNotEditIcon(UserPartyDeck*, int);
    void setLeaderIcon(UserPartyDeck*, int);
    void setGuestKeyIcon(UserPartyDeck*, int);
    int fontHalfLen(std::string, int);
    GameSprite* setUnitStatusLabel(cocos2d::CCSpriteBatchNode*, cocos2d::CCRect);
    void setElement(UserUnitInfo*, cocos2d::CCSpriteBatchNode*, int, int);
    void setUnitStatusEasy(int, int, int, int, int, UserUnitInfo*);
    void statusDrawChange(bool);
    void setUnitStatusEasy(int, int, int, int, int, std::string, std::string, int, UserUnitInfo*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*);
    void statusDrawChange(bool, bool);
    int getDeckLayerID(UserPartyDeck*);
    void setLeaderChangeBtn(bool);
    cocos2d::CCPoint getMarkPoint(int, int);
    void* addImg(std::string, int, int, int, float);
    void deckAnimDel(int);
    void removeDeck(int);
    void deckAgainSet();
    void changeCase(int, bool);
    int getBeforeDeckNum(int);
    int getNextDeckNum(int);
    void saveActiveDeckNumSet(int);
    void updateArrow();
    void leaderChangeAnim();
    bool colosseumLaterCheckMove();
    void* getPartyEditScrlPage(int);
    bool isLoadFinished();
    void changeCase(int);
    void organizeMaskOff();
    void organizeMaskOn();
    bool moveBackScene();
    bool checkReinforcementDeckSameUnit();
    bool colosseumPartyDeckCheck();
    bool checkReinforcementDeckOverlap();
    void setClip();
    bool moveDummyUnitSet(cocos2d::CCTouch*, UserPartyDeck*, int);
    void* getPartyUnitList(UserPartyDeck*);
    void* getMultiPartyUnitList(UserPartyDeck*);
    int deckDataChange(cocos2d::CCTouch*);
    void newTrialFriendSelectMove();
    void removeStatusIndex(cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>*, int);
    // members
    int m_338;
    char _p33c[0x4];
    ScrlObjectList* m_340;
    cocos2d::CCPoint m_348;
    SpriteButton* m_368;
    SpriteButton* m_370;
    bool m_378;
    char _p379[0x7];
    cocos2d::CCMutableArray<EdgeAnime*>* m_380;
    cocos2d::CCMutableArray<UserPartyDeck*>* m_388;
    DungeonMst* m_390;
    MissionMst* m_398;
    ReinforcementInfo* m_3a0;
    FriendInfo* m_3a8;
    int m_3b0;
    bool m_3b4;
    bool m_3b5;
    bool m_3b6;
    bool m_3b7;
    bool m_3b8;
    char _p3b9[0x3];
    int m_3bc;
    bool m_3c0;
    bool m_3c1;
    char _p3c2[0x6];
    bool m_3c8;
    char _p3c9[0x3];
    int m_3cc;
    CampaignMissionMst* m_3d0;
    int m_3d8;
    int m_3dc;
    SuperAnimEx* m_3e0;
    SuperAnimEx* m_3e8;
    bool m_3f0;
    char _p3f1[0x7];
    int m_3f8;
    bool m_3fc;
    bool m_3fd;
    char _p3fe[0x2];
    cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>* m_400;
    cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>* m_408;
    cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>* m_410;
    cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>* m_418;
    cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>* m_420;
    cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>* m_428;
    cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>* m_430;
    cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>* m_438;
    cocos2d::CCSpriteBatchNode* m_440;
    GameSprite* m_448;
    int m_450;
    char _p454[0x4];
    EdgeAnime* m_458;
    std::string m_460;
    char _p478[0x8];
    cocos2d::CCPoint m_480;
    cocos2d::CCPoint m_4a0;
    cocos2d::CCPoint m_4c0;
    cocos2d::CCSprite* m_4e0;
    int m_4e8;
    int m_4ec;
    int m_4f0;
    int m_4f4;
    bool m_4f8;
    char _p4f9[0x3];
    int m_4fc;
    int m_500;
    int m_504;
    bool m_508;
    bool m_509;
    bool m_50a;
    char _p50b[0x1];
    int m_50c;
    bool m_510;
    bool m_511;
    bool m_512;
    char _p513[0x1];
    int m_514;
    std::vector<int> m_518;
    int m_530;
    int m_534;
    int m_538;
    int m_53c;
    bool m_540;
    char _p541[0x7];
    void* m_548;
    ColosseumClassInfo* m_550;
    bool m_558;
    bool m_559;
    bool m_55a;
    char _p55b[0x5];
    std::string m_560;
    bool m_578;
    char _p579[0x3];
    int m_57c;
    bool m_580;
    bool m_581;
    bool m_582;
    bool m_583;
    int m_584;
    bool m_588;
    char _p589[0x3];
    int m_58c;
    bool m_590;
};
