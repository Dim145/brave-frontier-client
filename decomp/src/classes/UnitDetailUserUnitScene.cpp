// UnitDetailUserUnitScene: functions in the order of the library
#include "UnitDetailUserUnitScene.hpp"
#include "BaseScene.hpp"
#include "BitmapLabel.hpp"
#include "CampaignInfo.hpp"
#include "CommonUtils.hpp"
#include "ConnectRequestList.hpp"
#include "CrashlyticsUtil.hpp"
#include "DbbBondBoostTransitionHelper.hpp"
#include "DbbMst.hpp"
#include "DbbMstList.hpp"
#include "DbbSelectBondScene.hpp"
#include "DrawUtils.hpp"
#include "ExtraPassiveSkillMst.hpp"
#include "ExtraPassiveSkillMstList.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "ItemMst.hpp"
#include "ItemMstList.hpp"
#include "ItemSphereEqpRequest.hpp"
#include "ItemSphereSelectScene.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LeaderSkillMst.hpp"
#include "LeaderSkillMstList.hpp"
#include "ParamList.hpp"
#include "ProgressBarEx.hpp"
#include "ScrlLayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "SummonResultShareScene.hpp"
#include "SummonerAbilityListScene.hpp"
#include "SummonerArmMst.hpp"
#include "SummonerArmMstList.hpp"
#include "SummonerExSkillMst.hpp"
#include "SummonerExSkillMstList.hpp"
#include "SummonerImageMst.hpp"
#include "SummonerImageMstList.hpp"
#include "SummonerUnitStatusInfo.hpp"
#include "SummonerUnitUtils.hpp"
#include "SummonerWeaponSkillDetailScene.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "TextManager.hpp"
#include "TouchObject.hpp"
#include "UnitBoxScene.hpp"
#include "UnitCacheList.hpp"
#include "UnitDetailVirtuallyInfoScene.hpp"
#include "UnitExtMst.hpp"
#include "UnitExtMstList.hpp"
#include "UnitFavoriteRequest.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitOmniEvoMst.hpp"
#include "UnitOmniEvoMstList.hpp"
#include "UnitSkillMst.hpp"
#include "UnitSkillMstList.hpp"
#include "UnitStatusInfo.hpp"
#include "UnitTypeMst.hpp"
#include "UnitTypeMstList.hpp"
#include "UserFontSetting.hpp"
#include "UserState.hpp"
#include "UserSummonerArmsInfo.hpp"
#include "UserUnitDbbInfo.hpp"
#include "UserUnitDbbInfoList.hpp"
#include "UserUnitDictionaryList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
#include "UserWarehouseInfo.hpp"
#include "UserWarehouseInfoList.hpp"
#include "VideoReplayManager.hpp"
#include <string.h>
using namespace cocos2d;

UnitDetailUserUnitScene::UnitDetailUserUnitScene() : GameScene("UnitDetailUserUnitScene") {
    m_3ac = 2;
    m_338 = nullptr;
    m_340 = 0;
    m_350 = 0;
    m_358 = 0;
    m_35c = 0;
    m_360 = 0;
    m_368 = 0;
    m_370 = 0;
    m_378 = 0;
    m_380 = 0;
    m_388 = 0;
    m_3b0 = true;
    m_3b4 = 0;
    m_3b8 = false;
    m_3b9 = false;
    m_3ba = false;
    m_3bb = true;
    m_3bd = false;
    m_3be = false;
    m_3bf = false;
    m_3c0 = false;
    m_3c4 = 0;
    m_3d0 = 0;
    m_3d4 = 0;
    m_3d8 = false;
    m_3d9 = false;
    m_3da = false;
    m_3db = false;
    m_3dc = false;
    m_3dd = false;
    m_3de = false;
    m_3f8 = nullptr;
    m_410 = true;
    m_414 = -1;
    m_3e0 = 0;
    m_3e4 = false;
    m_3e5 = false;
    m_3e6 = false;
    m_3e7 = false;
    setLayerID();
    m_3ec = 0;
    m_3f0 = -1;
    m_170 &= ~0x200;
    m_400 = -1;
    m_3e8 = false;
    m_3e9 = false;
    m_418 = false;
}
void UnitDetailUserUnitScene::setLayerID() {
    int v = m_3ac;
    m_390 = v + 1;
    m_394 = v + 2;
    m_398 = v + 3;
    m_39c = v + 4;
    m_3a0 = v + 5;
    m_3a4 = v + 6;
    m_3a8 = v + 7;
}
UnitDetailUserUnitScene::~UnitDetailUserUnitScene() {
    if (m_350) {
        m_350->release();
        m_350 = nullptr;
    }
    if (m_3f8) ((cocos2d::CCObject*)m_3f8)->release();
}
void UnitDetailUserUnitScene::initConnect() { m_170 &= 4294963199; }
void UnitDetailUserUnitScene::downloadFiles()
{
    m_170 &= ~0x200;
    m_170 |= 0x2000;
    if (m_350->isSummoner()) {
        requestSummonerUnitFiles(m_350->getSex(), m_350->getElement(), m_350->getHairID(), m_350->getArmID(), true, true);
        SummonerArmMst* arm = SummonerArmMstList::shared()->getObjectAtArmID(m_350->getArmID());
        requestFile(arm->getImgThum());
        std::string name = "weapon_frame_";
        name += CommonUtils::IntToString(arm->getRare() - 1);
        name += ".png";
        requestFile(name);
    } else {
        requestUnitFiles(m_350->getUnitID(), false, true, true);
    }
    ItemMst* item = ItemMstList::shared()->getObject(m_350->getEquipItemID());
    if (item)
        requestItemFiles(item->getItemID());
    item = ItemMstList::shared()->getObject(m_350->getEquipItemID2());
    if (item)
        requestItemFiles(item->getItemID());
    if (m_350 && m_350->getOmniLevel() >= 1 && m_350->getOmniLevel() <= 3)
        requestFile(cocos2d::CCString::createWithFormat("omni_plus_rarity_%d.png", m_350->getOmniLevel())->getCString());
}
void UnitDetailUserUnitScene::loadFiles() { m_170 &= 4294950911; }
void UnitDetailUserUnitScene::initialize() {
    loadLayout("layout_unit_detail_userunit.csv");
    setStatusInfo();
    if (m_414 != -1) setChallengeArenaBackground(m_414);
}
extern bool FUNCK_CAMPAIGN;
extern bool FUNC_UNIT_VIRTUALLY;
void UnitDetailUserUnitScene::setStatusInfo() {
    m_340 = 0.0f;
    GameLayer::shared()->clear(m_390, m_39c);
    GameLayer::shared()->clear(m_3a0);
    GameLayer::shared()->clear(m_3a8);
    m_3d8 = false;
    if (m_350) {
        if (m_350->getExtraSkillLv() == 10) {
            if (m_350->isHaveUltimateSkill()) m_3d8 = true;
            if (m_350->isHaveExtraPassiv()) m_3d8 = true;
        }
    }
    setHaveExtraPassive2Flg();
    setExtUnitFlg(m_350->getUnitID());
    UnitMst* mst = UnitMstList::shared()->getObject(m_350->getUnitID());
    if (!mst) return;
    ItemMst* item = ItemMstList::shared()->getObject(m_350->getEquipItemID());
    ItemMst* item2 = ItemMstList::shared()->getObject(m_350->getEquipItemID2());
    UnitSkillMst* exSkill = UnitSkillMstList::shared()->getObject(m_350->getExtraSkillID());
    UnitTypeMst* type = UnitTypeMstList::shared()->getObject(m_350->getUnitTypeID());

    float offY = 0.0f;
    if (FUNCK_CAMPAIGN) {
        if (CampaignInfo::shared()->isMission()) offY = -78.0f;
    }

    {
        std::vector<std::string> pos;
        GameSprite* unit = nullptr;
        if (m_350->isSummoner()) {
            SummonerImageMst* img = SummonerImageMstList::shared()->getObject(m_350->getSex(), m_350->getElement(), m_350->getHairID(), m_350->getArmID());
            if (img) {
                std::string imgPos = img->getDetailImgPos();
                pos = CommonUtils::split(imgPos, ",");
                unit = SummonerUnitUtils::getUnitSprite(img);
            }
        } else {
            std::string imgPos = mst->getDetailImgPos(m_350->getUnitImgType());
            pos = CommonUtils::split(imgPos, ",");
            CCTexture2D* tex = CommonUtils::getTextureForLocal(GameUtils::getUnitIllsImage(mst->getUnitID(), "full", m_350->getUnitImgType()));
            unit = GameSprite::init(tex);
        }
        if (pos.size() >= 4 && unit) {
            float offX = 0.0f;
            float ix = CommonUtils::StrToFloat(pos[0]) * 0.5f;
            float iy = CommonUtils::StrToFloat(pos[1]) * 0.5f + offX;
            float iw = CommonUtils::StrToFloat(pos[2]) * 0.5f;
            float ih = CommonUtils::StrToFloat(pos[3]) * 0.5f;
            unit->setAnchorPoint(CCPoint(0.0f, 1.0f));
            unit->setPosition(ix, iy);
            unit->setSize(iw, ih);
            GameLayer::shared()->addChild(m_390, unit);
        }
    }

    float frameW = 0.0f;
    {
        LayoutCache* layout = m_208->getObject("type_frame");
        float x = layout->getX();
        float y = offY + layout->getY();
        float w = layout->getWidth();
        float h = layout->getHeight();
        float cx = x + 5.0f;
        float cy = y + h - 3.0f;
        GameSprite* cap = GameUtils::getStatusCaption(1, 1);
        cap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        cap->setPosition(cx, cy);
        GameLayer::shared()->addChild(m_398, cap);
        frameW += cap->getContentSize().width;
        float capW = cap->getContentSize().width;
        frameW += 10.0f;
        {
            std::string typeName = type ? type->getUnitTypeName() : std::string();
            float sx = x + capW + 5.0f + 5.0f;
            float sh = h - 4.0f;
            StringLabelList* label = GraphicUtils::drawString(m_398, typeName.c_str(), sx, y, w, sh, GameScene::getSystemColor("INFO_LABEL"), 7, 0xe);
            frameW += label->getStringWidth();
            frameW += 5.0f;
        }
        GameUtils::setStatusFrame(m_394, x, y, frameW, 2);

        if (shouldShowUnitTypeBonusSkillBtn()) {
            SpriteButton* btn = SpriteButton::initForPermChangeSprite(m_398, x + frameW, y + 1.0f, 0x753b,
                BaseScene::getTextureForResource("unit_view_square_btn.png"), BaseScene::getTextureForResource("unit_view_text_btn.png"),
                BaseScene::getTextureForResource("unit_view_square_btn.png"), BaseScene::getTextureForResource("unit_view_text_btn_2.png"));
            float bw = btn->getContentSize().width;
            btn->setTouchRect(x, y - 5.0f, frameW + bw + 5.0f, h + 10.0f);
        }
    }

    {
        LayoutCache* layout = m_208->getObject("lv_frame");
        float x = layout->getX();
        float y = offY + layout->getY();
        float h = layout->getHeight();
        float cx = x + 5.0f;
        float cy = y + h - 3.0f;
        GameSprite* cap = GameUtils::getStatusCaption(1, 2);
        cap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        cap->setPosition(cx, cy);
        GameLayer::shared()->addChild(m_398, cap);
        float capW = cap->getContentSize().width;
        float capW2 = cap->getContentSize().width;
        frameW = 0.0f;
        frameW += capW;
        BitmapLabel* lvLabel;
        {
            std::string lv = CommonUtils::IntToString(m_350->getLv());
            frameW += 5.0f;
            float lx = x + capW2 + 5.0f - 4.0f;
            float ly = y + 3.0f + 0.5f;
            lvLabel = GameUtils::getStatusBitmapLabel(lv, 2);
            lvLabel->setPosition(lx + 1.0f, ly + 1.0f);
            GameLayer::shared()->addChild(m_398, lvLabel);
            frameW += lvLabel->getWidth();
        }
        frameW += 5.0f;
        if (!m_350->isSummoner()) {
            float capW3 = cap->getContentSize().width;
            float lvW2 = lvLabel->getWidth();
            float mx = x + capW3 + lvW2 + 5.0f - 4.0f;
            float my = y + 7.0f;
            std::string maxLv = "/" + CommonUtils::IntToString(mst->getMaxLv());
            BitmapLabel* maxLabel = GameUtils::getStatusBitmapLabel(maxLv, 2);
            maxLabel->setScale(0.8f);
            maxLabel->setPosition(mx + 1.0f, my + 1.0f);
            GameLayer::shared()->addChild(m_398, maxLabel);
            frameW += maxLabel->getWidth();
        }
        GameUtils::setStatusFrame(m_394, x, y, frameW, 2);
    }

    if (!m_350->isSummoner()) {
        LayoutCache* layout = m_208->getObject("lvup_frame");
        float x = layout->getX();
        float y = offY + layout->getY();
        float w = layout->getWidth();
        float h = layout->getHeight();
        float cx = x + 5.0f;
        float cy = y + h - 3.0f;
        GameSprite* cap = GameUtils::getStatusCaption(1, 3);
        cap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        cap->setPosition(cx, cy);
        GameLayer::shared()->addChild(m_398, cap);
        frameW = 0.0f;
        frameW += cap->getContentSize().width;
        float capW = cap->getContentSize().width;
        float lx = x + capW + 5.0f;
        int restExp = GameUtils::getRestUnitExp(m_350->getUnitID(), m_350->getLv(), m_350->getExp());
        lx += 5.0f;
        float labelW;
        if (restExp < 0) {
            float sh = h - 4.0f + 4.0f;
            std::string str = "----";
            StringLabelList* label = GraphicUtils::drawString(m_398, str.c_str(), lx, y, w, sh, GameScene::getSystemColor("WHITE_LABEL"), 7, 0xe);
            labelW = label->getStringWidth();
        } else {
            std::string str = CommonUtils::IntToString(restExp);
            float ly = y + 3.0f;
            BitmapLabel* label = GameUtils::getStatusBitmapLabel(str, 2);
            label->setPosition(lx - 1.0f, ly + 1.0f);
            GameLayer::shared()->addChild(m_398, label);
            labelW = label->getWidth();
        }
        frameW += 5.0f;
        frameW += labelW;
        frameW += 5.0f;
        frameW += 5.0f;
        GameUtils::setStatusFrame(m_394, x, y, frameW, 2);
    }

    if (m_350->isDispExp()) {
        LayoutCache* layout = m_208->getObject("lv_gauge");
        float x = layout->getX();
        float y = layout->getY();
        ProgressBarEx* bar = new ProgressBarEx();
        bar->autorelease();
        bar->setBase(BaseScene::getTextureForResource("unit_mix_bar_base.png"));
        float by = offY + y;
        bar->setBar(BaseScene::getTextureForResource("unit_mix_bar_gauge.png"));
        bar->setPosition(x, by);
        bar->setBarOffset(0.0f, 0.0f);
        bar->addLayer(m_398);
        float per = GameUtils::getRestUnitExpPer(m_350->getUnitID(), m_350->getLv(), m_350->getExp());
        bar->setPercent(per);
    }

    float adjY = 0.0f;
    if (m_350->isSummoner()) {
        LayoutCache* lvup = m_208->getObject("lvup_frame");
        LayoutCache* hp = m_208->getObject("hp_frame");
        adjY = lvup->getY() - hp->getY();
    }

    {
        LayoutCache* hpLayout = m_208->getObject("hp_frame");
        LayoutCache* atkLayout = m_208->getObject("atk_frame");
        LayoutCache* defLayout = m_208->getObject("def_frame");
        LayoutCache* helLayout = m_208->getObject("hel_frame");
        float x = hpLayout->getX() + 5.0f;
        float h = hpLayout->getHeight();
        float y = adjY + (offY + (h + hpLayout->getY() - 3.0f));
        GameSprite* hpCap = GameUtils::getStatusCaption(1, 4);
        hpCap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        hpCap->setPosition(x, y);
        GameLayer::shared()->addChild(m_398, hpCap);
        float atkY = adjY + (offY + (h + atkLayout->getY() - 3.0f));
        GameSprite* atkCap = GameUtils::getStatusCaption(1, 5);
        atkCap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        atkCap->setPosition(x, atkY);
        GameLayer::shared()->addChild(m_398, atkCap);
        float defY = adjY + (offY + (h + defLayout->getY() - 3.0f));
        GameSprite* defCap = GameUtils::getStatusCaption(1, 6);
        defCap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        defCap->setPosition(x, defY);
        GameLayer::shared()->addChild(m_398, defCap);
        float helY = adjY + (offY + (h + helLayout->getY() - 3.0f));
        GameSprite* helCap = GameUtils::getStatusCaption(1, 7);
        helCap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        helCap->setPosition(x, helY);
        GameLayer::shared()->addChild(m_398, helCap);

        BitmapLabel* hpLabel = setStatusBitmapLabel(m_350->getMaxHp());
        BitmapLabel* atkLabel = setStatusBitmapLabel(m_350->getAtk());
        BitmapLabel* defLabel = setStatusBitmapLabel(m_350->getDef());
        BitmapLabel* helLabel = setStatusBitmapLabel(m_350->getHeal());

        StringLabelList* hpStr = nullptr;
        if (m_350->getMaxHp() == 0) hpStr = GraphicUtils::drawString(m_398, "-", 0.0f, 0.0f, GameScene::getSystemColor("WHITE_LABEL"), 4, 0x10);
        StringLabelList* atkStr = nullptr;
        if (m_350->getAtk() == 0) atkStr = GraphicUtils::drawString(m_398, "-", 0.0f, 0.0f, GameScene::getSystemColor("WHITE_LABEL"), 4, 0x10);
        StringLabelList* defStr = nullptr;
        if (m_350->getDef() == 0) defStr = GraphicUtils::drawString(m_398, "-", 0.0f, 0.0f, GameScene::getSystemColor("WHITE_LABEL"), 4, 0x10);
        StringLabelList* helStr = nullptr;
        if (m_350->getHeal() == 0) helStr = GraphicUtils::drawString(m_398, "-", 0.0f, 0.0f, GameScene::getSystemColor("WHITE_LABEL"), 4, 0x10);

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

        float ly = adjY + (offY + (hpLayout->getY() + 3.0f + 1.0f));
        hpLabel->setPosition(labelMax - hpLabel->getContentSize().width, ly);
        if (hpStr) hpStr->setPosition(labelMax - hpLabel->getContentSize().width, ly);
        ly = adjY + (offY + (atkLayout->getY() + 3.0f + 1.0f));
        atkLabel->setPosition(labelMax - atkLabel->getContentSize().width, ly);
        if (atkStr) atkStr->setPosition(labelMax - hpLabel->getContentSize().width, ly);
        ly = adjY + (offY + (defLayout->getY() + 3.0f + 1.0f));
        defLabel->setPosition(labelMax - defLabel->getContentSize().width, ly);
        if (defStr) defStr->setPosition(labelMax - hpLabel->getContentSize().width, ly);
        ly = adjY + (offY + (helLayout->getY() + 3.0f + 1.0f));
        helLabel->setPosition(labelMax - helLabel->getContentSize().width, ly);
        if (helStr) helStr->setPosition(labelMax - hpLabel->getContentSize().width, ly);

        std::vector<std::string> param = CommonUtils::parseList(mst->getParamMax(), ":");
        int maxHp = CommonUtils::StrToInt(param[0]);
        int maxAtk = CommonUtils::StrToInt(param[1]);
        int maxDef = CommonUtils::StrToInt(param[2]);
        int maxHeal = CommonUtils::StrToInt(param[3]);
        UserUnitInfo* userUnit = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_350->getUserUnitID());
        if (userUnit) {
            UnitOmniEvoMst* omni = UnitOmniEvoMstList::shared()->getObject(mst->getCost(), userUnit->getOmniLevel());
            if (omni) {
                maxHp += omni->getMaxImpHPIncrement();
                maxAtk += omni->getMaxImpATKIncrement();
                maxDef += omni->getMaxImpDEFIncrement();
                maxHeal += omni->getMaxImpRECIncrement();
            }
        }
        BitmapLabel* extHp = setStatusBitmapLabelExt(m_350->getExtHp(), m_350->getLimitOverHp(), maxHp, m_350->getExtHpLimitFlg());
        BitmapLabel* extAtk = setStatusBitmapLabelExt(m_350->getExtAtk(), m_350->getLimitOverAtk(), maxAtk, m_350->getExtAtkLimitFlg());
        BitmapLabel* extDef = setStatusBitmapLabelExt(m_350->getExtDef(), m_350->getLimitOverDef(), maxDef, m_350->getExtDefLimitFlg());
        BitmapLabel* extHeal = setStatusBitmapLabelExt(m_350->getExtHeal(), m_350->getLimitOverHeal(), maxHeal, m_350->getExtHealLimitFlg());

        StringLabelList* extHpStr = nullptr;
        if (m_350->getMaxHp() == 0 && m_350->getExtHpLimitFlg()) extHpStr = GraphicUtils::drawString(m_398, "-", 0.0f, 0.0f, GameScene::getSystemColor("WHITE_LABEL"), 4, 0xc);
        StringLabelList* extAtkStr = nullptr;
        if (m_350->getAtk() == 0 && m_350->getExtAtkLimitFlg()) extAtkStr = GraphicUtils::drawString(m_398, "-", 0.0f, 0.0f, GameScene::getSystemColor("WHITE_LABEL"), 4, 0xc);
        StringLabelList* extDefStr = nullptr;
        if (m_350->getDef() == 0 && m_350->getExtDefLimitFlg()) extDefStr = GraphicUtils::drawString(m_398, "-", 0.0f, 0.0f, GameScene::getSystemColor("WHITE_LABEL"), 4, 0xc);
        StringLabelList* extHelStr = nullptr;
        if (m_350->getHeal() == 0 && m_350->getExtHealLimitFlg()) extHelStr = GraphicUtils::drawString(m_398, "-", 0.0f, 0.0f, GameScene::getSystemColor("WHITE_LABEL"), 4, 0xc);

        float extCapMax = 0.0f;
        if (capMax < hpCap->getContentSize().width) extCapMax = hpCap->getContentSize().width;
        if (capMax < atkCap->getContentSize().width) extCapMax = atkCap->getContentSize().width;
        if (capMax < defCap->getContentSize().width) extCapMax = defCap->getContentSize().width;
        if (capMax < helCap->getContentSize().width) extCapMax = helCap->getContentSize().width;
        float extMax = 0.0f;
        if (extHp && extMax < extHp->getWidth()) extMax = extHp->getWidth();
        if (extAtk && extMax < extAtk->getWidth()) extMax = extAtk->getWidth();
        if (extDef && extMax < extDef->getWidth()) extMax = extDef->getWidth();
        if (extHeal && extMax < extHeal->getWidth()) extMax = extHeal->getWidth();
        int allW = labelMax + extMax + 10.0f;

        if ((m_350->getExtHp() > 0 || m_350->getExtHpLimitFlg()) && extHp) {
            float px = allW - extHp->getWidth() - 4.0f;
            float py = offY + (hpLayout->getY() + 3.0f + 6.0f);
            extHp->setPosition(px, py);
            if (extHpStr) extHpStr->setPosition(px, py);
        }
        if ((m_350->getExtAtk() > 0 || m_350->getExtAtkLimitFlg()) && extAtk) {
            float px = allW - extAtk->getWidth() - 4.0f;
            float py = offY + (atkLayout->getY() + 3.0f + 6.0f);
            extAtk->setPosition(px, py);
            if (extAtkStr) extAtkStr->setPosition(px, py);
        }
        if ((m_350->getExtDef() > 0 || m_350->getExtDefLimitFlg()) && extDef) {
            float px = allW - extDef->getWidth() - 4.0f;
            float py = offY + (defLayout->getY() + 3.0f + 6.0f);
            extDef->setPosition(px, py);
            if (extDefStr) extDefStr->setPosition(px, py);
        }
        if ((m_350->getExtHeal() > 0 || m_350->getExtHealLimitFlg()) && extHeal) {
            float px = allW - extHeal->getWidth() - 4.0f;
            float py = offY + (helLayout->getY() + 3.0f + 6.0f);
            extHeal->setPosition(px, py);
            if (extHelStr) extHelStr->setPosition(px, py);
        }

        float fx = hpLayout->getX();
        float extW = allW - labelMax;
        float fy = adjY + (offY + hpLayout->getY());
        GameUtils::setStatusFrame(m_394, fx, fy, labelMax, extW, 2, -1, nullptr, nullptr, nullptr, m_350->getExtHp() > 0 || m_350->getExtHpLimitFlg(), 0);
        fy = adjY + (offY + atkLayout->getY());
        GameUtils::setStatusFrame(m_394, fx, fy, labelMax, extW, 2, -1, nullptr, nullptr, nullptr, m_350->getExtAtk() > 0 || m_350->getExtAtkLimitFlg(), 0);
        fy = adjY + (offY + defLayout->getY());
        GameUtils::setStatusFrame(m_394, fx, fy, labelMax, extW, 2, -1, nullptr, nullptr, nullptr, m_350->getExtDef() > 0 || m_350->getExtDefLimitFlg(), 0);
        fy = adjY + (offY + helLayout->getY());
        GameUtils::setStatusFrame(m_394, fx, fy, labelMax, extW, 2, -1, nullptr, nullptr, nullptr, m_350->getExtHeal() > 0 || m_350->getExtHealLimitFlg(), 0);
    }

    if (m_350->isSummoner()) {
        LayoutCache* sphereLayout = m_208->getObject("sphere_frame2");
        LayoutCache* helLayout = m_208->getObject("hel_frame");
        float h = sphereLayout->getHeight();
        float x = sphereLayout->getX();
        float top = adjY + (offY + helLayout->getY());
        top = helLayout->getHeight() + top;
        float gap = sphereLayout->getY();
        gap -= top;
        gap -= h + h + 3.0f;
        gap *= 0.5f;
        SummonerExSkillMst* ex[2] = {
            SummonerExSkillMstList::shared()->getObjectAtPassiveID(m_350->getExtraPassivID()),
            SummonerExSkillMstList::shared()->getObjectAtPassiveID(m_350->getExtraPassivID2()),
        };
        float y = top + gap;
        for (int i = 1; i >= 0; i--) {
            SummonerExSkillMst* e = ex[i];
            float cy = y + h * 0.5f;
            GameSprite* icon;
            if (e == nullptr) {
                icon = new GameSprite();
                icon->initWithTexture(CommonUtils::getTextureForResource("sphere_thum_empty.png"));
                icon->setPosition(x + h * 0.5f, cy);
                icon->setSize(h - 1.0f, h - 1.0f);
            } else {
                int kind = e->getKind();
                float col = kind % 10;
                float row = kind / 10;
                icon = new GameSprite();
                icon->initWithTexture(CommonUtils::getTextureForResource("sphere_icon.png"), CCRect(col * 32.0f * 0.5f, row * 32.0f * 0.5f, 16.0f, 16.0f));
                icon->setPosition(x + h * 0.5f, cy);
                icon->setSize(icon->getWidth() + 1, icon->getHeight() + 1);
            }
            GameLayer::shared()->addChild(m_398, icon);
            GameSprite* frame = GameSprite::init(CommonUtils::getTextureForResource("item_frame_0.png"));
            frame->setPosition(x, y);
            frame->setSize(h, h);
            GameLayer::shared()->addChild(m_398, frame);
            float tx = x + h + 5.0f;
            StringLabelList* label;
            if (e) {
                label = GraphicUtils::drawString(m_398, e->getName().c_str(), tx, y, 320.0f, h, GameScene::getSystemColor("WHITE_LABEL"), 4, 0xe);
            } else {
                label = GraphicUtils::drawString(m_398, getText("SPHERE_UNEQUIPPED"), tx, y, 320.0f, h, GameScene::getSystemColor("WHITE_LABEL"), 4, 0xe);
            }
            if (label) {
                float r = tx + label->getStringWidth();
                GameUtils::setStatusFrame(m_394, x, y, r, 2, -1, 0x7537 + i);
                if (m_340 < r) m_340 = r;
            }
            y += h + 3.0f;
        }
    }

    if (m_350->isSummoner()) {
        SummonerArmMst* arm = SummonerArmMstList::shared()->getObjectAtArmID(m_350->getArmID());
        if (arm) {
            LayoutCache* layout = m_208->getObject("sphere_frame2");
            float x = layout->getX();
            float y = layout->getY();
            float h = layout->getHeight();
            GameSprite* bg = GameSprite::init(BaseScene::getTextureForResource("item_frame_bg.png"));
            bg->setPosition(x, y);
            bg->setSize(h, h);
            GameLayer::shared()->addChild(m_398, bg);
            GameSprite* thumb = new GameSprite();
            thumb->initWithTexture(CommonUtils::getTextureForLocal(arm->getImgThum()), CCRect(0.0f, 0.0f, 49.0f, 49.0f));
            thumb->setPosition(x + h * 0.5f, y + h * 0.5f);
            thumb->setSize(h, h);
            GameLayer::shared()->addChild(m_398, thumb);
            {
                std::string path = "weapon_frame_";
                path += CommonUtils::IntToString(arm->getRare() - 1);
                path += ".png";
                GameSprite* weapon = GameSprite::init(BaseScene::getTextureForResource(path));
                weapon->setPosition(x, y);
                weapon->setSize(h, h);
                GameLayer::shared()->addChild(m_398, weapon);
            }
            float tx = x + h + 5.0f;
            StringLabelList* label;
            {
                std::string name = arm->getSummonerArmName();
                label = GraphicUtils::drawString(m_398, name.c_str(), tx, y, 320.0f, h, GameScene::getSystemColor("WHITE_LABEL"), 4, 0xe);
            }
            if (label) {
                float r = tx + label->getStringWidth();
                GameUtils::setStatusFrame(m_394, x, y, r, 2, -1, 0x7539);
                if (m_340 < r) m_340 = r;
            }
        }
    }

    LayoutCache* costLayout = m_208->getObject("cost_frame");
    float x = costLayout->getX();
    float y = costLayout->getY();
    y += GameLayer::getOffsetY() * -0.5f;
    float h = costLayout->getHeight();
    costLayout->getWidth();
    m_360 = nullptr;
    m_388 = nullptr;
    bool hasBB = false;
    if (m_350->isSummoner()) {
        hasBB = SummonerUnitUtils::getSbbLevel(m_350) > 0 || m_350->getExtraPassivID() != "0";
    } else {
        hasBB = (exSkill && m_350->getExtraSkillLv() > 0) || m_350->isHaveExtraPassiv2();
    }
    if (hasBB) {
        float bbH = BaseScene::getTextureForResource("bb_btn1.png")->getPixelsHigh() / 2;
        float by = h + y - bbH + 2.0f;
        float off = 0.0f;
        if (FUNC_UNIT_VIRTUALLY && isVirtuallyReinforcement()) {
            setVirtuallyReinforcementBtn(x - 4.0f, by - 2.0f);
            off = 30.0f;
        }
        setChangeSkillBtn(x - 4.0f, by + off);
        y -= bbH + 4.0f - 4.0f;
    }

    float bottom = h + y;
    if (FUNC_UNIT_VIRTUALLY && isVirtuallyReinforcement() && !(m_3c4 & 2)) {
        float cx = x + 5.0f;
        float cy = bottom - 3.0f;
        GameSprite* cap = GameUtils::getStatusCaption(2, 0xb);
        cap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        cap->setPosition(cx, cy);
        GameLayer::shared()->addChild(m_398, cap);
        frameW = 0.0f;
        frameW += cap->getContentSize().width;
        float capW = cap->getContentSize().width;
        float lx = x + capW + 5.0f;
        UserUnitInfo* userUnit = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_350->getUserUnitID());
        {
            std::string str = CommonUtils::IntToString(userUnit ? userUnit->getFeBP() + userUnit->getFeUsedBP() : 0);
            frameW += 5.0f;
            lx += 5.0f;
            lx += 1.0f;
            float ly = y + 3.0f + 1.0f;
            BitmapLabel* label = GameUtils::getStatusBitmapLabel(str, 2);
            label->setPosition(lx, ly);
            GameLayer::shared()->addChild(m_398, label);
            frameW = frameW + label->getWidth() + 5.0f + 5.0f;
        }
        GameUtils::setStatusFrame(m_394, x, y, frameW, 2);

        float cy2 = cy - 25.0f;
        cap = GameUtils::getStatusCaption(2, 8);
        cap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        cap->setPosition(cx, cy2);
        GameLayer::shared()->addChild(m_398, cap);
        frameW = 0.0f;
        frameW += cap->getContentSize().width;
        capW = cap->getContentSize().width;
        {
            std::string str = CommonUtils::IntToString(mst->getCost());
            frameW += 5.0f;
            float lx = x + capW + 5.0f + 5.0f;
            float ly = y + 3.0f + 1.0f - 24.0f;
            BitmapLabel* label = GameUtils::getStatusBitmapLabel(str, 2);
            label->setPosition(lx, ly);
            GameLayer::shared()->addChild(m_398, label);
            frameW = frameW + label->getWidth() + 5.0f + 5.0f;
        }
        GameUtils::setStatusFrame(m_394, x, y - 24.0f, frameW, 2);
    } else {
        float cx = x + 5.0f;
        float cy = bottom - 3.0f;
        GameSprite* cap = GameUtils::getStatusCaption(2, 8);
        cap->setAnchorPoint(CCPoint(0.0f, 0.0f));
        cap->setPosition(cx, cy);
        GameLayer::shared()->addChild(m_398, cap);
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
            GameLayer::shared()->addChild(m_398, label);
            frameW = frameW + label->getWidth() + 5.0f + 5.0f;
        }
        GameUtils::setStatusFrame(m_394, x, y, frameW, 2);
    }

#define EMPTY_SPHERE(layoutName, id) \
    { \
        LayoutCache* layout = m_208->getObject(layoutName); \
        float sx = layout->getX(); \
        float sy = layout->getY(); \
        float sh = layout->getHeight(); \
        GameSprite* empty = GameSprite::init(CommonUtils::getTextureForResource("sphere_thum_empty.png")); \
        empty->setPosition(sx + sh * 0.5f + 0.5f - 11.0f, sy + sh * 0.5f + 0.5f - 11.0f); \
        float size = sh - 0.5f; \
        empty->setSize(size, size); \
        GameLayer::shared()->addChild(m_398, empty); \
        GameSprite* frame = GameSprite::init(CommonUtils::getTextureForResource("item_frame_3.png")); \
        frame->setPosition(sx + 0.5f, sy + 0.5f); \
        frame->setSize(size, size); \
        frame->setAnchorPoint(CCPoint(0.0f, 1.0f)); \
        GameLayer::shared()->addChild(m_398, frame); \
        float tx; \
        StringLabelList* label; \
        { \
            std::string name = getText("SPHERE_UNEQUIPPED"); \
            tx = sx + sh + 5.0f; \
            label = GraphicUtils::drawString(m_398, name.c_str(), tx, sy, 320.0f, sh, GameScene::getSystemColor("WHITE_LABEL"), 4, 0xe); \
        } \
        float r = tx + label->getStringWidth(); \
        GameUtils::setStatusFrame(m_394, sx, sy, r, 2, -1, id); \
        if (m_340 < r) m_340 = r; \
    }

#define ITEM_SPHERE(layoutName, index, id, getFrameID) \
    { \
        LayoutCache* layout = m_208->getObject(layoutName); \
        float sx = layout->getX(); \
        float sy = layout->getY(); \
        float sh = layout->getHeight(); \
        GameSprite* thumb = GameUtils::getItemThumbnail(items[index]->getItemID()); \
        thumb->setPosition(sx + sh * 0.5f + 0.5f, sy + sh * 0.5f + 0.5f); \
        float size = sh - 0.5f; \
        thumb->setSize(size, size); \
        GameLayer::shared()->addChild(m_398, thumb); \
        GameSprite* frame = GameSprite::init(CommonUtils::getTextureForResource(items[index]->getItemFrameName())); \
        frame->setPosition(sx + 0.5f, sy + 0.5f); \
        frame->setSize(size, size); \
        frame->setAnchorPoint(CCPoint(0.0f, 1.0f)); \
        GameLayer::shared()->addChild(m_398, frame); \
        float tx; \
        StringLabelList* label; \
        { \
            std::string name = items[index]->getItemName(); \
            tx = sx + sh + 5.0f; \
            label = GraphicUtils::drawString(m_398, name.c_str(), tx, sy, 320.0f, sh, GameScene::getSystemColor("WHITE_LABEL"), 4, 0xe); \
        } \
        float r = tx + label->getStringWidth(); \
        GameUtils::setStatusFrame(m_394, sx, sy, r, 2, -1, id); \
        if (m_340 < r) m_340 = r; \
        if (m_350->getFrameID() != "-1") { \
            int idx = CommonUtils::StrToInt(m_350->getFrameID()); \
            UserWarehouseInfo* info = UserWarehouseInfoList::shared()->getObjectAtItemIndex(idx); \
            if (info && info->getFavoFlg()) { \
                GameSprite* star = GameSprite::init(CommonUtils::getTextureForResource("star_favorite.png")); \
                star->setScale(0.3f); \
                star->setPosition(sx + sh * 0.5f + 3.0f, sy + sh * 0.5f + 3.0f); \
                GameLayer::shared()->addChild(m_398, 1, star); \
            } \
        } \
    }

    if (!m_350->isSummoner()) {
        int n = 0;
        std::vector<ItemMst*> items;
        if (item) {
            items.push_back(item);
            n++;
        }
        if (item2) {
            items.push_back(item2);
            n++;
        }
        for (int i = items.size(); i >= 0; i--) {
            if (i == 1) {
                if (items[1] && n == 2) {
                    ITEM_SPHERE("sphere_frame1", 1, 0x7531, getEquipItemFrameID2)
                } else if (!(m_3c4 & 2)) {
                    if (m_350->getEquipItemFrameID2() != "-1") EMPTY_SPHERE("sphere_frame1", 0x7531)
                }
            } else if (n >= 1 && i == 0) {
                if (items[0]) {
                    ITEM_SPHERE("sphere_frame2", 0, 0x7530, getEquipItemFrameID)
                } else if (!(m_3c4 & 2)) {
                    EMPTY_SPHERE("sphere_frame2", 0x7530)
                }
            }
        }
        if (!(m_3c4 & 2) && items.empty()) {
            if (m_350->getEquipItemFrameID2() == "-1") {
                if (!CampaignInfo::shared()->isMission()) EMPTY_SPHERE("sphere_frame2", 0x7530)
            } else {
                EMPTY_SPHERE("sphere_frame1", 0x7530)
                EMPTY_SPHERE("sphere_frame2", 0x7531)
            }
        }
    }

    switch (m_358) {
    case 0: setDetailNormal(); break;
    case 1: setDetailExtra(); break;
    case 2: setDetailBBUp(); break;
    case 3: setDetailSpehreExt(); break;
    case 4: setDetailParamUp(); break;
    case 5: setDetailReinForce(); break;
    case 6: setDetailEvo(); break;
    case 7: setDetailSell(); break;
    case 10000: setDetailSPFuse(); break;
    case 10001: setDetailMaxSPFuse(); break;
    case 10002: setDbbFuse(); break;
    case 10003: setDbbLevelUp(); break;
    case 10010: setDetailUnit("reinforcement_material_label.png", getText("SG_MYSTERY_FROG_RANDOM")); break;
    case 10011: setDetailUnit("reinforcement_material_label.png", getText("SG_MYSTERY_FROG_LORD")); break;
    case 10012: setDetailUnit("reinforcement_material_label.png", getText("SG_MYSTERY_FROG_ANIMA")); break;
    case 10013: setDetailUnit("reinforcement_material_label.png", getText("SG_MYSTERY_FROG_BREAKER")); break;
    case 10014: setDetailUnit("reinforcement_material_label.png", getText("SG_MYSTERY_FROG_GUARDIAN")); break;
    case 10015: setDetailUnit("reinforcement_material_label.png", getText("SG_MYSTERY_FROG_ORACLE")); break;
    case 10016: setDetailUnit("reinforcement_material_label.png", getText("SG_MYSTERY_FROG_REX")); break;
    }

    if (m_3b9) {
        int fav = m_350->getFavorite();
        float by = (int)(GameLayer::getOffsetY() * 0.5f + 84.0f + 0.0f);
        if (fav == 1) {
            SpriteButton::initForChangeSprite(m_398, 264.0f, by, -0x1386,
                BaseScene::getTextureForLocal("sub_square2_btn1.png"), BaseScene::getTextureForLocal("favorite_cancel_btn_label1.png"),
                BaseScene::getTextureForLocal("sub_square2_btn2.png"), BaseScene::getTextureForLocal("favorite_cancel_btn_label2.png"));
        } else {
            SpriteButton::initForChangeSprite(m_398, 264.0f, by, -0x1387,
                BaseScene::getTextureForLocal("sub_square2_btn1.png"), BaseScene::getTextureForLocal("favorite_register_btn_label1.png"),
                BaseScene::getTextureForLocal("sub_square2_btn2.png"), BaseScene::getTextureForLocal("favorite_register_btn_label2.png"));
        }
        if (m_3bc) {
            int iy = GameLayer::getOffsetY() * 0.5f + 84.0f + 0.0f;
            CCTexture2D* t1 = BaseScene::getTextureForResource("sub_square2_btn1.png");
            CCTexture2D* t2 = BaseScene::getTextureForResource("disp_switch_btn_label1.png");
            CCTexture2D* t3 = BaseScene::getTextureForResource("sub_square2_btn2.png");
            CCTexture2D* t4 = BaseScene::getTextureForResource("disp_switch_btn_label2.png");
            SpriteButton::initForChangeSprite(m_398, 208.0f, iy, -0x1382, t1, t2, t3, t4);
        }
    }

    initSubHeader();

    if (m_350 && m_350->getFavorite() == 1) {
        float sy = m_3ec + 114.0f + GameLayer::getOffsetY() * 0.5f;
        if (!m_3b9) sy -= GameLayer::getOffsetY() * 0.5f + 30.0f;
        std::string starName = "star_favorite.png";
        GameSprite* star = GameSprite::init(CommonUtils::getTextureForResource(starName));
        star->setScale(0.6f);
        star->setPosition(300.0f, sy);
        GameLayer::shared()->addChild(m_398, 100, star);
    }

    if (m_350->isSummoner()) {
        float by = (int)(GameLayer::getOffsetY() * 0.5f + 84.0f);
        SpriteButton::initForChangeSprite(m_398, 210.0f, by, 0x7536,
            BaseScene::getTextureForResource("sub_square2_btn1.png"), BaseScene::getTextureForResource("sub_square2_btn_capacity_building_label1.png"),
            BaseScene::getTextureForResource("sub_square2_btn2.png"), BaseScene::getTextureForResource("sub_square2_btn_capacity_building_label2.png"));
    }
    if (!m_350->isSummoner()) {
        TouchObject::setTouchPoint(m_398, 7.5f, 278.0f, m_340, 105.0f, 0x7532);
    }
    skillDescriptionFrameSet();

    UserUnitDbbInfo* dbb = UserUnitDbbInfoList::shared()->objectForKey(m_350->getUserUnitID());
    if (dbb) {
        GameSprite* dbbFrame = GameSprite::init(CommonUtils::getTextureForResource("dbb_thum_frame.png"));
        dbbFrame->setAnchorPoint(CCPoint(0.0f, 0.0f));
        float dx = x - 1.0f;
        dbbFrame->setPosition(dx, y + dbbFrame->getContentSize().height * -0.5f);
        dbbFrame->setTag(0x753a);
        if (dbb->getDbbBondedUserUnitId().empty()) {
            GraphicUtils::fillRect(m_398, dbbFrame->getPositionX(), dbbFrame->getPositionY() - dbbFrame->getContentSize().height,
                                   dbbFrame->getContentSize().width, dbbFrame->getContentSize().height, 0x80, 0, ccc3(0, 0, 0));
        } else {
            UserUnitInfo* bonded = UserUnitInfoList::sharedOriginal()->getObjectWithUserUnitID(dbb->getDbbBondedUserUnitId());
            if (bonded) {
                std::string thum = GameUtils::getUnitListThum(bonded->getUnitID(), 1, bonded->isDbbEligible());
                GameSprite* icon = GameSprite::init(CommonUtils::getTextureForLocal(thum));
                float iy = y + icon->getContentSize().height * -0.5f;
                icon->setAnchorPoint(CCPoint(0.0f, 0.0f));
                icon->setPosition(x, iy);
                icon->setTag(0x753a);
                GameLayer::shared()->addChild(m_398 - 1, 100, icon);
                iy -= icon->getContentSize().height;
                GameUtils::setEquipSphereIcon(this, dbb->getDbbBondedUserUnitId(), m_398 - 1, bonded, x - 102.0f + 16.0f + 35.0f, iy, 102.0f, h, 100, nullptr, nullptr);
                GameUtils::setAddExtraSkillIcon(this, dbb->getDbbBondedUserUnitId(), m_398 - 1, bonded, x, iy, 102.0f, h, 100);
                GameUtils::setDbbFusedIcon(this, dbb->getDbbBondedUserUnitId(), m_398 - 1, bonded, x, iy, 102.0f, h, 100);
            }
        }
        GameLayer::shared()->addChild(m_398 - 1, dbbFrame);
    }

    if (m_350->isSwitchUnit() && m_3f0 == -1 && m_400 == -1) {
        CCMutableArray<UserUnitInfo*>* list = getUnitList();
        int count = list->count();
        if (count >= 1) {
            for (int i = 0; i < count; i++) {
                if (list->getObjectAtIndex(i)->getUserUnitID() == m_350->getUserUnitID()) {
                    m_400 = i;
                    break;
                }
            }
            m_408 = list->getObjectAtIndex((m_400 + 1) % count);
        }
    }
}
void UnitDetailUserUnitScene::setLayoutControl(LayoutControl* a0) { m_208->addObject(a0); }
void UnitDetailUserUnitScene::setParamsChallenge(GameScene* gs, UnitStatusInfo* usi, int a, int b) {
    m_3bd = true;
    setParams(gs, usi, a, b);
}
class HomeScene2 : public GameScene { public: virtual void stubKey(); };
void UnitDetailUserUnitScene::setParams(GameScene* scene, UnitStatusInfo* info, int a, int b)
{
    m_348 = scene;
    m_350 = info;
    cocos2d::CCString* s = cocos2d::CCString::createWithFormat("DetailUnit %s", info->getUnitID().c_str());
    CrashlyticsUtil::crashlyticsCustomLog("UnitDetailUserUnitScene::setParams", s->getCString());
    m_3c4 = b;
    m_3c8 = b;
    m_3cc = b;
    m_3ac = a;
    if (m_350) {
        m_3b9 = m_350->getFavChangeFlag();
        m_3bc = UserUnitDictionaryList::shared()->isUnitImgType(m_350->getUnitID());
    }
    int base = m_3ac;
    for (int i = 0; i < 4; i++)
        (&m_390)[i] = base + i + 1;
    m_3a0 = base + 5;
    m_3a4 = base + 6;
    m_3a8 = base + 7;
    HomeScene2* home = dynamic_cast<HomeScene2*>(m_348);
    UnitBoxScene* box = dynamic_cast<UnitBoxScene*>(m_348);
    UserUnitInfo* uui = UserUnitInfoList::shared()->getObjectWithUserUnitID(info->getUserUnitID());
    if (home && uui) {
        DbbBondBoostTransitionHelper::shared()->setOriginScene(0x29);
        DbbBondBoostTransitionHelper::shared()->setLastUserUnitId(uui->getUserUnitID());
    } else if (box && uui) {
        DbbBondBoostTransitionHelper::shared()->setOriginScene(0x141);
        DbbBondBoostTransitionHelper::shared()->setLastUserUnitId(uui->getUserUnitID());
    } else {
        DbbBondBoostTransitionHelper::shared()->resetData();
    }
}
void UnitDetailUserUnitScene::setParamsSPChallenge(GameScene* gs, UnitStatusInfo* usi, int a, int b) {
    m_3be = true;
    setParams(gs, usi, a, b);
}
void UnitDetailUserUnitScene::setParamsRaid(GameScene* gs, UnitStatusInfo* usi, int a, int b) {
    m_3c0 = true;
    setParams(gs, usi, a, b);
}
void UnitDetailUserUnitScene::setParamsFrontierGate(GameScene* gs, UserUnitInfo* uui, UnitStatusInfo* usi, int a, int b) {
    m_3bd = true;
    m_3bf = true;
    setParams(gs, usi, a, b);
    updateFrontierGateSummonerInfo(uui);
}
static inline bool isFg(UnitStatusInfo* i, UserUnitInfo* u) { return u && i && i->isSummoner(); }
void UnitDetailUserUnitScene::updateFrontierGateSummonerInfo(UserUnitInfo* uui) {
    if (m_3bf && isFg(m_350, uui)) {
    if (m_350->getFriendID().length() != 0) {
        const std::string& id = m_350->getFriendID();
        if (id.length() != 18 || memcmp(id.c_str(), "FROGATE_FRIEND_TEM", 18) != 0) return;
    }
    SummonerUnitStatusInfo s((SummonerReinforcementInfo*)GameUtils::userUnitInfoConversion(uui), false);
    m_350->setMaxHp(s.getHp());
    m_350->setAtk(s.getAtk());
    m_350->setDef(s.getDef());
    m_350->setHeal(s.getHeal());
    }
}
void UnitDetailUserUnitScene::setParamsChallengeArena(GameScene* gs, UnitStatusInfo* usi, int a, int b, int c) {
    m_414 = c;
    setParams(gs, usi, a, b);
}
void UnitDetailUserUnitScene::setStatusFlgNext(int a0) { m_3cc = a0; }
void UnitDetailUserUnitScene::setNeedHeader(bool a0) { m_3b0 = a0; }
void UnitDetailUserUnitScene::setLowerLayerVisible(bool a0) { m_3b8 = a0; }
void UnitDetailUserUnitScene::setParamPartyEdit(bool a0) { m_3de = a0; }
void UnitDetailUserUnitScene::onSceneVisible() {
    if (UserState::shared()->isMultiPlayingFlg()) {
        setHeaderMenu(true);
    }
    slideOutFooter();
    slideOutTicker();
    if (ConnectRequestList::shared()->getObjectRequestID(std::string("2p9LHCNh"))) {
        m_3e4 = true;
    }
    if (m_3ba) {
        bool sw = m_350->isSwitchUnit();
        drawRenewal();
        m_350->setSwitchUnit(sw);
        m_3ba = false;
        return;
    }
    if (FUNC_UNIT_VIRTUALLY) {
        if (ConnectRequestList::shared()->getObjectRequestID(std::string("0IXGiC9t"))) {
            m_3e5 = true;
        }
    }
    setExtUnitFlg(m_350->getUnitID());
    if (!m_3e6 && !m_3e8) {
        GameScene::onSceneVisible();
    }
    m_230 |= 2;
    if (m_3c0) {
        setHeader(0);
    } else {
        if (UserState::shared()->isMultiPlayingFlg()) {
            setMultiHeader();
        }
    }
    if (m_3b0) {
        slideInHeader(0.0f);
    } else {
        slideOutHeader(0.0f);
    }
    if (!m_3b8) {
        if (m_390 >= 3) {
            for (int i = 2; i < m_390; i++) {
                GameLayer::shared()->setVisible(i, false);
            }
        }
    }
    if (FUNC_UNIT_VIRTUALLY && m_3e9) {
        initSubHeader();
        slideOutTicker(0.0f);
        return;
    }
    if (!(m_170 & 1)) {
        slideOutTicker(0.0f);
        return;
    }
    GameLayer::shared()->clear(m_3a0);
    UserUnitInfo* uu = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_350->getUserUnitID());
    bool summon = m_350->getSummonLimitFlg();
    if (uu == nullptr) return;
    UnitStatusInfo* old = m_350;
    m_350 = new UnitStatusInfo(uu, old->isSwitchUnit(), m_3b9, summon);
    if (old) old->release();
    cocos2d::CCString* str = cocos2d::CCString::createWithFormat("DetailUnit %s", m_350->getUnitID().c_str());
    CrashlyticsUtil::crashlyticsCustomLog(std::string("UnitDetailUserUnitScene::onSceneVisible"), std::string(str->getCString()));
    setStatusInfo();
}
void UnitDetailUserUnitScene::drawRenewal() {
    if (!m_350->isSummoner()) {
        UserUnitInfo* uui = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_350->getUserUnitID());
        if (uui) {
            int sw = m_350->isSwitchUnit();
            delete m_350;
            m_350 = new UnitStatusInfo(uui, sw & 1, m_3b9);
        }
    }
    setStatusInfo();
}
void UnitDetailUserUnitScene::setExtUnitFlg(std::string unitId) {
    m_358 = 0;
    if (m_3c4 & 2) return;
    UnitMst* mst = UnitMstList::shared()->getObject(unitId);
    if (mst->getKind() == 1) {
        LeaderSkillMst* ls = LeaderSkillMstList::shared()->getObject(mst->getLeaderSkillID());
        if (ls) return;
        m_358 = 5;
    }
    if (mst->getKind() == 2) { m_358 = 6; return; }
    if (mst->getKind() == 3) { m_358 = 7; return; }
    if (mst->getKind() == 0x2710) { m_358 = 0x2710; return; }
    if (mst->getKind() == 0x2711) { m_358 = 0x2711; return; }
    if (mst->getKind() == 0x2712) { m_358 = 0x2712; return; }
    if (mst->getKind() == 0x2713) { m_358 = 0x2713; return; }
    if (UnitExtMstList::shared()->getObject(m_350->getUnitID())) {
        if (UnitExtMstList::shared()->getObject(m_350->getUnitID())->isExtraSkillFlgAbsUnit()
            || UnitExtMstList::shared()->getObject(m_350->getUnitID())->isExtraSkillFlgGiveUnit()) { m_358 = 1; return; }
        if (UnitExtMstList::shared()->getObject(m_350->getUnitID())->getDoubleSphereTrigger()) { m_358 = 3; return; }
        if (UnitExtMstList::shared()->getObject(m_350->getUnitID())->isParamUpUnit()) { m_358 = 4; return; }
    }
    if (mst->getSkillUpAdjust() >= 1) { m_358 = 2; return; }
    if (mst->getKind() == 0x271a) { m_358 = 0x271a; return; }
    if (mst->getKind() == 0x271b) { m_358 = 0x271b; return; }
    if (mst->getKind() == 0x271c) { m_358 = 0x271c; return; }
    if (mst->getKind() == 0x271d) { m_358 = 0x271d; return; }
    if (mst->getKind() == 0x271e) { m_358 = 0x271e; return; }
    if (mst->getKind() == 0x271f) { m_358 = 0x271f; return; }
    if (mst->getKind() == 0x2720) { m_358 = 0x2720; return; }
}
void UnitDetailUserUnitScene::onSceneInvisible() {
    GameScene::onSceneInvisible();
    int n = m_390;
    GameLayer* layer = GameLayer::shared();
    if (n >= 3) {
        int i = 2;
        int e;
        do {
            layer->setVisible(i, true);
            e = m_390;
            i++;
            layer = GameLayer::shared();
        } while (i < e);
    }
    layer->clear(m_390);
    GameLayer::shared()->clear(m_394);
    GameLayer::shared()->clear(m_398);
    GameLayer::shared()->clear(m_39c);
    GameLayer::shared()->clear(m_3a0);
    GameLayer::shared()->clear(m_3a8);
}
void UnitDetailUserUnitScene::initSubHeader()
{
    GameLayer::shared()->clear(58);
    float base = GameLayer::getOffsetY() * 0.5f + 83.0f;
    float s10 = m_3b0 ? base : 8.0f;
    if (FUNCK_CAMPAIGN) {
        if (CampaignInfo::shared()->isMission())
            s10 = 0.0f;
    }
    int k = (m_3bd || m_3be) ? -39 : 0;
    float ka = (float)k;
    int v = k;
    if (s10 != 83.0f)
        v = (int)(s10 - 83.0f + (float)k);
    m_3ec = v;
    if (UserState::shared()->isMultiPlayingFlg())
        setSubHeaderBase(58, 0.0f, 58.0f, true);
    else
        setSubHeaderBase(58, -1.0f, s10 + (float)k, true);

    UnitMst* mst = UnitMstList::shared()->getObject(m_350->getUnitID());
    float s8 = s10 + 4.0f + (float)k;
    float s12 = s8;
    if (UserState::shared()->isMultiPlayingFlg())
        s12 = s8 - 25.0f;
    float ty = s12 + 2.0f;

    StringLabelList* label = nullptr;
    int rare = 0;
    if (m_350->isSummoner()) {
        std::string text = mst->getUnitName();
        label = GraphicUtils::drawString(58, text.c_str(), 51.0f, ty, 137.0f, 31.0f, ccWHITE, 1, 12);
    } else {
        std::string A = "<size=" + CommonUtils::IntToString(6) + ">";
        A += " ";
        A += "</size>";
        A += "Unit";
        A += "<size=" + CommonUtils::IntToString(6) + ">";
        A += " ";
        A += "</size>";
        A += "No.";
        if (m_350->isGuest())
            A += "----";
        else
            A += CommonUtils::IntToString(mst->getDispOrder());
        GraphicUtils::drawString(58, A.c_str(), 51.0f, ty, 137.0f, 31.0f, ccWHITE, 1, 12);
    }
    if (mst)
        rare = mst->getRare();

    bool extra = false;
    if (UnitExtMstList::shared()->getObject(m_350->getUnitID())) {
        UnitExtMst* e = UnitExtMstList::shared()->getObject(m_350->getUnitID());
        if (e->isExtraSkillFlgGiveUnit()) {
            ExtraPassiveSkillMst* p = ExtraPassiveSkillMstList::shared()->getObject(m_350->getAddExtraPassivSkillID());
            if (p) {
                rare = mst->getRare(m_350->getUserUnitID());
                extra = true;
            }
        }
    }

    if (rare == 8 && FUNC_UNIT_VIRTUALLY) {
        GameSprite* ph = GameSprite::init(CommonUtils::getTextureForResource("phantom_icon.png"));
        float px, py;
        if (m_350->isSummoner()) {
            px = 51.0f;
            if (label)
                px = (float)label->getStringWidth() + 2.0f + 51.0f;
            py = s12 + 3.0f;
            ph->setPosition(px, py);
        } else {
            px = 125.0f;
            py = ty;
            ph->setPosition(px, py);
        }
        
        ph->setScale(0.5f);
        GameLayer::shared()->addChild(58, ph);
        if (m_350 && m_350->getOmniLevel() >= 1 && m_350->getOmniLevel() <= 3) {
            std::string on = CCString::createWithFormat("omni_plus_rarity_%d.png", m_350->getOmniLevel())->getCString();
            GameSprite* om = GameSprite::init(CommonUtils::getTextureForResource(on));
            om->setAnchorPoint(CCPoint(0.0f, 1.0f));
            float ox = ph->getPositionX() + (float)ph->getWidth();
            float oy = ph->getPositionY() + 1.0f;
            om->setPosition(ox, oy);
            om->setScale(0.4f);
            GameLayer::shared()->addChild(58, om);
        }
    } else {
        for (int i = 0; i < rare; i++) {
            GameSprite* star;
            if (extra) {
                std::string n = "star_rare_extra2.png";
                star = GameSprite::init(CommonUtils::getTextureForResource(n));
            } else {
                std::string n = "star_rare.png";
                star = GameSprite::init(CommonUtils::getTextureForResource(n));
            }
            star->setScale(rare == 7 ? 0.37f : 0.4f);
            star->setPosition((float)(star->getWidth() * i) + 125.0f, s12 + 4.0f);
            GameLayer::shared()->addChild(58, star);
        }
    }

    int elem;
    if (m_350->isSummoner())
        elem = m_350->getElement();
    else
        {
        UnitMst* em = UnitMstList::shared()->getObject(m_350->getUnitID());
        elem = em->getElement();
    }
    float s8n = 31.0f;
    GameSprite* attr = new GameSprite();
    {
    std::string an = "attribute_mark_M.png";
    CCTexture2D* tex = BaseScene::getTextureForResource(an);
    float rx = (float)(elem * 20 - 20);
    attr->initWithTexture(tex, CCRect(rx, 0.0f, 20.0f, 20.0f));
    }
    attr->setAnchorPoint(CCPoint(0.0f, 0.0f));
    attr->setPosition(51.0f, s12 + s8n);
    attr->setScale(0.7f);
    GameLayer::shared()->addChild(58, attr);

    {
    std::string text;
    if (m_350->isSummoner()) {
        text = m_350->getSummonerName();
    } else {
        text = mst->getUnitName();
        std::string uid = m_350->getUserUnitID();
        if (isGuestUnit(m_350)) {
            text = uid.erase(0, 5);
        }
    }
    float s8b = s12 - 2.0f;
    StringLabelList* label2 = GraphicUtils::drawString(58, text.data(), 68.0f, s8b, 137.0f, 31.0f, GameScene::getSystemColor("WHITE_LABEL"), 7, 12);
    if (m_350 && m_350->getFavorite() == 1) {
        float s9b = (float)label2->getStringWidth() + 68.0f;
        float s8d = s8b + 18.0f;
        std::string sn = "star_favorite.png";
        GameSprite* star = GameSprite::init(CommonUtils::getTextureForResource(sn));
        star->setScale(0.6f);
        star->setPosition(s9b, s8d);
        GameLayer::shared()->addChild(58, 100, star);
    }
    }
    if (UserState::shared()->isMultiPlayingFlg())
        setSubHeaderBackBtn(58, 0.0f, 58.0f, -1900);
    else
        setSubHeaderBackBtn(58, -1.0f, s10 + (float)k, -1900);
}
bool UnitDetailUserUnitScene::isGuestUnit(UnitStatusInfo* info)
{
    std::string userID = info->getUserUnitID();
    int guest = CommonUtils::StrToInt(m_350->getGuestID());
    if (guest > 0)
        return true;
    return userID.find("guest") != std::string::npos;
}
int UnitDetailUserUnitScene::getSubHeaderAddPosY() { return m_3ec; }
void UnitDetailUserUnitScene::updateEvent()
{
    if (m_3e0 > 0)
        m_3e0--;
    if (m_3e7 && m_3e0 <= 0) {
            m_3e7 = false;
            unitImgTypeChange();
            ConnectRequestList::shared()->addObject(new UnitFavoriteRequest());
            m_3e4 = true;
            bool sw = m_350->isSwitchUnit();
            drawRenewal();
            m_350->setSwitchUnit(sw);
            m_3e0 = 15;
    }
    if (m_3e6) {
        m_3e6 = false;
        BaseRequest* r = ConnectRequestList::shared()->getObjectRequestID("2p9LHCNh");
        if (r)
            ConnectRequestList::shared()->removeObject(r);
        SphereSelectSceneMove();
    }
    if (FUNC_UNIT_VIRTUALLY && m_3e5) {
        if (!GameLayer::shared()->isSlide() && !GameLayer::shared()->isFade()) {
            BaseRequest* r = ConnectRequestList::shared()->getObjectRequestID("0IXGiC9t");
            if (r) {
                m_3e8 = true;
                m_178 &= ~4;
                ConnectRequestList::shared()->removeObject(r);
                m_170 |= 0x1000;
                accessPhp(new ItemSphereEqpRequest());
                m_3e5 = false;
            }
        }
    }
}
void UnitDetailUserUnitScene::unitImgTypeChange()
{
    UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_350->getUserUnitID());
    if (info) {
        if (UserUnitDictionaryList::shared()->isUnitImgType(info->getUnitID())) {
            unsigned int t = info->getUnitImgType();
            info->setUnitImgType(t < 2u ? 2 : 1);
            info->setUnitCacheClear(true);
            UnitCacheList::shared()->removeUnitInfo(info);
        }
    }
}
void UnitDetailUserUnitScene::SphereSelectSceneMove()
{
    ItemSphereSelectScene* s = new ItemSphereSelectScene();
    UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_350->getUserUnitID());
    int p = m_3a4;
    m_35c = 2;
    s->setParams(u, 0, p, false);
    if (m_3bd)
        s->setParamFrohan();
    m_178 |= 4;
    pushScene(s, true);
}
void UnitDetailUserUnitScene::noticeOK(int a0) { GameScene::noticeOK(a0); }
void UnitDetailUserUnitScene::resumeEvent()
{
    if (m_3da) {
        skillDescriptionFrameClean();
        m_3da = false;
    }
}
void UnitDetailUserUnitScene::skillDescriptionFrameClean() {
    if (m_3dc || m_3db || m_3dd) {
        GameSprite* s0 = getCacheSprite("touchInfo", "Frame1");
        GameSprite* s1 = getCacheSprite("touchInfo", "Frame2");
        GameSprite* s2 = getCacheSprite("touchInfo", "Frame3");
        GameSprite* s3 = getCacheSprite("touchInfo", "Frame4");
        GameSprite* s4 = getCacheSprite("touchInfo", "Frame5");
        GameSprite* s5 = getCacheSprite("touchInfo", "Frame6");
        GameSprite* s6 = getCacheSprite("touchInfo", "Frame7");
        GameSprite* s7 = getCacheSprite("touchInfo", "Frame8");
        GameSprite* s8 = getCacheSprite("touchInfo", "Frame5_2");
        GameSprite* s9 = getCacheSprite("touchInfo", "Frame6_2");
        GameSprite* s10 = getCacheSprite("touchInfo", "frameRect1");
        GameSprite* s11 = getCacheSprite("touchInfo", "frameRect2");
        GameSprite* s12 = getCacheSprite("touchInfo", "frameRect3");
        GameSprite* s13 = getCacheSprite("touchInfo", "frameRect4");
        GameSprite* s14 = getCacheSprite("touchInfo", "frameRect5");
        GameSprite* s15 = getCacheSprite("touchInfo", "frameRect6");
        GameSprite* s16 = getCacheSprite("touchInfo", "frameRect7");
        GameSprite* s17 = getCacheSprite("touchInfo", "frameRect8");
        GameSprite* s18 = getCacheSprite("touchInfo", "frameRect5_2");
        GameSprite* s19 = getCacheSprite("touchInfo", "frameRect6_2");
        GameSprite* s20 = getCacheSprite("touchInfo", "frameLabel1");
        GameSprite* s21 = getCacheSprite("touchInfo", "frameLabel2");
        GameSprite* s22 = getCacheSprite("touchInfo", "frameLabel3");
        GameSprite* s23 = getCacheSprite("touchInfo", "frameLabel4");
        GameSprite* s24 = getCacheSprite("touchInfo", "frameLabel5");
        GameSprite* s25 = getCacheSprite("touchInfo", "frameLabel6");
        GameSprite* s26 = getCacheSprite("touchInfo", "frameLabel7");
        GameSprite* s27 = getCacheSprite("touchInfo", "frameLabel8");
        GameSprite* s28 = getCacheSprite("touchInfo", "frameLabel5_2");
        GameSprite* s29 = getCacheSprite("touchInfo", "frameLabel6_2");
        GameSprite* s30 = getCacheSprite("touchInfo", "sphIcon1");
        GameSprite* s31 = getCacheSprite("touchInfo", "sphIcon2");
        GameSprite* s32 = getCacheSprite("touchInfo", "thumBg1");
        GameSprite* s33 = getCacheSprite("touchInfo", "thumIcon1");
        GameSprite* s34 = getCacheSprite("touchInfo", "favoIcon1");
        GameSprite* s35 = getCacheSprite("touchInfo", "thumFrame1");
        GameSprite* s36 = getCacheSprite("touchInfo", "thumBg2");
        GameSprite* s37 = getCacheSprite("touchInfo", "thumIcon2");
        GameSprite* s38 = getCacheSprite("touchInfo", "favoIcon2");
        GameSprite* s39 = getCacheSprite("touchInfo", "thumFrame2");
        if (s0) s0->setOpacity(0);
        if (s1) s1->setOpacity(0);
        if (s2) s2->setOpacity(0);
        if (s3) s3->setOpacity(0);
        if (s4) s4->setOpacity(0);
        if (s5) s5->setOpacity(0);
        if (s6) s6->setOpacity(0);
        if (s7) s7->setOpacity(0);
        if (s8) s8->setOpacity(0);
        if (s9) s9->setOpacity(0);
        if (s10) s10->setOpacity(0);
        if (s11) s11->setOpacity(0);
        if (s12) s12->setOpacity(0);
        if (s13) s13->setOpacity(0);
        if (s14) s14->setOpacity(0);
        if (s15) s15->setOpacity(0);
        if (s16) s16->setOpacity(0);
        if (s17) s17->setOpacity(0);
        if (s18) s18->setOpacity(0);
        if (s19) s19->setOpacity(0);
        if (s20) s20->setOpacity(0);
        if (s21) s21->setOpacity(0);
        if (s22) s22->setOpacity(0);
        if (s23) s23->setOpacity(0);
        if (s24) s24->setOpacity(0);
        if (s25) s25->setOpacity(0);
        if (s26) s26->setOpacity(0);
        if (s27) s27->setOpacity(0);
        if (s28) s28->setOpacity(0);
        if (s29) s29->setOpacity(0);
        if (s30) s30->setOpacity(0);
        if (s31) s31->setOpacity(0);
        if (s32) s32->setOpacity(0);
        if (s33) s33->setOpacity(0);
        if (s34) s34->setOpacity(0);
        if (s35) s35->setOpacity(0);
        if (s36) s36->setOpacity(0);
        if (s37) s37->setOpacity(0);
        if (s38) s38->setOpacity(0);
        if (s39) s39->setOpacity(0);
        StringLabelList* l0 = getCacheStringLabelList("touchInfo", "nameData");
        StringLabelList* l1 = getCacheStringLabelList("touchInfo", "nameDataEx");
        StringLabelList* l2 = getCacheStringLabelList("touchInfo", "nameDataUl");
        StringLabelList* l3 = getCacheStringLabelList("touchInfo", "lvData");
        StringLabelList* l4 = getCacheStringLabelList("touchInfo", "lvDataEx");
        StringLabelList* l5 = getCacheStringLabelList("touchInfo", "descData");
        StringLabelList* l6 = getCacheStringLabelList("touchInfo", "descDataEx");
        StringLabelList* l7 = getCacheStringLabelList("touchInfo", "descDataUl");
        StringLabelList* l8 = getCacheStringLabelList("touchInfo", "leaderName");
        StringLabelList* l9 = getCacheStringLabelList("touchInfo", "extraName");
        StringLabelList* l10 = getCacheStringLabelList("touchInfo", "addName");
        StringLabelList* l11 = getCacheStringLabelList("touchInfo", "extraName2");
        StringLabelList* l12 = getCacheStringLabelList("touchInfo", "addName2");
        StringLabelList* l13 = getCacheStringLabelList("touchInfo", "leaderDesc");
        StringLabelList* l14 = getCacheStringLabelList("touchInfo", "extraDesc");
        StringLabelList* l15 = getCacheStringLabelList("touchInfo", "addDesc");
        StringLabelList* l16 = getCacheStringLabelList("touchInfo", "extraDesc2");
        StringLabelList* l17 = getCacheStringLabelList("touchInfo", "addDesc2");
        StringLabelList* l18 = getCacheStringLabelList("touchInfo", "sphNameLabel1");
        StringLabelList* l19 = getCacheStringLabelList("touchInfo", "sphNameLabel2");
        StringLabelList* l20 = getCacheStringLabelList("touchInfo", "sphDescLabel1");
        StringLabelList* l21 = getCacheStringLabelList("touchInfo", "sphDescLabel2");
        if (l0) l0->setOpacity(0);
        if (l1) l1->setOpacity(0);
        if (l2) l2->setOpacity(0);
        if (l3) l3->setOpacity(0);
        if (l4) l4->setOpacity(0);
        if (l5) l5->setOpacity(0);
        if (l6) l6->setOpacity(0);
        if (l7) l7->setOpacity(0);
        if (l8) l8->setOpacity(0);
        if (l9) l9->setOpacity(0);
        if (l10) l10->setOpacity(0);
        if (l11) l11->setOpacity(0);
        if (l12) l12->setOpacity(0);
        if (l13) l13->setOpacity(0);
        if (l14) l14->setOpacity(0);
        if (l15) l15->setOpacity(0);
        if (l16) l16->setOpacity(0);
        if (l17) l17->setOpacity(0);
        if (l18) l18->setOpacity(0);
        if (l19) l19->setOpacity(0);
        if (l20) l20->setOpacity(0);
        if (l21) l21->setOpacity(0);
        skillDescriptionFrameClean_SkillUnitType();
        m_3db = false;
        m_3dc = false;
        m_3dd = false;
        GameUtils::setSphereRareIconVisible(this, "sphereRare1", "sphere1", false, 7);
        GameUtils::setSphereRareIconVisible(this, "sphereRare2", "sphere2", false, 7);
    }
}
extern bool FUNC_SORT;
cocos2d::CCMutableArray<UserUnitInfo*>* UnitDetailUserUnitScene::getUnitList() {
    cocos2d::CCMutableArray<UserUnitInfo*>* result = new cocos2d::CCMutableArray<UserUnitInfo*>();
    result->autorelease();
    cocos2d::CCMutableArray<UserUnitInfo*>* deckList = new cocos2d::CCMutableArray<UserUnitInfo*>();
    deckList->autorelease();
    cocos2d::CCMutableArray<UserUnitInfo*>* otherList = new cocos2d::CCMutableArray<UserUnitInfo*>();
    otherList->autorelease();

    UserUnitInfoList::shared()->get();
    cocos2d::CCMutableArray<UserUnitInfo*>* all;
    if (m_3c4 & 0x10000) {
        all = UserUnitInfoList::shared()->getWithSummoner();
    } else {
        all = UserUnitInfoList::shared()->get();
    }

    cocos2d::CCMutableArray<UserUnitInfo*>* units = (cocos2d::CCMutableArray<UserUnitInfo*>*)m_338;
    if (units == nullptr) {
        if (FUNC_SORT && m_350->isSwitchUnit()) {
            units = GameUtils::sortUnitList(all);
        } else {
            units = GameUtils::sortUnit(UserState::shared()->getUnitSortID(), 0, all);
        }
    }

    if (m_3de || m_338) {
        result->addObjectsFromArray(units);
    } else {
        for (unsigned int i = 0; i < units->count(); i++) {
            UserUnitInfo* u = units->getObjectAtIndex(i);
            if (GameUtils::isDeckUnit(u->getUserUnitID())) {
                deckList->addObject(u);
            } else {
                otherList->addObject(u);
            }
        }
        result->addObjectsFromArray(deckList);
        result->addObjectsFromArray(otherList);
    }
    return result;
}
bool UnitDetailUserUnitScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    m_3b4 = 0.0f;
    GameScene::touchBegan(touch, event);
    if (m_3e0 == 0 && !m_3e7) {
        m_3da = false;
        isTouchObject(-5000, touch);
        if (m_350->isSummoner()) {
            if (isTouchObject(0x7539, touch)) {
                if (m_3f8)
                    m_3f8->release();
                m_3f8 = new UserSummonerArmsInfo();
                m_3f8->setSummonerArmID(m_350->getArmID());
                m_3f8->setExp(m_350->getArmExp());
                m_3f8->setLevel(m_350->getArmLv());
                m_3ba = true;
                playOkSe();
                SummonerWeaponSkillDetailScene* d = new SummonerWeaponSkillDetailScene();
                d->setParam(m_3f8, m_3a0);
                m_178 &= ~4;
                pushScene(d, false);
                m_3e0 = 15;
            }
        }
    }
    return true;
}
void UnitDetailUserUnitScene::touchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchMoved(touch, event);
    if (m_3e0 == 0 && !m_3e7) {
        if (m_3b4 == 0.0f) {
            cocos2d::CCPoint tmp = touch->getLocationInView();
            m_3b4 = tmp.x;
        }
        if (m_3da) {
            if (isTouchObject(0x7534, touch))
                skillDescriptionFrameSkillDraw();
            else if (isTouchObject(0x7533, touch))
                skillDescriptionFrameBBDraw();
            else if (isTouchObject(0x7535, touch))
                skillDescriptionFrameSphereDraw();
            else if (isTouchObject(0x7537, touch) || isTouchObject(0x7538, touch))
                skillDescriptionFrameExSkillDraw();
            else
                skillDescriptionFrameClean();
        }
    }
}
void UnitDetailUserUnitScene::skillDescriptionFrameSkillDraw()
{
    if (m_3db) return;
    skillDescriptionFrameClean();
    bool go = false;
    if (m_350->isSummoner()) {
        ItemMst* im = ItemMstList::shared()->getObject(m_350->getEquipItemID());
        go = im != nullptr;
    } else {
        UnitMst* um = UnitMstList::shared()->getObject(m_350->getUnitID());
        if (um) {
            std::string lid = um->getLeaderSkillID();
            if (!lid.empty()) {
                LeaderSkillMst* lm = LeaderSkillMstList::shared()->getObject(lid);
                go = lm != nullptr;
            }
        }
    }
    if (go) {
        GameSprite* s1 = getCacheSprite("touchInfo", "Frame4");
        GameSprite* s2 = getCacheSprite("touchInfo", "frameLabel4");
        GameSprite* s3 = getCacheSprite("touchInfo", "frameRect4");
        StringLabelList* l1 = getCacheStringLabelList("touchInfo", "leaderName");
        StringLabelList* l2 = getCacheStringLabelList("touchInfo", "leaderDesc");
        if (s1) s1->setOpacity(255);
        if (s2) s2->setOpacity(255);
        if (s3) s3->setOpacity(255);
        if (l1) l1->setOpacity(255);
        if (l2) l2->setOpacity(255);
    }
    bool extra = false;
    if (!m_350->isSummoner() && m_350->getExtraSkillLv() == 10 && m_350->isHaveExtraPassiv()) extra = true;
    if (!extra && m_350->isSummoner() && m_350->isHaveExtraPassiv()) extra = true;
    if (extra) {
        GameSprite* s1 = getCacheSprite("touchInfo", "Frame5");
        GameSprite* s2 = getCacheSprite("touchInfo", "frameLabel5");
        GameSprite* s3 = getCacheSprite("touchInfo", "frameRect5");
        StringLabelList* l1 = getCacheStringLabelList("touchInfo", "extraName");
        StringLabelList* l2 = getCacheStringLabelList("touchInfo", "extraDesc");
        if (s1) s1->setOpacity(255);
        if (s2) s2->setOpacity(255);
        if (s3) s3->setOpacity(255);
        if (l1) l1->setOpacity(255);
        if (l2) l2->setOpacity(255);
    }
    if (m_350->isHaveExtraPassiv2()) {
        GameSprite* s1 = getCacheSprite("touchInfo", "Frame6");
        GameSprite* s2 = getCacheSprite("touchInfo", "frameLabel6");
        GameSprite* s3 = getCacheSprite("touchInfo", "frameRect6");
        StringLabelList* l1 = getCacheStringLabelList("touchInfo", "addName");
        StringLabelList* l2 = getCacheStringLabelList("touchInfo", "addDesc");
        if (s1) s1->setOpacity(255);
        if (s2) s2->setOpacity(255);
        if (s3) s3->setOpacity(255);
        if (l1) l1->setOpacity(255);
        if (l2) l2->setOpacity(255);
    }
    m_3db = true;
}
void UnitDetailUserUnitScene::skillDescriptionFrameBBDraw()
{
    if (m_3dc) return;
    skillDescriptionFrameClean();
    std::string skillId = m_350->getSkillID();
    std::string extraId = m_350->getExtraSkillID();
    UnitSkillMst* skill1 = nullptr;
    if (!skillId.empty()) skill1 = UnitSkillMstList::shared()->getObject(m_350->getSkillID());
    UnitSkillMst* skill2 = nullptr;
    if (!extraId.empty()) skill2 = UnitSkillMstList::shared()->getObject(m_350->getExtraSkillID());

    if (skill1) {
        GameSprite* sp1 = getCacheSprite("touchInfo", "Frame1");
        GameSprite* sp2 = getCacheSprite("touchInfo", "frameLabel1");
        GameSprite* sp3 = getCacheSprite("touchInfo", "frameRect1");
        StringLabelList* l1 = getCacheStringLabelList("touchInfo", "nameData");
        StringLabelList* l2 = getCacheStringLabelList("touchInfo", "lvData");
        StringLabelList* l3 = getCacheStringLabelList("touchInfo", "descData");
        if (sp1) sp1->setOpacity(255);
        if (sp2) sp2->setOpacity(255);
        if (sp3) sp3->setOpacity(255);
        if (l1) l1->setOpacity(255);
        if (l2) l2->setOpacity(255);
        if (l3) l3->setOpacity(255);
    }
    if (skill2 && m_350->getExtraSkillLv() >= 1) {
        GameSprite* sp1 = getCacheSprite("touchInfo", "Frame2");
        GameSprite* sp2 = getCacheSprite("touchInfo", "frameLabel2");
        GameSprite* sp3 = getCacheSprite("touchInfo", "frameRect2");
        StringLabelList* l1 = getCacheStringLabelList("touchInfo", "nameDataEx");
        StringLabelList* l2 = getCacheStringLabelList("touchInfo", "lvDataEx");
        StringLabelList* l3 = getCacheStringLabelList("touchInfo", "descDataEx");
        if (sp1) sp1->setOpacity(255);
        if (sp2) sp2->setOpacity(255);
        if (sp3) sp3->setOpacity(255);
        if (l1) l1->setOpacity(255);
        if (l2) l2->setOpacity(255);
        if (l3) l3->setOpacity(255);
    }
    if (m_350->getExtraSkillLv() == 10 && m_350->isHaveUltimateSkill()) {
        GameSprite* sp1 = getCacheSprite("touchInfo", "Frame3");
        GameSprite* sp2 = getCacheSprite("touchInfo", "frameLabel3");
        GameSprite* sp3 = getCacheSprite("touchInfo", "frameRect3");
        StringLabelList* l1 = getCacheStringLabelList("touchInfo", "nameDataUl");
        StringLabelList* l2 = getCacheStringLabelList("touchInfo", "descDataUl");
        if (sp1) sp1->setOpacity(255);
        if (sp2) sp2->setOpacity(255);
        if (sp3) sp3->setOpacity(255);
        if (l1) l1->setOpacity(255);
        if (l2) l2->setOpacity(255);
    }
    m_3dc = true;
}
void UnitDetailUserUnitScene::skillDescriptionFrameSphereDraw()
{
    if (m_3dd)
        return;
    skillDescriptionFrameClean();
    ItemMst* first = ItemMstList::shared()->getObject(m_350->getEquipItemID());
    ItemMst* second = ItemMstList::shared()->getObject(m_350->getEquipItemID2());
    ItemMst* base = second == nullptr ? nullptr : first;
    ItemMst* item = second == nullptr ? first : second;
    if (item) {
        GameSprite* frame7 = getCacheSprite("touchInfo", "Frame7");
        GameSprite* frameLabel7 = getCacheSprite("touchInfo", "frameLabel7");
        GameSprite* frameRect7 = getCacheSprite("touchInfo", "frameRect7");
        GameSprite* sphIcon1 = getCacheSprite("touchInfo", "sphIcon1");
        GameSprite* thumBg1 = getCacheSprite("touchInfo", "thumBg1");
        GameSprite* thumIcon1 = getCacheSprite("touchInfo", "thumIcon1");
        GameSprite* thumFrame1 = getCacheSprite("touchInfo", "thumFrame1");
        GameSprite* favoIcon1 = getCacheSprite("touchInfo", "favoIcon1");
        StringLabelList* sphNameLabel1 = getCacheStringLabelList("touchInfo", "sphNameLabel1");
        StringLabelList* sphDescLabel1 = getCacheStringLabelList("touchInfo", "sphDescLabel1");
        if (frame7)
            frame7->setOpacity(255);
        if (frameLabel7)
            frameLabel7->setOpacity(255);
        if (frameRect7)
            frameRect7->setOpacity(255);
        if (sphIcon1)
            sphIcon1->setOpacity(255);
        if (sphNameLabel1)
            sphNameLabel1->setOpacity(255);
        if (sphDescLabel1)
            sphDescLabel1->setOpacity(255);
        if (thumBg1)
            thumBg1->setOpacity(255);
        if (thumIcon1)
            thumIcon1->setOpacity(255);
        if (thumFrame1)
            thumFrame1->setOpacity(255);
        if (favoIcon1)
            favoIcon1->setOpacity(255);
        GameUtils::setSphereRareIconVisible(this, "sphereRare1", "sphere1", true, item->getRare());
    }
    if (base) {
            GameSprite* frame8 = getCacheSprite("touchInfo", "Frame8");
            GameSprite* frameLabel8 = getCacheSprite("touchInfo", "frameLabel8");
            GameSprite* frameRect8 = getCacheSprite("touchInfo", "frameRect8");
            GameSprite* sphIcon2 = getCacheSprite("touchInfo", "sphIcon2");
            GameSprite* thumBg2 = getCacheSprite("touchInfo", "thumBg2");
            GameSprite* thumIcon2 = getCacheSprite("touchInfo", "thumIcon2");
            GameSprite* thumFrame2 = getCacheSprite("touchInfo", "thumFrame2");
            GameSprite* favoIcon2 = getCacheSprite("touchInfo", "favoIcon2");
            StringLabelList* sphNameLabel2 = getCacheStringLabelList("touchInfo", "sphNameLabel2");
            StringLabelList* sphDescLabel2 = getCacheStringLabelList("touchInfo", "sphDescLabel2");
            if (frame8)
                frame8->setOpacity(255);
            if (frameLabel8)
                frameLabel8->setOpacity(255);
            if (frameRect8)
                frameRect8->setOpacity(255);
            if (sphIcon2)
                sphIcon2->setOpacity(255);
            if (sphNameLabel2)
                sphNameLabel2->setOpacity(255);
            if (sphDescLabel2)
                sphDescLabel2->setOpacity(255);
            if (thumBg2)
                thumBg2->setOpacity(255);
            if (thumIcon2)
                thumIcon2->setOpacity(255);
            if (thumFrame2)
                thumFrame2->setOpacity(255);
            if (favoIcon2)
                favoIcon2->setOpacity(255);
            GameUtils::setSphereRareIconVisible(this, "sphereRare2", "sphere2", true, base->getRare());
    }
    m_3dd = true;
}
void UnitDetailUserUnitScene::skillDescriptionFrameExSkillDraw()
{
    if (m_3db) return;
    skillDescriptionFrameClean();
    bool ex = false;
    if (!m_350->isSummoner()) {
        if (m_350->getExtraSkillLv() == 10 && m_350->isHaveExtraPassiv()) ex = true;
    }
    if (!ex) {
        if (m_350->isSummoner() && m_350->isHaveExtraPassiv()) ex = true;
    }
    if (ex) {
        GameSprite* s20 = getCacheSprite("touchInfo", "Frame5_2");
        GameSprite* s21 = getCacheSprite("touchInfo", "frameLabel5_2");
        GameSprite* s22 = getCacheSprite("touchInfo", "frameRect5_2");
        StringLabelList* s23 = getCacheStringLabelList("touchInfo", "extraName2");
        StringLabelList* s24 = getCacheStringLabelList("touchInfo", "extraDesc2");
        if (s20) s20->setOpacity(255);
        if (s21) s21->setOpacity(255);
        if (s22) s22->setOpacity(255);
        if (s23) s23->setOpacity(255);
        if (s24) s24->setOpacity(255);
    }
    if (m_350->isHaveExtraPassiv2()) {
        GameSprite* s20 = getCacheSprite("touchInfo", "Frame6_2");
        GameSprite* s21 = getCacheSprite("touchInfo", "frameLabel6_2");
        GameSprite* s22 = getCacheSprite("touchInfo", "frameRect6_2");
        StringLabelList* s23 = getCacheStringLabelList("touchInfo", "addName2");
        StringLabelList* s24 = getCacheStringLabelList("touchInfo", "addDesc2");
        if (s20) s20->setOpacity(255);
        if (s21) s21->setOpacity(255);
        if (s22) s22->setOpacity(255);
        if (s23) s23->setOpacity(255);
        if (s24) s24->setOpacity(255);
    }
    m_3db = true;
}
void UnitDetailUserUnitScene::touchEnded2(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent) {
    if (m_170 & 0x10000) return;
    if (m_3da) {
        skillDescriptionFrameClean();
        m_3da = false;
        return;
    }
    GameScene::touchEnded(pTouch, pEvent);
    if (m_3e0 != 0) return;
    if (m_3e7) return;
    cocos2d::CCPoint pos = pTouch->getLocationInView();
    if (m_418) {
        skillDescriptionFrameClean();
        return;
    }
    if (isTouchObject(0x7532, pTouch)) {
        if (!(m_3c4 & 1)) {
            skillDescriptionFrameClean();
            if (UserWarehouseInfoList::shared()->getSphereCount() >= 1) {
                m_3e0 = 0xf;
                playOkSe();
                if (m_3e4) {
                    m_170 |= 0x1000;
                    accessPhp(new UnitFavoriteRequest());
                    m_3e6 = true;
                } else {
                    SphereSelectSceneMove();
                }
            }
        }
        return;
    }
    if (m_3bb) {
        if (isTouchObject(-0x1387, pTouch)) {
            playOkSe();
            changeNoticeScene(-0x1385, getText("UNIT_FAVORITE_RECORD"), true, -1);
            skillDescriptionFrameClean();
            setFavorite(1);
            ConnectRequestList::shared()->addObject(new UnitFavoriteRequest());
            m_3e0 = 0xf;
            m_3e4 = true;
            m_3ba = true;
            return;
        }
        if (isTouchObject(-0x1386, pTouch)) {
            playOkSe();
            if (m_350->isSummoner()) {
                changeNoticeScene(-0x1385, getText("UNIT_FAVORITE_CANCEL_SUMMONER"), true, -1);
                m_3ba = true;
            } else {
                changeNoticeScene(-0x1385, getText("UNIT_FAVORITE_CANCEL"), true, -1);
                skillDescriptionFrameClean();
                setFavorite(0);
                ConnectRequestList::shared()->addObject(new UnitFavoriteRequest());
                m_3e0 = 0xf;
                m_3e4 = true;
                m_3ba = true;
            }
            return;
        }
        if (isTouchObject(-0x1382, pTouch)) {
            playOkSe();
            m_3e7 = true;
            m_3e0 = 5;
            return;
        }
    }
    if (isTouchObject(-0x1384, pTouch)) {
        playOkSe();
        switch (m_3d0) {
        case 0:
            if (m_350->getExtraSkillLv() >= 1) {
                if (UnitSkillMstList::shared()->getObject(m_350->getExtraSkillID())) {
                    m_3d0 = 1;
                    setBraveBurst();
                }
            }
            break;
        case 1:
            if (m_350->getExtraSkillLv() == 10 && UnitSkillMstList::shared()->getObject(m_350->getUltimateSkillID())) {
                m_3d0 = 2;
            } else {
                m_3d0 = 0;
            }
            setBraveBurst();
            break;
        case 2:
            m_3d0 = 0;
            setBraveBurst();
            break;
        }
        switch (m_3d4) {
        case 0:
            if ((!m_350->isSummoner() && m_350->getExtraSkillLv() == 10 && m_350->isHaveExtraPassiv())
                || (m_350->isSummoner() && m_350->isHaveExtraPassiv())) {
                m_3d4 = 1;
                setExtraPassivSkill();
            } else if (m_350->isHaveExtraPassiv2()) {
                m_3d4 = 2;
                setAddExtraPassivSkill();
            }
            break;
        case 1:
            if (m_350->isHaveExtraPassiv2()) {
                m_3d4 = 2;
                setAddExtraPassivSkill();
            } else {
                m_3d4 = 0;
                setLeaderSkill();
            }
            break;
        case 2:
            m_3d4 = 0;
            setLeaderSkill();
            break;
        }
        if (m_368) {
            m_368->setVisible(false);
            if (m_3d0 == 1 && UnitSkillMstList::shared()->getObject(m_350->getExtraSkillID())) {
                m_368->setVisible(true);
            }
        }
        if (m_370) {
            m_370->setVisible(false);
            if (m_3d0 == 2) m_370->setVisible(true);
        }
        if (m_378) {
            m_378->setVisible(false);
            if (m_3d4 == 1) m_378->setVisible(true);
        }
        if (m_380) {
            m_380->setVisible(false);
            if (m_3d4 == 2) m_380->setVisible(true);
        }
        return;
    }
    if (FUNC_UNIT_VIRTUALLY && isTouchObject(-0x1381, pTouch)) {
        playOkSe();
        skillDescriptionFrameClean();
        virtuallyInfoSceneMove();
        m_3e0 = 0xf;
        return;
    }
    if (isTouchObject(0x7534, pTouch)) {
        if (m_3db) skillDescriptionFrameClean();
        else skillDescriptionFrameSkillDraw();
    } else if (isTouchObject(0x7533, pTouch)) {
        if (m_3dc) skillDescriptionFrameClean();
        else skillDescriptionFrameBBDraw();
    } else if (isTouchObject(0x7537, pTouch) || isTouchObject(0x7538, pTouch)) {
        if (m_3db) skillDescriptionFrameClean();
        else skillDescriptionFrameExSkillDraw();
    } else if (isTouchObject(0x7536, pTouch)) {
        m_3ba = true;
        playOkSe();
        SummonerAbilityListScene* scene = new SummonerAbilityListScene();
        std::string ability = m_350->getAbilityInfo();
        if (ability.empty() || ability == "0") {
            changeNoticeScene(-0x723, getText("SUMMONER_POWER_UP_NOTHING"), true, -1);
        } else {
            scene->setParamsUnitDetail(m_3a0, ability, m_3bd);
            pushScene(scene, false);
        }
    } else if (isTouchObject(0x753a, pTouch) && !(m_3c4 & 1)) {
        m_3e0 = 0xf;
        playOkSe();
        dbbSelectBondSceneMove();
    } else if (isTouchObject(0x753b, pTouch)) {
        if (m_3db) {
            skillDescriptionFrameClean();
        } else {
            playOkSe();
            skillDescriptionFrameUnitDraw_SkillUnitType();
            cocos2d::CCNode* node = GameLayer::shared()->getLayer(m_398)->getChildByTag(0x753b);
            if (node) {
                TouchObject* obj = dynamic_cast<TouchObject*>(node);
                if (obj && obj->getSpriteBtn()) obj->getSpriteBtn()->changeSprite(0);
            }
        }
    } else if (m_3b4 != 0 && fabsf(m_3b4 - pos.x) >= 30.0f && m_350->isSwitchUnit()) {
        cocos2d::CCMutableArray<UserUnitInfo*>* list = getUnitList();
        int num = list->count();
        int last = num - 1;
        if (last >= 0) {
            int idx = m_3f0;
            if (idx == -1) {
                for (int i = 0; i < num; i++) {
                    UserUnitInfo* u = *(list->begin() + i);
                    if (u->getUserUnitID() == m_350->getUserUnitID() && u->getFriendID() == m_350->getFriendID()) {
                        idx = i;
                        break;
                    }
                }
            }
            bool right = m_3b4 > pos.x;
            int next = right ? idx + 1 : idx - 1 + num;
            next %= num;
            if (idx == -1 && m_400 >= 0) {
                next = (m_400 + (m_3b4 > pos.x ? 0 : last)) % num;
                if (m_408->getUserUnitID() == (*(list->begin() + (unsigned int)((m_400 + 1) % num)))->getUserUnitID()) {
                    next = (next + 1) % num;
                }
            }
            UserUnitInfo* unit = list->getObjectAtIndex(next);
            if (m_3de && unit->getUserUnitID().empty() && unit->getUnitID().empty()) {
                bool right2 = m_3b4 > pos.x;
                next = right2 ? next + 1 : next - 1 + num;
                next %= num;
                unit = list->getObjectAtIndex(next);
            }
            if (m_3f0 != -1) m_3f0 = next;
            unit->updatePlayerUnit();
            CC_SAFE_RELEASE_NULL(m_350);
            bool friendUnit = !UserUnitInfoList::shared()->exist(unit->getUserUnitID())
                || unit->getUserUnitID() == "FROGATE_FRIEND_ID";
            if (friendUnit) {
                m_3c8 = m_3c4;
                m_3c4 = 3;
            } else if (m_3c4 == 3) {
                m_3c4 = m_3cc;
            }
            m_350 = new UnitStatusInfo(unit, true, m_3b9);
            if (m_3bf) updateFrontierGateSummonerInfo(unit);
            m_400 = next;
            m_408 = list->getObjectAtIndex((next + 1) % num);
            m_3bc = UserUnitDictionaryList::shared()->isUnitImgType(m_350->getUnitID());
        }
        m_3d0 = 0;
        if (m_338) drawRenewal();
        else setStatusInfo();
        m_3b4 = 0;
    } else {
        skillDescriptionFrameClean();
        touchBackPressed();
        m_3e0 = 0xf;
    }
}
void UnitDetailUserUnitScene::setFavorite(int fav)
{
    UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_350->getUserUnitID());
    if (info) {
        info->setFavorite(fav);
    }
}
void UnitDetailUserUnitScene::setBraveBurst()
{
    UnitSkillMst* skill = nullptr;
if (m_350->isSummoner()) {
if (m_3d0 == 0) {
 skill = (UnitSkillMst*)SummonerUnitUtils::getBbSkillInfo(m_350);
} else {
switch (m_3d0) {
case 1:
 skill = (UnitSkillMst*)SummonerUnitUtils::getSbbSkillInfo(m_350);
 break;
case 2:
 skill = (UnitSkillMst*)SummonerUnitUtils::getUbbSkillInfo(m_350);
 if (!skill) skill = (UnitSkillMst*)SummonerUnitUtils::getBbSkillInfo(m_350);
 break;
}
}


} else {
if (m_3d0 == 0) {
 skill = UnitSkillMstList::shared()->getObject(m_350->getSkillID());
} else if (m_3d0 == 1) {
 skill = UnitSkillMstList::shared()->getObject(m_350->getExtraSkillID());
 if (!skill) skill = UnitSkillMstList::shared()->getObject(m_350->getSkillID());
} else if (m_3d0 == 2) {
 skill = UnitSkillMstList::shared()->getObject(m_350->getUltimateSkillID());
}


}
    std::string textKey = "";
    std::string nameKey = "";
    std::string text = "";
    textKey = "braveTextKey";
    nameKey = "skillName";
    LayoutCache* lc = m_208->getObject(std::string("brave_burst_name"));
    text = static_cast<const std::string&>(skill ? skill->getSkillName() : std::string(getText("NO_BRAVE_BURST")));
    StringLabelList* label = getCacheStringLabelList(textKey, nameKey);
    if (!label) {
        label = GraphicUtils::drawString(m_398, text.c_str(), lc->getX(), lc->getY() - GameLayer::getOffsetY() + 0.0f, lc->getWidth(), lc->getHeight(), getSystemColor("INFO_LABEL"), 4, 12);
        setCacheStringLabelList(textKey, nameKey, label);
    } else {
        label->changeString(text, false);
    }
    if (!GameLayer::shared()->containsChild(m_398, label))
        GameLayer::shared()->addChild(m_398, label);
    nameKey = "skillLv";
    text = "";
    if (skill && m_3d0 != 2) {
        int lv = 0;
        if (m_350->isSummoner()) {
            switch (m_3d0) {
            case 0:
                lv = SummonerUnitUtils::getBbLevel(m_350);
                break;
            case 1:
                lv = SummonerUnitUtils::getSbbLevel(m_350);
                break;
            }
        } else if (m_3d0 != 2) {
            lv = m_3d0 == 0 ? m_350->getSkillLv() : m_350->getExtraSkillLv();
        }
        text = getText("LV_CAP") + CommonUtils::IntToString(lv);
    }
    label = getCacheStringLabelList(textKey, nameKey);
    if (!label) {
        label = GraphicUtils::drawString(m_398, text.c_str(), lc->getX(), lc->getY() - GameLayer::getOffsetY() + 0.0f, lc->getWidth(), lc->getHeight(), getSystemColor("INFO_LABEL"), 6, 12);
        setCacheStringLabelList(textKey, nameKey, label);
    } else {
        label->changeString(text, false);
    }
    if (!GameLayer::shared()->containsChild(m_398, label))
        GameLayer::shared()->addChild(m_398, label);
    nameKey = "skillDesc";
    UserFontSetting::shared()->setActiveFont(std::string("Arial Bold.ttf"));
    lc = m_208->getObject(std::string("brave_burst_desc"));
    text = static_cast<const std::string&>(skill ? skill->getDescription() : std::string(getText("NO_BRAVE_BURST")));
    std::string rest = text;
    std::vector<std::string> lines;
    int len = text.length();
    while (len > 252) {
        int n = len / 6u * 3;
        if (len % 3u == 0)
            n = 252;
        std::string head = rest.substr(0, n);
        std::string tail = rest.substr(n);
        lines.push_back(head);
        rest = tail;
        len = rest.length();
    }
    lines.push_back(rest);
    if (lines.size() == 1) {
        std::string key = nameKey + CommonUtils::IntToString(0);
        label = getCacheStringLabelList(textKey, key);
        if (!label) {
            label = GraphicUtils::drawString(m_39c, text.c_str(), lc->getX(), lc->getY() + lc->getHeight() * 0.5f - GameLayer::getOffsetY() + 0.0f, cocos2d::ccc3(255, 255, 255), 4, 12);
            setCacheStringLabelList(textKey, key, label);
        } else if (label->getString() != text) {
            label->changeString(text, false);
        }
        if (!GameLayer::shared()->containsChild(m_39c, label))
            GameLayer::shared()->addChild(m_39c, label);
        setSlideText(label, lc, 0);
        for (int i = 1; ; i++) {
            key = nameKey + CommonUtils::IntToString(i);
            label = getCacheStringLabelList(textKey, key);
            if (!label)
                break;
            label->changeString("", false);
        }
    } else {
        std::vector<StringLabelList*> labels;
        for (size_t i = 0; lines.size() > i; i++) {
            std::string key = nameKey + CommonUtils::IntToString(i);
            label = getCacheStringLabelList(textKey, key);
            if (!label) {
                label = GraphicUtils::drawString(m_39c, lines[i].c_str(), lc->getX(), lc->getY() + lc->getHeight() * 0.5f - GameLayer::getOffsetY() + 0.0f, cocos2d::ccc3(255, 255, 255), 4, 12);
                setCacheStringLabelList(textKey, key, label);
            } else if (label->getString() != lines[i]) {
                label->changeString(lines[i], false);
            }
            if (!GameLayer::shared()->containsChild(m_39c, label))
                GameLayer::shared()->addChild(m_39c, label);
            labels.push_back(label);
        }
        setSlideTextForMulti(&labels, lc, 0);
        for (int i = lines.size(); ; ) {
            std::string key = nameKey + CommonUtils::IntToString(i);
            label = getCacheStringLabelList(textKey, key);
            if (!label)
                break;
            label->changeString("", false);
            i++;
        }
    }
    UserFontSetting::shared()->resetFont();
}
void UnitDetailUserUnitScene::setExtraPassivSkill() {
    std::string extraId = m_350->getExtraPassivID();
    std::string textKey = "";
    std::string labelKey = "";
    std::string name = getText("NO_LEADER_SKILL");
    std::string desc = getText("NO_LEADER_SKILL");

    if (extraId.length() > 0) {
        if (m_350->isSummoner()) {
            SummonerExSkillMst* mst = (SummonerExSkillMst*)SummonerExSkillMstList::shared()->getObjectAtPassiveID(extraId);
            if (mst) {
                name = mst->getName();
                desc = mst->getDescription();
            }
        } else {
            ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(extraId);
            if (mst) {
                name = mst->getSkillName();
                desc = mst->getDescription();
            }
        }
    }

    updateSkillIconState();

    textKey = "leaderSkillTextKey";
    labelKey = "skillName";
    LayoutCache* layout = m_208->getObject("leader_skill_name");
    StringLabelList* label = getCacheStringLabelList(textKey, labelKey);
    float offset = 0.0f;
    if (!label) {
        label = GraphicUtils::drawString(m_398, name.c_str(), layout->getX(), layout->getY() - GameLayer::getOffsetY() + offset,
                                         layout->getWidth(), layout->getHeight(), getSystemColor("INFO_LABEL"), 4, 12);
        setCacheStringLabelList(textKey, labelKey, label);
    } else {
        label->setPosition(layout->getX(), layout->getY() - GameLayer::getOffsetY() + offset);
        label->changeString(name, false);
    }
    if (!GameLayer::shared()->containsChild(m_398, (cocos2d::CCNode*)label)) {
        GameLayer::shared()->addChild(m_398, (cocos2d::CCNode*)label);
    }

    labelKey = "skillDesc";
    UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
    LayoutCache* descLayout = m_208->getObject("leader_skill_desc");

    std::string rest = desc;
    std::vector<std::string> parts;
    int len = desc.length();
    while (len > 252) {
        std::string head = rest.substr(0, 252);
        std::string tail = rest.substr(252);
        parts.push_back(head);
        rest = tail;
        len = rest.length();
    }
    parts.push_back(rest);

    if (parts.size() == 1) {
        std::string key = labelKey + CommonUtils::IntToString(0);
        label = getCacheStringLabelList(textKey, key);
        if (!label) {
            label = GraphicUtils::drawString(m_39c, desc.c_str(), descLayout->getX(),
                                             descLayout->getY() + descLayout->getHeight() * 0.5f - GameLayer::getOffsetY() + offset,
                                             cocos2d::ccc3(255, 255, 255), 4, 12);
            setCacheStringLabelList(textKey, key, label);
        } else {
            label->changeString(desc, false);
        }
        if (!GameLayer::shared()->containsChild(m_39c, (cocos2d::CCNode*)label)) {
            GameLayer::shared()->addChild(m_39c, (cocos2d::CCNode*)label);
        }
        setSlideText(label, descLayout, 0);
        for (int i = 1; ; i++) {
            key = labelKey + CommonUtils::IntToString(i);
            label = getCacheStringLabelList(textKey, key);
            if (!label) break;
            label->changeString("", false);
        }
    } else {
        std::vector<StringLabelList*> labels;
        for (size_t i = 0; parts.size() > i; i++) {
            std::string key = labelKey + CommonUtils::IntToString((int)i);
            label = getCacheStringLabelList(textKey, key);
            if (!label) {
                label = GraphicUtils::drawString(m_39c, parts[i].c_str(), descLayout->getX(),
                                                 descLayout->getY() + descLayout->getHeight() * 0.5f - GameLayer::getOffsetY() + offset,
                                                 cocos2d::ccc3(255, 255, 255), 4, 12);
                setCacheStringLabelList(textKey, key, label);
            } else {
                if (label->getString() != parts[i]) {
                    label->changeString(parts[i], false);
                }
            }
            if (!GameLayer::shared()->containsChild(m_39c, (cocos2d::CCNode*)label)) {
                GameLayer::shared()->addChild(m_39c, (cocos2d::CCNode*)label);
            }
            labels.push_back(label);
        }
        setSlideTextForMulti(&labels, descLayout, 0);
        {
            int i = parts.size();
            bool next;
            do {
                std::string key = labelKey + CommonUtils::IntToString(i);
                label = getCacheStringLabelList(textKey, key);
                next = false;
                if (label) {
                    label->changeString("", false);
                    i++;
                    next = true;
                }
            } while (next);
        }
    }
    UserFontSetting::shared()->resetFont();
}
void UnitDetailUserUnitScene::setAddExtraPassivSkill()
{
    std::string passiveID = m_350->getExtraPassivID2();
    std::string key = "";
    std::string cacheName = "";
    std::string nameText = getText("NO_LEADER_SKILL");
    std::string descText = getText("NO_LEADER_SKILL");

    if (passiveID.length() != 0) {
        if (m_350->isSummoner()) {
            SummonerExSkillMst* mst = (SummonerExSkillMst*)SummonerExSkillMstList::shared()->getObjectAtPassiveID(passiveID);
            if (mst) {
                nameText = mst->getName();
                descText = mst->getDescription();
            }
        } else {
            ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(passiveID);
            if (mst) {
                nameText = mst->getSkillName();
                descText = mst->getDescription();
            }
        }
    }

    updateSkillIconState();

    key = "leaderSkillTextKey";
    cacheName = "skillName";
    LayoutCache* nameLayout = m_208->getObject("leader_skill_name");
    StringLabelList* nameLabel = getCacheStringLabelList(key, cacheName);
    if (!nameLabel) {
        nameLabel = GraphicUtils::drawString(m_398, nameText.c_str(), nameLayout->getX(), nameLayout->getY() - GameLayer::getOffsetY() + 0.0f,
                                             nameLayout->getWidth(), nameLayout->getHeight(), GameScene::getSystemColor("INFO_LABEL"), 4, 12);
        setCacheStringLabelList(key, cacheName, nameLabel);
    } else {
        nameLabel->changeString(nameText, false);
    }
    if (!GameLayer::shared()->containsChild(m_398, nameLabel)) {
        GameLayer::shared()->addChild(m_398, nameLabel);
    }

    cacheName = "skillDesc";
    UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
    LayoutCache* descLayout = m_208->getObject("leader_skill_desc");

    std::string rest = descText;
    std::vector<std::string> lines;
    int len = descText.length();
    while (len > 0xfc) {
        std::string head = rest.substr(0, 0xfc);
        std::string tail = rest.substr(0xfc);
        lines.push_back(head);
        rest = tail;
        len = rest.length();
    }
    lines.push_back(rest);

    if (lines.size() == 1) {
        std::string name = cacheName + CommonUtils::IntToString(0);
        StringLabelList* label = getCacheStringLabelList(key, name);
        if (!label) {
            label = GraphicUtils::drawString(m_39c, descText.c_str(), descLayout->getX(),
                                             descLayout->getY() + descLayout->getHeight() * 0.5f - GameLayer::getOffsetY() + 0.0f,
                                             cocos2d::ccc3(255, 255, 255), 4, 12);
            setCacheStringLabelList(key, name, label);
        } else {
            label->changeString(descText, false);
        }
        if (!GameLayer::shared()->containsChild(m_39c, label)) {
            GameLayer::shared()->addChild(m_39c, label);
        }
        setSlideText(label, descLayout, 0);
        for (int i = 1; ; i++) {
            name = cacheName + CommonUtils::IntToString(i);
            StringLabelList* other = getCacheStringLabelList(key, name);
            if (!other) break;
            other->changeString("", false);
        }
    } else {
        std::vector<StringLabelList*> labels;
        for (size_t i = 0; lines.size() > i; i++) {
            std::string name = cacheName + CommonUtils::IntToString(i);
            StringLabelList* label = getCacheStringLabelList(key, name);
            if (!label) {
                label = GraphicUtils::drawString(m_39c, lines[i].c_str(), descLayout->getX(),
                                                 descLayout->getY() + descLayout->getHeight() * 0.5f - GameLayer::getOffsetY() + 0.0f,
                                                 cocos2d::ccc3(255, 255, 255), 4, 12);
                setCacheStringLabelList(key, name, label);
            } else {
                if (label->getString() != lines[i]) {
                    label->changeString(lines[i], false);
                }
            }
            if (!GameLayer::shared()->containsChild(m_39c, label)) {
                GameLayer::shared()->addChild(m_39c, label);
            }
            labels.push_back(label);
        }
        setSlideTextForMulti(&labels, descLayout, 0);
        int i = lines.size();
        bool more = true;
        while (more) {
            std::string name = cacheName + CommonUtils::IntToString(i);
            StringLabelList* other = getCacheStringLabelList(key, name);
            if (other) {
                other->changeString("", false);
                i++;
            } else {
                more = false;
            }
        }
    }

    UserFontSetting::shared()->resetFont();
}
void UnitDetailUserUnitScene::setLeaderSkill()
{
    UnitMst* unit = UnitMstList::shared()->getObject(m_350->getUnitID());
    if (!unit) return;

    std::string category;
    std::string key = "";
    std::string skillName = getText("NO_LEADER_SKILL");
    std::string skillDesc = getText("NO_LEADER_SKILL");
    float offY = 0.0f;
    int offsetX = 0;

    if (m_350->isSummoner()) {
        ItemMst* item = ItemMstList::shared()->getObject(m_350->getEquipItemID());
        if (item) {
            skillName = item->getItemName();
            skillDesc = item->getDescription();
            LayoutCache* layout = m_208->getObject("leader_skill_name");
            float x = layout->getX();
            float y = layout->getY() - 3.0f + offY - GameLayer::getOffsetY();
            category = "ls_sphere";
            key = "item_thum";
            GameSprite* icon = getCacheSprite(category, key);
            if (!icon) {
                icon = GameSprite::init(CommonUtils::getTextureForLocal(item->getItemImg()));
                icon->setPosition(x, y);
                icon->setSize(20.0f, 20.0f);
                icon->setAnchorPoint(CCPoint(0.0f, 1.0f));
                GameLayer::shared()->addChild(m_398, icon);
                setCacheSprite(category, key, icon);
            }
            icon->setVisible(true);
            offsetX = icon->getWidth() + 5.0f;
            key = "item_frame";
            GameSprite* frame = getCacheSprite(category, key);
            if (!frame) {
                frame = GameSprite::init(CommonUtils::getTextureForResource(item->getItemFrameName()));
                frame->setPosition(x, y);
                frame->setSize(20.0f, 20.0f);
                frame->setAnchorPoint(CCPoint(0.0f, 1.0f));
                GameLayer::shared()->addChild(m_398, frame);
                setCacheSprite(category, key, frame);
            }
            frame->setVisible(true);
        }
    } else {
        std::string guestID;
        if (isGuestUnit(m_350)) {
            guestID = m_350->getGuestID();
        }
        if (guestID != "" && guestID != "0") {
            skillName = GameUtils::getGuestLeaderSkillName(guestID);
            skillDesc = GameUtils::getGuestLeaderSkillDesc(guestID);
        } else {
            LeaderSkillMst* skill = LeaderSkillMstList::shared()->getObject(unit->getLeaderSkillID());
            if (skill) {
                skillName = skill->getLeaderSkillName();
                skillDesc = skill->getDescription();
            }
        }
    }

    category = "leaderSkillTextKey";
    key = "skillName";
    LayoutCache* layout = m_208->getObject("leader_skill_name");
    StringLabelList* label = getCacheStringLabelList(category, key);
    if (!label) {
        label = GraphicUtils::drawString(m_398, skillName.c_str(), layout->getX() + offsetX,
                                         layout->getY() - GameLayer::getOffsetY() + offY,
                                         layout->getWidth(), layout->getHeight(),
                                         getSystemColor("INFO_LABEL"), 4, 12);
        setCacheStringLabelList(category, key, label);
    } else {
        label->setPosition(layout->getX() + offsetX, layout->getY() - GameLayer::getOffsetY() + offY);
        label->changeString(skillName, false);
    }
    if (!GameLayer::shared()->containsChild(m_398, label)) {
        GameLayer::shared()->addChild(m_398, label);
    }

    key = "skillDesc";
    UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
    LayoutCache* descLayout = m_208->getObject("leader_skill_desc");

    std::string desc = skillDesc;
    std::vector<std::string> lines;
    int len = desc.length();
    while (len > 0xfc) {
        std::string head = desc.substr(0, 0xfc);
        std::string rest = desc.substr(0xfc);
        lines.push_back(head);
        desc = rest;
        len = desc.length();
    }
    lines.push_back(desc);

    if (lines.size() == 1) {
        std::string k = key + CommonUtils::IntToString(0);
        StringLabelList* descLabel = getCacheStringLabelList(category, k);
        if (!descLabel) {
            descLabel = GraphicUtils::drawString(m_39c, lines[0].c_str(), descLayout->getX(),
                                                 descLayout->getY() + descLayout->getHeight() * 0.5f - GameLayer::getOffsetY() + offY,
                                                 ccWHITE, 4, 12);
            setCacheStringLabelList(category, k, descLabel);
        } else {
            if (descLabel->getString() != skillDesc) {
                descLabel->changeString(skillDesc, false);
            }
        }
        if (!GameLayer::shared()->containsChild(m_39c, descLabel)) {
            GameLayer::shared()->addChild(m_39c, descLabel);
        }
        setSlideText(descLabel, descLayout, 0);
    } else {
        std::vector<StringLabelList*> labels;;
        for (int i = 0; i < lines.size(); i++) {
            std::string k = key + CommonUtils::IntToString(i);
            StringLabelList* descLabel = getCacheStringLabelList(category, k);
            if (!descLabel) {
                descLabel = GraphicUtils::drawString(m_39c, lines[i].c_str(), descLayout->getX(),
                                                     descLayout->getY() + descLayout->getHeight() * 0.5f - GameLayer::getOffsetY() + offY,
                                                     ccWHITE, 4, 12);
                setCacheStringLabelList(category, k, descLabel);
            } else {
                if (descLabel->getString() != lines[i]) {
                    descLabel->changeString(lines[i], false);
                }
            }
            if (!GameLayer::shared()->containsChild(m_39c, descLabel)) {
                GameLayer::shared()->addChild(m_39c, descLabel);
            }
            labels.push_back(descLabel);
        }
        setSlideTextForMulti(&labels, descLayout, 0);
    }
    UserFontSetting::shared()->resetFont();
}
void UnitDetailUserUnitScene::virtuallyInfoSceneMove()
{
    if (m_350) {
        int w22 = m_3c4;
        int b25 = m_3bb != 0;
        int b26 = !(w22 & 1);
        bool pa = b26 && b25; if (w22 & 0x10) pa = true;
        bool pb = (w22 & 4) != 0;
        m_3e8 = true;
        UnitDetailVirtuallyInfoScene* info = new UnitDetailVirtuallyInfoScene();
        UserUnitInfo* u = nullptr;
        if (!(m_3c4 & 2) && !CampaignInfo::shared()->isMission()) {
            u = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_350->getUserUnitID());
        }
        if (u) {
            info->setParamsMy(this, m_350->getUserUnitID(), m_350->getUnitImgType(), pa  != 0, pb, m_3a4);
        } else {
            m_3e9 = true;
            info->setParamsFriend(this, m_350->getUnitID(), m_350->getUnitImgType(), m_350->getFeSkillList(), m_3a4);
        }
        pushScene(info, false);
    }
}
void UnitDetailUserUnitScene::dbbSelectBondSceneMove()
{
    DbbSelectBondScene* scene = new DbbSelectBondScene();
    UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_350->getUserUnitID());
    scene->setParams(info, 0, m_3a4, false);
    if (m_3bd) {
        scene->setParamFrohan();
    }
    m_178 |= 4;
    pushScene(scene, true);
}
static inline size_t lenOf(const std::string& s) { return s.length(); }
void UnitDetailUserUnitScene::skillDescriptionFrameUnitDraw_SkillUnitType() {
    if (m_3db) return;
    skillDescriptionFrameClean();
    int layer = m_3a8;
    GraphicUtils::drawSystemWindow(layer, 15.0f, 155.0f, 290.0f, 200.0f);
    UserUnitDbbInfo* dbbInfo = UserUnitDbbInfoList::shared()->objectForKey(m_350->getUserUnitID());
    float y = 168.5f;
    if (dbbInfo && lenOf(dbbInfo->getDbbBondedUserUnitId()) != 0) {
        UserUnitInfo* bonded = UserUnitInfoList::sharedOriginal()->getObjectWithUserUnitID(dbbInfo->getDbbBondedUserUnitId());
        DbbMst* dbbMst;
        {
            std::string unitId = bonded ? bonded->getUnitID() : "";
            dbbMst = DbbMstList::shared()->getDbbMstByUnitIdsCombo(m_350->getUnitID(), unitId);
        }
        UnitSkillMst* skill = NULL;
        if (dbbMst) skill = UnitSkillMstList::shared()->getObject(dbbMst->getSkillId());
        if (bonded) {
            std::string caption = TextManager::shared()->getText("BATTLE_DBB_SELECT_ELEMENT_DUAL_BRAVE_BURST_CAPTION");
            GraphicUtils::drawString(layer, caption, 26.5f, 168.5f, GameScene::getSystemColor("GOLD_LABEL"), 1, 10);
            GraphicUtils::fillRect(layer, 26.5f, 181.5f, 260.0f, 1.0f, GameScene::getSystemColor("GOLD_LABEL"));
            int e1 = m_350->getElement();
            std::string desc = getEdbbDescription(e1, bonded->getElement());
            StringLabelList* list = GraphicUtils::drawString(layer, TextManager::shared()->getText(desc), 26.5f, 181.5f, 260.0f, 16.5f, GameScene::getSystemColor("WHITE_LABEL"), 1, 8);
            int h = list->getStringHeight() + 13;
            y = h + 181.5f;
        }
        if (skill) {
            std::string caption = TextManager::shared()->getText("BATTLE_DBB_SELECT_DUAL_BRAVE_BURST_CAPTION");
            GraphicUtils::drawString(layer, caption, 26.5f, y, GameScene::getSystemColor("INFO_LABEL"), 1, 10);
            y += 12.0f;
            GraphicUtils::fillRect(layer, 26.5f, y, 260.0f, 1.0f, GameScene::getSystemColor("GOLD_LABEL"));
            std::string name = skill->getSkillName();
            GraphicUtils::drawString(layer, name, 26.5f, y, GameScene::getSystemColor("WHITE_LABEL"), 1, 16);
            std::string detail = skill->getDescription();
            y += 19.5f;
            StringLabelList* list = GraphicUtils::drawString(layer, detail, 26.5f, y, 260.0f, 16.5f, GameScene::getSystemColor("WHITE_LABEL"), 1, 8);
            int h = list->getStringHeight() + 13;
            y += h;
        }
    }
    {
    std::string title = "";
    std::string desc = "";
    std::string passive = m_350->getExtraPassiveID3();
    if (passive.length() > 0 && passive != "0") {
        if (m_350->isSummoner()) {
            SummonerExSkillMst* mst = SummonerExSkillMstList::shared()->getObjectAtPassiveID(passive);
            if (mst) {
                title = mst->getName();
                desc = mst->getDescription();
            }
        } else {
            ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(passive);
            if (mst) {
                title = mst->getSkillName();
                desc = mst->getDescription();
            }
        }
    }
    if (title.length() > 0 && desc.length() > 0) {
        std::string caption = "UNIT TYPE BONUS SKILL";
        GraphicUtils::drawString(layer, caption, 26.5f, y, GameScene::getSystemColor("INFO_LABEL"), 1, 10);
        y += 12.0f;
        GraphicUtils::fillRect(layer, 26.5f, y, 260.0f, 1.0f, GameScene::getSystemColor("GOLD_LABEL"));
        GraphicUtils::drawString(layer, desc, 26.5f, y, 260.0f, 16.5f, GameScene::getSystemColor("WHITE_LABEL"), 1, 8);
    }
    }
    m_418 = true;
    m_3db = true;
    cocos2d::CCNode* node = GameLayer::shared()->getLayer(m_398)->getChildByTag(0x753b);
    if (node) {
        TouchObject* touch = dynamic_cast<TouchObject*>(node);
        if (touch && touch->getSpriteBtn()) touch->getSpriteBtn()->changeSprite(0);
    }
}
void UnitDetailUserUnitScene::touchLong(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    m_3da = true;
    if (m_3e0 != 0 || m_3e7) {
        return;
    }
    if (isTouchObject(-0x1383, touch)) {
        return;
    }
    if (isTouchObject(0x7534, touch)) {
        skillDescriptionFrameSkillDraw();
        return;
    }
    if (isTouchObject(0x7533, touch)) {
        skillDescriptionFrameBBDraw();
        return;
    }
    if (isTouchObject(0x7535, touch)) {
        skillDescriptionFrameSphereDraw();
        return;
    }
    if (isTouchObject(0x7537, touch) || isTouchObject(0x7538, touch)) {
        skillDescriptionFrameExSkillDraw();
    }
}
bool UnitDetailUserUnitScene::touchBackPressed()
{
    if (m_410 && m_3e0 == 0 && !m_3e7) {
        playCancelSe();
        int keep = m_170;
        if (m_178 & 8) {
            m_178 |= 4;
        }
        m_3bb = false;
        if (VideoReplayManager::shared()->getIsRecording()) {
            VideoReplayManager::shared()->stopRecording();
            SummonResultShareScene* scene = new SummonResultShareScene();
            changeScene(scene, (keep >> 15) & 1);
            m_410 = false;
        } else if (!getPopFlg()) {
    int origin = DbbBondBoostTransitionHelper::shared()->getOriginScene();
    DbbBondBoostTransitionHelper* helper = DbbBondBoostTransitionHelper::shared();
    if (origin == 0x29) {
        helper->resetData();
        changeSceneWithSceneID(0x29, false);
    } else if (helper->getOriginScene() == 0x141) {
        DbbBondBoostTransitionHelper::shared()->resetData();
        changeSceneWithSceneID(0x141, false);
    } else {
        popScene((keep >> 15) & 1);
        m_348->messageEvent("UNIT_DETAIL_BACK");
    }
        }
    }
    return true;
}
void UnitDetailUserUnitScene::setSlideText(StringLabelList* list, LayoutCache* lc, int)
{
    if (list->isRunningAction()) {
        list->stopAllActions();
    }
    list->setBaseX(lc->getX() + lc->getWidth());
    list->updatePosition();
    float by = list->getBaseY();
    cocos2d::CCPoint a = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(list->getBaseX(), by));
    cocos2d::CCPoint b = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(lc->getX(), by));
    float t = getSlideTime(a, b) * 0.125f;
    cocos2d::CCActionInterval* ease = cocos2d::CCEaseOut::create(cocos2d::CCMoveTo::create(t, b), 3.5f);
    if ((float)list->getStringWidth() > lc->getWidth()) {
        float sw = (float)list->getStringWidth();
        cocos2d::CCFiniteTimeAction* first = cocos2d::CCMoveTo::create(0.001f, a);
        cocos2d::CCActionInterval* delay = cocos2d::CCDelayTime::create(0.5f);
        cocos2d::CCPoint c = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(-(sw + 4.0f), by));
        cocos2d::CCActionInterval* back = cocos2d::CCMoveTo::create(sw * 0.05f, c);
        cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(first, ease, delay, back, nullptr);
        list->runStringAction(cocos2d::CCRepeatForever::create((cocos2d::CCActionInterval*)seq));
    } else {
        list->runStringAction(ease);
    }
    list->setIsVisible(true);
}
static inline float addW(float sum, std::vector<StringLabelList*>* list, size_t k) { return sum + fabsf((float)list->at(k)->getStringWidth() / 20.5f); }
static inline float firstW(std::vector<StringLabelList*>* list, LayoutCache* cache) {
float d = (float)list->at(0)->getStringWidth() - (float)CommonUtils::getScreenWidth();
return (cache->getX() + d) / 20.5f;
}
void UnitDetailUserUnitScene::setSlideTextForMulti(std::vector<StringLabelList*>* list, LayoutCache* cache, int)
{
    for (int i = 0; i < list->size(); i++) {
        StringLabelList* item = (*list)[i];
        bool running = item->isRunningAction();
        if (i != 0) {
            if (running) item->stopAllActions();
            item->setBaseX((float)CommonUtils::getScreenWidth());
            item->updatePosition();
            float y = item->getBaseY();
            cocos2d::CCPoint p2 = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(item->getBaseX(), y));
            cocos2d::CCMoveTo* moveA = cocos2d::CCMoveTo::create(0.0f, p2);
            float sum = 0.0f;
            for (int k = 0; k < i; k++) {
if (k != 0) {
sum = addW(sum, list, k);
} else {
float a = fabsf(firstW(list, cache));
sum = sum + 0.0f + 0.15f + 0.5f + a;
}
            }
            cocos2d::CCDelayTime* d1 = cocos2d::CCDelayTime::create(sum);
            float wf = (float)item->getStringWidth();
            cocos2d::CCPoint p4 = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(-(wf + 4.0f), y));
            p4.x = -wf;
            cocos2d::CCMoveTo* moveC = cocos2d::CCMoveTo::create(fabsf((p4.x - p2.x) / 20.5f), p4);
            float total = 0.0f;
            for (int j = i + 1; j < list->size(); j++)
                total += (float)(*list)[j]->getStringWidth();
            cocos2d::CCDelayTime* d2 = cocos2d::CCDelayTime::create(fabsf(total / 20.5f));
            item->runStringAction(cocos2d::CCRepeatForever::create((cocos2d::CCActionInterval*)cocos2d::CCSequence::create(moveA, d1, moveC, d2, NULL)));
        } else {
            if (running) item->stopAllActions();
            float cx = cache->getX();
            item->setBaseX(cx + cache->getWidth());
            item->setBaseX((float)CommonUtils::getScreenWidth());
            item->updatePosition();
            float y = item->getBaseY();
            cocos2d::CCPoint p2 = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(item->getBaseX(), y));
            cocos2d::CCPoint p4 = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(cache->getX(), y));
            cocos2d::CCMoveTo* moveA = cocos2d::CCMoveTo::create(0.0f, p2);
            cocos2d::CCMoveTo* moveB = cocos2d::CCMoveTo::create(0.15f, p4);
            cocos2d::CCEaseOut* ease = cocos2d::CCEaseOut::create(moveB, 3.5f);
            cocos2d::CCDelayTime* delay = cocos2d::CCDelayTime::create(0.5f);
            float wf = (float)item->getStringWidth();
            cocos2d::CCPoint p6 = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(-(wf + 4.0f), y));
            p6.x = -wf;
            cocos2d::CCMoveTo* moveC = cocos2d::CCMoveTo::create(fabsf((p6.x - p4.x) / 20.5f), p6);
            float total = 0.0f;
            for (int j = i + 1; j < list->size(); j++)
                total += (float)(*list)[j]->getStringWidth();
            cocos2d::CCDelayTime* d2 = cocos2d::CCDelayTime::create(fabsf(total / 20.5f));
            item->runStringAction(cocos2d::CCRepeatForever::create((cocos2d::CCActionInterval*)cocos2d::CCSequence::create(moveA, ease, delay, moveC, d2, NULL)));
        }
        item->setIsVisible(true);
    }
}
static inline void setSpriteVisible(GameSprite* s, bool v)
{
    if (s)
        s->setVisible(v);
}
void UnitDetailUserUnitScene::updateSkillIconState()
{
    std::string sphere = "ls_sphere";
    setSpriteVisible(getCacheSprite(sphere, "item_thum"), m_3d4 == 0);
    setSpriteVisible(getCacheSprite(sphere, "item_frame"), m_3d4 == 0);
}
void UnitDetailUserUnitScene::setAddExtraSkillLabel()
{
    std::string skill = m_350->getAddExtraPassivSkillID();
    std::string textKey = "";
    std::string nameKey = "";
    std::string text = "";
    ExtraPassiveSkillMst* skillMst = nullptr;
    if (!skill.empty())
        skillMst = ExtraPassiveSkillMstList::shared()->getObject(skill);
    textKey = "extraSkillTextKey";
    nameKey = "extraSkillName";
    LayoutCache* lc = m_208->getObject(std::string("leader_skill_name"));
    text = getText("NO_LEADER_SKILL");
    if (skillMst)
        text = skillMst->getSkillName();
    StringLabelList* label = getCacheStringLabelList(textKey, nameKey);
    if (!label) {
        label = GraphicUtils::drawString(m_398, text.c_str(), lc->getX(), lc->getY(), lc->getWidth(), lc->getHeight(), getSystemColor("INFO_LABEL"), 4, 12);
        setCacheStringLabelList(textKey, nameKey, label);
    } else {
        label->changeString(text, false);
    }
    if (!GameLayer::shared()->containsChild(m_398, label))
        GameLayer::shared()->addChild(m_398, label);
    nameKey = "extraSkillDesc";
    UserFontSetting::shared()->setActiveFont(std::string("Arial Bold.ttf"));
    lc = m_208->getObject(std::string("add_extra_skill_desc"));
    text = getText("NO_LEADER_SKILL");
    if (skillMst)
        text = skillMst->getDescription();
    label = getCacheStringLabelList(textKey, nameKey);
    if (!label) {
        label = GraphicUtils::drawString(m_39c, text.c_str(), lc->getX(), lc->getY(), lc->getWidth(), lc->getHeight(), cocos2d::ccc3(255, 255, 255), 4, 12);
        setCacheStringLabelList(textKey, nameKey, label);
    } else {
        label->changeString(text, false);
    }
    if (!GameLayer::shared()->containsChild(m_39c, label))
        GameLayer::shared()->addChild(m_39c, label);
    setSlideAddExtraText(label, lc, 0);
    UserFontSetting::shared()->resetFont();
}
void UnitDetailUserUnitScene::setSlideAddExtraText(StringLabelList* list, LayoutCache* lc, int)
{
    if (list->isRunningAction())
        list->stopAllActions();
    list->setBaseX(lc->getX() + lc->getWidth());
    list->updatePosition();
    float y = list->getBaseY();
    cocos2d::CCDirector* director = cocos2d::CCDirector::sharedDirector();
    cocos2d::CCPoint from = director->convertToGL(cocos2d::CCPoint(list->getBaseX(), y));
    director = cocos2d::CCDirector::sharedDirector();
    cocos2d::CCPoint to = director->convertToGL(cocos2d::CCPoint(lc->getX(), y));
    float dur = getSlideTime(from, to) * 0.125f;
    cocos2d::CCMoveTo* move = cocos2d::CCMoveTo::create(dur, to);
    cocos2d::CCEaseOut* ease = cocos2d::CCEaseOut::create(move, 3.5f);
    list->runStringAction(ease);
    list->setIsVisible(true);
}
void UnitDetailUserUnitScene::setAbsExtraSkillLabel()
{
    std::string cacheName = "";
    std::string key = "";
    std::string absText = "";
    key = "extraSkillDesc";
    UserFontSetting::shared()->setActiveFont(std::string("Arial Bold.ttf"));
    LayoutCache* lc = m_208->getObject(std::string("add_extra_skill_desc"));
    absText = getText("UNIT_DETAIL_ABS_TEXT");
    StringLabelList* lbl = getCacheStringLabelList(cacheName, key);
    if (lbl == nullptr) {
        lbl = GraphicUtils::drawString(m_39c, absText.c_str(), lc->getX(), lc->getY(), lc->getWidth(), lc->getHeight(), cocos2d::ccc3(255, 255, 255), 4, 12);
        setCacheStringLabelList(cacheName, key, lbl);
    } else {
        lbl->changeString(absText, false);
    }
    if (!GameLayer::shared()->containsChild(m_39c, lbl))
        GameLayer::shared()->addChild(m_39c, lbl);
    setSlideAddExtraText(lbl, lc, 0);
    UserFontSetting::shared()->resetFont();
}
void UnitDetailUserUnitScene::setChangeSkillBtn(int a, int b)
{
    if (m_360 != nullptr) {
        if (GameLayer::shared()->containsChild(m_394, m_360))
            GameLayer::shared()->removeChild(m_360);
    }
    m_360 = nullptr;
    std::string name1 = "change_btn1.png";
    std::string name2 = "change_btn2.png";
    int id = m_3a0;
    float fx = (float)a;
    float fy = (float)b;
    cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(name1);
    cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(name2);
    m_360 = SpriteButton::initForChangeSprite(id, fx, fy, -4996, t1, t2);
    GameSprite* f = GraphicUtils::fillRect(m_3a0, (float)a, (float)b, 100.0f, 32.0f, cocos2d::ccc3(0, 0, 0));
    if (f != nullptr) {
        f->setOpacity(0);
        f->setTag(-4995);
    }
}
void UnitDetailUserUnitScene::ubbOrPassiveSet()
{
    m_3d8 = false;
    if (m_350 != nullptr && m_350->getExtraSkillLv() == 10) {
        if (m_350->isHaveUltimateSkill())
            m_3d8 = true;
        if (m_350->isHaveExtraPassiv())
            m_3d8 = true;
    }
}
void UnitDetailUserUnitScene::setHaveExtraPassive2Flg() {
    m_3d9 = false;
    if (m_350) {
        bool f;
        {
            std::string a = m_350->getExtraPassivID2();
            f = a != "0" && m_350->getExtraPassivID2().length() != 0;
        }
        if (f) m_3d9 = true;
    }
}
bool UnitDetailUserUnitScene::shouldShowUnitTypeBonusSkillBtn()
{
    UnitSkillMst* skill = nullptr;
    UserUnitInfo* o = nullptr;
    UserUnitDbbInfo* dbb = UserUnitDbbInfoList::shared()->objectForKey(m_350->getUserUnitID());
    if (dbb && dbb->getDbbBondedUserUnitId().length() > 0) {
        o = UserUnitInfoList::sharedOriginal()->getObjectWithUserUnitID(dbb->getDbbBondedUserUnitId());
        DbbMst* mst = nullptr;
        {
            std::string bonded = o ? o->getUnitID() : "";
            mst = DbbMstList::shared()->getDbbMstByUnitIdsCombo(m_350->getUnitID(), bonded);
        }
        if (mst) skill = UnitSkillMstList::shared()->getObject(mst->getSkillId());
    }
    std::string extra = m_350->getExtraPassiveID3();
    bool extraOk = false;
    if (!extra.empty() && extra != "0") {
        if (m_350->isSummoner()) {
            SummonerExSkillMst* m = SummonerExSkillMstList::shared()->getObjectAtPassiveID(extra);
            extraOk = m != nullptr;
        } else {
            ExtraPassiveSkillMst* m = ExtraPassiveSkillMstList::shared()->getObject(extra);
            extraOk = m != nullptr;
        }
    }
    return (o != nullptr || skill != nullptr) || extraOk;
}
GameSprite* UnitDetailUserUnitScene::setStatusCaption(float x, float y, int id) {
    GameSprite* s = GameUtils::getStatusCaption(1, id);
    s->setAnchorPoint(cocos2d::CCPoint(0.0f, 0.0f));
    s->setPosition(x, y);
    GameLayer::shared()->addChild(m_398, s);
    return s;
}
BitmapLabel* UnitDetailUserUnitScene::setStatusBitmapLabel(long long v) {
    std::string key = CommonUtils::LongLongToString(v);
    BitmapLabel* label = GameUtils::getStatusBitmapLabel(key, 2);
    if (v != 0) GameLayer::shared()->addChild(m_398, label);
    return label;
}
BitmapLabel* UnitDetailUserUnitScene::setStatusBitmapLabelExt(long long v, int p2, int p3, bool c) {
    if (v <= 0 && !c) return nullptr;
    cocos2d::ccColor3B c2 = cocos2d::ccc3(255, 166, 0);
    cocos2d::ccColor3B c1 = cocos2d::ccc3(241, 233, 130);
    cocos2d::ccColor3B c3 = cocos2d::ccc3(255, 0, 0);
    std::string key = CommonUtils::LongLongToString(v);
    BitmapLabel* label = GameUtils::getStatusBitmapLabel(key, 2);
    if (p3 > v) label->setColor(c1);
    else if (p2 == 0 || p3 + p2 > v) label->setColor(c2);
    else label->setColor(c3);
    label->setScale(0.75f);
    if (v >= 1) GameLayer::shared()->addChild(m_398, label);
    return label;
}
void UnitDetailUserUnitScene::setSphereCollisionWidth(float v) {
    if (m_340 < v) m_340 = v;
}
bool UnitDetailUserUnitScene::isVirtuallyReinforcement() {
    if (!FUNC_UNIT_VIRTUALLY) return false;
    if (m_350 == nullptr) return false;
    if (m_350->isSummoner()) return false;
    UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_350->getUserUnitID());
    bool fe = true;
    if (u) {
        fe = m_350->getUserUnitID() == "FROGATE_FRIEND_ID";
    }
    if (fe) {
        size_t n = lenOf(m_350->getFeSkillList());
        if (n == 0) return false;
    }
    UnitMst* m = UnitMstList::shared()->getObject(m_350->getUnitID());
    if (m == nullptr) return false;
    if (m->getRare() < 8) return false;
    if (m_3d8 && m_350->getLv() == m->getMaxLv()) return true;
    return false;
}
void UnitDetailUserUnitScene::setVirtuallyReinforcementBtn(int p1, int p2) {
    if (FUNC_UNIT_VIRTUALLY && isVirtuallyReinforcement()) {
        if (m_388) {
            if (GameLayer::shared()->containsChild(m_394, m_388)) {
                GameLayer::shared()->removeChild(m_388);
            }
        }
        m_388 = nullptr;
        std::string btn1 = "sp_strengthen_btn1.png";
        std::string btn2 = "sp_strengthen_btn2.png";
        int id = m_394;
        float fx = (float)p1;
        float fy = (float)p2;
        cocos2d::CCTexture2D* tex1 = BaseScene::getTextureForResource(btn1);
        cocos2d::CCTexture2D* tex2 = BaseScene::getTextureForResource(btn2);
        m_388 = SpriteButton::initForChangeSprite(id, fx, fy, -0x1381, tex1, tex2);
        if (m_3c4 & 0x100) {
            m_388->setIsEnable(false);
        } else {
            bool hide = (m_3c4 & 1);
            if (m_3bb == 0) hide = true;
            if (m_3c4 & 0x10) hide = false;
            if (!hide) {
                SuperAnimList* list = SuperAnimList::shared();
                int sid = m_394;
                SuperAnimEx* anim = list->addAnime(sid, CommonUtils::getLocalPath(std::string("sp_strengthen_btn_blink.sam")));
                anim->setPosition(fx + 32.0f, fy + 16.0f);
            }
        }
    }
}
void UnitDetailUserUnitScene::setDetailNormal()
{
    LayoutCache* lc = m_208->getObject("leader_skill_label");
    float x = lc->getX();
    float y = lc->getY();
    float py = 0.0f;
    py += y - GameLayer::getOffsetY();
    GameSprite* a = GameSprite::init(CommonUtils::getTextureForResource("leader_burst_label.png"));
    a->setPosition(x, py);
    GameLayer::shared()->addChild(m_398, a);

    m_368 = nullptr;
    lc = m_208->getObject("leader_skill_label");
    x = lc->getX();
    y = lc->getY();
    py = 0.0f;
    py += y - GameLayer::getOffsetY();
    m_368 = GameSprite::init(CommonUtils::getTextureForResource("leader_burst_label_super.png"));
    m_368->setPosition(x, py);
    GameLayer::shared()->addChild(m_398, m_368);
    m_368->setVisible(false);

    m_370 = GameSprite::init(CommonUtils::getTextureForResource("leader_burst_label_ultimate.png"));
    m_370->setPosition(x, py);
    GameLayer::shared()->addChild(m_398, m_370);
    m_370->setVisible(false);

    m_378 = GameSprite::init(CommonUtils::getTextureForResource("leader_burst_label_extra.png"));
    m_378->setPosition(x, py);
    GameLayer::shared()->addChild(m_398, m_378);
    m_378->setVisible(false);

    m_380 = GameSprite::init(CommonUtils::getTextureForResource("leader_burst_label_extra2.png"));
    m_380->setPosition(x, py);
    GameLayer::shared()->addChild(m_398, m_380);
    m_380->setVisible(false);

    GameScene::removeCache("ls_sphere");
    m_3d4 = 0;
    setLeaderSkill();
    m_3d0 = 0;
    setBraveBurst();
    GameLayer* layer = GameLayer::shared();
    int z = m_39c;
    float w = (float)BaseScene::getScreenWidth() - 8.0f;
    float h = (float)BaseScene::getScreenHeight();
    layer->setClip(z, 4.0f, 0.0f, w, h);
}
void UnitDetailUserUnitScene::setDetailExtra() {
    LayoutCache* lc = m_208->getObject(std::string("add_extra_skill_base"));
    float x = lc->getX();
    float y = lc->getY();
    GameSprite* spr = GameSprite::init(CommonUtils::getTextureForResource(std::string("extra2_label.png")));
    spr->setPosition(x, y);
    GameLayer::shared()->addChild(m_398, spr);
    if (m_350->isHaveAddExtraPassivSkillID()) {
        setAddExtraSkillLabel();
    } else {
        bool abs = UnitExtMstList::shared()->getObject(m_350->getUnitID())->isExtraSkillFlgAbsUnit();
        if (abs) {
            setAbsExtraSkillLabel();
        }
    }
    GameLayer* layer = GameLayer::shared();
    int clipId = m_39c;
    float fw = (float)BaseScene::getScreenWidth() - 8.0f;
    float fh = (float)BaseScene::getScreenHeight();
    layer->setClip(clipId, 4.0f, 0.0f, fw, fh);
}
void UnitDetailUserUnitScene::setDetailBBUp() {
    std::string txt = getText("UNIT_DETAIL_BB_Up");
    UnitMst* mst = UnitMstList::shared()->getObject(m_350->getUnitID());
    ParamList::shared()->setValue("value", mst->getSkillUpAdjust());
    setDetailUnit(std::string("reinforcement_material_label.png"), txt);
}
void UnitDetailUserUnitScene::setDetailSpehreExt() {
    setDetailUnit(std::string("reinforcement_material_label.png"), getText("UNIT_DETAIL_SPHERE_EXT"));
}
void UnitDetailUserUnitScene::setDetailParamUp()
{
    int t = GameUtils::isParamUp(m_350->getUnitID());
    std::string text = GameScene::getText("UNIT_DETAIL_PARAM_UP_FRONT");
    switch (t) {
    case 4:
        text.append(GameScene::getText("HP"));
        break;
    case 5:
        text.append(GameScene::getText("ATK_CAP"));
        break;
    case 6:
        text.append(GameScene::getText("DEF_CAP"));
        break;
    case 7:
        text.append(GameScene::getText("HEAL_CAP"));
        break;
    case 8:
        text.append(GameScene::getText("HP"));
        text.append("、", 3);
        text.append(GameScene::getText("ATK_CAP"));
        text.append("、", 3);
        text.append(GameScene::getText("DEF_CAP"));
        text.append("、", 3);
        text.append(GameScene::getText("HEAL_CAP"));
        break;
    }
    text.append(GameScene::getText("UNIT_DETAIL_PARAM_UP_LATER"));
    setDetailUnit("reinforcement_material_label.png", text);
}
void UnitDetailUserUnitScene::setDetailReinForce() {
    setDetailUnit(std::string("reinforcement_material_label.png"), getText("UNIT_DETAIL_REINFORCE"));
}
void UnitDetailUserUnitScene::setDetailEvo()
{
    setDetailUnit("evolution_material_label.png", GameScene::getText("UNIT_DETAIL_EVO"));
}
void UnitDetailUserUnitScene::setDetailSell()
{
    setDetailUnit("sell_material_label.png", GameScene::getText("UNIT_DETAIL_SELL"));
}
void UnitDetailUserUnitScene::setDetailSPFuse() {
    setDetailUnit(std::string("reinforcement_material_label.png"), getText("SG_UNIT_DETAIL_SP_FUSE"));
}
void UnitDetailUserUnitScene::setDetailMaxSPFuse() {
    setDetailUnit(std::string("reinforcement_material_label.png"), getText("SG_UNIT_DETAIL_MAX_SP_FUSE"));
}
void UnitDetailUserUnitScene::setDbbFuse() {
    setDetailUnit(std::string("reinforcement_material_label.png"), getText("SG_DBB_MATERIAL_UNIT_FUSE"));
}
void UnitDetailUserUnitScene::setDbbLevelUp() {
    setDetailUnit(std::string("reinforcement_material_label.png"), getText("SG_DBB_MATERIAL_UNIT_FUSE2"));
}
void UnitDetailUserUnitScene::setDetailUnit(std::string a, std::string b)
{
    LayoutCache* base = m_208->getObject(std::string("add_extra_skill_base"));
    float x = base->getX();
    float y = base->getY();
    float py = 0.0f;
    py += y - GameLayer::getOffsetY();
    GameSprite* sprite = GameSprite::init(CommonUtils::getTextureForResource(a));
    sprite->setPosition(x, py);
    GameLayer::shared()->addChild(m_398, sprite);
    std::string s98 = "";
    std::string key = "";
    std::string text = "";
    key = "extraSkillDesc";
    UserFontSetting::shared()->setActiveFont(std::string("Arial Bold.ttf"));
    LayoutCache* dl = m_208->getObject(std::string("add_extra_skill_desc"));
    text = b;
    StringLabelList* lbl = getCacheStringLabelList(s98, key);
    if (!lbl) {
        lbl = GraphicUtils::drawString(m_39c, text.c_str(), dl->getX(), dl->getY() - GameLayer::getOffsetY() + 0.0f,
                                       dl->getWidth(), dl->getHeight(), cocos2d::ccc3(255, 255, 255), 4, 12);
        setCacheStringLabelList(s98, key, lbl);
    } else {
        lbl->changeString(text, false);
    }
    if (!GameLayer::shared()->containsChild(m_39c, lbl))
        GameLayer::shared()->addChild(m_39c, lbl);
    setSlideAddExtraText(lbl, dl, 0);
    UserFontSetting::shared()->resetFont();
}
extern bool FUNC_SPHERE_RARE;
void UnitDetailUserUnitScene::skillDescriptionFrameSet() {
    delCacheKey("sphereIcon");
    LayoutCache* frame = m_208->getObject("leader_skill_label");
    LayoutCache* sph = m_208->getObject("sphere_frame1");
    if (frame && sph) {
        float base = 0.0f;
        float x = frame->getX() + base;
        float y = frame->getY() - GameLayer::getOffsetY() + base;
        float sx = sph->getX();
        float sy = sph->getY();
        DrawUtils::setRect(m_398, x, y, CommonUtils::getScreenWidth(), 47, cocos2d::ccc3(0, 0, 0), 0, 0x7534);
        DrawUtils::setRect(m_398, x, y + 47.0f, CommonUtils::getScreenWidth(), 47, cocos2d::ccc3(200, 0, 0), 0, 0x7533);
        if (!m_350->isSummoner()) {
            float ry = sy + base;
            float rx = sx + base;
            DrawUtils::setRect(m_398, rx, ry, sph->getWidth() + 50.0f, 50, cocos2d::ccc3(0, 0, 0), 0, 0x7535);
        }
    }
    if (m_350) {
        UnitMst* unitMst = UnitMstList::shared()->getObject(m_350->getUnitID());
        std::string leaderId = "";
        if (unitMst) leaderId = unitMst->getLeaderSkillID();
        float sphY = 0.0f;
        float extY = 0.0f;
        if (m_350->isSummoner()) {
            if (m_350->getEquipItemID().length() == 0 || m_350->getEquipItemID() == "0") {
                extY = -65.0f;
                sphY = -65.0f;
            }
        } else if (!m_3d8) {
            if (leaderId.length() == 0 || leaderId == "0") extY = -130.0f;
            else extY = -65.0f;
        }
        GameSprite* frame1 = GameSprite::init(CommonUtils::getTextureForResource("list_frame1.png"));
        GameSprite* frame2 = GameSprite::init(CommonUtils::getTextureForResource("list_frame1.png"));
        GameSprite* frame3 = GameSprite::init(CommonUtils::getTextureForResource("list_frame1.png"));
        GameSprite* frame4 = GameSprite::init(CommonUtils::getTextureForResource("list_frame1.png"));
        GameSprite* frame5 = GameSprite::init(CommonUtils::getTextureForResource("list_frame1.png"));
        GameSprite* frame6 = GameSprite::init(CommonUtils::getTextureForResource("list_frame1.png"));
        GameSprite* frame7 = GameSprite::init(CommonUtils::getTextureForResource("list_frame1.png"));
        GameSprite* frame8 = GameSprite::init(CommonUtils::getTextureForResource("list_frame1.png"));
        GameSprite* frame5_2 = GameSprite::init(CommonUtils::getTextureForResource("list_frame1.png"));
        GameSprite* frame6_2 = GameSprite::init(CommonUtils::getTextureForResource("list_frame1.png"));
        frame1->setPosition(0.0f, 120.0f);
        frame2->setPosition(0.0f, 185.0f);
        frame3->setPosition(0.0f, 250.0f);
        frame4->setPosition(0.0f, 120.0f);
        frame5->setPosition(0.0f, sphY + 185.0f);
        frame6->setPosition(0.0f, extY + 250.0f);
        frame7->setPosition(0.0f, 120.0f);
        frame8->setPosition(0.0f, 185.0f);
        frame5_2->setPosition(0.0f, 120.0f);
        frame6_2->setPosition(0.0f, 185.0f);
        frame1->_setZOrder(100);
        frame2->_setZOrder(100);
        frame3->_setZOrder(100);
        frame4->_setZOrder(100);
        frame5->_setZOrder(100);
        frame6->_setZOrder(100);
        frame7->_setZOrder(100);
        frame8->_setZOrder(100);
        frame5_2->_setZOrder(100);
        frame6_2->_setZOrder(100);
        GameLayer::shared()->addChild(m_398, 0, frame1);
        GameLayer::shared()->addChild(m_398, 0, frame2);
        GameLayer::shared()->addChild(m_398, 0, frame3);
        GameLayer::shared()->addChild(m_398, 0, frame4);
        GameLayer::shared()->addChild(m_398, 0, frame5);
        GameLayer::shared()->addChild(m_398, 0, frame6);
        GameLayer::shared()->addChild(m_398, 0, frame7);
        GameLayer::shared()->addChild(m_398, 0, frame8);
        GameLayer::shared()->addChild(m_398, 0, frame5_2);
        GameLayer::shared()->addChild(m_398, 0, frame6_2);
        setCacheSprite("touchInfo", "Frame1", frame1);
        setCacheSprite("touchInfo", "Frame2", frame2);
        setCacheSprite("touchInfo", "Frame3", frame3);
        setCacheSprite("touchInfo", "Frame4", frame4);
        setCacheSprite("touchInfo", "Frame5", frame5);
        setCacheSprite("touchInfo", "Frame6", frame6);
        setCacheSprite("touchInfo", "Frame7", frame7);
        setCacheSprite("touchInfo", "Frame8", frame8);
        setCacheSprite("touchInfo", "Frame5_2", frame5_2);
        setCacheSprite("touchInfo", "Frame6_2", frame6_2);
        GameSprite* rect1 = GraphicUtils::fillRect(m_398, 24.0f, 154.0f, 272.0f, 0.5f, getSystemColor("GOLD_LABEL"));
        GameSprite* rect2 = GraphicUtils::fillRect(m_398, 24.0f, 219.0f, 272.0f, 0.5f, getSystemColor("GOLD_LABEL"));
        GameSprite* rect3 = GraphicUtils::fillRect(m_398, 24.0f, 284.0f, 272.0f, 0.5f, getSystemColor("GOLD_LABEL"));
        GameSprite* rect4 = GraphicUtils::fillRect(m_398, 24.0f, 154.0f, 272.0f, 0.5f, getSystemColor("GOLD_LABEL"));
        GameSprite* rect5 = GraphicUtils::fillRect(m_398, 24.0f, sphY + 219.0f, 272.0f, 0.5f, getSystemColor("GOLD_LABEL"));
        GameSprite* rect6 = GraphicUtils::fillRect(m_398, 24.0f, extY + 284.0f, 272.0f, 0.5f, getSystemColor("GOLD_LABEL"));
        GameSprite* rect7 = GraphicUtils::fillRect(m_398, 62.0f, 154.0f, 234.0f, 0.5f, getSystemColor("GOLD_LABEL"));
        GameSprite* rect8 = GraphicUtils::fillRect(m_398, 62.0f, 219.0f, 234.0f, 0.5f, getSystemColor("GOLD_LABEL"));
        GameSprite* rect5_2 = GraphicUtils::fillRect(m_398, 24.0f, 154.0f, 272.0f, 0.5f, getSystemColor("GOLD_LABEL"));
        GameSprite* rect6_2 = GraphicUtils::fillRect(m_398, 24.0f, 219.0f, 272.0f, 0.5f, getSystemColor("GOLD_LABEL"));
        rect1->_setZOrder(120);
        rect2->_setZOrder(120);
        rect3->_setZOrder(120);
        rect4->_setZOrder(120);
        rect5->_setZOrder(120);
        rect6->_setZOrder(120);
        rect7->_setZOrder(120);
        rect8->_setZOrder(120);
        rect5_2->_setZOrder(120);
        rect6_2->_setZOrder(120);
        setCacheSprite("touchInfo", "frameRect1", rect1);
        setCacheSprite("touchInfo", "frameRect2", rect2);
        setCacheSprite("touchInfo", "frameRect3", rect3);
        setCacheSprite("touchInfo", "frameRect4", rect4);
        setCacheSprite("touchInfo", "frameRect5", rect5);
        setCacheSprite("touchInfo", "frameRect6", rect6);
        setCacheSprite("touchInfo", "frameRect7", rect7);
        setCacheSprite("touchInfo", "frameRect8", rect8);
        setCacheSprite("touchInfo", "frameRect5_2", rect5_2);
        setCacheSprite("touchInfo", "frameRect6_2", rect6_2);
        cocos2d::CCTexture2D* uiTex = CommonUtils::getTextureForResource("battle_ui.png");
        if (uiTex) {
            GameSprite* label1 = GameSprite::init(uiTex, cocos2d::CCRect(149.0f, 447.0f, 57.0f, 7.0f));
            GameSprite* label2 = GameSprite::init(uiTex, cocos2d::CCRect(149.0f, 455.0f, 85.0f, 7.0f));
            GameSprite* label3 = GameSprite::init(uiTex, cocos2d::CCRect(149.0f, 472.0f, 93.0f, 8.0f));
            GameSprite* label4 = GameSprite::init(CommonUtils::getTextureForResource("leader_skill_icon.png"));
            GameSprite* label5 = GameSprite::init(CommonUtils::getTextureForResource("extra_skill_icon.png"));
            GameSprite* label6 = GameSprite::init(CommonUtils::getTextureForResource("extra_skill_icon2.png"));
            GameSprite* label7 = GameSprite::init(CommonUtils::getTextureForResource("sphere_effect_icon.png"));
            GameSprite* label8 = GameSprite::init(CommonUtils::getTextureForResource("sphere_effect_icon.png"));
            GameSprite* label5_2 = GameSprite::init(CommonUtils::getTextureForResource("extra_skill_icon.png"));
            GameSprite* label6_2 = GameSprite::init(CommonUtils::getTextureForResource("extra_skill_icon2.png"));
            label1->_setZOrder(200);
            label2->_setZOrder(200);
            label3->_setZOrder(200);
            label4->_setZOrder(200);
            label5->_setZOrder(200);
            label6->_setZOrder(200);
            label7->_setZOrder(200);
            label8->_setZOrder(200);
            label5_2->_setZOrder(200);
            label6_2->_setZOrder(200);
            label1->setPosition(20.0f, 128.0f);
            label2->setPosition(20.0f, 191.0f);
            label3->setPosition(20.0f, 258.0f);
            label4->setPosition(20.0f, 126.0f);
            label5->setPosition(20.0f, sphY + 191.0f);
            label6->setPosition(20.0f, extY + 256.0f);
            label7->setPosition(17.0f, 125.0f);
            label8->setPosition(17.0f, 190.0f);
            label5_2->setPosition(20.0f, 126.0f);
            label6_2->setPosition(20.0f, 191.0f);
            label1->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            label2->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            label3->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            label4->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            label5->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            label6->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            label7->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            label8->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            label5_2->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            label6_2->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            GameLayer::shared()->addChild(m_398, label1);
            GameLayer::shared()->addChild(m_398, label2);
            GameLayer::shared()->addChild(m_398, label3);
            GameLayer::shared()->addChild(m_398, label4);
            GameLayer::shared()->addChild(m_398, label5);
            GameLayer::shared()->addChild(m_398, label6);
            GameLayer::shared()->addChild(m_398, label7);
            GameLayer::shared()->addChild(m_398, label8);
            GameLayer::shared()->addChild(m_398, label5_2);
            GameLayer::shared()->addChild(m_398, label6_2);
            setCacheSprite("touchInfo", "frameLabel1", label1);
            setCacheSprite("touchInfo", "frameLabel2", label2);
            setCacheSprite("touchInfo", "frameLabel3", label3);
            setCacheSprite("touchInfo", "frameLabel4", label4);
            setCacheSprite("touchInfo", "frameLabel5", label5);
            setCacheSprite("touchInfo", "frameLabel6", label6);
            setCacheSprite("touchInfo", "frameLabel7", label7);
            setCacheSprite("touchInfo", "frameLabel8", label8);
            setCacheSprite("touchInfo", "frameLabel5_2", label5_2);
            setCacheSprite("touchInfo", "frameLabel6_2", label6_2);
        }

        std::string skillId = m_350->getSkillID();
        std::string exSkillId = m_350->getExtraSkillID();
        std::string ultSkillId = m_350->getUltimateSkillID();
        UnitSkillMst* skill = NULL;
        if (skillId != "") skill = UnitSkillMstList::shared()->getObject(m_350->getSkillID());
        UnitSkillMst* exSkill = NULL;
        if (exSkillId != "") exSkill = UnitSkillMstList::shared()->getObject(m_350->getExtraSkillID());
        UnitSkillMst* ultSkill = NULL;
        if (ultSkillId != "") ultSkill = UnitSkillMstList::shared()->getObject(m_350->getUltimateSkillID());
        std::string skillName = "";
        std::string exSkillName = "";
        std::string ultSkillName = "";
        if (skill) skillName = skill->getSkillName();
        if (exSkill) exSkillName = exSkill->getSkillName();
        if (ultSkill) ultSkillName = ultSkill->getSkillName();
        StringLabelList* nameData = GraphicUtils::drawString(m_398, skillName, 26.0f, 136.0f, cocos2d::ccc3(255, 255, 255), 1, 14);
        StringLabelList* nameDataEx = GraphicUtils::drawString(m_398, exSkillName, 26.0f, 201.0f, cocos2d::ccc3(255, 255, 255), 1, 14);
        StringLabelList* nameDataUl = GraphicUtils::drawString(m_398, ultSkillName, 26.0f, 266.0f, cocos2d::ccc3(255, 255, 255), 1, 14);
        nameData->_setZOrder(150);
        nameDataEx->_setZOrder(150);
        nameDataUl->_setZOrder(150);
        setCacheStringLabelList("touchInfo", "nameData", nameData);
        setCacheStringLabelList("touchInfo", "nameDataEx", nameDataEx);
        setCacheStringLabelList("touchInfo", "nameDataUl", nameDataUl);
        std::string lv = "";
        std::string exLv = "";
        std::string ultLv = "";
        if (skill) lv = getText("LV_CAP") + CommonUtils::IntToString(m_350->getSkillLv());
        if (exSkill) exLv = getText("LV_CAP") + CommonUtils::IntToString(m_350->getExtraSkillLv());
        StringLabelList* lvData = GraphicUtils::drawString(m_398, lv, 292.0f, 136.0f, getSystemColor("INFO_LABEL"), 3, 14);
        StringLabelList* lvDataEx = GraphicUtils::drawString(m_398, exLv, 292.0f, 201.0f, getSystemColor("INFO_LABEL"), 3, 14);
        lvData->_setZOrder(150);
        lvDataEx->_setZOrder(150);
        setCacheStringLabelList("touchInfo", "lvData", lvData);
        setCacheStringLabelList("touchInfo", "lvDataEx", lvDataEx);
        std::string desc = "";
        std::string exDesc = "";
        std::string ultDesc = "";
        if (skill) desc = skill->getDescription();
        if (exSkill) exDesc = exSkill->getDescription();
        if (ultSkill) ultDesc = ultSkill->getDescription();
        int size = 10;
        int exSize = 10;
        int ultSize = 10;
        if (desc.length() > 161) size = 8;
        if (exDesc.length() > 161) exSize = 8;
        if (ultDesc.length() > 161) ultSize = 8;
        if (desc.length() > 308) size = 7;
        if (exDesc.length() > 308) exSize = 7;
        if (ultDesc.length() > 308) ultSize = 7;
        StringLabelList* descData = GraphicUtils::drawString(m_398, desc, 26.0f, 157.0f, 274.0f, 23.0f, cocos2d::ccc3(255, 255, 255), 4, size);
        StringLabelList* descDataEx = GraphicUtils::drawString(m_398, exDesc, 26.0f, 222.0f, 274.0f, 23.0f, cocos2d::ccc3(255, 255, 255), 4, exSize);
        StringLabelList* descDataUl = GraphicUtils::drawString(m_398, ultDesc, 26.0f, 287.0f, 274.0f, 23.0f, cocos2d::ccc3(255, 255, 255), 4, ultSize);
        descData->_setZOrder(150);
        descDataEx->_setZOrder(150);
        descDataUl->_setZOrder(150);
        setCacheStringLabelList("touchInfo", "descData", descData);
        setCacheStringLabelList("touchInfo", "descDataEx", descDataEx);
        setCacheStringLabelList("touchInfo", "descDataUl", descDataUl);
        std::string leaderName = "";
        std::string leaderDesc = "";
        std::string extraName = "";
        std::string extraDesc = "";
        std::string addName = "";
        std::string addDesc = "";
        if (m_350->isSummoner()) {
            ItemMst* item = ItemMstList::shared()->getObject(m_350->getEquipItemID());
            if (item) {
                leaderName = item->getItemName();
                leaderDesc = item->getDescription();
            }
        } else if (unitMst) {
            std::string leaderSkillId = unitMst->getLeaderSkillID();
            if (leaderSkillId != "") {
                LeaderSkillMst* mst = LeaderSkillMstList::shared()->getObject(leaderSkillId);
                if (mst) {
                    leaderName = mst->getLeaderSkillName();
                    leaderDesc = mst->getDescription();
                }
            }
        }
        std::string passive1 = m_350->getExtraPassivID();
        if (passive1 != "" && passive1 != "0") {
            if (m_350->isSummoner()) {
                SummonerExSkillMst* mst = SummonerExSkillMstList::shared()->getObjectAtPassiveID(passive1);
                if (mst) {
                    extraName = mst->getName();
                    extraDesc = mst->getDescription();
                }
            } else {
                ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(passive1);
                if (mst) {
                    extraName = mst->getSkillName();
                    extraDesc = mst->getDescription();
                }
            }
        }
        std::string passive2 = m_350->getExtraPassivID2();
        if (passive2 != "" && passive2 != "0") {
            if (m_350->isSummoner()) {
                SummonerExSkillMst* mst = SummonerExSkillMstList::shared()->getObjectAtPassiveID(passive2);
                if (mst) {
                    addName = mst->getName();
                    addDesc = mst->getDescription();
                }
            } else {
                ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(passive2);
                if (mst) {
                    addName = mst->getSkillName();
                    addDesc = mst->getDescription();
                }
            }
        }
        StringLabelList* leaderNameData = GraphicUtils::drawString(m_398, leaderName, 26.0f, 136.0f, cocos2d::ccc3(255, 255, 255), 1, 14);
        StringLabelList* extraNameData = GraphicUtils::drawString(m_398, extraName, 26.0f, sphY + 201.0f, cocos2d::ccc3(255, 255, 255), 1, 14);
        StringLabelList* addNameData = GraphicUtils::drawString(m_398, addName, 26.0f, extY + 266.0f, cocos2d::ccc3(255, 255, 255), 1, 14);
        StringLabelList* extraName2Data = GraphicUtils::drawString(m_398, extraName, 26.0f, 136.0f, cocos2d::ccc3(255, 255, 255), 1, 14);
        StringLabelList* addName2Data = GraphicUtils::drawString(m_398, addName, 26.0f, 201.0f, cocos2d::ccc3(255, 255, 255), 1, 14);
        leaderNameData->_setZOrder(150);
        extraNameData->_setZOrder(150);
        addNameData->_setZOrder(150);
        extraName2Data->_setZOrder(150);
        addName2Data->_setZOrder(150);
        setCacheStringLabelList("touchInfo", "leaderName", leaderNameData);
        setCacheStringLabelList("touchInfo", "extraName", extraNameData);
        setCacheStringLabelList("touchInfo", "addName", addNameData);
        setCacheStringLabelList("touchInfo", "extraName2", extraName2Data);
        setCacheStringLabelList("touchInfo", "addName2", addName2Data);
        int leaderSize = 10;
        int extraSize = 10;
        int addSize = 10;
        if (leaderDesc.length() > 161) leaderSize = 8;
        if (extraDesc.length() > 161) extraSize = 8;
        if (addDesc.length() > 161) addSize = 8;
        if (leaderDesc.length() > 308) leaderSize = 7;
        if (extraDesc.length() > 308) extraSize = 7;
        if (addDesc.length() > 308) addSize = 7;
        StringLabelList* leaderDescData = GraphicUtils::drawString(m_398, leaderDesc, 26.0f, 157.0f, 274.0f, 23.0f, cocos2d::ccc3(255, 255, 255), 4, leaderSize);
        StringLabelList* extraDescData = GraphicUtils::drawString(m_398, extraDesc, 26.0f, sphY + 222.0f, 274.0f, 23.0f, cocos2d::ccc3(255, 255, 255), 4, extraSize);
        StringLabelList* addDescData = GraphicUtils::drawString(m_398, addDesc, 26.0f, extY + 287.0f, 274.0f, 23.0f, cocos2d::ccc3(255, 255, 255), 4, addSize);
        StringLabelList* extraDesc2Data = GraphicUtils::drawString(m_398, extraDesc, 26.0f, 157.0f, 274.0f, 23.0f, cocos2d::ccc3(255, 255, 255), 4, extraSize);
        StringLabelList* addDesc2Data = GraphicUtils::drawString(m_398, addDesc, 26.0f, 222.0f, 274.0f, 23.0f, cocos2d::ccc3(255, 255, 255), 4, addSize);
        leaderDescData->_setZOrder(150);
        extraDescData->_setZOrder(150);
        addDescData->_setZOrder(150);
        extraDesc2Data->_setZOrder(150);
        addDesc2Data->_setZOrder(150);
        setCacheStringLabelList("touchInfo", "leaderDesc", leaderDescData);
        setCacheStringLabelList("touchInfo", "extraDesc", extraDescData);
        setCacheStringLabelList("touchInfo", "addDesc", addDescData);
        setCacheStringLabelList("touchInfo", "extraDesc2", extraDesc2Data);
        setCacheStringLabelList("touchInfo", "addDesc2", addDesc2Data);
        std::string frameId2 = m_350->getEquipItemFrameID2();
        ItemMst* item1 = ItemMstList::shared()->getObject(m_350->getEquipItemID());
        ItemMst* item2 = ItemMstList::shared()->getObject(m_350->getEquipItemID2());
        UserUnitInfo* userUnit = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_350->getUserUnitID());
        UserWarehouseInfo* info1 = NULL;
        UserWarehouseInfo* info2 = NULL;
        if (userUnit) {
            int frame1Id = CommonUtils::StrToInt(m_350->getEquipItemFrameID());
            int frame2Id = CommonUtils::StrToInt(m_350->getEquipItemFrameID2());
            info1 = UserWarehouseInfoList::shared()->getObjectAtItemIndex(frame1Id);
            info2 = UserWarehouseInfoList::shared()->getObjectAtItemIndex(frame2Id);
        }
        ItemMst* item = item2 == NULL ? item1 : item2;
        ItemMst* subItem = item2 == NULL ? NULL : item1;
        UserWarehouseInfo* favo = item2 == NULL ? info1 : info2;
        UserWarehouseInfo* subFavo = item2 == NULL ? info2 : info1;
        std::string sphId = "";
        std::string sphId2 = "";
        std::string sphName = "";
        std::string sphName2 = "";
        std::string sphDesc = "";
        std::string sphDesc2 = "";
        std::string sphKind = "";
        std::string sphKind2 = "";
        if (item) {
            sphId = item->getItemID();
            sphName = item->getItemName();
            sphDesc = item->getDescription();
            sphKind = item->getItemKind();
        }
        if (subItem) {
            sphId2 = subItem->getItemID();
            sphName2 = subItem->getItemName();
            sphDesc2 = subItem->getDescription();
            sphKind2 = subItem->getItemKind();
        }
        if (sphKind != "") {
            GameSprite* thumb = GameUtils::getItemThumbnail(sphId);
            if (thumb) {
                GameSprite* thumbBg = GameSprite::init(CommonUtils::getTextureForResource("item_frame_bg.png"));
                GameSprite* thumbFrame = GameSprite::init(CommonUtils::getTextureForResource("item_frame_3.png"));
                thumbBg->setPosition(10.0f, 132.0f);
                thumb->setPosition(10.0f, 132.0f);
                thumbFrame->setPosition(10.0f, 132.0f);
                thumbBg->_setZOrder(160);
                thumb->_setZOrder(160);
                thumbFrame->_setZOrder(150);
                thumb->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
                GameLayer::shared()->addChild(m_398, 0, thumbBg);
                GameLayer::shared()->addChild(m_398, 0, thumb);
                GameLayer::shared()->addChild(m_398, 0, thumbFrame);
                setCacheSprite("touchInfo", "thumBg1", thumbBg);
                setCacheSprite("touchInfo", "thumIcon1", thumb);
                setCacheSprite("touchInfo", "thumFrame1", thumbFrame);
                GameSprite* sphIcon = (GameSprite*)GameUtils::getSphereIconImage(this, "touchInfo", "sphIcon1", m_398, sphKind, 150);
                sphIcon->setPosition(62.0f, 137.0f);
                GameSprite* favoIcon = GameSprite::init(CommonUtils::getTextureForResource("star_favorite.png"));
                favoIcon->setScale(0.6f);
                favoIcon->setPosition(41.0f, 163.0f);
                if (favo) favoIcon->setVisible(favo->getFavoFlg() != 0);
                else favoIcon->setVisible(false);
                GameLayer::shared()->addChild(m_398, 150, favoIcon);
                setCacheSprite("touchInfo", "favoIcon1", favoIcon);
                if (FUNC_SPHERE_RARE) {
                    ItemMst* rareMst = ItemMstList::shared()->getObject(sphId);
                    if (rareMst) GameUtils::setSphereRareIcon(this, "sphereRare1", "sphere1", m_398, rareMst, 10.0f, 132.0f, 50.0f, 50.0f, 151);
                }
            }
        }
        if (sphKind2 != "") {
            GameSprite* thumb = GameUtils::getItemThumbnail(sphId2);
            if (thumb) {
                GameSprite* thumbBg = GameSprite::init(CommonUtils::getTextureForResource("item_frame_bg.png"));
                GameSprite* thumbFrame = GameSprite::init(CommonUtils::getTextureForResource("item_frame_3.png"));
                thumbBg->setPosition(10.0f, 197.0f);
                thumb->setPosition(10.0f, 197.0f);
                thumbFrame->setPosition(10.0f, 197.0f);
                thumbBg->_setZOrder(150);
                thumb->_setZOrder(155);
                thumbFrame->_setZOrder(160);
                thumb->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
                GameLayer::shared()->addChild(m_398, 0, thumbBg);
                GameLayer::shared()->addChild(m_398, 0, thumb);
                GameLayer::shared()->addChild(m_398, 0, thumbFrame);
                setCacheSprite("touchInfo", "thumBg2", thumbBg);
                setCacheSprite("touchInfo", "thumIcon2", thumb);
                setCacheSprite("touchInfo", "thumFrame2", thumbFrame);
                GameSprite* sphIcon = (GameSprite*)GameUtils::getSphereIconImage(this, "touchInfo", "sphIcon2", m_398, sphKind2, 150);
                sphIcon->setPosition(62.0f, 202.0f);
                GameSprite* favoIcon = GameSprite::init(CommonUtils::getTextureForResource("star_favorite.png"));
                favoIcon->setScale(0.6f);
                favoIcon->setPosition(41.0f, 228.0f);
                if (subFavo) favoIcon->setVisible(subFavo->getFavoFlg() != 0);
                else favoIcon->setVisible(false);
                GameLayer::shared()->addChild(m_398, 150, favoIcon);
                setCacheSprite("touchInfo", "favoIcon2", favoIcon);
                if (FUNC_SPHERE_RARE) {
                    ItemMst* rareMst = ItemMstList::shared()->getObject(sphId2);
                    if (rareMst) GameUtils::setSphereRareIcon(this, "sphereRare2", "sphere2", m_398, rareMst, 10.0f, 197.0f, 50.0f, 50.0f, 151);
                }
            }
        }
        StringLabelList* sphNameLabel1 = GraphicUtils::drawString(m_398, sphName, 80.0f, 136.0f, cocos2d::ccc3(255, 255, 255), 1, 14);
        StringLabelList* sphNameLabel2 = GraphicUtils::drawString(m_398, sphName2, 80.0f, 201.0f, cocos2d::ccc3(255, 255, 255), 1, 14);
        sphNameLabel1->_setZOrder(150);
        sphNameLabel2->_setZOrder(150);
        setCacheStringLabelList("touchInfo", "sphNameLabel1", sphNameLabel1);
        setCacheStringLabelList("touchInfo", "sphNameLabel2", sphNameLabel2);
        int sphSize = 10;
        int sphSize2 = 10;
        if (sphDesc.length() > 99) sphSize = 8;
        if (sphDesc2.length() > 99) sphSize2 = 8;
        bool sphLong = sphDesc.length() > 259;
        bool sphLong2 = sphDesc2.length() > 259;
        if (sphLong) sphSize = 7;
        if (sphLong2) sphSize2 = 7;
        int sphWide = sphLong | sphLong2;
        StringLabelList* sphDescLabel1 = GraphicUtils::drawString(m_398, sphDesc, 67.0f, 157.0f, sphWide ? 240.0f : 236.0f, 23.0f, cocos2d::ccc3(255, 255, 255), 4, sphSize);
        StringLabelList* sphDescLabel2 = GraphicUtils::drawString(m_398, sphDesc2, 67.0f, 222.0f, sphWide ? 240.0f : 236.0f, 23.0f, cocos2d::ccc3(255, 255, 255), 4, sphSize2);
        sphDescLabel1->_setZOrder(150);
        sphDescLabel2->_setZOrder(150);
        setCacheStringLabelList("touchInfo", "sphDescLabel1", sphDescLabel1);
        setCacheStringLabelList("touchInfo", "sphDescLabel2", sphDescLabel2);
        m_3dd = true;
        m_3db = true;
        m_3dc = true;
    }
    skillDescriptionFrameClean();
}
static inline bool isPair(int a, int b, int x, int y) { return (a == x && b == y) || (a == y && b == x); }
std::string UnitDetailUserUnitScene::getEdbbDescription(int a, int b)
{
    std::string s = "";
    if (a == b) {
        switch (a) {
        case 1: s = "EDBB_NAME_TITLE_AND_DESC_BLAZE"; break;
        case 2: s = "EDBB_NAME_TITLE_AND_DESC_TSUNAMI"; break;
        case 3: s = "EDBB_NAME_TITLE_AND_DESC_TREMOR"; break;
        case 4: s = "EDBB_NAME_TITLE_AND_DESC_PLASMA"; break;
        case 5: s = "EDBB_NAME_TITLE_AND_DESC_AURORA"; break;
        case 6: s = "EDBB_NAME_TITLE_AND_DESC_ABYSS"; break;
        default: break;
        }
    } else if ((a == 2 && b == 6) || (a == 6 && b == 2)) { s = "EDBB_NAME_TITLE_AND_DESC_MIASMA"; }
    else if (a == 5 && b == 6) { s = "EDBB_NAME_TITLE_AND_DESC_TWILIGHT"; }
    else if (a == 6 && b == 5) { s = "EDBB_NAME_TITLE_AND_DESC_TWILIGHT"; }
    else if (isPair(a, b, 1, 5)) { s = "EDBB_NAME_TITLE_AND_DESC_NOVA"; }
    else if (isPair(a, b, 3, 5)) { s = "EDBB_NAME_TITLE_AND_DESC_PRISM"; }
    else if (isPair(a, b, 4, 5)) { s = "EDBB_NAME_TITLE_AND_DESC_RADIANCE"; }
    else if (isPair(a, b, 2, 5)) { s = "EDBB_NAME_TITLE_AND_DESC_MIST"; }
    else if (isPair(a, b, 2, 3)) { s = "EDBB_NAME_TITLE_AND_DESC_QUAGMIRE"; }
    else if (isPair(a, b, 3, 4)) { s = "EDBB_NAME_TITLE_AND_DESC_ERUPTION"; }
    else if (isPair(a, b, 1, 4)) { s = "EDBB_NAME_TITLE_AND_DESC_BLAST"; }
    else if (isPair(a, b, 1, 2)) { s = "EDBB_NAME_TITLE_AND_DESC_STEAM"; }
    else if (isPair(a, b, 1, 6)) { s = "EDBB_NAME_TITLE_AND_DESC_PYRE"; }
    else if (isPair(a, b, 1, 3)) { s = "EDBB_NAME_TITLE_AND_DESC_MAGMA"; }
    else if (isPair(a, b, 3, 6)) { s = "EDBB_NAME_TITLE_AND_DESC_OBSIDIAN"; }
    else if (isPair(a, b, 2, 4)) { s = "EDBB_NAME_TITLE_AND_DESC_TEMPEST"; }
    else if (isPair(a, b, 4, 6)) { s = "EDBB_NAME_TITLE_AND_DESC_CYCLONE"; }
    
    return s;
}
void UnitDetailUserUnitScene::skillDescriptionFrameClean_SkillUnitType()
{
    m_418 = false;
    cocos2d::CCNode* n = GameLayer::shared()->getLayer(m_398)->getChildByTag(0x753b);
    TouchObject* t = dynamic_cast<TouchObject*>(n);
    if (t && t->getSpriteBtn())
        t->getSpriteBtn()->changeSprite(1);
    GameLayer::shared()->clear(m_3a8);
}
BitmapLabel* UnitDetailUserUnitScene::setStatusBitmapLabel(int v)
{
    std::string s = CommonUtils::IntToString(v);
    BitmapLabel* l = GameUtils::getStatusBitmapLabel(s, 2);
    if (v)
        GameLayer::shared()->addChild(m_398, l);
    return l;
}
void* UnitDetailUserUnitScene::getNode(int id)
{
    return GameLayer::shared()->getNodeStatusReverse(id);
}
void UnitDetailUserUnitScene::setFriendIndex(int a0) { m_3f0 = a0; }
int UnitDetailUserUnitScene::isUnkownUnit(UnitStatusInfo* info) {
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
void* UnitDetailUserUnitScene::getSendUnitList() const { return m_338; }
void UnitDetailUserUnitScene::setSendUnitList(cocos2d::CCMutableArray<UserUnitInfo*>* l)
{
    m_338 = l;
}
