#pragma once
// CampaignResultBonusScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <CampaignResultSceneBase.hpp>
class SuperAnimEx;
class CampaignRewardBonusInfo;
class LayoutControl;
class CampaignResultBonusScene : public CampaignResultSceneBase {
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
    virtual void confirmAnswerYes(int); // 0x350
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    CampaignResultBonusScene();
    ~CampaignResultBonusScene();
    void updateStateQuestEff();
    void updateStateQuestEffWait();
    void updateStateQuestInit();
    void updateStateQuestMove();
    void setReward(CampaignRewardBonusInfo*, int);
    void bonusUpdateHeader(CampaignRewardBonusInfo*);
    void rewardLabel(std::string, int, CampaignRewardBonusInfo*);
    void frameBG(std::string, int);
    void thumSet(std::string, CampaignRewardBonusInfo*, int, std::string);
    void rewardFrameSet(std::string, CampaignRewardBonusInfo*, int);
    void rewardFrameSet(std::string, int, std::string);
    // members
    int m_360;
    int m_364;
    SuperAnimEx* m_368;
};
