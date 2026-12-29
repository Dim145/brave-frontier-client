#pragma once
// CampaignPartyScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <CampaignSceneBase.hpp>
class CampaignMissionMst;
class GameSprite;
class LayoutControl;
class UserPartyDeck;
class UserPartyInfo;
class UserUnitInfo;
class CampaignPartyScene : public CampaignSceneBase {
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
    virtual bool checkConnectResult(); // 0x310
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void confirmAnswerDedicate(int); // 0x368
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    CampaignPartyScene();
    ~CampaignPartyScene();
    void setParam(CampaignMissionMst*);
    void copyActiveDeck();
    void checkDeck();
    void setLeader(UserPartyDeck*);
    void setLayout();
    void setPartyLayout();
    void* getEmptySprite(int);
    void* getReservedSprite(int);
    void* getLockSprite(int);
    void* getMaskSprite(int);
    void stepNextScene();
    void changeCase(int);
    void setMaskCaseSelect();
    void setMaskCaseChange();
    void setMaskCaseSort();
    bool touchBeganCaseSelect(cocos2d::CCTouch*, cocos2d::CCEvent*);
    bool touchBeganCaseChange(cocos2d::CCTouch*, cocos2d::CCEvent*);
    bool touchBeganCaseSort(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void checkEditRequest();
    bool checkEditDeck();
    void dummyClear();
    void* getUnitSprite(std::string);
    void* touchEndedCaseSelect(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void touchEndedCaseMoveChange(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void touchEndedCaseMoveSort(cocos2d::CCTouch*, cocos2d::CCEvent*);
    bool checkSpacePack(UserPartyDeck*);
    bool checkHaveLeader(UserPartyDeck*);
    int getVacancyDispNo(UserPartyDeck*);
    bool touchLongMyUnit(UserPartyDeck*, cocos2d::CCTouch*);
    bool touchLongGuestUnit(UserPartyDeck*, int, cocos2d::CCTouch*);
    void* getGuestUnitSprite(std::string);
    bool checkExitUserUnitInDeckNum1();
    bool checkExitUserUnitInDeck();
    void pushUnitDetailScene(int, UserUnitInfo*, int);
    void pushUnitDetailScene(int, UserUnitInfo*, int, int);
    void* getPartyUnitList(UserPartyDeck*, int);
    void* getFriendUnitInfo(int);
    // members
    bool m_344;
    char _p345[0x3];
    void* m_348;
    void* m_350;
    void* m_358;
    char _p360[0x8];
    int m_368;
    bool m_36c;
    bool m_36d;
    char _p36e[0x2];
    GameSprite* m_370;
    GameSprite* m_378;
    GameSprite* m_380;
    GameSprite* m_388;
    GameSprite* m_390;
    UserPartyInfo* m_398;
    UserPartyDeck* m_3a0;
    char _p3a8[0x18];
    float m_3c0;
    float m_3c4;
    CampaignMissionMst* m_3c8;
    int m_3d0;
    char _p3d4[0x8];
    bool m_3dc;
    bool m_3dd;
    char _p3de[0x2];
    void* m_3e0;
    void* m_3e8;
    void* m_3f0;
    char _p3f8[0x8];
};
