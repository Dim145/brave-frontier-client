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
                                             CCTexture2D *texture2);
    void setZorder(int zOrder);
    void setIsVisible(bool visible);
    void setIsEnable(bool enable);
    void setTouchEnable(bool enable);
};

class BaseScene
{
public:
    static CCTexture2D *getTextureForResource(const std::string &path);
};

class GameScene : public BaseScene
{
public:
    SpriteButton *getCacheSpriteButton(const std::string &name, const std::string &group);
    void setCacheSpriteButton(const std::string &name, const std::string &group, SpriteButton *button);
};

class SummonerWeaponDescriptionScene : public GameScene
{
public:
    void setFrameAdvanceBtn(bool flg);

private:
    char m_pad[0x208];
    LayoutCacheList *m_layoutCacheList; // 0x208
};

void SummonerWeaponDescriptionScene::setFrameAdvanceBtn(bool flg)
{
    LayoutCache *cache = m_layoutCacheList->getObject("frame_advance_btn");
    float x = cache->getX();
    float y = cache->getY();
    std::string name = "advanceFrame";
    SpriteButton *button = getCacheSpriteButton(name, "");
    if (button == NULL) {
        button = SpriteButton::initForChangeSprite(23, x, y, 113,
                                                   getTextureForResource("motion_single_frame_btn_1.png"),
                                                   getTextureForResource("motion_single_frame_btn_2.png"));
        button->setZorder(10);
        setCacheSpriteButton(name, "", button);
    }
    if (flg) {
        button->setTag(113);
        button->setIsVisible(true);
        button->setIsEnable(true);
        button->setTouchEnable(true);
    } else {
        button->setIsVisible(false);
        button->setIsEnable(false);
        button->setTouchEnable(false);
        button->setTag(-1);
    }
}
