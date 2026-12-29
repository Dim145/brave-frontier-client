#pragma once
// UnitDetailCommentScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameSprite;
class LayoutControl;
class UnitMst;
class UserUnitInfo;
class UnitDetailCommentScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    UnitDetailCommentScene();
    void setLayerID();
    ~UnitDetailCommentScene();
    void setUnitInfo();
    void setIsFixGacha(bool);
    void setParamSummon(UserUnitInfo*, bool, int);
    void setParamSummonList(UserUnitInfo*, int);
    void setParamMissionResult(UserUnitInfo*, int);
    void setParamUnitEvoResult(UserUnitInfo*, int, bool);
    void setParamUnitEvoResult(UserUnitInfo*, int, bool, bool);
    GameSprite* getUnitSprite(UnitMst*, int, int);
    void animUnit(GameSprite*, std::vector<std::string, std::allocator<std::string > >, int, int, bool);
    bool ignoreDetailsDisplay(bool);
    void setChallengeArenaFlg(int);
    // members
    int m_338;
    int m_33c;
    int m_340;
    int m_344;
    UserUnitInfo* m_348;
    GameSprite* m_350;
    GameSprite* m_358;
    GameSprite* m_360;
    GameSprite* m_368;
    bool m_370;
    char _p371[0x3];
    int m_374;
    int m_378;
    int m_37c;
    bool m_380;
    bool m_381;
    bool m_382;
    char _p383[0x1];
    int m_384;
    bool m_388;
    bool m_389;
    char _p38a[0x2];
    int m_38c;
    bool m_390;
    bool m_391;
    bool m_392;
    char _p393[0x1];
    int m_394;
};
