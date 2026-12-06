#include "GameScene.hpp"

extern bool FUNC_UNIT_VIRTUALLY;

class LayoutCache
{
public:
    float getX();
    float getY();
    float getWidth();
    float getHeight();
    int getFontSize();
};

class LayoutCacheList
{
public:
    LayoutCache *getObject(std::string name);
};

class UnitMst : public cocos2d::CCObject
{
public:
    std::string getUnitID();
    int getRare();
};

class UnitMstList
{
public:
    static UnitMstList *shared();
    UnitMst *getObject(std::string unitID);
};

class UnitExtMst : public cocos2d::CCObject
{
public:
    bool isExtraSkillFlgGiveUnit();
};

class UnitExtMstList
{
public:
    static UnitExtMstList *shared();
    UnitExtMst *getObject(std::string unitID);
};

class ExtraPassiveSkillMst : public cocos2d::CCObject
{
public:
    virtual int getGroupID() const;
    virtual void setGroupID(int groupID);
    virtual int getPriority() const;
    virtual void setPriority(int priority);
    virtual int getSkillType() const;
    virtual void setSkillType(int skillType);
    virtual int getRare() const;
    virtual void setRare(int rare);
};

class ExtraPassiveSkillMstList
{
public:
    static ExtraPassiveSkillMstList *shared();
    ExtraPassiveSkillMst *getObject(std::string id);
};

class GuildExchangeMst
{
public:
    const std::string &getID() { return m_id; }
    int getType() { return m_type; }
    std::string getItemID() { return m_itemID; }
    int getCount() { return m_count; }
    std::string getExtraSkillID() { return m_extraSkillID; }
    std::string getDescription() { return m_description; }
    const std::string &getTradeName() const;

private:
    std::string m_id;                 // 0x00
    char m_pad[0xc0 - sizeof(std::string)];
    int m_type;                       // 0xc0
    int m_pad2;
    std::string m_itemID;             // 0xc8
    int m_count;                      // 0xe0
    int m_pad3;
    std::string m_extraSkillID;       // 0xe8
    std::string m_description;        // 0x100
};

class GuildExchangeMstList
{
public:
    static GuildExchangeMstList *shared();
    GuildExchangeMst *find(const char *id);
};

class PresentCommon
{
public:
    static std::string createPresentName(int type, const char *id, int count, const std::string &param);
};

class GameSprite : public cocos2d::CCSprite
{
};

class DrawUtils
{
public:
    static GameSprite *setImage(std::string file, int layer, bool a, bool b, int x, int y, int z);
};

class StringLabelList : public cocos2d::CCNode
{
public:
    void setShadowFlg(bool flg);
    int getStringWidth();
    void setPosition(float x, float y);
};

class GraphicUtils
{
public:
    static StringLabelList *drawString(int layer, std::string text, float x, float y, float w, float h,
                                       cocos2d::ccColor3B color, int align, int fontSize);
    static void fillRect(int layer, float x, float y, float w, float h, cocos2d::ccColor3B color);
};

class UserFontSetting
{
public:
    static UserFontSetting *shared();
    void setActiveFont(std::string font);
    void resetFont();
};

class GuildExchangeDetailScene : public GameScene
{
public:
    void setLayoutUnitName(GuildExchangeMst *mst);

private:
    char m_pad[0x208 - sizeof(GameScene)];
    LayoutCacheList *m_layoutList; // 0x208
    char m_pad2[0x3d4 - 0x210];
    bool m_isExtraUnit;            // 0x3d4
};

void GuildExchangeDetailScene::setLayoutUnitName(GuildExchangeMst *mst)
{
    LayoutCache *cache = m_layoutList->getObject("item_name");
    float x = cache->getX();
    float y = cache->getY();
    float width = cache->getWidth();
    float height = cache->getHeight();
    float fontSize = cache->getFontSize();

    UnitMst *unit = UnitMstList::shared()->getObject(mst->getItemID().c_str());

    {
        std::string name = "<color=255:255:0>";
        UnitExtMst *ext = UnitExtMstList::shared()->getObject(unit->getUnitID());
        if (ext) {
            ext = UnitExtMstList::shared()->getObject(unit->getUnitID());
            if (ext && ext->isExtraSkillFlgGiveUnit())
                name = "<color=190:136:244>";
        }

        int rare = unit->getRare();
        ext = UnitExtMstList::shared()->getObject(unit->getUnitID());
        if (ext) {
            ext = UnitExtMstList::shared()->getObject(unit->getUnitID());
            if (ext && ext->isExtraSkillFlgGiveUnit()) {
                GuildExchangeMst *exchange = GuildExchangeMstList::shared()->find(mst->getID().c_str());
                if (exchange) {
                    ExtraPassiveSkillMst *skill =
                        ExtraPassiveSkillMstList::shared()->getObject(exchange->getExtraSkillID());
                    if (skill) {
                        rare = skill->getRare();
                        m_isExtraUnit = true;
                    }
                }
            }
        }

        if (rare == 8 && FUNC_UNIT_VIRTUALLY) {
            name += "";
            GameSprite *icon = DrawUtils::setImage("phantom_icon.png", 12, false, false, (int)x, (int)(y + 1.0f), 100);
            icon->setScale(0.5f);
            x += 10;
        } else {
            for (int i = 0; i < rare; i++)
                name += "★";
        }
        name += "</color> ";

        std::string tradeName = mst->getTradeName();
        if (!tradeName.empty()) {
            name += tradeName;
        } else {
            name += PresentCommon::createPresentName(mst->getType(), mst->getItemID().c_str(), mst->getCount(),
                                                     std::string());
        }

        UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
        StringLabelList *label = GraphicUtils::drawString(12, name.c_str(), x, y - 2, width + 100, height,
                                                          cocos2d::ccc3(255, 255, 255), 4, (int)fontSize);
        UserFontSetting::shared()->resetFont();
        label->setShadowFlg(false);
        if (label && !m_isExtraUnit && label->getStringWidth() >= 196) {
            label->setScale(0.8f);
            label->setPosition(x - 4, y - 2);
            label->draw();
        }
    }

    cache = m_layoutList->getObject("separate_bar1");
    x = cache->getX();
    y = cache->getY();
    width = cache->getWidth();
    fontSize = cache->getFontSize();
    GraphicUtils::fillRect(12, x, y, width, 1.0f, GameScene::getSystemColor("GOLD_LABEL"));

    cache = m_layoutList->getObject("efficacy_desc");
    x = cache->getX();
    y = cache->getY();
    width = cache->getWidth();
    height = cache->getHeight();
    fontSize = cache->getFontSize();
    std::string description = mst->getDescription();
    if (description.length() > 101)
        fontSize -= 3;
    UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
    StringLabelList *descLabel = GraphicUtils::drawString(12, description.c_str(), x, y, width, height, cocos2d::ccc3(255, 255, 255), 4,
                                     (int)fontSize);
    UserFontSetting::shared()->resetFont();
    descLabel->setShadowFlg(false);
}
