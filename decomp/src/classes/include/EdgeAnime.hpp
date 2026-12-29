#pragma once
// EdgeAnime: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class EdgeAnimeCgg;
class EdgeAnimeCgs;
class EdgeAnimeCgsFrame;
class GameSprite;
class GuildRaidFieldScene;
class SuperAnimEx;
class EdgeAnime : public cocos2d::CCNode {
public:
    // overrides a cocos2d method (use its return type): virtual ? getScaleX(); // 0x50
    // overrides a cocos2d method (use its return type): virtual ? setScaleX(float); // 0x58
    // overrides a cocos2d method (use its return type): virtual ? getScaleY(); // 0x60
    // overrides a cocos2d method (use its return type): virtual ? setScaleY(float); // 0x68
    // overrides a cocos2d method (use its return type): virtual ? setTag(int); // 0x110
    EdgeAnime();
    ~EdgeAnime();
    void init(int, cocos2d::CCMutableArray<cocos2d::CCTexture2D*>*, EdgeAnimeCgg*, bool);
    void setIsVisible(bool);
    void setOpacity(int);
    void init(int, cocos2d::CCTexture2D*, EdgeAnimeCgg*, bool);
    void init(int, cocos2d::CCTexture2D*, EdgeAnimeCgg*, EdgeAnimeCgs*, bool);
    void addCgs(int, EdgeAnimeCgs*, int);
    void setActiveCgs(int);
    void init(int, cocos2d::CCMutableArray<cocos2d::CCTexture2D*>*, EdgeAnimeCgg*, EdgeAnimeCgs*, bool);
    void init(int, cocos2d::CCSpriteBatchNode*, EdgeAnimeCgg*, EdgeAnimeCgs*);
    void initSam(int, std::string, int);
    void addCgs(int, int, int);
    void modCgs(int, int, int);
    void addCgsWithNextCgsID(int, EdgeAnimeCgs*, int);
    void reset();
    bool existCgs(int);
    EdgeAnimeCgs* getActiveCgs();
    int getActiveCgsID();
    void setRandomCgs();
    void changeLayer(int);
    void changeTexrure(cocos2d::CCTexture2D*);
    void changeTexrure(cocos2d::CCTexture2D*, int);
    void setCggSpriteForBatchNode(EdgeAnimeCgsFrame*, float, float);
    bool getIsVisible();
    void setSpriteOpacity(GameSprite*);
    void setCggSprite(EdgeAnimeCgsFrame*, float, float);
    void clear();
    void setAnimeSlow(float);
    int getAnimeSlow();
    void setPosition(float, float);
    void setScale(float);
    void action();
    void copyActionParam();
    int getMaxFrame(int);
    int getAnimeIndex();
    bool isEnd();
    void setLayerID(int);
    void setTouchArea(int, int, float, float, float, float);
    bool getIsFlipX();
    GuildRaidFieldScene* setIsFlipX(bool);
    bool getIsFlipY();
    void setIsFlipY(bool);
    void setZorder(int);
    int getZorder();
    int getOpacity();
    void pauseAnime();
    void resumeAnime();
    bool isPause();
    bool getIsEnable();
    void setIsEnable(bool);
    void setWaitFrame(int);
    int getWaitFrame();
    std::string getAnimeID();
    void setAnimeID(std::string);
    float getAnimeX();
    float getAnimeY();
    void setRotate(int);
    cocos2d::CCSize getSize();
    cocos2d::CCSize getSize(int);
    void runEdgeAction(cocos2d::CCAction*);
    void runEdgeAction(cocos2d::CCAction*, bool);
    bool getIsStart();
    void stopEdgeActions();
    bool isRunnningActions();
    void* getSAM(); // SuperAnim::SuperAnimNode* getSAM();
    int getLayerID();
    void setName(std::string);
    void setAnimeCounter(int);
    int getAnimeCounter();
    int getFirstFrameNumOfCurLabel();
    int getLastFrameNumOfCurLabel();
    int getCurFrame();
    // members
    char _p15c[0x4];
    void* m_160;
    SuperAnimEx* m_168;
    int m_170;
    float m_174;
    float m_178;
    float m_17c;
    float m_180;
    char _p184[0x4];
    int m_188;
    int m_18c;
    float m_190;
    char _p194[0x4];
    void* m_198;
    void* m_1a0;
    void* m_1a8;
    void* m_1b0;
    void* m_1b8;
    EdgeAnimeCgs* m_1c0;
    int m_1c8;
    int m_1cc;
    bool m_1d0;
    bool m_1d1;
    char _p1d2[0x2];
    int m_1d4;
    bool m_1d8;
    char _p1d9[0x3];
    int m_1dc;
    short m_1e0;
    char _p1e2[0x2];
    int m_1e4;
    bool m_1e8;
    bool m_1e9;
    char _p1ea[0x2];
    int m_1ec;
    bool m_1f0;
    char _p1f1[0x7];
    std::string m_1f8;
    bool m_210;
    char _p211[0x7];
    GameSprite* m_218;
    double m_220;
    bool m_228;
    bool m_229;
    bool m_22a;
    char _p22b[0x5];
    void* m_230;
    double m_238;
    int m_240;
    bool m_244;
    char _p245[0x3];
    void* m_248;
    void* m_250;
    void* m_258;
    bool m_260;
};
