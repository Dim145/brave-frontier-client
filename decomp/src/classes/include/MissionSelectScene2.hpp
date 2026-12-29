#pragma once
// MissionSelectScene2: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LayoutControl;
class MissionMst;
class MissionSelectScene2 : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void onBackPressedTutorial(); // 0x308
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void confirmAnswerDedicate(int); // 0x368
    virtual void confirmAnswerVideo(int); // 0x370
    virtual void noticeOK(int); // 0x378
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void completeViewVideoAds(int, int); // 0x3e0
    MissionSelectScene2();
    ~MissionSelectScene2();
    void setMissionList();
    void* getMissionList();
    void setParams(DungeonMst*, int);
    void selectMission();
    void setMissionListForGod();
    void isSecretDungeon(MissionMst*);
    bool isLockDungeon(MissionMst*);
    bool isChallengeFixPt(MissionMst*);
    bool isMissionFixPt(MissionMst*);
    bool isDiscloseFixPt(MissionMst*);
    int getPossessionUnitCount(std::string);
    std::string getMissionFixPtFriend();
    bool startEventSet();
    // members
    int m_338;
    int m_33c;
    char _p340[0x4];
    int m_344;
    int m_348;
    char _p34c[0x4];
    DungeonMst* m_350;
    MissionMst* m_358;
    int m_360;
    bool m_364;
    bool m_365;
    bool m_366;
    char _p367[0x1];
    double m_368;
    char _p370[0x8];
    void* m_378;
    bool m_380;
    bool m_381;
    bool m_382;
    bool m_383;
    bool m_384;
};
