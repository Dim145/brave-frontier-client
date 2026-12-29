#pragma once
// ReinforcementSelectScene2: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignFriendInfo;
class DungeonMst;
class FrontierGateMst;
class LayoutCache;
class LayoutControl;
class MissionMst;
class ReinforcementInfo;
class UserTrialFriendInfo;
class ReinforcementSelectScene2 : public GameScene {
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
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    ReinforcementSelectScene2();
    ~ReinforcementSelectScene2();
    void setFixedReinforcementList();
    void createFriendList();
    void setFilterBtn();
    void setFixedReinforcementList(int, bool);
    void setFriendList();
    void setReinforcementList();
    void setParams(DungeonMst*, MissionMst*, int);
    void setParamsSPChallenge(DungeonMst*, MissionMst*, int);
    void setParamsFrontierGate(DungeonMst*, MissionMst*, FrontierGateMst*, int);
    void setParamsFGPlus(DungeonMst*, MissionMst*, FrontierGateMst*, int);
    void setparamTrial(UserTrialFriendInfo*, int);
    void setparamCampaign(CampaignFriendInfo*, int);
    void nextScene(ReinforcementInfo*);
    void changeSortLabel();
    void updateFriendVisible();
    void createSummonerWeaponNameLayout(LayoutCache*);
    void createSummonerSphereIconLayout(LayoutCache*);
    void createSummonerSphereNameLayout(LayoutCache*);
    std::string getUnitCacheKey(std::string);
    void pushSortScene(int, int, int);
    void pushRemoveFilter(GameScene*, int);
    void changePage(int);
    // members
    int m_338;
    int m_33c;
    int m_340;
    char _p344[0x4];
    void* m_348;
    void* m_350;
    void* m_358;
    void* m_360;
    DungeonMst* m_368;
    MissionMst* m_370;
    int m_378;
    int m_37c;
    int m_380;
    char _p384[0x4];
    void* m_388;
    std::string m_390;
    bool m_3a8;
    char _p3a9[0x3];
    int m_3ac;
    int m_3b0;
    bool m_3b4;
    char _p3b5[0x3];
    void* m_3b8;
    void* m_3c0;
    int m_3c8;
    bool m_3cc;
    char _p3cd[0x3];
    int m_3d0;
    char _p3d4[0x4];
    void* m_3d8;
    void* m_3e0;
    void* m_3e8;
    bool m_3f0;
    char _p3f1[0x7];
    void* m_3f8;
    bool m_400;
    bool m_401;
    bool m_402;
};
