#pragma once
// ShopBuyCoinScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DungeonMst;
class GachaInfo;
class LayoutControl;
class MissionMst;
class ProgressBarEx;
class PurchaseMst;
class SpriteButton;
class ShopBuyCoinScene : public GameScene {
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
    virtual void completeOfferWallAds(int, int); // 0x3e8
    ShopBuyCoinScene();
    ~ShopBuyCoinScene();
    void setCoinList(int, bool);
    void setChallengFlg(int);
    void setFrogateFlg(int);
    void setRaidFlg(int);
    void setResultFlg(int);
    void setTrialFlg();
    void setNewTrialFlg();
    void setCampaign(int);
    void setInputAgeFlg();
    void onGumiLiveReceiptVerificationComplete(cocos2d::CCObject*);
    void setParam(DungeonMst*, MissionMst*, int);
    void setParam(int);
    void setAutoOfferWallPopUp(bool);
    void setParam(GachaInfo*);
    void updateProgressionBar();
    void backSceneSet();
    void confirmAnswer(bool);
    void callBackStart();
    void callBackStoreKit();
    void callBackEnd();
    // members
    void* m_338;
    void* m_340;
    int m_348;
    int m_34c;
    bool m_350;
    bool m_351;
    char _p352[0x6];
    void* m_358;
    PurchaseMst* m_360;
    bool m_368;
    bool m_369;
    bool m_36a;
    bool m_36b;
    bool m_36c;
    char _p36d[0x3];
    int m_370;
    bool m_374;
    bool m_375;
    char _p376[0x2];
    int m_378;
    bool m_37c;
    char _p37d[0x3];
    int m_380;
    bool m_384;
    char _p385[0x3];
    int m_388;
    bool m_38c;
    char _p38d[0x3];
    int m_390;
    bool m_394;
    char _p395[0x3];
    ProgressBarEx* m_398;
    void* m_3a0;
    SpriteButton* m_3a8;
    SpriteButton* m_3b0;
    bool m_3b8;
    bool m_3b9;
    bool m_3ba;
    bool m_3bb;
    int m_3bc;
    bool m_3c0;
    char _p3c1[0x7];
    bool m_3c8;
    char _p3c9[0xf];
    void* m_3d8;
    short m_3e0;
    bool m_3e2;
    bool m_3e3;
};
