#pragma once
// UnitDetailVirtuallyInfoScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SpriteButton;
class FESkillMst;
class LayoutControl;
class UnitDetailUserUnitScene;
class UnitFESkillMst;
class UnitDetailVirtuallyInfoScene : public GameScene {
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
    UnitDetailVirtuallyInfoScene();
    ~UnitDetailVirtuallyInfoScene();
    void drawDel();
    void useLayerclear();
    void drawUP();
    void setBack();
    void setFrameReaction(int, bool);
    void skillGetDialog();
    void setParamsMy(UnitDetailUserUnitScene*, std::string, int, bool, bool, int);
    void setParamsFriend(UnitDetailUserUnitScene*, std::string, int, std::string, int);
    void resetConnect();
    void sceneMixMove();
    void resetDialog();
    void feSkillGetConnect();
    int touchSkill(cocos2d::CCTouch*);
    void drawUI();
    void drawList();
    void filterBtnSet();
    void pointDraw();
    void mixBtnSet();
    int categoryFrameDraw(std::string, int, int, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*);
    bool skillDrawCheck(FESkillMst*);
    int skillTermCheck(UnitFESkillMst*, FESkillMst*);
    void setCategoryIcon(int, int, float, float, float);
    void setFrameBtnIcon(int, int, int, int, int, FESkillMst*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*);
    bool resetBtnSet(int);
    void windowBar(int, int);
    int getCategoryCount(std::string);
    bool mySkillCheck(FESkillMst*);
    bool friendSkillCheck(FESkillMst*);
    void windowFrameSet(int);
    void skillDialogTermComment();
    void skillDialogSp();
    SpriteButton* btnSet(float, float, std::string, std::string, int, int, float);
    void skillDialogErrSp();
    void skillDialogErr(int);
    std::string getTermComment(UnitFESkillMst*);
    bool errorSkillGetCheck();
    void mask(int);
    // members
    int m_338;
    bool m_33c;
    char _p33d[0x3];
    std::string m_340;
    std::string m_358;
    int m_370;
    bool m_374;
    bool m_375;
    char _p376[0x2];
    std::vector<std::string> m_378;
    int m_390;
    int m_394;
    int m_398;
    int m_39c;
    int m_3a0;
    int m_3a4;
    int m_3a8;
    bool m_3ac;
    char _p3ad[0x3];
    int m_3b0;
    bool m_3b4;
    char _p3b5[0x3];
    int m_3b8;
    int m_3bc;
    std::string m_3c0;
    UnitDetailUserUnitScene* m_3d8;
};
