#pragma once
// BaseScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FileLoader;
class GameSprite;
class HttpConnector;
class NodeStatus;
class BaseScene : public cocos2d::CCScene {
public:
    virtual void onEnter(); // 0x188
    virtual void onExit(); // 0x198
    virtual void draw(); // 0x1f8
    virtual void initialize() = 0; // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneChange(); // 0x238
    virtual void onSceneInitialize(); // 0x240
    virtual void onSceneInvisible(); // 0x248
    virtual void onScenePush(); // 0x250
    virtual void onResumeFromMultiInvateScheme(); // 0x258
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x280
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void touchEnded2(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x290
    virtual void touchCancelled(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x298
    virtual void touchesBegan(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x2a0
    virtual void touchesMoved(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x2a8
    virtual void touchesEnded(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x2b0
    virtual void touchesEnded2(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x2b8
    virtual void touchesCancelled(cocos2d::CCSet*, cocos2d::CCEvent*); // 0x2c0
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual bool touchBackPressed(); // 0x2d0
    virtual void startTouchEffect(int, cocos2d::CCPoint); // 0x2d8
    virtual void* getNode(int); // 0x2e0
    virtual void* getNode(int, int); // 0x2e8
    virtual void isTouchEnable(); // 0x2f0
    virtual void pushScene(BaseScene*, bool); // 0x2f8
    virtual void onConnectError(); // 0x300
    virtual void onBackPressedTutorial(); // 0x308
    virtual bool checkConnectResult(); // 0x310
    virtual void changeScene(BaseScene*); // 0x318
    virtual void changeScene(BaseScene*, bool); // 0x320
    virtual void changeScene(BaseScene*, bool, int); // 0x328
    virtual bool isChangeSnene(); // 0x330
    virtual void updateSlideOut(); // 0x338
    virtual bool isStepScene(); // 0x340
    virtual void update(); // 0x348
    BaseScene();
    ~BaseScene();
    bool isInitialize();
    bool isNeedConnect();
    bool isNeedLoading();
    bool isLayerFadeIn(int);
    void stopAnime();
    void startAnime();
    bool isStopAnime();
    void sceneFadeOut();
    bool sceneFadeIn();
    void setScrlEnable(bool);
    bool isLayerFadeOut(int);
    void transitionalDLCScenePopHandler();
    long long transitionalDLCScenePushHandler(BaseScene*);
    long long transitionalDLCSceneReplaceHandler(BaseScene*);
    void setFadeIn(bool);
    void setFadeIn(int);
    void addChildNode(int, cocos2d::CCNode*);
    void addSprite(int, GameSprite*);
    void addSprite(int, GameSprite*, int, int);
    static void addSprite(int, GameSprite*, int, int, int);
    bool isTouchObject(int, cocos2d::CCTouch*);
    bool isTouchObject(int, cocos2d::CCTouch*, int, int);
    bool isTouchObject(int, cocos2d::CCTouch*, int);
    int isTouchObject(int, cocos2d::CCTouch*, int, int, int, int);
    bool isTouchObject(int, int, cocos2d::CCTouch*);
    bool isTouchObject(int, GameSprite*, cocos2d::CCTouch*, int, int, int, int);
    int isTouchObject(NodeStatus*, cocos2d::CCTouch*, int, int, int, int);
    void clearLayer();
    void requestFile(std::string const&);
    void requestFile(std::string const&, bool);
    void requestFile(std::string const&, std::string const&);
    void requestFile(std::string, std::string const&, bool);
    void requestFileWithEncode(std::string const&, bool, bool);
    void requestFileWithEncode(std::string const&, bool);
    int isExistFile(std::string const&);
    bool isNeedDownload();
    void setPushedScene(bool);
    void popScene();
    void popScene(bool);
    bool getPopFlg();
    long long getColor(int, int, int);
    void loadTexture(std::string const&);
    void loadTextureForLocal(std::string const&);
    void loadTextureForResource(std::string const&);
    static cocos2d::CCTexture2D* getTextureForLocal(std::string const&);
    static cocos2d::CCTexture2D* getTextureForResource(std::string const&);
    void removeTextureForLocal(std::string const&);
    void removeTextureForResource(std::string const&);
    void checkStartTouchLong(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void resetTouchLong();
    static int getScreenWidth();
    static int getScreenHeight();
    void setLongTouchFrame(int);
    bool isFlickLeft();
    bool isFlickRight();
    bool isFlickUp();
    bool isFlickDown();
    bool isConnectErrorHandling();
    void forceTouchTagEnable(int);
    void forceTouchTagDisable();
    bool isPushedScene();
    bool isShowiPhoneXWallpaper();
    // members
    char _p15c[0x4];
    FileLoader* m_160;
    HttpConnector* m_168;
    int m_170;
    int m_174;
    unsigned char m_178;
    char _p179[0x3];
    int m_17c;
    bool m_180;
    bool m_181;
    char _p182[0x6];
    std::string m_188;
    void* m_1a0;
    bool m_1a8;
    char _p1a9[0x7];
    void* m_1b0;
    void* m_1b8;
    int m_1c0;
    int m_1c4;
    bool m_1c8;
    char _p1c9[0x3];
    int m_1cc;
    char _p1d0[0x10];
    int m_1e0;
    bool m_1e4;
    char _p1e5[0x3];
    int m_1e8;
    short m_1ec;
    bool m_1ee;
};
