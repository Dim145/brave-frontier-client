#pragma once
// UnitSellTopScene2: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <UnitListBaseScene.hpp>
class LayoutControl;
class SpriteButton;
class UserUnitInfo;
class UnitSellTopScene2 : public UnitListBaseScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    virtual void updateUnitVisible(int, bool); // 0x3f0
    virtual void setUnitList(int, int); // 0x400
    UnitSellTopScene2();
    ~UnitSellTopScene2();
    int getMaxSellUnit();
    void setSellInfo();
    void setCountBadge();
    void updateClearBtn();
    void setCountBadge(float, float, float, float, int);
    void clearCountBadge();
    void* checkFilterElgifDetail();
    void allUnitMskClear();
    static void createConnectRequestList();
    void setInfoFrame();
    bool sellUnitRareCheck();
    bool sellUnitStatusUpCheck();
    bool sellUnitDoubleSphereCheck();
    void setSellUnitConfirm();
    bool sellUnitExSkillCheck();
    bool sellUnitNaviCheck();
    int getMaskFlg(UserUnitInfo*);
    void sellCheckWindow();
    void setSellUnit(UserUnitInfo*);
    void removeSellUnit(UserUnitInfo*);
    void updateZellDisplay();
    void setSellListMax();
    int checkPermitSell(UserUnitInfo*);
    void createCanNotSellMessage(int);
    void sellUnit();
    int getRareUnitCountInSellList();
    bool sellUnitDBBFuseCheck();
    void raidRoomFlag(int);
    // members
    int m_3e8;
    int m_3ec;
    bool m_3f0;
    bool m_3f1;
    char _p3f2[0x6];
    cocos2d::CCMutableArray<UserUnitInfo*>* m_3f8;
    char _p400[0x8];
    int m_408;
    short m_40c;
    bool m_40e;
    char _p40f[0x1];
    UserUnitInfo* m_410;
    bool m_418;
    char _p419[0x3];
    int m_41c;
    SpriteButton* m_420;
    SpriteButton* m_428;
    int m_430;
};
