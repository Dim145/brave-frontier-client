#include <string>

#include "cocos2d.h"

using namespace cocos2d;

class LayoutCache
{
public:
    float getX();
    float getY();
};

class LayoutCacheList
{
public:
    LayoutCache *getObject(std::string name);
};

class SpriteButton : public CCNode
{
public:
    static SpriteButton *initForChangeSprite(int layerId, float x, float y, int tag, CCTexture2D *texture1,
                                             CCTexture2D *label1, CCTexture2D *texture2, CCTexture2D *label2);
};

class BaseScene
{
public:
    static CCTexture2D *getTextureForResource(const std::string &path);
};

class GameScene : public BaseScene
{
};

class RaidSceneBase : public GameScene
{
};

class RaidItemEditScene : public RaidSceneBase
{
public:
    void setButtonLayout();

private:
    char m_pad[0x208];
    LayoutCacheList *m_layoutCacheList; // 0x208
    char m_pad2[0x348 - 0x210];
    int m_layerId;                      // 0x348
};

void RaidItemEditScene::setButtonLayout()
{
    LayoutCache *cache = m_layoutCacheList->getObject("full_btn");
    SpriteButton::initForChangeSprite(m_layerId, cache->getX(), cache->getY(), 4003,
                                      getTextureForResource("sub_m_btn1.png"),
                                      getTextureForResource("full_tank_btn_label1.png"),
                                      getTextureForResource("sub_m_btn2.png"),
                                      getTextureForResource("full_tank_btn_label2.png"));

    cache = m_layoutCacheList->getObject("reset_btn");
    SpriteButton::initForChangeSprite(m_layerId, cache->getX(), cache->getY(), 4004,
                                      getTextureForResource("sub_m_btn1.png"),
                                      getTextureForResource("reset_btn_label1.png"),
                                      getTextureForResource("sub_m_btn2.png"),
                                      getTextureForResource("reset_btn_label2.png"));
}
