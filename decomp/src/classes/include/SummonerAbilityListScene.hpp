#pragma once
// SummonerAbilityListScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerAbilityLevelMst;
class SummonerAbilityMst;
class SummonerAbilityListScene : public GameScene {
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
    virtual bool checkConnectResult(); // 0x310
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    SummonerAbilityListScene();
    ~SummonerAbilityListScene();
    void drawDel();
    void useLayerclear();
    void drawUP();
    void* getNextLevelMst(SummonerAbilityMst*);
    void skillGetDialog(SummonerAbilityMst*, SummonerAbilityLevelMst*);
    void setReleaseInfo(std::string);
    void setParamsMy(int, std::string);
    void setParamsFriend(int, std::string);
    void setParamsUnitDetail(int, std::string, bool);
    void getAbilityRequest();
    void drawUI();
    void drawList();
    void invisibleSprite();
    void* setBatchNode(std::string, int, std::string, std::string);
    int categoryFrameDraw(int, int, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*);
    void* getSummonerAbilityInfo(std::string);
    int abilityState(SummonerAbilityMst*);
    void setSprite(cocos2d::CCSpriteBatchNode*, std::string, std::string);
    void setFrameBtnIcon(int, int, int, int, int, std::string, SummonerAbilityLevelMst*, SummonerAbilityLevelMst*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*);
    void windowBar(int, int);
    void* getCategoryCount(int);
    void mask(int);
    void windowFrameSet(int);
    void* getNowLevelMst(SummonerAbilityMst*);
    bool haveSPCheck(SummonerAbilityLevelMst*);
    void skillDialogSp(SummonerAbilityLevelMst*);
    void* btnSet(float, float, std::string, std::string, int, int, float);
    void skillDialogErrSp(SummonerAbilityLevelMst*);
    void skillDialogErr();
    void listChangeBtnSet();
    void setBack();
    void setCategoryIcon(int, int, std::string, std::string, float, float, float);
    void setSprite(cocos2d::CCSpriteBatchNode*, std::string, std::string, cocos2d::CCRect);
    void* setBatchNode(std::string, int, std::string, std::string, bool);
    // members
    int m_338;
    bool m_33c;
    char _p33d[0x3];
    int m_340;
    int m_344;
    int m_348;
    int m_34c;
    int m_350;
    int m_354;
    int m_358;
    int m_35c;
    int m_360;
    bool m_364;
    char _p365[0x3];
    int m_368;
    char _p36c[0x4];
    std::string m_370;
    void* m_388;
    void* m_390;
    void* m_398;
    void* m_3a0;
    bool m_3a8;
    bool m_3a9;
    bool m_3aa;
    bool m_3ab;
};
