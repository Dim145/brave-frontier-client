#pragma once
// ColosseumFormationSelectScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ColosseumClassInfo;
class LayoutCache;
class LayoutControl;
class ColosseumFormationSelectScene : public GameScene {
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
    virtual void confirmAnswerYes(int); // 0x350
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    ColosseumFormationSelectScene();
    ~ColosseumFormationSelectScene();
    void setList();
    void descriptionText();
    void listDraw();
    bool initSetting();
    void changeBtn();
    void setParam(int, int, int, int);
    void backScene();
    void changeTypeScene();
    void* listNum();
    void colosseumGivingMove();
    void* imgSet(std::string, std::string, int, bool, bool, int, int);
    void* nodeSet(std::string, std::string);
    void baseFrame(LayoutCache*, int, int, int);
    void windowBar(int, int, int, int, int);
    // members
    int m_338;
    bool m_33c;
    char _p33d[0x3];
    int m_340;
    int m_344;
    int m_348;
    char _p34c[0x4];
    ColosseumClassInfo* m_350;
    void* m_358;
};
