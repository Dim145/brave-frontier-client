#pragma once
// SummonsAnimeScene2: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonsAnimeScene2 : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void onBackPressedTutorial(); // 0x308
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    SummonsAnimeScene2();
    ~SummonsAnimeScene2();
    void setIsFixGacha(bool);
    void setChallengeArenaFlg(int);
    // members
    bool m_338;
    char _p339[0x3];
    int m_33c;
    void* m_340;
    bool m_348;
    char _p349[0xf];
    void* m_358;
    int m_360;
    char _p364[0x4];
    void* m_368;
    bool m_370;
    char _p371[0x1];
    bool m_372;
    char _p373[0x1];
    int m_374;
};
