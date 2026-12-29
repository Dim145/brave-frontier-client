// UnitConfirmScene: functions in the order of the library
#include "UnitConfirmScene.hpp"
#include "BasePartyInfoList.hpp"
#include "BaseScene.hpp"
#include "BitmapLabel.hpp"
#include "CommonUtils.hpp"
#include "ConnectRequestList.hpp"
#include "DeckEditRequest.hpp"
#include "DungeonMst.hpp"
#include "EdgeAnimeList.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "ItemMst.hpp"
#include "ItemMstList.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "MissionMst.hpp"
#include "PartyEditListScene2.hpp"
#include "ReinforcementInfo.hpp"
#include "ScriptEngine.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitStatusInfo.hpp"
#include "UnitTypeMst.hpp"
#include "UnitTypeMstList.hpp"
#include "UserInfo.hpp"
#include "UserPartyInfoList.hpp"
#include "UserTeamInfo.hpp"
using namespace cocos2d;

UnitConfirmScene::UnitConfirmScene() : GameScene("UnitConfirmScene") {
    m_380 = 2;
    m_170 &= ~4;
    m_338 = 2;
    m_33c[0] = 3;
    m_33c[1] = 4;
    m_33c[2] = 5;
    m_33c[3] = 6;
    m_36c = false;
    m_384 = false;
    m_350 = nullptr;
    m_360 = nullptr;
    m_358 = nullptr;
}
void UnitConfirmScene::setLayerID() {
    m_338 = m_380;
    for (int i = 0; i < 4; i++) m_33c[i] = m_380 + i + 1;
}
UnitConfirmScene::~UnitConfirmScene() {
}
void UnitConfirmScene::initConnect() { m_170 &= 4294963199; }
void UnitConfirmScene::downloadFiles() {
    m_170 |= 0x2000;
    if (m_378->isSummoner()) {
        requestSummonerUnitFiles(m_378->getSex(), m_378->getElement(), m_378->getHairID(), m_378->getArmID(), true, true);
    } else {
        std::string unitId = m_378->getUnitID();
        requestUnitFiles(unitId, false, true, true);
    }
}
void UnitConfirmScene::loadFiles() { m_170 &= 4294950911; }
void UnitConfirmScene::initialize() {
    if (UserInfo::shared()->isTutoPlaying()) m_384 = true;
    EdgeAnimeList::shared()->removeAllAnime();
    loadLayout("layout_unit_confirm.csv");
    setStatusInfo();
    m_170 &= ~0x8000;
}
void UnitConfirmScene::setStatusInfo() {
    UnitMst* mst = UnitMstList::shared()->getObject(m_378->getUnitID());
    if (!mst) return;
    UnitTypeMst* type = UnitTypeMstList::shared()->getObject(m_378->getUnitTypeID());
    ItemMst* item = ItemMstList::shared()->getObject(m_378->getEquipItemID());

    LayoutCache* plate = m_208->getObject("plate_totalcost");
    float px = plate->getX();
    float py = plate->getY();
    float pw = plate->getWidth();
    float ph = plate->getHeight();
    GameSprite* plateSprite = GameSprite::initWithSize(CommonUtils::getTextureForResource("plate_unit.png"), pw, ph);
    plateSprite->setPosition(px, py);
    GameLayer::shared()->addChild(m_33c[3], plateSprite);

    LayoutCache* total = m_208->getObject("total_cost");
    float tx = total->getX();
    float ty = total->getY();
    float tw = total->getWidth();
    float th = total->getHeight();
    int cost = UserPartyInfoList::shared()->getCost();
    int deckCost = UserTeamInfo::shared()->getDeckCost();
    GameUtils::drawPageLimitNumber(m_33c[3], cost, deckCost, tx, ty, tw, th);

    {
        std::string imgPos = mst->getConfirmImgPos(m_378->getUnitImgType());
        std::vector<std::string> pos = CommonUtils::split(imgPos, ",");
        float ix = CommonUtils::StrToFloat(pos[0]) * 0.5f;
        float iy = CommonUtils::StrToFloat(pos[1]) * 0.5f;
        float iw = CommonUtils::StrToFloat(pos[2]) * 0.5f;
        float ih = CommonUtils::StrToFloat(pos[3]) * 0.5f;
        float fly = CommonUtils::StrToFloat(pos[4]);
        CCTexture2D* tex = CommonUtils::getTextureForLocal(GameUtils::getUnitIllsImage(mst->getUnitID(), "full", m_378->getUnitImgType()));
        GameSprite* unit = GameSprite::init(tex);
        unit->setAnchorPoint(CCPoint(0.0f, 1.0f));
        unit->setPosition(ix, iy);
        unit->setSize(iw, ih);
        GameLayer::shared()->addChild(m_33c[0], unit);
        if (fly != 0.0f) {
            GameUtils::setAnimeFlying(unit, (CCMutableArray<GameSprite*>*)m_218);
        }
    }

    float frameW = 0.0f;
    {
        LayoutCache* layout = m_208->getObject("type_frame");
        float x = layout->getX();
        float y = layout->getY();
        float w = layout->getWidth();
        float h = layout->getHeight();
        float cx = x + 5.0f;
        float cy = y + h - 3.0f;
        GameSprite* cap = GameUtils::getStatusCaption(1, 1);
        cap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        cap->setPosition(cx, cy);
        GameLayer::shared()->addChild(m_33c[3], cap);
        frameW += cap->getContentSize().width;
        float capW = cap->getContentSize().width;
        frameW += 10.0f;
        {
            std::string typeName = type->getUnitTypeName();
            float sx = x + capW + 5.0f + 5.0f;
            float sh = h - 4.0f;
            StringLabelList* label = GraphicUtils::drawString(m_33c[3], typeName.c_str(), sx, y, w, sh, GameScene::getSystemColor("INFO_LABEL"), 7, 0xe);
            frameW += label->getStringWidth();
            frameW += 5.0f;
        }
        GameUtils::setStatusFrame(m_33c[1], x, y, frameW, 2);
    }

    {
        LayoutCache* layout = m_208->getObject("lv_frame");
        float x = layout->getX();
        float y = layout->getY();
        float h = layout->getHeight();
        float cx = x + 5.0f;
        float cy = y + h - 3.0f;
        GameSprite* cap = GameUtils::getStatusCaption(1, 2);
        cap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        cap->setPosition(cx, cy);
        GameLayer::shared()->addChild(m_33c[3], cap);
        float capW = cap->getContentSize().width;
        float capW2 = cap->getContentSize().width;
        frameW = 0.0f;
        frameW += capW;
        BitmapLabel* lvLabel;
        float lvW;
        {
            std::string lv = CommonUtils::IntToString(m_378->getLv());
            float lx = x + capW2 + 5.0f - 4.0f;
            float ly = y + 3.0f + 0.5f;
            lvLabel = GameUtils::getStatusBitmapLabel(lv, 2);
            lvLabel->setPosition(lx + 1.0f, ly + 1.0f);
            GameLayer::shared()->addChild(m_33c[3], lvLabel);
            lvW = lvLabel->getWidth();
        }

        float capW3 = cap->getContentSize().width;
        float lvW2 = lvLabel->getWidth();
        {
        std::string maxLv = "/" + CommonUtils::IntToString(mst->getMaxLv());
        frameW = frameW + 5.0f + lvW + 5.0f;
        float mx = x + capW3 + lvW2 + 5.0f - 4.0f;
        float my = y + 7.0f;
        BitmapLabel* maxLabel = GameUtils::getStatusBitmapLabel(maxLv, 2);
        maxLabel->setScale(0.8f);
        maxLabel->setPosition(mx + 1.0f, my + 1.0f);
        GameLayer::shared()->addChild(m_33c[3], maxLabel);
        frameW += maxLabel->getWidth();
        }
        GameUtils::setStatusFrame(m_33c[1], x, y, frameW, 2);
    }

    {
        LayoutCache* hpLayout = m_208->getObject("hp_frame");
        LayoutCache* atkLayout = m_208->getObject("atk_frame");
        LayoutCache* defLayout = m_208->getObject("def_frame");
        LayoutCache* helLayout = m_208->getObject("hel_frame");
        float x = hpLayout->getX() + 5.0f;
        float h = hpLayout->getHeight();
        float y = h + hpLayout->getY() - 3.0f;
        GameSprite* hpCap = GameUtils::getStatusCaption(1, 4);
        hpCap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        hpCap->setPosition(x, y);
        GameLayer::shared()->addChild(m_33c[3], hpCap);
        float atkY = h + atkLayout->getY() - 3.0f;
        GameSprite* atkCap = GameUtils::getStatusCaption(1, 5);
        atkCap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        atkCap->setPosition(x, atkY);
        GameLayer::shared()->addChild(m_33c[3], atkCap);
        float defY = h + defLayout->getY() - 3.0f;
        GameSprite* defCap = GameUtils::getStatusCaption(1, 6);
        defCap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        defCap->setPosition(x, defY);
        GameLayer::shared()->addChild(m_33c[3], defCap);
        float helY = h + helLayout->getY() - 3.0f;
        GameSprite* helCap = GameUtils::getStatusCaption(1, 7);
        helCap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        helCap->setPosition(x, helY);
        GameLayer::shared()->addChild(m_33c[3], helCap);

        BitmapLabel* hpLabel;
        BitmapLabel* atkLabel;
        BitmapLabel* defLabel;
        BitmapLabel* helLabel;
        {
            std::string str = CommonUtils::LongLongToString(m_378->getMaxHp());
            hpLabel = GameUtils::getStatusBitmapLabel(str, 2);
            GameLayer::shared()->addChild(m_33c[3], hpLabel);
        }
        {
            std::string str = CommonUtils::LongLongToString(m_378->getAtk());
            atkLabel = GameUtils::getStatusBitmapLabel(str, 2);
            GameLayer::shared()->addChild(m_33c[3], atkLabel);
        }
        {
            std::string str = CommonUtils::LongLongToString(m_378->getDef());
            defLabel = GameUtils::getStatusBitmapLabel(str, 2);
            GameLayer::shared()->addChild(m_33c[3], defLabel);
        }
        {
            std::string str = CommonUtils::LongLongToString(m_378->getHeal());
            helLabel = GameUtils::getStatusBitmapLabel(str, 2);
            GameLayer::shared()->addChild(m_33c[3], helLabel);
        }

        float capMax = 0.0f;
        if (capMax < hpCap->getContentSize().width) capMax = hpCap->getContentSize().width;
        if (capMax < atkCap->getContentSize().width) capMax = atkCap->getContentSize().width;
        if (capMax < defCap->getContentSize().width) capMax = defCap->getContentSize().width;
        if (capMax < helCap->getContentSize().width) capMax = helCap->getContentSize().width;
        float labelMax = 0.0f;
        if (labelMax < hpLabel->getWidth()) labelMax = hpLabel->getWidth();
        if (labelMax < atkLabel->getWidth()) labelMax = atkLabel->getWidth();
        if (labelMax < defLabel->getWidth()) labelMax = defLabel->getWidth();
        if (labelMax < helLabel->getWidth()) labelMax = helLabel->getWidth();
        labelMax += hpLayout->getX() + 5.0f + capMax + 5.0f;

        float ly = hpLayout->getY() + 3.0f + 1.0f;
        hpLabel->setPosition(labelMax - hpLabel->getContentSize().width, ly);
        ly = atkLayout->getY() + 3.0f + 1.0f;
        atkLabel->setPosition(labelMax - atkLabel->getContentSize().width, ly);
        ly = defLayout->getY() + 3.0f + 1.0f;
        defLabel->setPosition(labelMax - defLabel->getContentSize().width, ly);
        ly = helLayout->getY() + 3.0f + 1.0f;
        helLabel->setPosition(labelMax - helLabel->getContentSize().width, ly);

        float fx = hpLayout->getX();
        float hpY2 = hpLayout->getY();
        GameUtils::setStatusFrame(m_33c[1], fx, hpY2, labelMax, 2);
        float atkY2 = atkLayout->getY();
        GameUtils::setStatusFrame(m_33c[1], fx, atkY2, labelMax, 2);
        float defY2 = defLayout->getY();
        GameUtils::setStatusFrame(m_33c[1], fx, defY2, labelMax, 2);
        float helY2 = helLayout->getY();
        GameUtils::setStatusFrame(m_33c[1], fx, helY2, labelMax, 2);
    }

    {
        LayoutCache* layout = m_208->getObject("cost_frame");
        float x = layout->getX();
        float y = layout->getY();
        float h = layout->getHeight();
        float cx = x + 5.0f;
        float cy = y + h - 3.0f;
        GameSprite* cap = GameUtils::getStatusCaption(2, 8);
        cap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        cap->setPosition(cx, cy);
        GameLayer::shared()->addChild(m_33c[3], cap);
        frameW = 0.0f;
        frameW += cap->getContentSize().width;
        float capW = cap->getContentSize().width;
        {
        std::string str = CommonUtils::IntToString(mst->getCost());
        frameW += 5.0f;
        float lx = x + capW + 5.0f + 5.0f;
        float ly = y + 3.0f + 1.0f;
        BitmapLabel* label = GameUtils::getStatusBitmapLabel(str, 2);
        label->setPosition(lx, ly);
        GameLayer::shared()->addChild(m_33c[3], label);
        frameW = frameW + label->getWidth() + 5.0f + 5.0f;
        }
        GameUtils::setStatusFrame(m_33c[1], x, y, frameW, 2);
    }

    if (item) {
        LayoutCache* layout = m_208->getObject("sphere_frame");
        float x = layout->getX();
        float y = layout->getY();
        float w = layout->getWidth();
        float h = layout->getHeight();
        GameSprite* thumb = GameUtils::getItemThumbnail(item->getItemID());
        thumb->setPosition(x + h * 0.5f + 0.5f, y + h * 0.5f + 0.5f);
        float size = h - 0.5f;
        thumb->setSize(size, size);
        GameLayer::shared()->addChild(m_33c[3], thumb);
        GameSprite* frame = GameSprite::init(CommonUtils::getTextureForResource(item->getItemFrameName()));
        frame->setPosition(x + 0.5f, y + 0.5f);
        frame->setSize(size, size);
        frame->setAnchorPoint(CCPoint(0.0f, 1.0f));
        GameLayer::shared()->addChild(m_33c[3], frame);
        float nx;
        StringLabelList* label;
        {
            std::string name = item->getItemName();
            nx = x + h + 5.0f;
            label = GraphicUtils::drawString(m_33c[3], name.c_str(), nx, y, w, h, GameScene::getSystemColor("WHITE_LABEL"), 4, 0xe);
        }
        float nw = nx + label->getStringWidth();
        GameUtils::setStatusFrame(m_33c[1], x, y, nw, 2);
    }
}
void UnitConfirmScene::setLayoutControl(LayoutControl* lc)
{
    m_208->addObject(lc);
    float x = lc->getX();
    float y = lc->getY();
    std::string id = lc->getCustomID();
    if (id.compare("ok_btn") == 0) {
        SpriteButton::initForChangeSprite(m_33c[3], x, y, -1898,
            BaseScene::getTextureForResource("sub_m_btn1.png"),
            BaseScene::getTextureForResource("ok_btn_label1.png"),
            BaseScene::getTextureForResource("sub_m_btn2.png"),
            BaseScene::getTextureForResource("ok_btn_label2.png"));
    }
    if (id.compare("detail_btn") == 0) {
        SpriteButton::initForChangeSprite(m_33c[3], x, y, -1897,
            BaseScene::getTextureForResource("sub_m_btn1.png"),
            BaseScene::getTextureForResource("detail_btn_label1.png"),
            BaseScene::getTextureForResource("sub_m_btn2.png"),
            BaseScene::getTextureForResource("detail_btn_label2.png"));
    }
}
void UnitConfirmScene::setParams(GameScene* scene, UnitStatusInfo* info, int n) {
    m_370 = scene;
    m_378 = info;
    m_380 = n;
    m_338 = n;
    for (int i = 0; i < 4; i++) m_33c[i] = n + i + 1;
}
void UnitConfirmScene::setParams(DungeonMst* dungeon, MissionMst* mission, ReinforcementInfo* reinf, int n) {
    m_350 = dungeon;
    m_358 = mission;
    m_360 = reinf;
    m_368 = n;
    m_36c = false;
}
void UnitConfirmScene::setParams(bool isOk) {
    m_350 = nullptr;
    m_358 = nullptr;
    m_360 = nullptr;
    m_36c = true;
}
void UnitConfirmScene::onSceneVisible() {
    GameScene::onSceneVisible();
    ScriptEngine::shared()->setGameScene(this);
    slideInFooter();
    std::string bgMask = "bg_mask";
    std::string mask = "mask";
    if (getCacheSprite(bgMask, mask) == nullptr) {
        int id = m_338;
        float offY = GameLayer::getOffsetY();
        float w = (float)BaseScene::getScreenWidth();
        float h = (float)BaseScene::getScreenHeight();
        GameSprite* sprite = GameScene::setMask(id, cocos2d::CCRect(0.0f, offY, w, h));
        setCacheSprite(bgMask, mask, sprite);
    }
    if (!(m_170 & 1)) {
        if (m_380 >= 3) {
            for (int i = 2; i < m_380; i++) GameLayer::shared()->setActive(i, false);
        }
    }
}
void UnitConfirmScene::onSceneInvisible() {
    GameScene::onSceneInvisible();
    GameLayer::shared()->clear(m_338);
    GameLayer::shared()->clear(m_33c[0]);
    GameLayer::shared()->clear(m_33c[1]);
    GameLayer::shared()->clear(m_33c[3]);
    GameLayer::shared()->clear(m_33c[3]);
    if (m_380 >= 3) {
        for (int i = 2; i < m_380; i++) GameLayer::shared()->setActive(i, true);
    }
}
void UnitConfirmScene::initSubHeader()
{
    GameLayer::shared()->clear(0x3a);
    setSubHeaderBase(0x3a, -1.0f, 83.0f, true);
    UnitMst* mst = UnitMstList::shared()->getObject(m_378->getUnitID());

    {
        std::string s = "<size=" + CommonUtils::IntToString(6) + ">";
        s += " ";
        s += "</size>";
        s += "Unit";
        s += "<size=" + CommonUtils::IntToString(6) + ">";
        s += " ";
        s += "</size>";
        s += "No.";
        if (m_378->isGuest()) {
            s += "----";
        } else {
            s += CommonUtils::IntToString(mst->getDispOrder());
        }
        GraphicUtils::drawString(0x3a, s.c_str(), 51.0f, 89.0f, 137.0f, 31.0f, cocos2d::ccc3(255, 255, 255), 1, 12);
    }

    if (mst) {
        int rare = mst->getRare();
        if (rare >= 1) {
            for (int i = 0; i < rare; i++) {
                GameSprite* star = GameSprite::init(CommonUtils::getTextureForResource("star_rare.png"));
                star->setScale(0.4f);
                float x = i * star->getWidth() + 120.0f;
                star->setPosition(x, 91.0f);
                GameLayer::shared()->addChild(0x3a, star);
            }
        }
    }

    UnitMst* mst2 = UnitMstList::shared()->getObject(m_378->getUnitID());
    GameSprite* icon = new GameSprite();
    icon->initWithTexture(BaseScene::getTextureForResource("attribute_mark_M.png"),
                          cocos2d::CCRect(mst2 ? mst2->getElement() * 20 - 20 : -20.0f, 0.0f, 20.0f, 20.0f));
    icon->setAnchorPoint(cocos2d::CCPoint(0.0f, 0.0f));
    icon->setPosition(51.0f, 118.0f);
    icon->setScale(0.7f);
    GameLayer::shared()->addChild(0x3a, icon);

    {
        std::string name = mst ? mst->getUnitName() : std::string();
        GraphicUtils::drawString(0x3a, name.c_str(), 68.5f, 85.0f, 137.0f, 31.0f, GameScene::getSystemColor("WHITE_LABEL"), 7, 12);
    }
    setSubHeaderBackBtn(0x3a, -1.0f, 83.0f, -1899);
}
void UnitConfirmScene::updateEvent() {
    if (m_384) ScriptEngine::shared()->process();
}
bool UnitConfirmScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    GameScene::touchBegan(touch, event);
    if (m_384) {
        ScriptEngine::shared()->touchBegan(touch, event);
        return true;
    }
    if (isTouchObject(-0x76b, touch)) {
        playCancelSe();
        popScene();
        m_370->messageEvent("UNIT_CONFIRM_BACK");
        return true;
    }
    if (isTouchObject(-0x76a, touch)) {
        playOkSe();
        if (m_350) {
            PartyEditListScene2* scene = new PartyEditListScene2();
            scene->setParams(m_350, m_358, m_360, m_368);
        } else if (m_36c) {
            PartyEditListScene2* scene = new PartyEditListScene2();
            scene->setParams(m_36c);
        }
        popScene();
        m_370->messageEvent("UNIT_CONFIRM_OK");
        return true;
    }
    if (isTouchObject(-0x769, touch)) {
        playOkSe();
        pushUnitDetailScene(m_378, m_33c[3] + 1);
    }
    return true;
}
void UnitConfirmScene::scriptEvent(std::string const& a, std::string const& b) {
    if (a.size() == 13) {
        if (a == "party_edit_ok") {
            popScene();
            ConnectRequestList::shared()->addObject(new DeckEditRequest());
            m_370->messageEvent("UNIT_CONFIRM_OK");
        }
    }
}
bool UnitConfirmScene::isFinishedScriptEvent(std::string const& a, std::string const& b) {
    bool r = false;
    if (a.size() != 13) {
        if (a == "change_party_edit_confirm_scene") {
            r = !isSlideOutLayer();
        }
    } else if (a == "party_edit_ok") {
        isSlideOutLayer();
    }
    return r;
}
int UnitConfirmScene::isGuestUnit(UnitStatusInfo* info) {
    std::string id = info->getUserUnitID();
    return id.find("guest") != std::string::npos;
}
int UnitConfirmScene::isUnkownUnit(UnitStatusInfo* info) {
    std::string id = info->getUserUnitID();
    if (id.size() == 0) {
        return 1;
    }
    if (id.size() == 1) {
        return id[0] == '0';
    }
    if (id.size() == 2) {
        return id == "-1";
    }
    return 0;
}
void UnitConfirmScene::onBackPressedTutorial() {
    if (m_384) {
        ScriptEngine::shared()->onBackButtonPressedTutorial();
    }
}
