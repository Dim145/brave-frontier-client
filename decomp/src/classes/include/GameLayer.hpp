#pragma once
// GameLayer: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BaseScene;
class ColosseumPartySetScene;
class GameScene;
class GameSprite;
class ScrlLayer;
class GameLayer : public cocos2d::CCObject {
public:
    static GameLayer* shared();
    GameLayer();
    float getOffsetX();
    static float getOffsetY();
    void update();
    ScrlLayer* getLayer(int);
    std::string addScene(void*);
    void setWallPaper();
    void setPosition(int, float, float);
    void setOpacity(int);
    void setOpacity(int, int);
    void setNodeOpacity(cocos2d::CCNode*, int);
    int getNodeOpacity(cocos2d::CCNode*);
    void fadeOutStart(int);
    int fadeOut(int, int);
    void fadeInStart(int);
    bool fadeIn(int, int);
    int isMask(GameSprite*);
    void setTransParentNodeList();
    void setTransParentNodeList(int);
    bool needFadeIn();
    GameScene* clear();
    void clear(int);
    void clearZorder(int, int);
    void clearTrnsList();
    void clearWork();
    void clearWorkSpecial();
    void removeMask(int);
    BaseScene* clear(int, int);
    void addChild(int, cocos2d::CCNode*);
    void addChild(int, int, cocos2d::CCNode*);
    bool containsChild(int, cocos2d::CCNode*);
    void removeChild(int, cocos2d::CCNode*);
    void removeChild(int, cocos2d::CCNode*, bool);
    void removeChild(cocos2d::CCNode*);
    void removeChild(cocos2d::CCNode*, bool);
    void addSprite(int, GameSprite*, int, int, int);
    void* getNode(int);
    void* getNodeStatus(int);
    void* getNodeStatusReverse(int);
    void* getNodeStatus(int, int);
    std::string touchBeganForGameLayer(cocos2d::CCTouch*, cocos2d::CCEvent*);
    std::string touchMovedForGameLayer(cocos2d::CCTouch*, cocos2d::CCEvent*);
    std::string touchEndedForGameLayer(cocos2d::CCTouch*, cocos2d::CCEvent*);
    std::string touchCancelledForGameLayer(cocos2d::CCTouch*, cocos2d::CCEvent*);
    float getScrlX(int);
    float getScrlY(int);
    void scrlLayer(int, cocos2d::CCPoint);
    void reEntry(int, cocos2d::CCNode*);
    void reEntry(int, int, cocos2d::CCNode*);
    void setClip(int, float, float, float, float);
    bool isScrlArea(cocos2d::CCTouch*);
    void pauseNodeActions();
    void resumeNodeActions();
    std::string removeScene(BaseScene*);
    void* getParentLayer(cocos2d::CCNode*);
    ColosseumPartySetScene* setActive(int, bool);
    void setActive(int, int, bool);
    void setVisible(int, bool);
    void* setMask(std::string, int, float, float, float, float, int, int, cocos2d::_ccColor3B);
    void setMask(GameSprite*);
    void removeMask();
    void removeMask(std::string);
    void* getMask(std::string);
    void* getMask(int);
    std::string getNextMaskTag();
    void reorderChid(int, int, cocos2d::CCNode*);
    void setFadeOutList(int);
    void setFadeInList(int);
    int isDispNode(int, cocos2d::CCNode*);
    int isRunninngAction(int);
    bool isFade();
    bool isSlide();
    bool isSlide(int);
    void* getAllNodeList(int);
    void scrollBy(int, cocos2d::CCPoint, float);
    void scrollTo(int, cocos2d::CCPoint, float);
    void setVisible(int, int, bool);
    void setSlideEnable(int, bool);
    std::string setSlideEnable(int, int, bool);
    std::string initScrl();
    void setModifyTransList(bool);
    void setIPhoneXWallpaper(bool);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    void* m_28;
    void* m_30;
    bool m_38;
    bool m_39;
};
