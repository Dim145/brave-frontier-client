#pragma once
// MissionBattleCoinListScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class PurchaseMst;
class MissionBattleCoinListScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    MissionBattleCoinListScene();
    void setLayerID();
    ~MissionBattleCoinListScene();
    void setCoinList();
    void setParams(int);
    void onGumiLiveReceiptVerificationComplete(cocos2d::CCObject*);
    void callBackStart();
    void callBackStoreKit();
    void callBackEnd();
    // members
    int m_338;
    int m_33c;
    int m_340;
    int m_344;
    PurchaseMst* m_348;
    bool m_350;
    bool m_351;
    bool m_352;
    bool m_353;
    bool m_354;
    bool m_355;
    char _p356[0x2];
    int m_358;
    bool m_35c;
};
