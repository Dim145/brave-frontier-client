#pragma once
// PartyEditListScene2: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BasePartyInfoList;
class CampaignMissionMst;
class DungeonMst;
class FriendInfo;
class LayoutControl;
class MissionMst;
class MultiMissionMst;
class ReinforcementInfo;
class UserPartyDeck;
class UserUnitInfo;
class PartyEditListScene2 : public UnitListBaseScene {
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
    virtual void sortUnitList(); // 0x3f8
    virtual void setUnitList(int, int); // 0x400
    PartyEditListScene2();
    ~PartyEditListScene2();
    int saveActiveDeckNum();
    void setTickerMessage();
    void setParams(DungeonMst*, MissionMst*, ReinforcementInfo*, int);
    void setPartyDeck(UserPartyDeck*);
    void setParams(bool);
    void setParamsChallenge();
    void setParamsSPChallenge();
    void setParamsFrontierGate(bool);
    void setParamsFGPlus(bool, MissionMst*);
    void setParamsSandbag(bool);
    void setParamsSandbag(bool, FriendInfo*, std::string);
    void setParamsTrial(int, int);
    void setParamsNewTrial(int, int);
    void setParamsColosseum(int, int, int);
    void setParamsCampaign(int, int, CampaignMissionMst*);
    void setParamsRaid(int);
    void setParamsGuildRaid(int, int);
    void setParamsMulti(MultiMissionMst*, int, std::string const&);
    void setParamsVortexArena();
    void setParamsBack(int);
    void setParamsFriend(FriendInfo*);
    void changeNextScene();
    void requestConnect();
    bool isEntryChange(UserUnitInfo*);
    bool isUnitChange(UserUnitInfo*);
    void exchangeUnit(UserUnitInfo*);
    int setupRemoveUnitButton(float, float, float, float);
    bool isEntrySetUnitChange(cocos2d::CCMutableArray<UserUnitInfo*>*);
    bool checkExitUserUnitInDeckNum1();
    void setLineNum();
    // members
    DungeonMst* m_3e8;
    void* m_3f0;
    void* m_3f8;
    FriendInfo* m_400;
    int m_408;
    bool m_40c;
    bool m_40d;
    bool m_40e;
    bool m_40f;
    bool m_410;
    bool m_411;
    bool m_412;
    bool m_413;
    char _p414[0x4];
    std::string m_418;
    bool m_430;
    bool m_431;
    bool m_432;
    char _p433[0x1];
    int m_434;
    int m_438;
    bool m_43c;
    char _p43d[0x3];
    int m_440;
    char _p444[0x4];
    void* m_448;
    int m_450;
    char _p454[0x4];
    void* m_458;
    bool m_460;
    char _p461[0x7];
    BasePartyInfoList* m_468;
    int m_470;
    bool m_474;
    char _p475[0x3];
    int m_478;
    int m_47c;
    int m_480;
    bool m_484;
    char _p485[0x3];
    int m_488;
    bool m_48c;
    char _p48d[0x3];
    int m_490;
    char _p494[0x4];
    std::string m_498;
    MultiMissionMst* m_4b0;
    int m_4b8;
    int m_4bc;
    bool m_4c0;
    bool m_4c1;
    bool m_4c2;
    char _p4c3[0x1];
    int m_4c4;
    bool m_4c8;
    bool m_4c9;
    char _p4ca[0x6];
    void* m_4d0;
};
