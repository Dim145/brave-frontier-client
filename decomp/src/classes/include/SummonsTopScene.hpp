#pragma once
// SummonsTopScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ScrlObjectList;
class SummonsTopScene : public GameScene {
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
    virtual void onBackPressedTutorial(); // 0x308
    virtual bool checkConnectResult(); // 0x310
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void confirmAnswerDedicate(int); // 0x368
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void onScrollEnded(); // 0x3f0
    SummonsTopScene();
    ~SummonsTopScene();
    void setSummonsInfo();
    void updateSummonBadge();
    void setParams(std::string);
    void setRefreshFlg(bool);
    void setListScrlX(float);
    void setChallengeArenaFlg(int);
    void onGachaBonusGateTimeoutCallback(cocos2d::CCObject*);
    bool autoScrollToTargetGate();
    void autoScrollToBonusGate();
    void* getGachaInfoList();
    // members
    void* m_338;
    bool m_340;
    char _p341[0x7];
    void* m_348;
    void* m_350;
    ScrlObjectList* m_358;
    char _p360[0x18];
    float m_378;
    char _p37c[0x4];
    bool m_380;
    char _p381[0x7];
    bool m_388;
    char _p389[0xf];
    void* m_398;
    bool m_3a0;
    char _p3a1[0xf];
    void* m_3b0;
    bool m_3b8;
    bool m_3b9;
    char _p3ba[0x2];
    int m_3bc;
    bool m_3c0;
    char _p3c1[0x3];
    int m_3c4;
    bool m_3c8;
    char _p3c9[0x3];
    int m_3cc;
    bool m_3d0;
    char _p3d1[0x7];
    void* m_3d8;
    bool m_3e0;
    char _p3e1[0x7];
    bool m_3e8;
    char _p3e9[0x7];
    void* m_3f0;
    void* m_3f8;
};
