#pragma once
// SpriteButton: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameSprite;
class SpriteButton : public cocos2d::CCNode {
public:
    // overrides a cocos2d method (use its return type): virtual ? draw(); // 0x1f8
    SpriteButton();
    ~SpriteButton();
    SpriteButton* initForChangeColor(int, float, float, int, GameSprite*);
    void* init(int, float, float, int, int, int, GameSprite*);
    void addLayer();
    void* initForZoom(int, float, float, int, GameSprite*);
    void initForZoom(int, float, float, int, int, GameSprite*);
    static SpriteButton* initForChangeSprite(int, float, float, int, GameSprite*, GameSprite*);
    static SpriteButton* initForChangeSprite(int, float, float, int, GameSprite*, GameSprite*, int);
    static SpriteButton* initForChangeSprite(int, float, float, int, GameSprite*, GameSprite*, GameSprite*, GameSprite*);
    static SpriteButton* initForChangeSprite(int, float, float, int, GameSprite*, GameSprite*, GameSprite*, GameSprite*, int);
    static SpriteButton* initForChangeSprite(int, float, float, int, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*, cocos2d::CCSpriteBatchNode*);
    void init(int, float, float, int, int, int, GameSprite*, GameSprite*);
    SpriteButton* initForChangeSpriteWithBatchNode(int, float, float, int, GameSprite*, GameSprite*, GameSprite*, GameSprite*);
    static SpriteButton* initForChangeSprite(int, float, float, int, cocos2d::CCSpriteBatchNode*, cocos2d::CCRect, cocos2d::CCRect);
    void updatePosition();
    void setIsVisible(bool);
    void setIsEnable(bool);
    static SpriteButton* initForChangeSprite(int, float, float, int, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*);
    static SpriteButton* initForChangeSprite(int, float, float, int, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*, int);
    static SpriteButton* initForChangeSprite(int, float, float, int, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*);
    static SpriteButton* initForPermChangeSprite(int, float, float, int, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*);
    void initForBitmapLabel(int, float, float, int, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*, char const*, char const*);
    void initForBitmapLabel(int, float, float, int, GameSprite*, GameSprite*, char const*, char const*);
    void initForBitmapLabel(int, float, float, int, GameSprite*, GameSprite*, char const*, char const*, int);
    void setBitmalLabelScale(float);
    float setTouchRect(float, float, float, float);
    void updatePosition(float, float);
    void setButtonX(float);
    void setButtonY(float);
    void setTouchRect();
    void setTouchTag(int);
    void removeBtn();
    void setMask(bool);
    void setTouchEnable(bool);
    bool getIsEnable();
    bool isMask();
    void anime();
    void actionZoom(cocos2d::CCNode*);
    void actionSceneChangeColor(cocos2d::CCNode*);
    void actionSceneChangeSprite(cocos2d::CCNode*);
    bool isRunningAction();
    void copyActionParam();
    GameSprite* getBaseSprite();
    GameSprite* getAnimeSprite();
    GameSprite* getAnimeCaptionSprite();
    void setBaseSprite(GameSprite*);
    GameSprite* getBaseCaptionSprite();
    void setBaseCaptionSprite(GameSprite*);
    void* getTextSprite();
    void setTextSprite(GameSprite*);
    float getButtonX();
    float getButtonY();
    int getButtonType();
    void setButtonType(int);
    void setZorder(int);
    void runButtonAction(cocos2d::CCAction*);
    void changeSprite(int);
    void setOpacity(int);
    void setTextScale(float);
    void removeFromParent();
    int getButtonTag();
    // members
    char _p15c[0x4];
    GameSprite* m_160;
    void* m_168;
    void* m_170;
    void* m_178;
    void* m_180;
    void* m_188;
    void* m_190;
    float m_198;
    float m_19c;
    int m_1a0;
    int m_1a4;
    int m_1a8;
    float m_1ac;
    bool m_1b0;
    bool m_1b1;
    char _p1b2[0x2];
    int m_1b4;
    GameSprite* m_1b8;
    bool m_1c0;
    static void initForChangeSprite(int, float, float, int, GameSprite*, GameSprite*, cocos2d::CCTexture2D*, cocos2d::CCTexture2D*, int);
};
