// UnitEvoDetailScene: functions in the order of the library
#include "UnitEvoDetailScene.hpp"
#include "BaseScene.hpp"
#include "BitmapLabel.hpp"
#include "CommonUtils.hpp"
#include "DrawUtils.hpp"
#include "EdgeAnime.hpp"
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
#include "ParamList.hpp"
#include "SoundPlayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "SuperAnim.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "UnitEvoCatalystCommentMst.hpp"
#include "UnitEvoCatalystCommentMstList.hpp"
#include "UnitEvoMst.hpp"
#include "UnitEvoMstList.hpp"
#include "UnitEvoPlayScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitOmniEvoDupSelectionScene.hpp"
#include "UnitOmniEvoPlayScene.hpp"
#include "UnitOmniEvoScene.hpp"
#include "UnitStatusInfo.hpp"
#include "UserFontSetting.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitDictionaryList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
#include "UserWarehouseInfo.hpp"
#include "UserWarehouseInfoList.hpp"
#include "Utils.hpp"
using namespace cocos2d;

extern bool FUNC_EVO_ELEM_ITEM;
extern bool FUNC_UNIT_VIRTUALLY;
UnitEvoDetailScene::UnitEvoDetailScene() : GameScene("UnitEvoDetailScene")
{
    UserState::shared()->removeAllUserUnitList();
    m_348 = UserState::shared()->getSelectUserUnitID();
    m_33c = false;
    m_340 = 0;
    m_36c = 0;
    if (FUNC_EVO_ELEM_ITEM)
        UserState::shared()->removeAllUserItemList();
    m_368 = false;
    if (FUNC_UNIT_VIRTUALLY) {
        UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);
        if (info) {
            UnitEvoMst* evo = UnitEvoMstList::shared()->getObjectWithUnitID(info->getUnitID());
            if (evo) {
                UnitMst* mst = UnitMstList::shared()->getObject(evo->getEvoUnitID());
                if (mst && mst->getRare() >= 8)
                    m_368 = true;
                cocos2d::CCMutableArray<cocos2d::CCString*>* ids = evo->getElemIDList();
                if (ids)
                    m_36c = ids->count();
            }
        }
    }
}
UnitEvoDetailScene::~UnitEvoDetailScene() {
}
void UnitEvoDetailScene::initConnect() { m_170 &= 4294963199; }
void UnitEvoDetailScene::downloadFiles()
{
    m_170 |= 0x2000;
    UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);
    UnitEvoMst* evo = UnitEvoMstList::shared()->getObjectWithUnitID(info->getUnitID());
    if (FUNC_EVO_ELEM_ITEM) {
        cocos2d::CCMutableArray<cocos2d::CCString*>* types = (cocos2d::CCMutableArray<cocos2d::CCString*>*)evo->getElemTypeList();
        cocos2d::CCMutableArray<cocos2d::CCString*>* ids = (cocos2d::CCMutableArray<cocos2d::CCString*>*)evo->getElemIDList();
        for (unsigned int i = 0; i < ids->count(); i++) {
            int type = CommonUtils::StrToInt(types->getObjectAtIndex(i)->getCString());
            std::string id = ids->getObjectAtIndex(i)->getCString();
            if (type == 1) {
                GameScene::requestUnitFiles(id, true, true, true);
            } else if (type == 2) {
                GameScene::requestItemFiles(id);
            }
        }
    } else {
        cocos2d::CCMutableArray<cocos2d::CCString*>* list = (cocos2d::CCMutableArray<cocos2d::CCString*>*)evo->getElemList();
        for (unsigned int i = 0; i < list->count(); i++) {
            std::string id = list->getObjectAtIndex(i)->getCString();
            GameScene::requestUnitFiles(id, true, true, true);
        }
    }
    std::string evoId = evo->getEvoUnitID();
    GameScene::requestUnitFiles(evoId, true, true, true);
}
void UnitEvoDetailScene::loadFiles() { m_170 &= 4294950911; }
void UnitEvoDetailScene::initialize()
{
    Utils::point_ES();
    m_230 |= 3;
    setTickerMessage("UNIT_EVO_DETAIL");
    loadLayout("layout_unit_evo_detail.csv");
    setUnitInfoBf();
    setUnitInfoAf();
    setElemUnitInfo();
    Utils::point_EE();
}
void UnitEvoDetailScene::setUnitInfoBf()
{
    UserUnitInfo* userUnit = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);
    UnitMst* unitMst = UnitMstList::shared()->getObject(userUnit->getUnitID());
    if (!unitMst)
        return;

    LayoutCache* animeFrame = m_208->getObject("unit_anime_bf");
    EdgeAnime* anime = GameUtils::getUnitWaitAnime(3, userUnit->getUnitID());
    anime->setLayerID(3);
    anime->setPosition(animeFrame->getX() + animeFrame->getWidth() * 0.5f, animeFrame->getY() + animeFrame->getHeight());
    anime->setZorder(anime->getAnimeY());
    anime->pauseAnime();
    EdgeAnimeList::shared()->addAnime(anime);

    LayoutCache* tableFrame = m_208->getObject("unit_table_bf");
    float tx = tableFrame->getX();
    float ty = tableFrame->getY();
    float tw = tableFrame->getWidth();
    float th = tableFrame->getHeight();
    GameSprite* table = GameSprite::init(CommonUtils::getTextureForResource(CommonUtils::getResourcePath("unit_table.png")));
    tx += tw * 0.5f;
    ty += th * 0.5f;
    table->setPosition(tx, ty);
    table->setAnchorPoint(CCPoint(0.5f, 0.5f));
    table->setScale(0.75f);
    GameLayer::shared()->addChild(3, table);

    SuperAnimEx* circle = SuperAnimList::shared()->addAnime(3, CommonUtils::getLocalPath("ConvCircleAdd.sam"), tx, ty - 8.0f);
    circle->setScale(0.75f);

    LayoutCache* lvFrame = m_208->getObject("lv_frame_bf");
    LayoutCache* hpFrame = m_208->getObject("hp_frame_bf");
    LayoutCache* atkFrame = m_208->getObject("atk_frame_bf");
    LayoutCache* defFrame = m_208->getObject("def_frame_bf");
    LayoutCache* helFrame = m_208->getObject("hel_frame_bf");
    LayoutCache* costFrame = m_208->getObject("cost_frame_bf");

    float cx = lvFrame->getX() + 5.0f;
    float h = lvFrame->getHeight();

    float cy = h + lvFrame->getY() + 1.2f;
    GameSprite* lvCaption = GameUtils::getStatusCaption(2, 2);
    lvCaption->setAnchorPoint(CCPoint(0, 0));
    lvCaption->setPosition(cx, cy);
    lvCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, lvCaption);

    float hpY = h + hpFrame->getY() + 1.2f;
    GameSprite* hpCaption = GameUtils::getStatusCaption(2, 4);
    hpCaption->setAnchorPoint(CCPoint(0, 0));
    hpCaption->setPosition(cx, hpY);
    hpCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, hpCaption);

    float atkY = h + atkFrame->getY() + 1.2f;
    GameSprite* atkCaption = GameUtils::getStatusCaption(2, 5);
    atkCaption->setAnchorPoint(CCPoint(0, 0));
    atkCaption->setPosition(cx, atkY);
    atkCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, atkCaption);

    float defY = h + defFrame->getY() + 1.2f;
    GameSprite* defCaption = GameUtils::getStatusCaption(2, 6);
    defCaption->setAnchorPoint(CCPoint(0, 0));
    defCaption->setPosition(cx, defY);
    defCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, defCaption);

    float helY = h + helFrame->getY() + 1.2f;
    GameSprite* helCaption = GameUtils::getStatusCaption(2, 7);
    helCaption->setAnchorPoint(CCPoint(0, 0));
    helCaption->setPosition(cx, helY);
    helCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, helCaption);

    float costY = h + costFrame->getY() + 1.2f;
    GameSprite* costCaption = GameUtils::getStatusCaption(2, 8);
    costCaption->setAnchorPoint(CCPoint(0, 0));
    costCaption->setPosition(cx, costY);
    costCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, costCaption);

    BitmapLabel* lvLabel;
    BitmapLabel* maxLabel;
    BitmapLabel* hpLabel;
    BitmapLabel* atkLabel;
    BitmapLabel* defLabel;
    BitmapLabel* helLabel;
    BitmapLabel* costLabel;
    {
        UnitStatusInfo info(userUnit, true, true);
        {
            std::string s = CommonUtils::IntToString(userUnit->getUnitLv());
            lvLabel = GameUtils::getStatusBitmapLabel(s, 2);
            lvLabel->setScale(0.75f);
            if (userUnit->getUnitLv() != unitMst->getMaxLv())
                lvLabel->setColor(ccc3(255, 0, 0));
            GameLayer::shared()->addChild(5, lvLabel);
        }
        {
            std::string s = "/" + CommonUtils::IntToString(unitMst->getMaxLv());
            maxLabel = GameUtils::getStatusBitmapLabel(s, 2);
            maxLabel->setScale(0.55f);
            GameLayer::shared()->addChild(5, maxLabel);
        }
        {
            std::string s = CommonUtils::LongLongToString(info.getMaxHp());
            hpLabel = GameUtils::getStatusBitmapLabel(s, 2);
            hpLabel->setScale(0.75f);
            GameLayer::shared()->addChild(5, hpLabel);
        }
        {
            std::string s = CommonUtils::LongLongToString(info.getAtk());
            atkLabel = GameUtils::getStatusBitmapLabel(s, 2);
            atkLabel->setScale(0.75f);
            GameLayer::shared()->addChild(5, atkLabel);
        }
        {
            std::string s = CommonUtils::LongLongToString(info.getDef());
            defLabel = GameUtils::getStatusBitmapLabel(s, 2);
            defLabel->setScale(0.75f);
            GameLayer::shared()->addChild(5, defLabel);
        }
        {
            std::string s = CommonUtils::LongLongToString(info.getHeal());
            helLabel = GameUtils::getStatusBitmapLabel(s, 2);
            helLabel->setScale(0.75f);
            GameLayer::shared()->addChild(5, helLabel);
        }
        {
            std::string s = CommonUtils::IntToString(unitMst->getCost());
            costLabel = GameUtils::getStatusBitmapLabel(s, 2);
            costLabel->setScale(0.75f);
            GameLayer::shared()->addChild(5, costLabel);
        }
    }

    float capW = 0.0f;
    if (capW < lvCaption->getContentSize().width) capW = lvCaption->getContentSize().width;
    if (capW < hpCaption->getContentSize().width) capW = hpCaption->getContentSize().width;
    if (capW < atkCaption->getContentSize().width) capW = atkCaption->getContentSize().width;
    if (capW < defCaption->getContentSize().width) capW = defCaption->getContentSize().width;
    if (capW < helCaption->getContentSize().width) capW = helCaption->getContentSize().width;

    float valW = 0.0f;
    if (valW < lvLabel->getWidth() + maxLabel->getWidth()) valW = lvLabel->getWidth() + maxLabel->getWidth();
    if (valW < hpLabel->getWidth()) valW = hpLabel->getWidth();
    if (valW < atkLabel->getWidth()) valW = atkLabel->getWidth();
    if (valW < defLabel->getWidth()) valW = defLabel->getWidth();
    if (valW < helLabel->getWidth()) valW = helLabel->getWidth();
    if (valW < costLabel->getWidth()) valW = costLabel->getWidth();

    float right = valW + (capW + (lvFrame->getX() + 5.0f) + 5.0f);

    float y = lvFrame->getY() + 3.6f;
    lvLabel->setPosition(right - lvLabel->getContentSize().width * 0.75f - maxLabel->getContentSize().width * 0.75f + 3.0f, y);
    y = lvFrame->getY() + 3.6f;
    maxLabel->setPosition(right - maxLabel->getContentSize().width * 0.75f + 4.0f, y + 3.0f);
    y = hpFrame->getY() + 3.6f;
    hpLabel->setPosition(right - hpLabel->getContentSize().width * 0.75f, y);
    y = atkFrame->getY() + 3.6f;
    atkLabel->setPosition(right - atkLabel->getContentSize().width * 0.75f, y);
    y = defFrame->getY() + 3.6f;
    defLabel->setPosition(right - defLabel->getContentSize().width * 0.75f, y);
    y = helFrame->getY() + 3.6f;
    helLabel->setPosition(right - helLabel->getContentSize().width * 0.75f, y);
    y = costFrame->getY() + 3.6f;
    costLabel->setPosition(right - costLabel->getContentSize().width * 0.75f, y);

    float fx = lvFrame->getX();
    float fw = costLabel->getContentSize().width * 0.75f + costLabel->getPositionX() - fx + 5.0f;
    GameUtils::setStatusFrame(4, fx, lvFrame->getY(), fw, 1);
    GameUtils::setStatusFrame(4, fx, hpFrame->getY(), fw, 1);
    GameUtils::setStatusFrame(4, fx, atkFrame->getY(), fw, 1);
    GameUtils::setStatusFrame(4, fx, defFrame->getY(), fw, 1);
    GameUtils::setStatusFrame(4, fx, helFrame->getY(), fw, 1);
    GameUtils::setStatusFrame(4, fx, costFrame->getY(), fw, 1);
}
void UnitEvoDetailScene::setUnitInfoAf()
{
    UserUnitInfo* userUnit = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);
    UnitEvoMst* evoMst = UnitEvoMstList::shared()->getObjectWithUnitID(userUnit->getUnitID());
    UnitMst* unitMst = UnitMstList::shared()->getObject(evoMst->getEvoUnitID());
    if (!unitMst)
        return;

    UserUnitDictionary* dict = UserUnitDictionaryList::shared()->getObjectWithUnitID(unitMst->getUnitID());

    LayoutCache* animeFrame = m_208->getObject("unit_anime_af");
    {
        EdgeAnime* anime;
        std::string sam = GameUtils::getUnitAnmSAM(unitMst->getUnitID());
        if (CommonUtils::existsLocalFile(sam))
        {
            anime = new EdgeAnime();
            anime->initSam(3, CommonUtils::getLocalPath(sam), 2);
            anime->setActiveCgs(1);
            anime->setScale(1.8f);
        }
        else
        {
            anime = GameUtils::getUnitWaitAnime(3, unitMst->getUnitID());
        }
        anime->setLayerID(3);
        anime->setPosition(animeFrame->getX() + animeFrame->getWidth() * 0.5f, animeFrame->getY() + animeFrame->getHeight());
        anime->setZorder(anime->getAnimeY());
        anime->pauseAnime();
        if (!dict)
        {
            if (anime->m_168)
            {
                ((SuperAnim::SuperAnimNode*)anime->getSAM())->setWhiteTexture(true);
            }
            else
            {
                std::string path = CommonUtils::getLocalPath(GameUtils::getUnitAnmImage(unitMst->getUnitID()));
                CCTexture2D* tex = (CCTexture2D*)CommonUtils::textureFilledWhite(path);
                if (tex)
                    anime->changeTexrure(tex);
            }
        }
        EdgeAnimeList::shared()->addAnime(anime);
    }
    LayoutCache* tableFrame = m_208->getObject("unit_table_af");
    float tx = tableFrame->getX();
    float ty = tableFrame->getY();
    float tw = tableFrame->getWidth();
    float th = tableFrame->getHeight();
    GameSprite* table = GameSprite::init(CommonUtils::getTextureForResource(CommonUtils::getResourcePath("unit_table.png")));
    tx += tw * 0.5f;
    ty += th * 0.5f;
    table->setPosition(tx, ty);
    table->setAnchorPoint(CCPoint(0.5f, 0.5f));
    table->setScale(0.75f);
    GameLayer::shared()->addChild(3, table);

    SuperAnimEx* circle = SuperAnimList::shared()->addAnime(3, CommonUtils::getLocalPath("ConvCircleAdd.sam"), tx, ty - 8.0f);
    circle->setScale(0.75f);

    LayoutCache* lvFrame = m_208->getObject("lv_frame_af");
    LayoutCache* hpFrame = m_208->getObject("hp_frame_af");
    LayoutCache* atkFrame = m_208->getObject("atk_frame_af");
    LayoutCache* defFrame = m_208->getObject("def_frame_af");
    LayoutCache* helFrame = m_208->getObject("hel_frame_af");
    LayoutCache* costFrame = m_208->getObject("cost_frame_af");


    BitmapLabel* lvLabel;
    BitmapLabel* maxLabel;
    BitmapLabel* hpLabel;
    BitmapLabel* atkLabel;
    BitmapLabel* defLabel;
    BitmapLabel* helLabel;
    BitmapLabel* costLabel;
    {
        std::string s = "??";
        if (dict || isEvo())
            s = "1";
        lvLabel = GameUtils::getStatusBitmapLabel(s, 2);
        lvLabel->setScale(0.75f);
        GameLayer::shared()->addChild(5, lvLabel);
    }
    {
        std::string s = "/??";
        if (dict || isEvo())
            s = "/" + CommonUtils::IntToString(unitMst->getMaxLv());
        maxLabel = GameUtils::getStatusBitmapLabel(s, 2);
        maxLabel->setScale(0.55f);
        GameLayer::shared()->addChild(5, maxLabel);
    }
    {
        std::string s = "????";
        if (dict || isEvo())
            s = CommonUtils::IntToString(unitMst->getMinHp() + userUnit->getExtHp());
        hpLabel = GameUtils::getStatusBitmapLabel(s, 2);
        hpLabel->setScale(0.75f);
        GameLayer::shared()->addChild(5, hpLabel);
    }
    {
        std::string s = "????";
        if (dict || isEvo())
            s = CommonUtils::IntToString(unitMst->getMinAtk() + userUnit->getExtAtk());
        atkLabel = GameUtils::getStatusBitmapLabel(s, 2);
        atkLabel->setScale(0.75f);
        GameLayer::shared()->addChild(5, atkLabel);
    }
    {
        std::string s = "????";
        if (dict || isEvo())
            s = CommonUtils::IntToString(unitMst->getMinDef() + userUnit->getExtDef());
        defLabel = GameUtils::getStatusBitmapLabel(s, 2);
        defLabel->setScale(0.75f);
        GameLayer::shared()->addChild(5, defLabel);
    }
    {
        std::string s = "????";
        if (dict || isEvo())
            s = CommonUtils::IntToString(unitMst->getMinHel() + userUnit->getExtHeal());
        helLabel = GameUtils::getStatusBitmapLabel(s, 2);
        helLabel->setScale(0.75f);
        GameLayer::shared()->addChild(5, helLabel);
    }
    {
        std::string s = CommonUtils::IntToString(unitMst->getCost());
        costLabel = GameUtils::getStatusBitmapLabel(s, 2);
        costLabel->setScale(0.75f);
        GameLayer::shared()->addChild(5, costLabel);
    }

    float valW = 0.0f;
    if (valW < lvLabel->getWidth() + maxLabel->getWidth()) valW = lvLabel->getWidth() + maxLabel->getWidth();
    if (valW < hpLabel->getWidth()) valW = hpLabel->getWidth();
    if (valW < atkLabel->getWidth()) valW = atkLabel->getWidth();
    if (valW < defLabel->getWidth()) valW = defLabel->getWidth();
    if (valW < helLabel->getWidth()) valW = helLabel->getWidth();
    if (valW < costLabel->getWidth()) valW = costLabel->getWidth();

    float x = lvFrame->getX() + lvFrame->getWidth() - 5.0f - 2.0f;
    maxLabel->setPosition(x, lvFrame->getY() + 3.6f + 3.0f);
    maxLabel->setAnchorPoint(CCPoint(1.0f, 0));
    x -= maxLabel->getWidth() + 1.0f;
    lvLabel->setPosition(x, lvFrame->getY() + 3.6f);
    lvLabel->setAnchorPoint(CCPoint(1.0f, 0));
    hpLabel->setPosition(hpFrame->getX() + hpFrame->getWidth() - 5.0f - 2.0f, hpFrame->getY() + 3.6f);
    hpLabel->setAnchorPoint(CCPoint(1.0f, 0));
    atkLabel->setPosition(atkFrame->getX() + atkFrame->getWidth() - 5.0f - 2.0f, atkFrame->getY() + 3.6f);
    atkLabel->setAnchorPoint(CCPoint(1.0f, 0));
    defLabel->setPosition(defFrame->getX() + defFrame->getWidth() - 5.0f - 2.0f, defFrame->getY() + 3.6f);
    defLabel->setAnchorPoint(CCPoint(1.0f, 0));
    helLabel->setPosition(helFrame->getX() + helFrame->getWidth() - 5.0f - 2.0f, helFrame->getY() + 3.6f);
    helLabel->setAnchorPoint(CCPoint(1.0f, 0));
    costLabel->setPosition(costFrame->getX() + costFrame->getWidth() - 5.0f - 2.0f, costFrame->getY() + 3.6f);
    costLabel->setAnchorPoint(CCPoint(1.0f, 0));

    float cx = lvFrame->getX() + lvFrame->getWidth() - 5.0f - valW - 5.0f - 4.0f;
    float h = lvFrame->getHeight();
    float cy = h + lvFrame->getY() + 1.2f;
    GameSprite* lvCaption = GameUtils::getStatusCaption(2, 2);
    lvCaption->setAnchorPoint(CCPoint(1.0f, 0));
    lvCaption->setPosition(cx, cy);
    lvCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, lvCaption);

    float hpY = h + hpFrame->getY() + 1.2f;
    GameSprite* hpCaption = GameUtils::getStatusCaption(2, 4);
    hpCaption->setAnchorPoint(CCPoint(1.0f, 0));
    hpCaption->setPosition(cx, hpY);
    hpCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, hpCaption);

    float atkY = h + atkFrame->getY() + 1.2f;
    GameSprite* atkCaption = GameUtils::getStatusCaption(2, 5);
    atkCaption->setAnchorPoint(CCPoint(1.0f, 0));
    atkCaption->setPosition(cx, atkY);
    atkCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, atkCaption);

    float defY = h + defFrame->getY() + 1.2f;
    GameSprite* defCaption = GameUtils::getStatusCaption(2, 6);
    defCaption->setAnchorPoint(CCPoint(1.0f, 0));
    defCaption->setPosition(cx, defY);
    defCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, defCaption);

    float helY = h + helFrame->getY() + 1.2f;
    GameSprite* helCaption = GameUtils::getStatusCaption(2, 7);
    helCaption->setAnchorPoint(CCPoint(1.0f, 0));
    helCaption->setPosition(cx, helY);
    helCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, helCaption);

    float costY = h + costFrame->getY() + 1.2f;
    GameSprite* costCaption = GameUtils::getStatusCaption(2, 8);
    costCaption->setAnchorPoint(CCPoint(1.0f, 0));
    costCaption->setPosition(cx + costCaption->getContentSize().width * 0.5f - 2.5f, costY);
    costCaption->setScale(0.75f);
    GameLayer::shared()->addChild(5, costCaption);

    float capW = 0.0f;
    if (capW < lvCaption->getContentSize().width) capW = lvCaption->getContentSize().width;
    if (capW < hpCaption->getContentSize().width) capW = hpCaption->getContentSize().width;
    if (capW < atkCaption->getContentSize().width) capW = atkCaption->getContentSize().width;
    if (capW < defCaption->getContentSize().width) capW = defCaption->getContentSize().width;
    if (capW < helCaption->getContentSize().width) capW = helCaption->getContentSize().width;

    float fw = valW + (capW + 5.0f + 5.0f) + 5.0f + 1.0f;
    float fx = lvCaption->getPositionX() - capW - 2.5f;
    GameUtils::setStatusFrame(4, fx, lvFrame->getY(), fw, 1);
    GameUtils::setStatusFrame(4, fx, hpFrame->getY(), fw, 1);
    GameUtils::setStatusFrame(4, fx, atkFrame->getY(), fw, 1);
    GameUtils::setStatusFrame(4, fx, defFrame->getY(), fw, 1);
    GameUtils::setStatusFrame(4, fx, helFrame->getY(), fw, 1);
    GameUtils::setStatusFrame(4, fx, costFrame->getY(), fw, 1);
}
void UnitEvoDetailScene::setElemUnitInfo()
{
    UserUnitInfo* userUnit = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);
    UnitEvoMst* mst = UnitEvoMstList::shared()->getObjectWithUnitID(userUnit->getUnitID());
    CCMutableArray<CCString*>* typeList = mst->getElemTypeList();
    CCMutableArray<CCString*>* idList = mst->getElemIDList();

    {
        std::string typeStr;
        std::string idStr;
        for (unsigned int i = 0; i < typeList->count(); i++) {
            typeStr = typeList->getObjectAtIndex(i)->getCString();
            setCacheUnitType(i, typeStr);
        }
        for (unsigned int i = 0; i < idList->count(); i++) {
            idStr = idList->getObjectAtIndex(i)->getCString();
            setCacheUnitElem(i, idStr);
        }
    }

    std::string unused = "";
    int elemCount = idList->count();
    int baseX = 0;
    int baseY = 0;
    float iconOff = 0.0f;
    float scale = 1.0f;
    if (FUNC_UNIT_VIRTUALLY && elemCount > 5) {
        scale = 0.8f;
        iconOff = 2.5f;
        baseY = -26;
        baseX = 6;
    }

    std::map<int, std::map<std::string, int> > allCount;
    std::map<int, std::map<std::string, int> > favCount;
    std::map<int, std::map<std::string, int> > deckCount;
    std::map<int, std::map<std::string, int> > freeCount;

    for (unsigned int i = 0; i < idList->count(); i++) {
        int offY2 = 0;
        int offY = 0;
        int pos = i + 1;
        if (FUNC_UNIT_VIRTUALLY && elemCount > 5) {
            pos = i % 5 + 1;
            offY2 = baseY;
            if (i >= 5) offY2 = 42.0f + baseY;
            offY = offY2 - 8.0f;
        }
        int type = CommonUtils::StrToInt(typeList->getObjectAtIndex(i)->getCString());
        std::string id = idList->getObjectAtIndex(i)->getCString();

        if (!allCount.count(type) || !allCount[type].count(id)) {
            allCount[type][id] = 0;
            favCount[type][id] = 0;
            deckCount[type][id] = 0;
            switch (type) {
            case 1: {
                std::vector<std::string> keys = UserUnitInfoList::shared()->getAllKeys();
                for (size_t j = 0; keys.size() > j; j++) {
                    UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(keys[j]);
                    if (!u) continue;
                    if (u->getUnitID() != id) continue;
                    if (userUnit->getUserUnitID() == u->getUserUnitID()) continue;
                    allCount[type][id]++;
                    if (u->getFavorite() == 1) {
                        favCount[type][id]++;
                    } else if (checkContainDeck(u->getUserUnitID())) {
                        deckCount[type][id]++;
                    }
                }
            }
            case 2:
                if (type == 2) allCount[type][id] = UserWarehouseInfoList::shared()->getPossessionCount(id);
                break;
            }
            freeCount[type][id] = allCount[type][id] - favCount[type][id] - deckCount[type][id];
        }

        LayoutCache* thumFrame = m_208->getObject("elem_unit_thum_" + CommonUtils::IntToString(pos));
        float tw = thumFrame->getWidth();
        float th = thumFrame->getHeight();
        LayoutCache* cntFrame = m_208->getObject("elem_have_cnt_" + CommonUtils::IntToString(pos));
        float cx = cntFrame->getX();
        float cy = cntFrame->getY();
        float cw = cntFrame->getWidth();
        float ch = cntFrame->getHeight();

        std::string have = "";
        if (allCount[type][id] >= 100) {
            have += "99";
        } else {
            have += CommonUtils::IntToString(allCount[type][id]);
        }

        bool isItem = false;
        if (type == 1) {
            ParamList::shared()->setValue("num", have);
            have = getText("UNIT_EVOLVE_HAVE_CAP");
        }
        if (type == 2) {
            ParamList::shared()->setValue("num", have);
            have = getText("UNIT_EVOLVE_HAVE_CAP_ITEM");
            isItem = true;
        }

        float ly = cy + offY;
        int iw = tw * scale;
        int ih = th * scale;
        float lw = cw * scale;
        float lh = ch * scale;
        float lx = cx + baseX;
        int fontSize = cntFrame->getFontSize() * scale;
        cocos2d::_ccColor3B white = { 255, 255, 255 };
        StringLabelList* label = GraphicUtils::drawString(5, have.c_str(), lx, ly, lw, lh, white, 5, fontSize);
        label->setZorder(1500);

        std::string maskKey = "";
        int tx = thumFrame->getX();
        int ty = thumFrame->getY();
        int px = tx + baseX;
        int py = ty + offY2;

        if (type == 1) {
            maskKey = getUnitCacheKey(id);
            std::string thum = GameUtils::getUnitListThumDef(id);
            GameSprite* thumb = GameSprite::init(CommonUtils::getTextureForLocal(thum));
            thumb->setPosition(px, py);
            thumb->setSize(iw, ih);
            thumb->setTag(i + 10);
            GameLayer::shared()->addChild(5, thumb);
        }
        if (isItem) {
            maskKey = getItemCacheKey(id);
            GameSprite* bg = GameSprite::init(CommonUtils::getTextureForResource("item_frame_bg.png"));
            bg->setPosition(px, py);
            bg->setAnchorPoint(CCPoint(0, 1));
            bg->setScale(scale);
            GameLayer::shared()->addChild(5, bg);
            GameSprite* thumb = GameUtils::getItemThumbnail(id);
            thumb->setAnchorPoint(CCPoint(0, 1));
            thumb->setPosition(px, py);
            thumb->setSize(iw, ih);
            thumb->setTag(i + 10);
            GameLayer::shared()->addChild(5, thumb);
            ItemMst* item = ItemMstList::shared()->getObject(id);
            if (item) {
                GameSprite* frame = GameSprite::init(CommonUtils::getTextureForResource(item->getItemFrameName()));
                frame->setAnchorPoint(CCPoint(0, 1));
                frame->setPosition(px, py);
                frame->setScale(scale);
                GameLayer::shared()->addChild(5, frame);
            }
        }

        if (freeCount[type][id] > 0) {
            freeCount[type][id]--;
        } else {
            bool isFav = false;
            bool isDeck = false;
            if (favCount[type][id] > 0) {
                favCount[type][id]--;
                isFav = true;
            } else if (deckCount[type][id] > 0) {
                deckCount[type][id]--;
                isDeck = true;
            }
            std::string maskName = "unit_mask" + CommonUtils::IntToString(i);
            GameSprite* mask = getCacheMask(5, maskKey, maskName, iw, ih, 1000);
            mask->setPosition(px, py);
            if (isFav) {
                std::string iconName = "fav_icon" + CommonUtils::IntToString(i);
                GameSprite* icon = getCacheSprite(maskKey, iconName);
                if (!icon) {
                    icon = GameSprite::init(CommonUtils::getTextureForResource("favorite_icon.png"));
                    icon->setScale(scale);
                    GameLayer::shared()->addChild(5, 1001, icon);
                    setCacheSprite(maskKey, iconName, icon);
                }
                icon->setPosition(px + 1.0f, py - 4.0f + iconOff);
            }
            if (isDeck) {
                std::string iconName = "party_icon" + CommonUtils::IntToString(i);
                GameSprite* icon = getCacheSprite(maskKey, iconName);
                if (!icon) {
                    icon = GameSprite::init(CommonUtils::getTextureForResource("party_blue_icon.png"));
                    icon->setScale(scale);
                    GameLayer::shared()->addChild(5, 1001, icon);
                    setCacheSprite(maskKey, iconName, icon);
                }
                icon->setPosition(px + 1, py - 4 + iconOff);
            }
        }
    }
}
void UnitEvoDetailScene::setLayoutControl(LayoutControl* layout) {
    m_208->addObject(layout);
    float x = layout->getX();
    float y = layout->getY();
    float w = layout->getWidth();
    float h = layout->getHeight();
    std::string id = layout->getCustomID();

    if (!id.compare("mask_area")) {
        float top = y + GameLayer::getOffsetY();
        float a = 0.0f;
        a += h - GameLayer::getOffsetY() * 2;
        GameScene::setMask(2, 0.0f, top, 320.0f, a)->setOpacity(153);
    }
    if (!id.compare("arrow")) {
        GameUtils::getArrowRight(5, (int)(x + w * 0.5f), (int)(y + h * 0.5f));
    }
    if (!id.compare("elem_unit_cap")) {
if (FUNC_EVO_ELEM_ITEM) {
int ix = x; int iy = y; if (FUNC_UNIT_VIRTUALLY && m_36c >= 6) iy -= 22.0f; GameSprite* sp = GameSprite::init(CommonUtils::getTextureForResource("evo_elem_cap.png")); sp->setPosition(ix, iy); GameLayer::shared()->addChild(5, sp);
} else {
GameSprite* sp = GameSprite::init(CommonUtils::getTextureForResource("evo_elem_unit_cap.png")); sp->setPosition(x, y); GameLayer::shared()->addChild(5, sp);
}
    }
    if (!id.compare("evo_possible") && isEvo()) {
        int ix = x;
        int iy = y;
        if (FUNC_UNIT_VIRTUALLY) iy -= 22.0f;
        GameSprite* sp = GameSprite::init(CommonUtils::getTextureForResource("evo_possible.png"));
        sp->setPosition(ix + w, iy);
        sp->setAnchorPoint(CCPoint(1.0f, 1.0f));
        GameLayer::shared()->addChild(5, sp);
        GameUtils::setAnimeFlashing(sp, getStopAnimeList(), getFlashAnimeList(), false);
    }
    if (!id.compare("elem_area")) {
        GameSprite* sp = GameSprite::init(CommonUtils::getTextureForResource("gift_frame.png"));
        sp->setPosition(x, y);
        GameLayer::shared()->addChild(5, sp);
    }
    bool isKarma = false;
    if (FUNC_UNIT_VIRTUALLY) {
        UserUnitInfo* unit = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);
        if (unit) {
            UnitEvoMst* mst = UnitEvoMstList::shared()->getObjectWithUnitID(unit->getUnitID());
            if (mst) isKarma = mst->getKarma() != 0;
        }
    }
    if (!id.compare("ope_info_frame")) {
        y -= GameLayer::getOffsetY();
        std::string tex = "unit_common_plate.png";
        if (isKarma) tex = "unit_common_plate_phantom.png";
        GameSprite* sp = GameSprite::init(CommonUtils::getTextureForResource(tex));
        sp->setPosition(x, y);
        GameLayer::shared()->addChild(5, sp);

        float zx = 220.0f;
        float zy = 13.0f;
        if (FUNC_UNIT_VIRTUALLY) {
            zy = isKarma ? 14.0f : 13.0f;
            zx = isKarma ? 10.0f : 220.0f;
        }
{
        std::string zel = getText("EVO_ZEL");
        GraphicUtils::drawEnclosedString(5, zel.c_str(), x + zx, y + zy, 36.0f, 20.0f, GameScene::getSystemColor("INFO_LABEL"), 4, 9, 1, false);
}

        float ax = 311.5f;
        float ay = 13.0f;
        if (FUNC_UNIT_VIRTUALLY) {
            ax = isKarma ? 102.0f : 311.5f;
            ay = isKarma ? 14.0f : 13.0f;
        }
        UserUnitInfo* unit = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);
        UnitEvoMst* mst = UnitEvoMstList::shared()->getObjectWithUnitID(unit->getUnitID());
{
        std::string amount = "";
        if (mst->getAmount() > UserTeamInfo::shared()->getZel()) amount += "<color=255:0:0>";
        amount += CommonUtils::IntToString(mst->getAmount());
        if (mst->getAmount() > UserTeamInfo::shared()->getZel()) amount += "</color>";
        amount += "<size=" + CommonUtils::IntToString(4) + ">";
        amount += "</size>";
        GraphicUtils::drawStringSingleLineFixLineSpace(5, amount.c_str(), x + ax, y + ay, ccc3(255, 255, 255), 6, 9);
}

        if (FUNC_UNIT_VIRTUALLY && isKarma) {
            UserUnitInfo* unit2 = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);
            if (unit2) {
                UnitEvoMst* mst2 = UnitEvoMstList::shared()->getObjectWithUnitID(unit2->getUnitID());
                if (mst2) {
                    int karma = mst2->getKarma();
                    if (karma != 0) {
                        std::string label = "<color=255:165:0>" + getText("EVO_KARMA");
                        DrawUtils::setLabel(5, label, (int)(x + 216.0f), (int)(y + 10.0f), 100, 20, 1, false, ccc3(255, 255, 255), 8, 101, true);
                        std::string num = "";
                        num = CommonUtils::IntToString(karma);
                        if (mst2->getKarma() > UserTeamInfo::shared()->getKarma()) {
                            num = "<color=255:0:0>" + num + "</color>";
                        }
                        DrawUtils::setLabel(5, num, (int)(x + 253.0f), (int)(y + 5.0f), 60, 20, 6, false, ccc3(255, 255, 255), 9, 101, false);
                    }
                }
            }
        }

        float my = 31.0f;
        if (FUNC_UNIT_VIRTUALLY) my = isKarma ? 31.5f : 31.0f;
{
        std::string msg = getText("UNIT_EVO_OK_MESSAGE");
        ccColor3B color = GameScene::getSystemColor("WHITE_LABEL");
        if (!isEvo()) {
            if (m_338 == 1) {
                msg = getText("UNIT_EVO_ERROR_LV");
                color = GameScene::getSystemColor("RED_LABEL");
            }
            if (m_338 == 2) {
                msg = getText("UNIT_EVO_ERROR_ZEL");
                color = GameScene::getSystemColor("RED_LABEL");
            }
            if (m_338 == 5) {
                msg = getText("UNIT_EVO_ERROR_KARMA");
                color = GameScene::getSystemColor("RED_LABEL");
            }
            if (m_338 == 3) {
                msg = getText("UNIT_EVO_ERROR_MATERIAL");
                color = GameScene::getSystemColor("RED_LABEL");
            }
        }
        GraphicUtils::drawEnclosedString(5, msg.c_str(), x + 266.0f, y + my, 100.0f, 20.0f, color, 5, 9, 1, false);
}

        SpriteButton::initForChangeSprite(5, x + 109.0f, y + 2.5f, 1,
            BaseScene::getTextureForResource("sub_m_btn1.png"),
            BaseScene::getTextureForResource("unit_evo_btn_label1.png"),
            BaseScene::getTextureForResource("sub_m_btn2.png"),
            BaseScene::getTextureForResource("unit_evo_btn_label2.png"));
    }
}
using namespace cocos2d;
template<> void cocos2d::CCMutableArray<UserUnitInfo*>::addObject(UserUnitInfo*);
bool UnitEvoDetailScene::isEvo()
{
    bool result = false;
    if (FUNC_EVO_ELEM_ITEM) return isEvo2();
    
    UserUnitInfo* unit = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);
    UnitMst* mst = UnitMstList::shared()->getObject(unit->getUnitID());
    m_360 = UnitEvoMstList::shared()->getObjectWithUnitID(unit->getUnitID());
    m_338 = 0;
    CCMutableArray<CCString*>* idList = NULL; CCMutableArray<CCString*>* idList2 = NULL; CCMutableArray<UserUnitInfo*>* unitList = NULL; CCMutableArray<UserUnitInfo*>* unitList2 = NULL; 
    do { 

    if (unit->getUnitLv() != mst->getMaxLv()) { m_338 = 1; return false; }
    if (m_360->getAmount() > UserTeamInfo::shared()->getZel()) { m_338 = 2; return false; }
    if (FUNC_UNIT_VIRTUALLY && m_360->getKarma() > UserTeamInfo::shared()->getKarma()) { m_338 = 5; break; }
     
    idList = m_360->getElemList()->copy();
    idList2 = m_360->getElemList()->copy();
    unitList = new CCMutableArray<UserUnitInfo*>();
    unitList2 = new CCMutableArray<UserUnitInfo*>();
    unitList->autorelease();
    unitList2->autorelease();
    
    { 
    std::vector<std::string> keys = UserUnitInfoList::shared()->getAllKeys();
    for (size_t i = 0; keys.size() > i; i++) {
        UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(keys[i]);
        if (!checkContainDeck(info->getUserUnitID())) {
            unitList->addObject(info);
            unitList2->addObject(info);
        }
    }
    for (unsigned int i = 0; i < idList->count(); i++) {
        for (unsigned int j = 0; j < unitList->count(); j++) {
            if (idList->getObjectAtIndex(i)->compare(unitList->getObjectAtIndex(j)->getUnitID().c_str()) == 0) {
                idList->removeObjectAtIndex(i);
                unitList->removeObjectAtIndex(j);
                i = -1;
                break;
            }
        }
    }
    if (idList->count() != 0) { m_338 = 3; return false; }
    result = true;
    bool favorite = false;
    for (unsigned int i = 0; i < idList2->count(); i++) {
        for (unsigned int j = 0; j < unitList2->count(); j++) {
            if (idList2->getObjectAtIndex(i)->compare(unitList2->getObjectAtIndex(j)->getUnitID().c_str()) == 0) {
                if (unitList2->getObjectAtIndex(j)->getFavorite()) {
                    favorite = true;
                } else {
                    idList2->removeObjectAtIndex(i);
                    unitList2->removeObjectAtIndex(j);
                    i = -1;
                    break;
                }
            }
        }
    }
    if (idList2->count() != 0) { m_338 = favorite ? 4 : 3; return false; }
    }
    if (result) return true;
    } while (0);
    return false;
}
void UnitEvoDetailScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    if (!(m_170 & 1)) {
        GameLayer::shared()->clearWork();
        m_230 |= 3;
        setFooter();
        slideInHeader();
        slideInFooter();
    }
}
void UnitEvoDetailScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void UnitEvoDetailScene::initSubHeader()
{
    std::string title = getText("UNIT_EVO_SELECT_TITLE");
    if (FUNC_UNIT_VIRTUALLY && m_368)
        title = getText("UNIT_EVO_SELECT_VIR_TITLE");
    setSubHeader(title);
}
void UnitEvoDetailScene::updateEvent()
{
    int old = m_340;
    int n = old - 1;
    if (n < 0)
        return;
    m_340 = n;
    if (old != 1)
        return;
    GameLayer::shared()->clear(6);
    unlockScroll();
    m_33c = false;
    removeMask("notice_mask");
}
bool UnitEvoDetailScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    Utils::point_ES();
    Utils::point_EC();
    bool r = touchBegS(t, e);
    Utils::point_EE();
    return r;
}
extern bool FUNC_EVO_CATALYST_COMMENT;
bool UnitEvoDetailScene::touchBegS(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    if (m_33c) {
        if (isTouchObject(0x16, t)) {
            if (m_340 == 0) {
                playOkSe();
                m_340 = 3;
            }
        }
        return true;
    }
    GameScene::touchBegan(t, e);
    if (isTouchObject(-0x7d0, t)) {
        playCancelSe();
        changeSceneWithSceneID(0x13d);
        return true;
    }
    if (isTouchObject(1, t)) {
        if (isEvo()) {
            SoundPlayer::shared()->playLocalSe("bf309_se_union_act.mp3");
            if (FUNC_EVO_ELEM_ITEM) {
                setElemUnit2();
            } else {
                setElemUnit();
            }
            UserState::shared()->setEvoMst(m_360);
            UserState::shared()->setSelectUserUnitID(m_348);
            changeSceneWithSceneID(0x13f);
        } else {
            playOkSe();
            switch (m_338) {
            case 1:
                changeNoticeScene(2, getText("UNIT_EVO_NOT_REACHING_LV"), true, -1);
                return false;
            case 2:
                changeNoticeScene(2, getText("UNIT_EVO_SHORTAGE_ZEL"), true, -1);
                return false;
            case 3:
                if (FUNC_EVO_ELEM_ITEM) {
                    changeNoticeScene(2, getText("UNIT_EVO_NOT_ELEM_AND_ITEM"), true, -1);
                } else {
                    changeNoticeScene(2, getText("UNIT_EVO_NOT_ELEM"), true, -1);
                }
                return false;
            case 4:
                changeNoticeScene(2, getText("EVO_FAVORITE_NG"), true, -1);
                return false;
            case 5:
                changeNoticeScene(2, getText("UNIT_EVO_ERROR_KARMA"), true, -1);
                return false;
            }
        }
    }
    for (unsigned int i = 0; i < m_360->getElemIDList()->count(); i++) {
        if (!isTouchObject(0x3e8 + i, t)) {
            continue;
        }
        cocos2d::CCString* elem = (cocos2d::CCString*)m_360->getElemIDList()->getObjectAtIndex(i);
        cocos2d::CCMutableArray<cocos2d::CCString*>* types = (cocos2d::CCMutableArray<cocos2d::CCString*>*)m_360->getElemTypeList();
        int type = CommonUtils::StrToInt(types->getObjectAtIndex(i)->getCString());
        if (!elem || type != 1) {
            continue;
        }
        std::string key = "MATERIAL_EVO_DUNGEON_" + elem->m_sString;
        std::string msg = getText(key);
        std::string res = "";
        std::string br = "<br>";
        size_t p = msg.find(br);
        if (p != std::string::npos) {
            size_t start = 0;
            while (p != std::string::npos) {
                res.append(getText(msg.substr(start, p - start)) + br);
                start = p + sizeof(br);
                p = msg.find("<br>", start);
            }
            res.append(getText(msg.substr(start, p - start)));
        } else {
            res = getText(msg);
        }
        UnitMst* um = UnitMstList::shared()->getObject(elem->m_sString);
        std::string a;
        std::string tm = getText("MATERIAL_EVO_DUNGEON_MESSAGE");
        if (um) {
            a = um->getUnitName() + " " + tm + res;
        } else {
            a = getText("ELEM_UNIT") + " " + tm + res;
        }
        changeNoticeScene(a);
    }
if (FUNC_EVO_CATALYST_COMMENT) {
for (int i = 0; i < 10; i++) {
 if (isTouchObject(0xa + i, t)) {
            playOkSe();
            std::string ty = getCacheUnitType(i);
            std::string el = getCacheUnitElem(i);
            setElemUnitDetail(el, ty);
            m_33c = true;
 return true;
 }
 }
 }
 return true;
}
void UnitEvoDetailScene::setElemUnit2()
{
    UserUnitInfo* base = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);

    CCMutableArray<CCString*>* typeArr = ((CCMutableArray<CCString*>*)m_360->getElemTypeList())->copy();
    CCMutableArray<CCString*>* idArr = ((CCMutableArray<CCString*>*)m_360->getElemIDList())->copy();

    CCMutableArray<UserUnitInfo*>* unitsToAdd = new CCMutableArray<UserUnitInfo*>();
    unitsToAdd->autorelease();
    CCMutableArray<UserWarehouseInfo*>* whToAdd = new CCMutableArray<UserWarehouseInfo*>();
    whToAdd->autorelease();

    std::vector<std::string> keys = UserUnitInfoList::shared()->getAllKeys();
    for (size_t i = 0; keys.size() > i; i++) {
        UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(keys[i]);
        if (!u) continue;
        if (base->getUserUnitID() == u->getUserUnitID()) continue;
        if (checkContainDeck(u->getUserUnitID())) continue;
        unitsToAdd->addObject(u);
    }

    for (int i = 0; i < UserWarehouseInfoList::shared()->getCount(); i++) {
        UserWarehouseInfo* w = UserWarehouseInfoList::shared()->getObject(i);
        if (FUNC_UNIT_VIRTUALLY) {
            w->setEvoCount(w->getItemNum());
        }
        if (w) {
            whToAdd->addObject(w);
        }
    }

    for (unsigned int i = 0; i < idArr->count(); i++) {
        int code = CommonUtils::StrToInt(typeArr->getObjectAtIndex(i)->getCString());
        if (code == 1) {
            for (unsigned int j = 0; j < unitsToAdd->count(); j++) {
                if (idArr->getObjectAtIndex(i)->compare(unitsToAdd->getObjectAtIndex(j)->getUnitID().c_str()) == 0) {
                    if (unitsToAdd->getObjectAtIndex(j)->getFavorite()) continue;
                    idArr->removeObjectAtIndex(i);
                    typeArr->removeObjectAtIndex(i);
                    UserState::shared()->addUserUnitList(unitsToAdd->getObjectAtIndex(j));
                    unitsToAdd->removeObjectAtIndex(j);
                    i = -1;
                    break;
                }
            }
        }
        if (code == 2) {
            for (unsigned int k = 0; k < whToAdd->count(); k++) {
                if (idArr->getObjectAtIndex(i)->compare(whToAdd->getObjectAtIndex(k)->getItemID().c_str()) == 0) {
                    idArr->removeObjectAtIndex(i);
                    typeArr->removeObjectAtIndex(i);
                    UserState::shared()->addUserItemList(whToAdd->getObjectAtIndex(k));
                    if (FUNC_UNIT_VIRTUALLY) {
                        UserWarehouseInfo* w = whToAdd->getObjectAtIndex(k);
                        if (w) {
                            w->setEvoCount(w->getEvoCount() - 1);
                            if (w->getEvoCount() <= 0) whToAdd->removeObjectAtIndex(k);
                        }
                    } else {
                        whToAdd->removeObjectAtIndex(k);
                    }
                    i = -1;
                    break;
                }
            }
        }
    }
}
void UnitEvoDetailScene::setElemUnit() {
    UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);
    cocos2d::CCMutableArray<cocos2d::CCString*>* arr = m_360->getElemList()->copy();
    cocos2d::CCMutableArray<UserUnitInfo*>* list = new cocos2d::CCMutableArray<UserUnitInfo*>();
    list->autorelease();
    std::vector<std::string> keys = UserUnitInfoList::shared()->getAllKeys();
    for (size_t i = 0; keys.size() > i; i++) {
        UserUnitInfo* o = UserUnitInfoList::shared()->getObjectWithUserUnitID(keys[i]);
        if (!o) continue;
        if (u->getUserUnitID() == o->getUserUnitID()) continue;
        if (!checkContainDeck(o->getUserUnitID())) list->addObject(o);
    }
    for (unsigned int i = 0; i < arr->count(); i++) {
        for (unsigned int j = 0; j < list->count(); j++) {
            cocos2d::CCString* s = arr->getObjectAtIndex(i);
            UserUnitInfo* ui = list->getObjectAtIndex(j);
            if (s->compare(ui->getUnitID().c_str()) != 0) continue;
            if (list->getObjectAtIndex(j)->getFavorite()) continue;
            arr->removeObjectAtIndex(i);
            UserState::shared()->addUserUnitList(list->getObjectAtIndex(j));
            list->removeObjectAtIndex(j);
            i = -1;
            break;
        }
    }
}
std::string UnitEvoDetailScene::getCacheUnitType(int id)
{
    std::string k = "key_unit_type";
    std::string key = "unit_type_" + CommonUtils::IntToString(id);
    return getCacheString(k, key);
}
std::string UnitEvoDetailScene::getCacheUnitElem(int id)
{
    std::string k = "key_unit_elem";
    std::string key = "unit_elem_" + CommonUtils::IntToString(id);
    return getCacheString(k, key);
}
void UnitEvoDetailScene::setElemUnitDetail(std::string first, std::string second)
{
    GameLayer::shared()->setPosition(6, 0.0f, 0.0f);
    int type = CommonUtils::StrToInt(second);
    cocos2d::_ccColor3B black = { 0, 0, 0 };
    GameScene::setMask("notice_mask", 6, 0.0f, 0.0f, BaseScene::getScreenWidth(), BaseScene::getScreenHeight(), black, -2);

    GameSprite* thumb = nullptr;
    std::string name;
    if (type == 1) {
        UnitMst* um = UnitMstList::shared()->getObject(first);
        name = um->getUnitName();
        std::string thum = GameUtils::getUnitListThumDef(first);
        thumb = GameSprite::init(CommonUtils::getTextureForLocal(thum));
    } else if (type == 2) {
        ItemMst* im = ItemMstList::shared()->getObject(first);
        name = im->getItemName();
        thumb = GameUtils::getItemThumbnail(first);
        thumb->setAnchorPoint(cocos2d::CCPoint(0, 1));
    }

    int w = thumb->getWidth();
    float xa = 257.0f - (float)w - 18.0f - 18.0f;
    UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
    StringLabelList* goldLbl = static_cast<StringLabelList*>(GraphicUtils::drawString(6, name, 0.0f, 0.0f, xa, -1.0f, GameScene::getSystemColor("GOLD_LABEL"), 1, 12, 4));
    goldLbl->setZorder(10);
    UserFontSetting::shared()->resetFont();
    UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");

    StringLabelList* whiteLbl;
    {
        UnitEvoCatalystCommentMst* cm = static_cast<UnitEvoCatalystCommentMst*>(UnitEvoCatalystCommentMstList::shared()->getObjectWithKey(first));
        std::string comment = cm->getComment();
        whiteLbl = static_cast<StringLabelList*>(GraphicUtils::drawString(6, comment.c_str(), 0.0f, 0.0f, xa, -1.0f, GameScene::getSystemColor("WHITE_LABEL"), 1, 12, 4));
        whiteLbl->setZorder(10);
        UserFontSetting::shared()->resetFont();
    }

    int a1 = goldLbl->getStringHeight();
    int a2 = whiteLbl->getStringHeight();
    float hsum = (float)(a1 + a2 + 96);
    float top = (480.0f - hsum) * 0.5f;
    float y10 = top + 18.0f;
    int b1 = whiteLbl->getStringHeight();
    int b2 = goldLbl->getStringHeight();
    float s12 = (float)(b1 + b2) * 0.5f;
    float cy = s12 + (y10 - (float)thumb->getHeight() * 0.5f);
    if (cy < y10) {
        cy = y10;
    }
    GraphicUtils::drawSystemWindow(6, 22.0f, top, 275.0f, hsum);

    if (type == 1) {
        thumb->setPosition(40.0f, cy);
        GameLayer::shared()->addChild(6, thumb);
    } else if (type == 2) {
        GameSprite* frame = GameSprite::init(CommonUtils::getTextureForResource("item_frame_bg.png"));
        frame->setPosition(40.0f, cy);
        frame->setAnchorPoint(cocos2d::CCPoint(0, 1));
        GameLayer::shared()->addChild(6, frame);
        thumb->setPosition(40.0f, cy);
        GameLayer::shared()->addChild(6, thumb);
        ItemMst* im = ItemMstList::shared()->getObject(first);
        if (im) {
            GameSprite* itemFrame = GameSprite::init(CommonUtils::getTextureForResource(im->getItemFrameName()));
            itemFrame->setAnchorPoint(cocos2d::CCPoint(0, 1));
            itemFrame->setPosition(40.0f, cy);
            GameLayer::shared()->addChild(6, itemFrame);
        }
    }

    float xl = (float)thumb->getWidth() + 40.0f + 18.0f;
    goldLbl->setPosition(xl, y10);
    goldLbl->draw();
    float xl2 = (float)thumb->getWidth() + 40.0f + 18.0f;
    whiteLbl->setPosition(xl2, y10 + (float)goldLbl->getStringHeight());
    whiteLbl->draw();

    float by = top + hsum - 18.0f - 42.0f;
    SpriteButton::initForChangeSprite(6, 109.0f, by, 22,
        BaseScene::getTextureForResource("sub_m_btn1.png"),
        BaseScene::getTextureForResource("ok_btn_label1.png"),
        BaseScene::getTextureForResource("sub_m_btn2.png"),
        BaseScene::getTextureForResource("ok_btn_label2.png"));
}
void UnitEvoDetailScene::setCacheUnitType(int id, std::string value)
{
    std::string k = "key_unit_type";
    std::string key = "unit_type_" + CommonUtils::IntToString(id);
    setCacheString(k, key, value);
}
void UnitEvoDetailScene::setCacheUnitElem(int id, std::string value)
{
    std::string k = "key_unit_elem";
    std::string key = "unit_elem_" + CommonUtils::IntToString(id);
    setCacheString(k, key, value);
}
bool UnitEvoDetailScene::checkContainDeck(std::string s)
{
    bool res = false;
    if (GameUtils::isNormalDeckUnit(s)) res = true;
    else if (GameUtils::isRaidDeckUnit(s)) res = true;
    else if (GameUtils::isGuildRaidDeckUnit(s)) res = true;
    else if (GameUtils::isArenaDeckUnit(s)) res = true;
    else if (GameUtils::isEp3DeckUnit(s)) res = true;
    else res = GameUtils::isMultiDeckUnit(s);
    return res;
}
std::string UnitEvoDetailScene::getUnitCacheKey(std::string id)
{
    std::string key = "unit";
    key += id;
    return key.c_str();
}
std::string UnitEvoDetailScene::getItemCacheKey(std::string id)
{
    std::string key = "item";
    key += id;
    return key.c_str();
}
bool UnitEvoDetailScene::isEvo2()
{
    UserUnitInfo* unit = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348);
    UnitMst* mst = UnitMstList::shared()->getObject(unit->getUnitID());
    m_360 = UnitEvoMstList::shared()->getObjectWithUnitID(unit->getUnitID());
    m_338 = 0;
    bool result = false;
    do {

    if (unit->getUnitLv() != mst->getMaxLv()) {
        m_338 = 1;
        break;
    }
    if (m_360->getAmount() > UserTeamInfo::shared()->getZel()) {
        m_338 = 2;
        break;
    }
    if (FUNC_UNIT_VIRTUALLY && m_360->getKarma() > UserTeamInfo::shared()->getKarma()) {
        m_338 = 5;
        break;
    }

    
    
    CCMutableArray<CCString*>* typeList = m_360->getElemTypeList()->copy();
    CCMutableArray<CCString*>* typeList2 = m_360->getElemTypeList()->copy();
    CCMutableArray<CCString*>* idList = m_360->getElemIDList()->copy();
    CCMutableArray<CCString*>* idList2 = m_360->getElemIDList()->copy();

    CCMutableArray<UserUnitInfo*>* unitList = new CCMutableArray<UserUnitInfo*>();
    CCMutableArray<UserUnitInfo*>* unitList2 = new CCMutableArray<UserUnitInfo*>();
    unitList->autorelease();
    unitList2->autorelease();
    CCMutableArray<UserWarehouseInfo*>* itemList = new CCMutableArray<UserWarehouseInfo*>();
    CCMutableArray<UserWarehouseInfo*>* itemList2 = new CCMutableArray<UserWarehouseInfo*>();
    itemList->autorelease();
    itemList2->autorelease();

    {
    std::vector<std::string> keys = UserUnitInfoList::shared()->getAllKeys();
    for (size_t i = 0; keys.size() > i; i++) {
        UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(keys[i]);
        if (!checkContainDeck(info->getUserUnitID())) {
            unitList->addObject(info);
            unitList2->addObject(info);
        }
    }

    for (int i = 0; i < UserWarehouseInfoList::shared()->getCount(); i++) {
        UserWarehouseInfo* item = UserWarehouseInfoList::shared()->getObject(i);
        if (FUNC_UNIT_VIRTUALLY) {
            item->setEvoCount(item->getItemNum());
        }
        itemList->addObject(item);
        itemList2->addObject(item);
    }

    for (unsigned int i = 0; i < idList->count(); i++) {
        int type = CommonUtils::StrToInt(typeList->getObjectAtIndex(i)->getCString());
        if (type == 1) {
            for (unsigned int j = 0; j < unitList->count(); j++) {
                if (idList->getObjectAtIndex(i)->compare(unitList->getObjectAtIndex(j)->getUnitID().c_str()) == 0) {
                    idList->removeObjectAtIndex(i);
                    typeList->removeObjectAtIndex(i);
                    unitList->removeObjectAtIndex(j);
                    i = -1;
                    break;
                }
            }
        }
        if (type == 2) {
            for (unsigned int j = 0; j < itemList->count(); j++) {
                if (idList->getObjectAtIndex(i)->compare(itemList->getObjectAtIndex(j)->getItemID().c_str()) == 0) {
                    idList->removeObjectAtIndex(i);
                    typeList->removeObjectAtIndex(i);
                    if (FUNC_UNIT_VIRTUALLY) {
                        UserWarehouseInfo* item = itemList->getObjectAtIndex(j);
                        if (item) {
                            item->setEvoCount(item->getEvoCount() - 1);
                            if (item->getEvoCount() <= 0) {
                                itemList->removeObjectAtIndex(j);
                            }
                        }
                    } else {
                        itemList->removeObjectAtIndex(j);
                    }
                    i = -1;
                    break;
                }
            }
        }
    }

    if (FUNC_UNIT_VIRTUALLY) {
        for (unsigned int i = 0; i < itemList2->count(); i++) {
            UserWarehouseInfo* item = itemList2->getObjectAtIndex(i);
            if (item) {
                item->setEvoCount(item->getItemNum());
            }
        }
    }

    if (idList->count() != 0) {
        m_338 = 3;
        return false;
    }
    result = true;
    bool favorite = false;
    for (unsigned int i = 0; i < idList2->count(); i++) {
        int type = CommonUtils::StrToInt(typeList2->getObjectAtIndex(i)->getCString());
        if (type == 1) {
            for (unsigned int j = 0; j < unitList2->count(); j++) {
                if (idList2->getObjectAtIndex(i)->compare(unitList2->getObjectAtIndex(j)->getUnitID().c_str()) == 0) {
                    if (unitList2->getObjectAtIndex(j)->getFavorite()) {
                        favorite = true;
                    } else {
                        idList2->removeObjectAtIndex(i);
                        typeList2->removeObjectAtIndex(i);
                        unitList2->removeObjectAtIndex(j);
                        i = -1;
                        break;
                    }
                }
            }
        }
        if (type == 2) {
            for (unsigned int j = 0; j < itemList2->count(); j++) {
                if (idList2->getObjectAtIndex(i)->compare(itemList2->getObjectAtIndex(j)->getItemID().c_str()) == 0) {
                    idList2->removeObjectAtIndex(i);
                    typeList2->removeObjectAtIndex(i);
                    if (FUNC_UNIT_VIRTUALLY) {
                        UserWarehouseInfo* item = itemList2->getObjectAtIndex(j);
                        if (item) {
                            item->setEvoCount(item->getEvoCount() - 1);
                            if (item->getEvoCount() <= 0) {
                                itemList2->removeObjectAtIndex(j);
                            }
                        }
                    } else {
                        itemList2->removeObjectAtIndex(j);
                    }
                    i = -1;
                    break;
                }
            }
        }
    }

    if (idList2->count() != 0) {
        m_338 = favorite ? 4 : 3;
        return false;
    }
    }
    } while (0);
    if (result) { return true; } else { return false; }
}
