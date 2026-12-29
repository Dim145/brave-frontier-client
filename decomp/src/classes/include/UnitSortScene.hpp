#pragma once
// UnitSortScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LayoutControl;
class UnitSortScene : public GameScene {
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
    UnitSortScene();
    ~UnitSortScene();
    void headerDraw();
    void setSortBtn();
    void setFilterBtn();
    void setScrol();
    void setParam(int, int, int);
    void setLayerID();
    void pushDecideButton();
    void updateHeaderBtn();
    void setSelectFlg(int);
    void updateSortBtn();
    void pushFilterBtn1(int, long long);
    void* getBitElem(int);
    void* getBitRare(int);
    bool checkFilterState1(long long);
    void setFilterState1(long long);
    void updateFilterBtn(int);
    bool checkFilterState2(long long);
    void setFilterState2(long long);
    void pushFilterBtn2(int, long long);
    void clearAllFlgForLithograph(int);
    void selectAllFlg();
    void clearAllFlg();
    void setTabBtn(int, int, int, int, bool, std::string, std::string);
    void setChangeBtn(int, int, int, int, int, int, bool, std::string, std::string);
    bool checkSelectFlg(int);
    void clearLithographFlg(int, long long);
    void setPlaySE(bool);
    // members
    int m_338;
    int m_33c;
    int m_340;
    int m_344;
    int m_348;
    int m_34c;
    bool m_350;
    char _p351[0x3];
    int m_354;
    char _p358[0x1];
    bool m_359;
    char _p35a[0x2];
    int m_35c;
    int m_360;
    bool m_364;
    bool m_365;
    char _p366[0x2];
    int m_368;
    int m_36c;
    int m_370;
    bool m_374;
    char _p375[0x3];
    long long m_378;
    long long m_380;
    bool m_388;
    bool m_389;
    bool m_38a;
    bool m_38b;
    bool m_38c;
    bool m_38d;
    bool m_38e;
    bool m_38f;
};
