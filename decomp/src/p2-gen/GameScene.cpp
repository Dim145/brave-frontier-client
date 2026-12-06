#include <string>

#include "cocos2d.h"

using namespace cocos2d;

class GameSprite : public CCSprite
{
public:
    static GameSprite *init(CCTexture2D *texture);
    void setPosition(float x, float y);
    std::string getFileName();
};

class GameLayer
{
public:
    static GameLayer *shared();
    static float getOffsetY();
    CCLayer *getLayer(int index);
    void clear(int index);
    void addChild(int index, CCNode *node);
};

class SuperAnimList
{
public:
    void removeAllAnime();
};

class BgAnimList : public SuperAnimList
{
public:
    static BgAnimList *shared();
};

class BaseScene
{
public:
    static CCTexture2D *getTextureForLocal(const std::string &path);
};

extern std::string baseLayerSpriteName;

class GameScene
{
public:
    void setBaseLayer(GameSprite *sprite);
    void setBaseLayerForLocalPath(const char *path);
};

// Scaffolding: setBaseLayer is defined in the same file as setBaseLayerForLocalPath and does not use
// `this`; clang then passes an undefined `this` at the call. Body reconstructed plausibly, still
// different from the original.
void GameScene::setBaseLayer(GameSprite *sprite)
{
    if (sprite == NULL)
        return;
    GameLayer::shared()->clear(1);
    BgAnimList::shared()->removeAllAnime();
    sprite->setPosition(160.0f, GameLayer::getOffsetY() + 240.0f);
    sprite->setAnchorPoint(CCPoint(0.5f, 0.5f));
    GameLayer::shared()->addChild(1, sprite);
    baseLayerSpriteName = sprite->getFileName();
    sprite->setScale(sprite->getScale());
}

void GameScene::setBaseLayerForLocalPath(const char *path)
{
    CCLayer *layer = GameLayer::shared()->getLayer(1);
    if (baseLayerSpriteName == path && layer->getChildrenCount() > 0)
        return;
    GameSprite *sprite = GameSprite::init(BaseScene::getTextureForLocal(path));
    setBaseLayer(sprite);
}
