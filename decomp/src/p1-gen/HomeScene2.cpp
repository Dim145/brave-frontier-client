#include <string>

#include "cocos2d.h"

class GameSprite : public cocos2d::CCSprite
{
};

class BitmapLabel : public cocos2d::CCLabelBMFont
{
public:
    virtual void setScale(float scale);
};

class LayoutCache
{
public:
    float getWidth();
    float getHeight();
};

class LayoutCacheList
{
public:
    LayoutCache *getObject(std::string name);
};

class GameLayer
{
public:
    static GameLayer *shared();
    cocos2d::CCNode *getNode(int layerId);
    void removeChild(int layerId, cocos2d::CCNode *node);
    void addChild(int layerId, int zOrder, cocos2d::CCNode *node);
};

class GameUtils
{
public:
    static GameSprite *getCntBadgeIconRedS();
    static BitmapLabel *getBitmapLabel(std::string text);
    static void setCntBadge(int layerId, float x, float y, float width, float height, GameSprite *icon, BitmapLabel *label);
};

class GameScene
{
public:
    virtual ~GameScene();

protected:
    char m_pad8[0x208 - 8];
    LayoutCacheList *m_layoutCacheList; // 0x208
};

class HomeScene2 : public GameScene
{
public:
    void setPresentCntBadge();

private:
    char m_pad210[0x350 - 0x210];
    float m_presentBtnX;                // 0x350
    float m_presentBtnY;                // 0x354
    char m_pad358[0x448 - 0x358];
    cocos2d::CCNode *m_presentBadge;    // 0x448
};

void HomeScene2::setPresentCntBadge()
{
    float posX = m_presentBtnX;
    float posY = m_presentBtnY;

    cocos2d::CCNode *node = GameLayer::shared()->getNode(34);
    if (node)
        GameLayer::shared()->removeChild(6, node);
    if (m_presentBadge)
        GameLayer::shared()->removeChild(6, m_presentBadge);

    GameSprite *icon = GameUtils::getCntBadgeIconRedS();
    GameLayer::shared()->addChild(6, 9, icon);
    BitmapLabel *label = GameUtils::getBitmapLabel("!");
    GameLayer::shared()->addChild(6, 9, label);

    LayoutCache *cache = m_layoutCacheList->getObject("present_new_btn");
    GameUtils::setCntBadge(6, posX - 5.0f, posY + 3.0f, cache->getWidth(), cache->getHeight(), icon, label);
    label->setScale(0.7f);
}
