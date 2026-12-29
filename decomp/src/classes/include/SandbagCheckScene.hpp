#pragma once
// SandbagCheckScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FriendInfo;
class GameSprite;
class LayoutControl;
class ScrlObjectList;
class UserPartyDeck;
class UserUnitInfo;
class SandbagCheckScene : public GameScene {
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
    virtual void updateSlideOut(); // 0x338
    virtual void confirmAnswerYes(int); // 0x350
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    SandbagCheckScene();
    ~SandbagCheckScene();
    void slideInit();
    void setPartyInfo2();
    void positionMark();
    void positionMarkPos();
    void resetSlideText();
    void setParams(FriendInfo*);
    void setParamUnitID(std::string);
    void backImg();
    void arrowAnimeSet(std::string, int, int, int, int);
    std::string getUnitCacheKey(std::string);
    std::string getMarkPoint(int, int);
    bool isOverlapMyUnit(int, int);
    void setPreparation();
    void pushUnitDetailScene(UserPartyDeck*, UserUnitInfo*, int);
    void* getFriendUnitInfo();
    void pushUnitDetailScene(UserPartyDeck*, UserUnitInfo*, int, int);
    void* getPartyUnitList(UserPartyDeck*);
    // members
    int m_338;
    char _p33c[0x4];
    void* m_340;
    bool m_348;
    char _p349[0x7];
    void* m_350;
    void* m_358;
    char _p360[0x8];
    ScrlObjectList* m_368;
    char _p370[0x18];
    float m_388;
    char _p38c[0x4];
    bool m_390;
    bool m_391;
    char _p392[0x6];
    void* m_398;
    bool m_3a0;
    char _p3a1[0x7];
    GameSprite* m_3a8;
    int m_3b0;
    bool m_3b4;
};
