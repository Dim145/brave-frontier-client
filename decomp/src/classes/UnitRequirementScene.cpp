// UnitRequirementScene: functions in the order of the library
#include "UnitRequirementScene.hpp"
#include "BasePartyInfoList.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "ParamList.hpp"
#include "ScrlLayer.hpp"
#include "SpriteButton.hpp"
#include "TextManager.hpp"
#include "TextureCacheList.hpp"
#include "UICacheList.hpp"
#include "UnitRequirementInfo.hpp"
#include "UnitRequirementList.hpp"
#include "UserPartyDeckList.hpp"
#include "UserPartyInfo.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitRequirementScene::UnitRequirementScene() : GameScene("UnitRequirementScene") {
    m_340 = "";
    m_368 = nullptr;
    m_370 = nullptr;
}
UnitRequirementScene::~UnitRequirementScene() {
}
void UnitRequirementScene::initConnect() { m_170 &= 4294963199; }
void UnitRequirementScene::downloadFiles() { m_170 &= 4294959103; }
void UnitRequirementScene::loadFiles() { m_170 &= 4294950911; }
void UnitRequirementScene::initialize()
{
    loadLayout("layout_unit_requirement.csv");
    LayoutCache* frame = m_208->getObject(std::string("unit_info_frame"));
    float fx = frame->getX();
    float fy = frame->getY();
    float fw = frame->getWidth();
    float fh = frame->getHeight();
    GraphicUtils::drawSystemWindow(0x42, fx, fy, fw, fh);
    LayoutCache* titleLayout = m_208->getObject(std::string("unit_info_title"));
    {
        std::string text = TextManager::shared()->getText("UNIT_REQUIREMENT_TITLE");
        GraphicUtils::drawEnclosedString(0x42, text, titleLayout->getX(), titleLayout->getY(), titleLayout->getWidth(), titleLayout->getHeight(), GameScene::getSystemColor(std::string("WHITE_LABEL")), 4, titleLayout->getFontSize(), 0, false);
    }
    LayoutCache* back = m_208->getObject(std::string("back_button"));
    float bx = back->getX();
    float by = back->getY();
    {
        std::string n1("notice_close_btn.png");
        cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(n1);
        std::string n2("notice_close_btn.png");
        cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(n2);
        SpriteButton::initForChangeSprite(0x42, bx, by, 5, t1, t2);
    }
    LayoutCache* top = m_208->getObject(std::string("unit_frame_top"));
    float ux = top->getX();
    float uy = top->getY();
    float uw = top->getWidth();
    float uh = top->getHeight();
    GraphicUtils::fillRect(0x42, ux, uy, uw, uh, GameScene::getSystemColor(std::string("GOLD_LABEL")));
    setUnitsList();
}
template<> void cocos2d::CCMutableArray<UnitRequirementInfo*>::addObject(UnitRequirementInfo*);
static inline size_t lenOf(const std::string& s) { return s.length(); }
void UnitRequirementScene::setUnitsList()
{
    if (lenOf(m_340) == 0)
        return;

    m_368 = new cocos2d::CCMutableArray<UnitRequirementInfo*>();
    m_370 = new cocos2d::CCMutableArray<UnitRequirementInfo*>();
    m_378 = new cocos2d::CCMutableArray<UnitRequirementInfo*>();

    BasePartyInfoList* party = UserPartyDeckList::shared()->getObject(UserTeamInfo::shared()->getActiveDeckNum());

    for (int i = 0; i < UnitRequirementList::shared()->getCount(); i++) {
        UnitRequirementInfo* info = UnitRequirementList::shared()->getObject(i);
        if (info->getmissionID().compare(m_340) != 0)
            continue;
        if (info->getRequirementFlag() == 1) {
            m_368->addObject(info);
            m_378->addObject(info);
        } else if (info->getRequirementFlag() == 0) {
            m_370->addObject(info);
            m_378->addObject(info);
        }
    }

    if (m_368->count() == 0 && m_370->count() == 0)
        return;

    m_338 = 0;

    if (m_368->count() != 0) {
        LayoutCache* titleLayout = m_208->getObject("unit_required_title");
        {
            std::string title = TextManager::shared()->getText("NEED_CAP");
            m_358 = GraphicUtils::drawEnclosedString(0x42, title, titleLayout->getX(), titleLayout->getY(), titleLayout->getWidth(), titleLayout->getHeight(),
                GameScene::getSystemColor("WHITE_LABEL"), 4, titleLayout->getFontSize(), 0, false);
        }
        LayoutCache* base = m_208->getObject("unit_required_base");
        float x = base->getX();
        float y = base->getY();
        float w = base->getWidth();
        for (unsigned int i = 0; i < m_368->count(); i++) {
            UnitRequirementInfo* info = m_368->getObjectAtIndex(i);
            std::string cacheKey = GameUtils::getCacheKeyUserUnit("unit_num_required" + CommonUtils::IntToString(m_338));
            if (!m_210->exist(cacheKey)) {
                std::string unitId = "";
                bool mask = true;
                if (info->getSeries().compare("-1") == 0) {
                    for (int k = 0; k < 5; k++) {
                        UserPartyInfo* p = party->getObjectWithOrder(k);
                        if (p) {
                            UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(p->getUserUnitID());
                            if (u && u->getUnitID() == info->getUnitID()) {
                                mask = false;
                                break;
                            }
                        }
                    }
                    unitId = info->getUnitID();
                } else {
                    std::vector<std::string> ids = CommonUtils::split(info->getUnitID(), ",");
                    for (size_t j = 0; j < ids.size(); j++) {
                        for (int k = 0; k < 5; k++) {
                            UserPartyInfo* p = party->getObjectWithOrder(k);
                            if (p) {
                                UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(p->getUserUnitID());
                                if (u) { if (u->getUnitID() == ids[j]) { mask = false; break; } }
                            }
                        }
                        if (!mask)
                            break;
                    }
                    unitId = ids[0];
                }
                {
                std::string thumName = "unit_thum";
                std::string thumDef = GameUtils::getUnitListThumDef(unitId);
                GameSprite* sprite = getCacheSpriteForLocal(0x43, cacheKey, thumName, thumDef);
                if (mask)
                    sprite->setMask();
                sprite->setTag(m_338 + 6);
                sprite->setPosition(x + w * (int)i, y);
                TextureCacheList::shared()->add(thumDef, sprite->getTexture());
                }
                m_338++;
            }
        }
    }

    if (m_370->count() != 0) {
        LayoutCache* titleLayout = m_208->getObject("unit_optional_title");
        ParamList::shared()->setValue("optional_count", m_370->getObjectAtIndex(0)->getOptionalCount());
        float ofs = 0.0f;
        {
            std::string title = TextManager::shared()->getText("UNIT_REQUIREMENT_OPTIONAL");
            m_360 = GraphicUtils::drawEnclosedString(0x42, title, titleLayout->getX(), titleLayout->getY() + ofs, titleLayout->getWidth(), titleLayout->getHeight(),
                GameScene::getSystemColor("WHITE_LABEL"), 4, titleLayout->getFontSize(), 0, false);
        }
        LayoutCache* base = m_208->getObject("unit_optional_base");
        float x = base->getX();
        float y = base->getY();
        float w = base->getWidth();
        float by = y + ofs;
        bool mask = true;
        for (unsigned int i = 0; i < m_370->count(); i++) {
            UnitRequirementInfo* info = m_370->getObjectAtIndex(i);
            float h = base->getHeight();
            int row = i / 5;
            float fr = row;
            float py = (h + 8.0f) * fr;
            std::string cacheKey = GameUtils::getCacheKeyUserUnit("unit_num_optional" + CommonUtils::IntToString(m_338));
            if (!m_210->exist(cacheKey)) {
                for (int k = 0; k < 5; k++) {
                    UserPartyInfo* p = party->getObjectWithOrder(k);
                    if (p) {
                        UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(p->getUserUnitID());
                        if (u && u->getUnitID() == info->getUnitID())
                            mask = false;
                    }
                }
                std::string unitId = info->getUnitID();
                {
                std::string thumName = "unit_thum";
                std::string thumDef = GameUtils::getUnitListThumDef(unitId);
                GameSprite* sprite = getCacheSpriteForLocal(0x43, cacheKey, thumName, thumDef);
                if (mask)
                    sprite->setMask();
                sprite->setTag(m_338 + 6);
                int col = i - row * 5;
                sprite->setPosition(x + w * col, by + py);
                TextureCacheList::shared()->add(thumDef, sprite->getTexture());
                }
                m_338++;
            }
        }

        LayoutCache* area = m_208->getObject("scroll_area");
        int n = area->getHeight() / (base->getHeight() - 15.0f);
        unsigned int rows = m_370->count() / 5;
        ScrlLayer* layer = GameLayer::shared()->getLayer(0x43);
        if (rows < n) {
            layer->clearClip();
            removeScrollBar(0x43);
        } else {
            LayoutCache* bar = m_208->getObject("scroll_bar");
            LayoutCache* clip = m_208->getObject("clip_area");
            int total = (base->getHeight() - 15.0f) * (m_370->count() / 5 + m_370->count() % 5);
            setScrollBar(0x43, 0x42, bar->getX(), bar->getY() + ofs, bar->getWidth(), bar->getHeight(), total - area->getHeight());
            layer->setClip(clip->getX(), clip->getY() + ofs, clip->getWidth(), clip->getHeight());
            layer->setScrlArea(area->getX(), area->getY() + ofs, area->getWidth(), area->getHeight());
        }
    }
}
void UnitRequirementScene::onSceneVisible() {
    GameScene::onSceneVisible();
    GameLayer::shared()->setActive(0x43, true);
}
void UnitRequirementScene::onSceneInvisible() {
    GameScene::onSceneInvisible();
    GameLayer::shared()->clear(0x43);
    GameLayer::shared()->clear(0x42);
}
void UnitRequirementScene::setLayoutControl(LayoutControl* lc) {
    std::string id = lc->getCustomID();
    float off = GameLayer::getOffsetY();
    if (off != 0.0f) {
        if (id.compare("footer_ticker") != 0 && id.compare("package_btn") != 0)
            lc->setY(lc->getY() + off * 0.5f);
        if (id.compare("clip_area") == 0)
            lc->setHeight(lc->getHeight());
        else if (id.compare("scroll_area") == 0)
            lc->setHeight(lc->getHeight());
        else if (id.compare("scroll_bar") == 0)
            lc->setHeight(lc->getHeight());
    }
    m_208->addObject(lc);
}
void UnitRequirementScene::updateEvent() {  }
bool UnitRequirementScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    if (isTouchObject(5, t)) {
        popScene(false);
        return true;
    }
    return false;
}
void UnitRequirementScene::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    bool hit = GameUtils::isTouchRect(t, m_208->getObject(std::string("scroll_area")));
    if (!hit)
        return;
    int y = GameLayer::shared()->getScrlY(0x43);
    for (int i = 0; i < m_338; i++) {
        if (BaseScene::isTouchObject(i + 6, t, 0, y)) {
            playOkSe();
            if ((unsigned int)i < m_378->count()) {
                UnitRequirementInfo* info = m_378->getObjectAtIndex(i);
                if (info) {
                    changeConfirmSceneWithUnitThum(7, info->getHint(), info->getUnitID());
                    GameLayer::shared()->setActive(0x43, false);
                }
            }
            break;
        }
    }
}
void UnitRequirementScene::setfakeReq() {
    int n = 0;
    for (;;) {
        UnitRequirementInfo* info = new UnitRequirementInfo();
        int id = 0x271b + n;
        info->setHint("This is a test unit " + CommonUtils::IntToString(id));
        info->setUnitID(CommonUtils::IntToString(id));
        info->setMissionID(m_340);
        info->setRequirementFlag(0);
        UnitRequirementList::shared()->addObject(info);
        n++;
        if (n == 5)
            break;
    }
}
void UnitRequirementScene::setMissionID(std::string a0) { m_340 = a0; }
void UnitRequirementScene::noticeOK(int v) {
    GameScene::noticeOK(v);
    if (v == 7)
        GameLayer::shared()->setActive(0x43, true);
}
