#include <string>

#include "cocos2d.h"

class StringLabelList : public cocos2d::CCNode
{
public:
    void setShadowFlg(bool shadow);
    void setZorder(int zOrder);
};

class UserFontSetting
{
public:
    static UserFontSetting *shared();
    void setActiveFont(std::string font);
    void resetFont();
};

class GraphicUtils
{
public:
    static StringLabelList *drawString(int layerId, std::string text, float x, float y, float width, float height,
                                       cocos2d::ccColor3B color, int align, int fontSize);
};

class GuildRaidBaseScene
{
public:
    StringLabelList *labelSet(int layerId, std::string text, int x, int y, int width, int height, int align,
                              bool bold, cocos2d::ccColor3B color, int fontSize, int zOrder);
};

StringLabelList *GuildRaidBaseScene::labelSet(int layerId, std::string text, int x, int y, int width, int height,
                                              int align, bool bold, cocos2d::ccColor3B color, int fontSize, int zOrder)
{
    if (fontSize == 0)
        fontSize = 12;
    if (bold)
        UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
    StringLabelList *label = GraphicUtils::drawString(layerId, text.c_str(), x, y, width, height, color, align, fontSize);
    label->setShadowFlg(false);
    if (bold)
        UserFontSetting::shared()->resetFont();
    label->_setZOrder(zOrder);
    label->setZorder(zOrder);
    return label;
}
