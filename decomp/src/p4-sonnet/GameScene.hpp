#pragma once

#include <string>

#include "cocos2d.h"
#include "CCMutableArray.h"

// Interface as the 2nd base of GameScene (subobject at 0x1f0, own vtable).
class NetworkErrorHandler
{
public:
    virtual void onNetworkErrorDummy();
};

class LayoutControl;

// Vtable of the scenes (scripts/vtable.sh): CCNode, then BaseScene and GameScene.
class BaseScene : public cocos2d::CCNode
{
public:
    virtual ~BaseScene();
    virtual void initialize();
    virtual void onSceneVisible();
    virtual void onSceneChange();
    virtual void onSceneInitialize();
    virtual void onSceneInvisible();
    virtual void onScenePush();
    virtual void onResumeFromMultiInvateScheme();
    virtual void initConnect();
    virtual void downloadFiles();
    virtual void loadFiles();
    virtual bool touchBegan(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    virtual void touchMoved(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    virtual void touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    virtual void touchEnded2(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    virtual void touchCancelled(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    virtual void touchesBegan(cocos2d::CCSet *touches, cocos2d::CCEvent *event);
    virtual void touchesMoved(cocos2d::CCSet *touches, cocos2d::CCEvent *event);
    virtual void touchesEnded(cocos2d::CCSet *touches, cocos2d::CCEvent *event);
    virtual void touchesEnded2(cocos2d::CCSet *touches, cocos2d::CCEvent *event);
    virtual void touchesCancelled(cocos2d::CCSet *touches, cocos2d::CCEvent *event);
    virtual void touchLong(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    virtual void touchBackPressed();
    virtual void startTouchEffect(int layerId, cocos2d::CCPoint pos);
    virtual cocos2d::CCNode *getNode(int tag);
    virtual cocos2d::CCNode *getNode(int layerId, int tag);
    virtual bool isTouchEnable();
    virtual void pushScene(BaseScene *scene, bool flg);
    virtual void onConnectError();
    virtual void onBackPressedTutorial();
    virtual bool checkConnectResult();
    virtual void changeScene(BaseScene *scene);
    virtual void changeScene(BaseScene *scene, bool flg);
    virtual void changeScene(BaseScene *scene, bool flg, int a);
    virtual bool isChangeSnene();
    virtual void updateSlideOut();
    virtual bool isStepScene();
    virtual void update();
    virtual void confirmAnswerYes(int id);
    virtual void confirmAnswerNo(int id);
    virtual void confirmMultiJoinAnswer(int id, bool flg);
    virtual void confirmAnswerDedicate(int id);
    virtual void confirmAnswerVideo(int id);
    virtual void noticeOK(int id);
    virtual const char *getSceneFont();
    virtual void selectedPullDown(int id);
    virtual void messageEvent(const std::string &a);
    virtual void scriptEvent(const std::string &a, const std::string &b);
    virtual bool isFinishedScriptEvent(const std::string &a, const std::string &b);
    virtual void updateEvent();
    virtual void resumeEvent();
    virtual void setLayoutControl(LayoutControl *control);
    virtual void initSceneConnect();
    virtual void exitSceneConnect();
    virtual void initSubHeader();
    virtual void onNetworkError(int a, int b, void (*f)(void *));
    virtual void completeViewVideoAds(int a, int b);
    virtual void completeOfferWallAds(int a, int b);

    static int getScreenWidth();
    static int getScreenHeight();

protected:
    // the members start in the tail padding of CCNode (0x15c).
    char m_padHead[0x170 - 0x15c];
    // 0x170: flags (bit 14 = files loaded)
    bool m_flag0 : 1;
    unsigned int m_flagsRest : 13;
    unsigned int m_filesLoaded : 1;
    unsigned int m_flagsHigh : 17;
    char m_padBase[0x1f0 - 0x174];
};

class GameScene : public BaseScene, public NetworkErrorHandler
{
public:
    virtual ~GameScene();
    virtual void onEnter();
    virtual void onExit();
    virtual void onSceneVisible();
    virtual void onSceneChange();
    virtual void onSceneInitialize();
    virtual void onScenePush();
    virtual void onResumeFromMultiInvateScheme();
    virtual void touchMoved(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    virtual void touchCancelled(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    virtual void touchLong(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    virtual bool isTouchEnable();
    virtual void pushScene(BaseScene *scene, bool flg);
    virtual bool checkConnectResult();
    virtual void changeScene(BaseScene *scene);
    virtual void changeScene(BaseScene *scene, bool flg);
    virtual void changeScene(BaseScene *scene, bool flg, int a);
    virtual bool isChangeSnene();
    virtual void updateSlideOut();
    virtual void update();
    virtual void confirmAnswerYes(int id);
    virtual void confirmAnswerNo(int id);
    virtual void confirmMultiJoinAnswer(int id, bool flg);
    virtual void confirmAnswerDedicate(int id);
    virtual void confirmAnswerVideo(int id);
    virtual void noticeOK(int id);
    virtual const char *getSceneFont();
    virtual void selectedPullDown(int id);
    virtual void messageEvent(const std::string &a);
    virtual void scriptEvent(const std::string &a, const std::string &b);
    virtual bool isFinishedScriptEvent(const std::string &a, const std::string &b);
    virtual void resumeEvent();
    virtual void initSceneConnect();
    virtual void exitSceneConnect();
    virtual void onNetworkError(int a, int b, void (*f)(void *));
    virtual void completeViewVideoAds(int a, int b);
    virtual void completeOfferWallAds(int a, int b);

    static void setMask(const std::string &name, int tag, float x, float y, float w, float h, cocos2d::ccColor3B color,
                        int z);
    void loadLayout(const char *file);
    void removeCache(const std::string &name);
    static cocos2d::ccColor3B getSystemColor(const std::string &name);
    const std::string &getText(const char *key);
};

class GameLayer
{
public:
    static GameLayer *shared();
    void clear(int index);
    static float getOffsetY();
    void addChild(int index, cocos2d::CCNode *node);
    void setClip(int index, float x, float y, float w, float h);
};
