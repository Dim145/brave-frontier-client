#pragma once
// ScriptEngine: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <advEvent.hpp>
class AdventureLoad;
class AdventureSystem;
class EdgeAnime;
class GameLayer;
class GameScene;
class GameSprite;
class ScriptEngine : public advEvent {
public:
    class CmdParam;
    class CmdParam : public cocos2d::CCObject {
    public:
        virtual ~CmdParam();
        // members
        char _p15[0xb];
        void* m_20;
        char _p28[0x8];
        void* m_30;
        bool m_38;
        char _p39[0xf];
        void* m_48;
    };
    virtual void advConnect(cocos2d::CCMutableArray<AdventureLoad*>*) = 0; // 0x0
    virtual void advEffect(int, int, int) = 0; // 0x8
    virtual void advPlayBGM(int) = 0; // 0x10
    virtual void advPlaySE(int) = 0; // 0x18
    virtual bool advStopStart(int); // 0x20
    virtual void advParam(int, std::string); // 0x28
    static ScriptEngine* shared();
    ScriptEngine();
    ~ScriptEngine();
    void setUserName(std::string);
    std::string getScript(std::string);
    void initEngine(int, int, std::string);
    void initEngine(int, int, cocos2d::CCRect, int, int, int, cocos2d::_ccColor3B, std::string, bool);
    void initEngine(int, cocos2d::CCRect, int, int, int, cocos2d::_ccColor3B, std::string);
    void exit();
    void initLayerPosition();
    void setDefaultTouchArea();
    void* getColor(std::string);
    GameLayer* setGameScene(GameScene*);
    void clearImage();
    void process();
    bool autoExitPlay();
    void setAutoSkipCheckPlay();
    void procCommand(int, std::string);
    std::string getParams(std::string);
    void entryImage(std::string, GameSprite*);
    void* getImage(std::string);
    void fadeIn(GameSprite*, float);
    void fadeOut(GameSprite*, float);
    void moveSprtie(GameSprite*, float, float, float);
    void autoSkipBtnVisible(bool);
    void autoExitBtnVisible(bool);
    void* getEdgeAnime(std::string);
    void moveEdgeAnime(EdgeAnime*, float, float, float);
    void tutoSkipCompulsionOff();
    void setMessageParams(cocos2d::CCRect, int, int, int);
    void setNaviWindow(int);
    void setNaviArrow(float, float, int, std::string);
    float checkiPhone5Tag(std::string&, float&, float&);
    void clearScreen();
    float checkiPhone5Tag(std::string&, float&);
    void setTouchAnime(float, float, bool);
    void setTalkWindowVisible(bool);
    void setFocusMask(int, cocos2d::CCRect);
    void setFocusMask(int, cocos2d::CCRect, cocos2d::CCRect);
    void setAutoSkipInitEvent(bool);
    GameLayer* setAutoSkipValid(bool);
    void setExplicitSkipButton(bool);
    bool isFinishedCmd(ScriptEngine::CmdParam*);
    bool getAutoSkip();
    bool isFinished();
    bool getAutoSkipValid();
    void clearFocus();
    void clearTouchAnime();
    void setAutoExitFlg(bool);
    void setNaviWindowVisible(bool);
    bool isFinishedMessage();
    void touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void touchBeganAutoSkip(cocos2d::CCTouch*);
    void onBackButtonPressedTutorial();
    void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void setTouchFlg(bool);
    int getImgLayerID();
    int getTextLayerID();
    int getFlickNaviZorder();
    int getReturnPoint();
    void setMsgWaitAnimeEnable(bool);
    float skipSet();
    bool getStartFlg();
    bool isAutoSkipInitEvent();
    void setAutoSkipValid(bool, int);
    void setAutoSkipBtn();
    void setAutoSkip(bool);
    bool getAutoExitFlg();
    void autoSkipStipAnimPlay();
    void autoSkipBtnOpacity(int);
    void autoSkipStipOpacity(int);
    void autoSkipStipAnimSet();
    void autoExitSet();
    bool canFastForwardText();
    void stopFastForwardText();
    // members
    char _p0[0x8];
    bool m_8;
    bool m_9;
    char _pa[0x2];
    int m_c;
    bool m_10;
    char _p11[0x7];
    void* m_18;
    void* m_20;
    void* m_28;
    void* m_30;
    bool m_38;
    char _p39[0x7];
    void* m_40;
    void* m_48;
    void* m_50;
    void* m_58;
    void* m_60;
    void* m_68;
    void* m_70;
    void* m_78;
    void* m_80;
    int m_88;
    int m_8c;
    int m_90;
    int m_94;
    char _p98[0x18];
    void* m_b0;
    void* m_b8;
    void* m_c0;
    GameScene* m_c8;
    bool m_d0;
    char _pd1[0x7];
    void* m_d8;
    void* m_e0;
    bool m_e8;
    char _pe9[0xf];
    void* m_f8;
    bool m_100;
    char _p101[0xf];
    void* m_110;
    void* m_118;
    GameSprite* m_120;
    GameSprite* m_128;
    void* m_130;
    void* m_138;
    void* m_140;
    void* m_148;
    void* m_150;
    bool m_158;
    char _p159[0x1];
    bool m_15a;
    bool m_15b;
    bool m_15c;
    char _p15d[0x3];
    AdventureSystem* m_160;
    void* m_168;
    void* m_170;
    void* m_178;
    void* m_180;
    int m_188;
    char _p18c[0x4];
    void* m_190;
    char _p198[0x27];
    bool m_1bf;
    char _p1c0[0x37];
    bool m_1f7;
    char _p1f8[0x8];
    void* m_200;
    void* m_208;
    char _p210[0x20];
    short m_230;
    bool m_232;
    char _p233[0x1];
    int m_234;
    float m_238;
    int m_23c;
    bool m_240;
    char _p241[0x17];
    float m_258;
    char _p25c[0x4];
    bool m_260;
    bool m_261;
    char _p262[0x6];
    bool m_268;
    bool m_269;
    bool m_26a;
    char _p26b[0x1];
    float m_26c;
    bool m_270;
    char _p271[0x3];
    int m_274;
    bool m_278;
    char _p279[0x7];
    bool m_280;
    char _p281[0xf];
    void* m_290;
    bool m_298;
    char _p299[0xf];
    void* m_2a8;
    bool m_2b0;
    char _p2b1[0xf];
    void* m_2c0;
    bool m_2c8;
    char _p2c9[0xf];
    void* m_2d8;
    bool m_2e0;
    char _p2e1[0xf];
    void* m_2f0;
    bool m_2f8;
    char _p2f9[0xf];
    void* m_308;
    bool m_310;
    char _p311[0xf];
    void* m_320;
    bool m_328;
    char _p329[0xf];
    int m_338;
    char _p33c[0x4];
    bool m_340;
    char _p341[0xf];
    void* m_350;
    bool m_358;
    char _p359[0xf];
    void* m_368;
    int m_370;
    char _p374[0x4];
    void* m_378;
};
