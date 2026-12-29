#pragma once
// UnitDescriptionScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BaseScene;
class EdgeAnime;
class LayoutControl;
class ParticleAnime;
class StringLabelList;
class UnitMst;
class UnitSkillMst;
class UnitDescriptionScene : public GameScene {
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
    virtual bool touchBackPressed(); // 0x2d0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    UnitDescriptionScene();
    void setDefaultTimer();
    ~UnitDescriptionScene();
    void setUnitAnime(int);
    int getActionMoveType();
    void setUnitDesc();
    void changeDictMode();
    void setAnimeModeBtn(int, bool);
    void setPlayBtn(bool);
    void setFrameAdvanceBtn(bool);
    void drawAnimeFrame(bool);
    void setParams(cocos2d::CCMutableArray<UnitMst*>*, UnitMst*);
    void changeAnime(int);
    void updateAnimeFrame();
    void updatePlayEffectBtn(bool);
    void movePosition(float, float);
    void loopMove();
    void loopAction();
    void loopBack();
    void changeState(int);
    void setEnemyAnime();
    long long getScarecrowAnime(int);
    void setActionType(int);
    void setSkillCutIn();
    BaseScene* pause();
    void skillCutinExit();
    void resume();
    void setBbDesc();
    void playEffect(UnitSkillMst*, std::string);
    std::vector<std::string> getCommandParams(std::string);
    int getSkillMoveType();
    cocos2d::CCPoint getUnitMovePosition();
    cocos2d::CCPoint getTargetedMovePosition();
    void initMove();
    float getAttackMoveDt();
    float getAttackMoveSpeed();
    void setDestPositon(float, float);
    void initAction();
    void initBack();
    float getBackMoveDt();
    float getBackMoveSpeed();
    void initWait();
    int getActionType();
    // members
    int m_338;
    char _p33c[0x4];
    UnitMst* m_340;
    char _p348[0x8];
    UnitSkillMst* m_350;
    EdgeAnime* m_358;
    EdgeAnime* m_360;
    int m_368;
    int m_36c;
    float m_370;
    char _p374[0x14];
    void* m_388;
    char _p390[0x8];
    int m_398;
    char _p39c[0x4];
    int m_3a0;
    bool m_3a4;
    char _p3a5[0x3];
    void* m_3a8;
    StringLabelList* m_3b0;
    ParticleAnime* m_3b8;
    bool m_3c0;
    bool m_3c1;
    char _p3c2[0x2];
    int m_3c4;
    int m_3c8;
    int m_3cc;
    cocos2d::CCPoint m_3d0;
    cocos2d::CCPoint m_3f0;
    cocos2d::CCPoint m_410;
    cocos2d::CCRect m_430;
    bool m_488;
    char _p489[0x3];
    int m_48c;
    float m_490;
    float m_494;
    float m_498;
    float m_49c;
    char _p4a0[0x4];
    float m_4a4;
    float m_4a8;
    int m_4ac;
    int m_4b0;
    int m_4b4;
    bool m_4b8;
};
