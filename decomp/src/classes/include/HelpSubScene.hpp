#pragma once
// HelpSubScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LayoutControl;
class HelpSubScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    HelpSubScene();
    ~HelpSubScene();
    void setHelp(int, bool);
    void setChallengFlg(int);
    void setTrialFlg(int);
    void setNewTrialFlg(int);
    void setRaidFlg(int);
    void setCampaignFlg(int);
    void setCampaignMissionFlg(int);
    void setLobiRecFlg(int);
    void setMultiMenuTopFlg(int);
    void setTourneyFlag();
    void setDailyTaskFlag(int);
    void setChallengeArenaFlag(int);
    void setParam(int);
    void setBackScene(int);
    void campaignBackMask();
    void* getHelpSubMstList();
    // members
    void* m_338;
    int m_340;
    int m_344;
    bool m_348;
    bool m_349;
    char _p34a[0x2];
    int m_34c;
    bool m_350;
    char _p351[0x3];
    int m_354;
    bool m_358;
    char _p359[0x3];
    int m_35c;
    bool m_360;
    char _p361[0x3];
    int m_364;
    bool m_368;
    char _p369[0x3];
    int m_36c;
    bool m_370;
    char _p371[0x3];
    int m_374;
    bool m_378;
    char _p379[0x3];
    int m_37c;
    bool m_380;
    char _p381[0x3];
    int m_384;
    int m_388;
    bool m_38c;
    bool m_38d;
    char _p38e[0x2];
    int m_390;
    bool m_394;
    char _p395[0x3];
    int m_398;
};
