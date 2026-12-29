#pragma once
// UnitDetailUserUnitScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserSummonerArmsInfo;
class SpriteButton;
class BitmapLabel;
class GameSprite;
class HomeScene2;
class LayoutCache;
class LayoutControl;
class NewTrialPartySetScene;
class StringLabelList;
class UnitStatusInfo;
class UserUnitInfo;
class UnitDetailUserUnitScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x280
    virtual void touchEnded2(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x290
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual bool touchBackPressed(); // 0x2d0
    virtual void* getNode(int); // 0x2e0
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void resumeEvent(); // 0x3b0
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void* getSendUnitList() const; // 0x3f0
    virtual void setSendUnitList(cocos2d::CCMutableArray<UserUnitInfo*>*); // 0x3f8
    UnitDetailUserUnitScene();
    void setLayerID();
    ~UnitDetailUserUnitScene();
    void setStatusInfo();
    void setParamsChallenge(GameScene*, UnitStatusInfo*, int, int);
    void setParams(GameScene*, UnitStatusInfo*, int, int);
    void setParamsSPChallenge(GameScene*, UnitStatusInfo*, int, int);
    void setParamsRaid(GameScene*, UnitStatusInfo*, int, int);
    void setParamsFrontierGate(GameScene*, UserUnitInfo*, UnitStatusInfo*, int, int);
    void updateFrontierGateSummonerInfo(UserUnitInfo*);
    void setParamsChallengeArena(GameScene*, UnitStatusInfo*, int, int, int);
    void setStatusFlgNext(int);
    void setNeedHeader(bool);
    void setLowerLayerVisible(bool);
    void setParamPartyEdit(bool);
    void drawRenewal();
    void setExtUnitFlg(std::string);
    bool isGuestUnit(UnitStatusInfo*);
    int getSubHeaderAddPosY();
    void unitImgTypeChange();
    void SphereSelectSceneMove();
    void skillDescriptionFrameClean();
    cocos2d::CCMutableArray<UserUnitInfo*>* getUnitList();
    void skillDescriptionFrameSkillDraw();
    void skillDescriptionFrameBBDraw();
    void skillDescriptionFrameSphereDraw();
    void skillDescriptionFrameExSkillDraw();
    void setFavorite(int);
    void setBraveBurst();
    void setExtraPassivSkill();
    void setAddExtraPassivSkill();
    void setLeaderSkill();
    void virtuallyInfoSceneMove();
    void dbbSelectBondSceneMove();
    void skillDescriptionFrameUnitDraw_SkillUnitType();
    void setSlideText(StringLabelList*, LayoutCache*, int);
    void setSlideTextForMulti(std::vector<StringLabelList*, std::allocator<StringLabelList*> >*, LayoutCache*, int);
    void updateSkillIconState();
    void setAddExtraSkillLabel();
    void setSlideAddExtraText(StringLabelList*, LayoutCache*, int);
    void setAbsExtraSkillLabel();
    void setChangeSkillBtn(int, int);
    void ubbOrPassiveSet();
    void setHaveExtraPassive2Flg();
    bool shouldShowUnitTypeBonusSkillBtn();
    GameSprite* setStatusCaption(float, float, int);
    BitmapLabel* setStatusBitmapLabel(long long);
    BitmapLabel* setStatusBitmapLabelExt(long long, int, int, bool);
    void setSphereCollisionWidth(float);
    bool isVirtuallyReinforcement();
    void setVirtuallyReinforcementBtn(int, int);
    void setDetailNormal();
    void setDetailExtra();
    void setDetailBBUp();
    void setDetailSpehreExt();
    void setDetailParamUp();
    void setDetailReinForce();
    void setDetailEvo();
    void setDetailSell();
    void setDetailSPFuse();
    void setDetailMaxSPFuse();
    void setDbbFuse();
    void setDbbLevelUp();
    void setDetailUnit(std::string, std::string);
    void skillDescriptionFrameSet();
    std::string getEdbbDescription(int, int);
    void skillDescriptionFrameClean_SkillUnitType();
    BitmapLabel* setStatusBitmapLabel(int);
    void setFriendIndex(int);
    int isUnkownUnit(UnitStatusInfo*);
    // members
    void* m_338;
    float m_340;
    char _p344[0x4];
    GameScene* m_348;
    UnitStatusInfo* m_350;
    int m_358;
    int m_35c;
    cocos2d::CCNode* m_360;
    GameSprite* m_368;
    GameSprite* m_370;
    GameSprite* m_378;
    GameSprite* m_380;
    SpriteButton* m_388;
    int m_390;
    int m_394;
    int m_398;
    int m_39c;
    int m_3a0;
    int m_3a4;
    int m_3a8;
    int m_3ac;
    bool m_3b0;
    char _p3b1[0x3];
    float m_3b4;
    bool m_3b8;
    bool m_3b9;
    bool m_3ba;
    bool m_3bb;
    bool m_3bc;
    bool m_3bd;
    bool m_3be;
    bool m_3bf;
    bool m_3c0;
    char _p3c1[0x3];
    int m_3c4;
    int m_3c8;
    int m_3cc;
    int m_3d0;
    int m_3d4;
    bool m_3d8;
    bool m_3d9;
    bool m_3da;
    bool m_3db;
    bool m_3dc;
    bool m_3dd;
    bool m_3de;
    char _p3df[0x1];
    int m_3e0;
    bool m_3e4;
    bool m_3e5;
    bool m_3e6;
    bool m_3e7;
    bool m_3e8;
    bool m_3e9;
    char _p3ea[0x2];
    int m_3ec;
    int m_3f0;
    char _p3f4[0x4];
    UserSummonerArmsInfo* m_3f8;
    int m_400;
    char _p404[0x4];
    UserUnitInfo* m_408;
    bool m_410;
    char _p411[0x3];
    int m_414;
    bool m_418;
};
