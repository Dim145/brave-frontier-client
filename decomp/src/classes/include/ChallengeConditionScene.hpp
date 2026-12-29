#pragma once
// ChallengeConditionScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <ChallengeBase.hpp>
class LayoutCache;
class LayoutControl;
class ChallengeConditionScene : public ChallengeBase {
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
    virtual void confirmAnswerDedicate(int); // 0x368
    virtual void noticeOK(int); // 0x378
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    ChallengeConditionScene();
    ~ChallengeConditionScene();
    void agein();
    void btnSetSt(std::string, std::string, std::string, int);
    bool isChallengeFixPt();
    std::string strMission();
    std::string strExplain();
    void maxptSet();
    std::string strTermt();
    bool reinforcementScene();
    void ageinChange();
    void backSceneSet();
    bool nextSceneSet(cocos2d::CCTouch*, int);
    bool startCheck();
    std::string strMaxPt();
    int strMaxPtLen(LayoutCache*);
    void textWindow(std::string);
    void textWindowDia();
    void textWindowAube();
    bool startCheckCost(std::vector<std::string, std::allocator<std::string > >);
    bool startCheckRare(std::vector<std::string, std::allocator<std::string > >);
    bool startCheckElement(std::vector<std::string, std::allocator<std::string > >);
    bool startCheckSex(std::vector<std::string, std::allocator<std::string > >);
    bool startCheckTribe(std::vector<std::string, std::allocator<std::string > >);
    // written here: inlined everywhere in the game, the name is ours
    bool notice(std::string key) { dummySubHeaderTop(); changeNoticeScene(8, getText(key), true, -1); return true; }
    // members
    int m_36c;
    bool m_370;
    bool m_371;
};
