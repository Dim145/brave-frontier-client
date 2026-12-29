#pragma once
// UnitEvoDetailScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitEvoMst;
class UnitEvoDetailScene : public GameScene {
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
    UnitEvoDetailScene();
    ~UnitEvoDetailScene();
    void setUnitInfoBf();
    void setUnitInfoAf();
    void setElemUnitInfo();
    bool isEvo();
    bool touchBegS(cocos2d::CCTouch*, cocos2d::CCEvent*);
    void setElemUnit2();
    void setElemUnit();
    std::string getCacheUnitType(int);
    std::string getCacheUnitElem(int);
    void setElemUnitDetail(std::string, std::string);
    void setCacheUnitType(int, std::string);
    void setCacheUnitElem(int, std::string);
    bool checkContainDeck(std::string);
    std::string getUnitCacheKey(std::string);
    std::string getItemCacheKey(std::string);
    bool isEvo2();
    // members
    int m_338;
    bool m_33c;
    char _p33d[0x3];
    int m_340;
    char _p344[0x4];
    std::string m_348;
    UnitEvoMst* m_360;
    bool m_368;
    char _p369[0x3];
    int m_36c;
};
