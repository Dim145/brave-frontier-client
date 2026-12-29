#pragma once
// ColosseumResultFriendRequestScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <ArenaResultBaseScene.hpp>
class BattleManager;
class BattleParty;
class LayoutControl;
class ColosseumResultFriendRequestScene : public ArenaResultBaseScene {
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
    ColosseumResultFriendRequestScene();
    ~ColosseumResultFriendRequestScene();
    void changeNextScene();
    void window();
    void setParam(bool);
    // members
    char _p349[0x7];
    BattleManager* m_350;
    void* m_358;
    BattleParty* m_360;
    bool m_368;
    bool m_369;
    bool m_36a;
    bool m_36b;
    bool m_36c;
    bool m_36d;
    bool m_36e;
};
