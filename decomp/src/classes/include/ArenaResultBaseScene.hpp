#pragma once
// ArenaResultBaseScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ArenaRewardItemInfo;
class GameSprite;
class LayoutControl;
class SpriteButton;
class StringLabel;
class ArenaResultBaseScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    void* getPreviewButton();
    void setPreviewButton(SpriteButton*);
    ArenaResultBaseScene(char const*);
    ~ArenaResultBaseScene();
    void slideInLayer(int);
    void slideInLayer(int, float);
    double slideOutLayer(int);
    bool isSlideLayer(int);
    void setMoveLabel(int, std::string, std::string);
    void* setMoveLabel(int, std::string, std::string, float);
    float moveAction(StringLabel*, float, float);
    void setMoveNum(int, std::string, int);
    void* setMoveNum(int, std::string, int, cocos2d::CCPoint);
    void setMoveSprite(int, std::string, GameSprite*);
    void setMoveSprite(int, std::string, GameSprite*, float);
    void moveAction(GameSprite*, float, float);
    bool countUp();
    float getCountAnimeValue(float);
    void* getRewardItemList(int);
    bool existRewardItem(int);
    ArenaRewardItemInfo* getRewadItem(int, int);
    int getRewardItemNum(int);
    void userInfoBack(int);
    void userInfoRank(int);
    int getRankMax();
    int getLoopNum(int);
    // members
    int m_338;
    char _p33c[0x4];
    float m_340;
    float m_344;
    bool m_348;
};
