#pragma once
// NewTrialFriendSelectScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LayoutCache;
class LayoutControl;
class NewTrialFriendSelectScene : public GameScene {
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
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    NewTrialFriendSelectScene();
    ~NewTrialFriendSelectScene();
    void setFriendList();
    void createSelectList();
    void setSelectMark();
    void setSelectInfo();
    void setParam(int);
    void setSelectMode(int);
    void changeSortLabel();
    void setFilterBtn();
    void updateFriendVisible();
    void createSummonerWeaponNameLayout(LayoutCache*);
    void createSummonerSphereIconLayout(LayoutCache*);
    void createSummonerSphereNameLayout(LayoutCache*);
    void* decideFriendList();
    void pushSortScene(int, int, int);
    void pushRemoveFilter(GameScene*, int);
    void changePage(int);
    void clearSelectMark();
    void addSelectMark(float, float, float, float, int);
    void addCannnotSelectMark(float, float, float, float, int, int);
    // members
    int m_338;
    char _p33c[0x4];
    void* m_340;
    void* m_348;
    void* m_350;
    char _p358[0x8];
    void* m_360;
    void* m_368;
    void* m_370;
    int m_378;
    bool m_37c;
    char _p37d[0x3];
    int m_380;
    int m_384;
    int m_388;
    int m_38c;
    bool m_390;
    char _p391[0x7];
    std::string m_398;
};
