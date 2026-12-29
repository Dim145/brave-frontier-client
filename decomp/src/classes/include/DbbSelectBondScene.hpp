#pragma once
// DbbSelectBondScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DbbMst;
class LayoutControl;
class SpriteButton;
class StringLabelList;
class UserUnitInfo;
class DbbSelectBondScene : public GameScene {
public:
    class BondButton;
    class BondButton {
    public:
        enum BTN_STATE { BTN_STATE_0 };
        void changeState(DbbSelectBondScene::BondButton::BTN_STATE);
        BondButton(DbbSelectBondScene*, int, float, float, std::string, int);
        void* createBondButtonUi(int, DbbSelectBondScene*, std::string, std::string, std::string, std::string, std::string);
        // members
        char _p0[0x20];
        int m_20;
        char _p24[0x4];
        void* m_28;
        void* m_30;
        void* m_38;
    };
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
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    DbbSelectBondScene();
    ~DbbSelectBondScene();
    void setDbbList();
    void setParams(UserUnitInfo*, int, int, bool);
    void setParamsRaid(int);
    void setParamFrohan();
    void searchAndPopulateForValidBondUnitList(std::vector<DbbMst*, std::allocator<DbbMst*> >, int);
    std::string getNoExistUnitDbbMst(std::string);
    void setunitUiFrame(int, UserUnitInfo*, DbbMst*);
    void doBondRequest();
    void changeBtnState(std::string, std::string);
    void requestConnect();
    void pushSortScene(int, int, int);
    void pushRemoveFilter(GameScene*, int);
    void setFilterBtn();
    void changeSortLabel();
    void isBoostable();
    // members
    int m_338;
    int m_33c;
    int m_340;
    int m_344;
    char _p348[0x8];
    void* m_350;
    int m_358;
    int m_35c;
    bool m_360;
    bool m_361;
    char _p362[0x2];
    int m_364;
    bool m_368;
    char _p369[0x3];
    int m_36c;
    bool m_370;
    bool m_371;
    short m_372;
    char _p374[0x4];
    void* m_378;
    void* m_380;
    int m_388;
    char _p38c[0x4];
    void* m_390;
    bool m_398;
    char _p399[0x3];
    int m_39c;
    bool m_3a0;
    char _p3a1[0x7];
    std::string m_3a8;
    std::string m_3c0;
    SpriteButton* m_3d8;
    StringLabelList* m_3e0;
    int m_3e8;
    bool m_3ec;
    char _p3ed[0x3];
    void* m_3f0;
    void* m_3f8;
    void* m_400;
    void* m_408;
    void* m_410;
    void* m_418;
    std::string m_420;
    std::string m_438;
    std::string m_450;
};
