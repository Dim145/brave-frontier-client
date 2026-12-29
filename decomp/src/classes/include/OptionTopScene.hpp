#pragma once
// OptionTopScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class StringLabelList;
class LayoutControl;
class Slider;
class SpriteSwitchButton;
class OptionTopScene : public GameScene {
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
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void noticeOK(int); // 0x378
    virtual void messageEvent(std::string const&); // 0x390
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    OptionTopScene();
    void setLayerID();
    ~OptionTopScene();
    void setOptionInfo();
    void setParam(int);
    void setParam(int, float, float, bool);
    void onGumiLiveLoginSuccess(cocos2d::CCObject*);
    void setScrollToFacebook();
    void setCapText(std::string, std::string);
    void* setSwitchBtn(int, int, int, std::string, std::string);
    void systemWindow(std::string, int);
    void drawStr(std::string, std::string, int, bool, cocos2d::_ccColor3B);
    long long setSwitchBtn(int, int, int, std::string, std::string, std::string, std::string, int);
    std::string getPartyBtnName(int);
    void setExReinforcementButton(std::string, int, int, int);
    void updateExReinforcementButton();
    float setupFacebookLoginFrame(float, float);
    float setupSignInWithAppleFrame(float, float);
    void scrlSaveOn();
    void updateSwitchBtn(SpriteSwitchButton*, int);
    void updateSwitchBtn(SpriteSwitchButton*, int, bool);
    void connectDeckEditAdd();
    void updateRecBtn();
    void* setSwitchBtn(int, int, int, std::string, std::string, float);
    void setRecBtnActive(bool);
    void setPtName(std::string, int, int);
    // members
    int m_338;
    int m_33c;
    int m_340;
    char _p344[0x4];
    Slider* m_348;
    Slider* m_350;
    Slider* m_358;
    Slider* m_360;
    int m_368;
    bool m_36c;
    bool m_36d;
    bool m_36e;
    bool m_36f;
    float m_370;
    float m_374;
    bool m_378;
    char _p379[0x7];
    cocos2d::CCObject* m_380;
    void* m_388;
    cocos2d::CCObject* m_390;
    cocos2d::CCObject* m_398;
    char _p3a0[0x30];
    void* m_3d0[4];
    void* m_3f0;
    char _p3f8[0x18];
    void* m_410;
    cocos2d::CCObject* m_418;
    bool m_420[0x1a];
    char _p43a[0x2];
    int m_43c;
    bool m_440;
    char _p441[0x7];
    cocos2d::CCObject* m_448;
    cocos2d::CCObject* m_450;
    Slider* m_458;
    bool m_460;
    char _p461[0x7];
    StringLabelList* m_468;
    bool m_470;
    char _p471[0x3];
    float m_474;
    int m_478;
    int m_47c;
    std::string m_480;
    cocos2d::CCObject* m_498;
    cocos2d::CCObject* m_4a0;
    cocos2d::CCObject* m_4a8;
    cocos2d::CCObject* m_4b0;
    cocos2d::CCObject* m_4b8;
    char _p4c0[0x8];
    cocos2d::CCObject* m_4c8;
    cocos2d::CCObject* m_4d0;
    void* m_4d8[5];
    cocos2d::CCObject* m_500;
    void* m_508;
};
