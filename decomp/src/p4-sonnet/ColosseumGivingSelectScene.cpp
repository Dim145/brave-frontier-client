#include "GameScene.hpp"

class LayoutCache
{
public:
    float getX();
    float getY();
    float getWidth();
    float getHeight();
    void setPoint(cocos2d::CCPoint point);
    void setSize(cocos2d::CCSize size);
};

class LayoutCacheList
{
public:
    LayoutCache *getObject(std::string name);
};

class DrawUtils
{
public:
    static void setRect(int layer, int x, int y, int w, int h, cocos2d::ccColor3B color, int alpha, int z);
    static void setLabelLayout(LayoutCache *cache, int layer, std::string text, int a, bool b, int c, int d,
                               cocos2d::ccColor3B color, int size);
};

class ColosseumGivingSelectScene : public GameScene
{
public:
    void descriptionText();
    void imgSet(std::string name, std::string file, int layer, bool a, bool b, int c, int d);

private:
    char m_pad[0x208 - sizeof(GameScene)];
    LayoutCacheList *m_layoutList; // 0x208
    char m_pad2[0x338 - 0x210];
    int m_type;                    // 0x338
};

void ColosseumGivingSelectScene::descriptionText()
{
    std::string name = "msg_window";
    LayoutCache *window = m_layoutList->getObject(name);
    if (window) {
        int x = window->getX() + 5;
        int y = window->getY() + 4;
        int w = window->getWidth() - 8;
        int h = window->getHeight() - 7;
        DrawUtils::setRect(7, x, y, w, h, cocos2d::ccc3(0, 0, 0), 180, -1);
    }
    imgSet(name, "arena_rank_window.png", 7, true, false, 1, 0);

    std::string text;
    if (m_type == 1)
        text = getText("ARENA_COLOSSEUM_GIVING_MSG1");
    if (m_type == 2)
        text = getText("ARENA_COLOSSEUM_GIVING_MSG2");

    LayoutCache *cache = m_layoutList->getObject("msg_text");
    if (cache) {
        cocos2d::CCSize size;
        cocos2d::CCPoint point;
        point.x = cache->getX() + 10;
        point.y = cache->getY();
        cache->setPoint(point);
        size.width = cache->getWidth() - 10;
        size.height = cache->getHeight();
        cache->setSize(size);
        DrawUtils::setLabelLayout(cache, 7, text, 1, true, -5, 3, cocos2d::ccc3(255, 255, 255), 11);
    }
}
