// UnitMixMainScene: functions in the order of the library
#include "UnitMixMainScene.hpp"
#include "BasePartyInfoList.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "CrashlyticsUtil.hpp"
#include "DefineMst.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeList.hpp"
#include "ExtraPassiveSkillMst.hpp"
#include "ExtraPassiveSkillMstList.hpp"
#include "FileLoader.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "ItemSphereEqpRequest.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "ParamList.hpp"
#include "ProgressBarEx.hpp"
#include "ScriptEngine.hpp"
#include "ScrlLayer.hpp"
#include "SoundPlayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "TouchObject.hpp"
#include "UnitExtMst.hpp"
#include "UnitExtMstList.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitOmniEvoMstList.hpp"
#include "UnitSkillLevelMstList.hpp"
#include "UnitSkillMst.hpp"
#include "UnitSkillMstList.hpp"
#include "UnitStatusInfo.hpp"
#include "UserInfo.hpp"
#include "UserPartyInfo.hpp"
#include "UserPartyInfoList.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitDbbInfoList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoBase.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitMixMainScene::UnitMixMainScene() : GameScene("UnitMixMainScene") {
    m_33c = false;
    m_34c = false;
    m_338 = 0;
    m_22c = 0;
    m_350 = nullptr;
    m_358 = 0;
    m_348 = 3;
    m_35c = false;
}
UnitMixMainScene::~UnitMixMainScene() {
    if (m_350) m_350->removeAllChildrenWithCleanup(true);
}
void UnitMixMainScene::initConnect() { m_170 &= 4294963199; }
void UnitMixMainScene::downloadFiles() { m_170 &= 4294959103; }
void UnitMixMainScene::loadFiles() { m_170 &= 4294950911; }
extern bool FUNC_UNIT_VIRTUALLY;
void UnitMixMainScene::initialize() {
    if (UserInfo::shared()->isTutoPlaying()) m_33c = true;
    m_230 |= 3;
    m_350 = cocos2d::CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource(std::string("unit_table.png")), 29);
    GameLayer::shared()->addChild(11, 0, m_350);
    m_340 = UserUnitInfoList::shared()->getObjectWithUserUnitID(UserState::shared()->getSelectUserUnitID());
    UserState::shared()->setUnitTypeID(m_340->getUnitTypeID());
    UserState::shared()->setIsMysteryFrogFuse(false);
    if (FUNC_UNIT_VIRTUALLY) m_358 = UserState::shared()->getUserUnitListEfPoint(m_340);
    cocos2d::CCString* base = cocos2d::CCString::createWithFormat("Base %s", m_340->getUnitID().c_str());
    CrashlyticsUtil::crashlyticsCustomLog(std::string("UnitMixMainScene::setElemUnit"), std::string(base->getCString()));
    setTickerMessage(std::string("UNIT_MIX_MAIN"));
    loadLayout("layout_unit_mix_main.csv");
    setBaseUnit();
    setElemUnit();
}
void UnitMixMainScene::setBaseUnit() {
    LayoutCache* lc = m_208->getObject(std::string("base_unit"));
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    setMagicCircle(m_350, std::string("base_unit"), 100);
    SuperAnimEx* anim = SuperAnimList::shared()->addAnime(11, CommonUtils::getLocalPath("ConvCircleAdd.sam"), x + w * 0.5f, y + h * 0.5f - 8.0f);
    anim->setScale(1.0f);
    EdgeAnime* edge = GameUtils::getUnitWaitAnime(11, m_340->getUnitID());
    edge->setPosition(lc->getX() + lc->getWidth() * 0.5f - 2.0f, lc->getY() + lc->getHeight() * 0.5f - 7.0f);
    edge->setZorder((int)edge->getAnimeY());
    EdgeAnimeList::shared()->addAnime(edge);
    setUnitStatus(12, std::string("base_unit"), m_340);
}
static inline void appendNo(std::string& s, int n)
{
    s += CommonUtils::IntToString(n);
}
void UnitMixMainScene::setElemUnit()
{
    for (unsigned int i = 0; i < 5; i++) {
        std::string key = "elem_unit";
        appendNo(key, i);
        setMagicCircle((cocos2d::CCSpriteBatchNode*)m_350, key, i + 0xc8);
        LayoutCache* lc = m_208->getObject(key);
        cocos2d::CCMutableArray<UserUnitInfo*>* units = UserState::shared()->getUserUnitList();
        UserUnitInfo* u = nullptr;
        if (i < units->count())
            u = units->getObjectAtIndex(i);
        if (u) {
            cocos2d::CCString* s = cocos2d::CCString::createWithFormat("Elem %d %s", i, u->getUnitID().c_str());
            CrashlyticsUtil::crashlyticsCustomLog(std::string("UnitMixMainScene::setElemUnit"), std::string(s->getCString()));
            EdgeAnime* anim = (EdgeAnime*)GameUtils::getUnitWaitAnime(11, u->getUnitID());
            float px = lc->getX() + lc->getWidth() * 0.5f - 2.0f;
            float py = lc->getY() + lc->getHeight() * 0.5f - 8.0f;
            anim->setPosition(px, py);
            anim->setZorder((int)anim->getAnimeY());
            EdgeAnimeList::shared()->addAnime(anim);
            setUnitStatus(13, key, u);
            setBbUp(key, u);
        }
    }
    bool b = m_34c;
    ScrlLayer* layer = GameLayer::shared()->getLayer(13);
    bool vis;
    if (b) {
        layer->setActive(true);
        GameLayer::shared()->getLayer(13)->setVisible(true);
        vis = false;
    } else {
        layer->setActive(false);
        GameLayer::shared()->getLayer(13)->setVisible(false);
        vis = true;
    }
    setBbUpVisible(vis);
}
static inline int restNeed(UnitMixMainScene* self) {
    return GameUtils::getRestUnitExp(self->m_340);
}
void UnitMixMainScene::setLayoutControl(LayoutControl* lc) {
    m_208->addObject(lc);
    float x = lc->getX();
    float y = lc->getY();
    float offY = GameLayer::getOffsetY() * 0.5f;
    std::string id = lc->getCustomID();
    y += offY;

    if (id.compare("base_change_btn") == 0) {
        std::string b1 = "sub_square2_btn1.png";
        cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
        std::string l1 = "base_change_btn_label1.png";
        cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
        std::string b2 = "sub_square2_btn2.png";
        cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
        std::string l2 = "base_change_btn_label2.png";
        cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource(l2);
        SpriteButton::initForChangeSprite(0xc, x, y, 10000001, t1, t2, t3, t4);
    }
    if (id.compare("status_btn") == 0) {
        std::string b1 = "sub_square2_btn1.png";
        cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
        std::string l1 = "status_display_btn_label1.png";
        cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
        std::string b2 = "sub_square2_btn2.png";
        cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
        std::string l2 = "status_display_btn_label2.png";
        cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource(l2);
        SpriteButton::initForChangeSprite(0xc, x, y, 10000002, t1, t2, t3, t4);
    }
    if (id.compare("ope_info_frame") == 0) {
        y += GameLayer::getOffsetY() * -1.5f;
        GameSprite* plate = GameSprite::init(CommonUtils::getTextureForResource("unit_common_plate.png"));
        plate->setPosition(x, y);
        GameLayer::shared()->addChild(0xb, plate);
        {
            std::string label = getText("UNIT_MIX_ZEL");
            GraphicUtils::drawEnclosedString(0xb, label.c_str(), x + 220.0f, y + 13.0f, 36.0f, 20.0f, getSystemColor("INFO_LABEL"), 4, 9, 1, false);
        }
        {
            cocos2d::_ccColor3B color = getSystemColor("WHITE_LABEL");
            std::string cost = "";
            if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_340, UserState::shared()->getUserUnitList())) {
                cost += "<color=" + getSystemColorStr("RED_LABEL") + ">";
            }
            cost += CommonUtils::IntToString(GameUtils::getMixGold(m_340, UserState::shared()->getUserUnitList()));
            if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_340, UserState::shared()->getUserUnitList())) {
                cost += "</color>";
            }
            StringLabelList* list = GraphicUtils::drawStringSingleLineFixLineSpace(0xb, cost.c_str(), x + 311.5f, y + 13.0f, color, 6, 9);
            setCacheStringLabelList("mix_info", "mix_price", list);
        }
        {
            cocos2d::_ccColor3B color = getSystemColor("INFO_LABEL");
            std::string label = getText("GET_EXP");
            StringLabelList* list = (StringLabelList*)GraphicUtils::drawEnclosedString(0xb, label.c_str(), x + 220.0f, y + 31.5f, 36.0f, 20.0f, color, 4, 9, 1, false);
            setCacheStringLabelList("mix_info", "mix_expcap", list);
            if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_340, UserState::shared()->getUserUnitList())) {
                list->setOpacity(0);
            }
        }
        {
            cocos2d::_ccColor3B color = getSystemColor("WHITE_LABEL");
            std::string mixExp = CommonUtils::IntToString(GameUtils::getMixExp(m_340, UserState::shared()->getUserUnitList()));
            StringLabelList* list = GraphicUtils::drawStringSingleLineFixLineSpace(0xb, mixExp.c_str(), x + 311.0f, y + 31.5f, color, 6, 9);
            setCacheStringLabelList("mix_info", "mix_exp", list);
            if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_340, UserState::shared()->getUserUnitList())) {
                list->setOpacity(0);
            }
        }
        {
            cocos2d::_ccColor3B color = getSystemColor("RED_LABEL");
            std::string label = getText("UNIT_MIX_ZEL_NG");
            StringLabelList* list = (StringLabelList*)GraphicUtils::drawEnclosedString(0xb, label.c_str(), x + 265.5f, y + 31.5f, 100.0f, 20.0f, color, 5, 9, 1, false);
            setCacheStringLabelList("mix_info", "mix_zelng", list);
            if (UserTeamInfo::shared()->getZel() >= GameUtils::getMixGold(m_340, UserState::shared()->getUserUnitList())) {
                list->setOpacity(0);
            }
        }
        {
            float bx = x + 109.0f;
            float by = y + 2.5f;
            std::string b1 = "sub_m_btn1.png";
            cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
            std::string l1 = "unit_mix_btn_label1.png";
            cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
            std::string b2 = "sub_m_btn2.png";
            cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
            std::string l2 = "unit_mix_btn_label2.png";
            cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource(l2);
            SpriteButton::initForChangeSprite(0xb, bx, by, 10000000, t1, t2, t3, t4);
        }

        int nextLv = -1;
        int addExp = -1;
        bool isMax = false;
        checkReachLevel(&nextLv, &addExp, &isMax);
        int lv = nextLv;
        int curLv = m_340->getUnitLv();

        if (lv != curLv) {
            int nowLv = m_340->getUnitLv();
            std::string s = getText("LV_CAP") + CommonUtils::IntToString(nowLv) + " → ";
            if (isMax) {
                s = s + getText("LV_CAP_MAX");
            } else {
                s = s + getText("LV_CAP") + CommonUtils::IntToString(lv);
            }
            GraphicUtils::drawString(0xb, s.c_str(), x + 5.0f, y + 4.0f, getSystemColor("INFO_LABEL"), 1, 10);
        } else if (isMax) {
            std::string s = getText("LV_CAP_MAX");
            GraphicUtils::drawString(0xb, s.c_str(), x + 5.0f, y + 4.0f, getSystemColor("INFO_LABEL"), 1, 10);
        } else {
            int nowLv = m_340->getUnitLv();
            std::string s = getText("LV_CAP") + CommonUtils::IntToString(nowLv);
            GraphicUtils::drawString(0xb, s.c_str(), x + 5.0f, y + 4.0f, getSystemColor("INFO_LABEL"), 1, 10);
        }

        ProgressBarEx* bar = new ProgressBarEx();
        bar->autorelease();
        switch (lv != curLv) {
        case false: {
            bar->setBase(BaseScene::getTextureForResource("unit_mix_bar_base.png"));
            cocos2d::CCTexture2D* tex = BaseScene::getTextureForResource("unit_mix_bar_gauge.png");
            bar->setBar(tex);
            bar->setPosition(x + 2.0f, y + 17.0f);
            bar->setBarOffset(0.0f, 0.0f);
            bar->addLayer(0xb);
            float per = GameUtils::getRestUnitExpPer(m_340);
            if (per >= 100.0f) per = 100.0f;
            else if (per > 94.0f) per = 94.0f;
            bar->setPercent(per);
            int need = GameUtils::getNeedUnitExp(m_340->getUnitID(), m_340->getUnitLv() + 1);
            if (need > 0 && GameUtils::getMixExp(m_340, UserState::shared()->getUserUnitList()) > 0) {
                int cur = m_340->getExp();
                int exp = addExp + cur;
                float per2 = CommonUtils::getPercent(need, exp);
                if (per2 >= 100.0f) per2 = 100.0f;
                else if (per2 > 95.0f) per2 = 95.0f;
                cocos2d::CCSize size = tex->getContentSize();
                float w = size.width;
                float px = per * w / 100.0f;
                float pw = (per2 - per) * w / 100.0f;
                float h = size.height;
                GameSprite* g = GameSprite::init(BaseScene::getTextureForResource("unit_mix_bar_gauge2.png"), cocos2d::CCRect(px, 0.0f, pw, h));
                g->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
                g->setPosition(x + 2.0f + px, y + 17.0f);
                GameLayer::shared()->addChild(0xb, g);
                GameSprite* g2 = GameSprite::init(BaseScene::getTextureForResource("unit_mix_bar_gauge3.png"), cocos2d::CCRect(px, 0.0f, pw, h));
                g2->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
                g2->setPosition(x + 2.0f + px, y + 17.0f);
                GameLayer::shared()->addChild(0xb, g2);
                GameUtils::setAnimeFlashing(g2, getStopAnimeList(), getFlashAnimeList(), false);
            }
            break;
        }
        case true: {
            bar->setBase(BaseScene::getTextureForResource("unit_mix_bar_base.png"));
            cocos2d::CCTexture2D* tex = BaseScene::getTextureForResource("unit_mix_bar_gauge.png");
            bar->setBar(tex);
            bar->setPosition(x + 2.0f, y + 17.0f);
            bar->setBarOffset(0.0f, 0.0f);
            bar->addLayer(0xb);
            bar->setPercent(0.0f);
            cocos2d::CCSize size = tex->getContentSize();
            float h = size.height;
            if (isMax) {
                float w = size.width;
                float px = 0.0f;
                GameSprite* g = GameSprite::init(BaseScene::getTextureForResource("unit_mix_bar_gauge2.png"), cocos2d::CCRect(px, 0.0f, w, h));
                g->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
                g->setPosition(x + 2.0f + px, y + 17.0f);
                GameLayer::shared()->addChild(0xb, g);
                GameSprite* g2 = GameSprite::init(BaseScene::getTextureForResource("unit_mix_bar_gauge3.png"), cocos2d::CCRect(px, 0.0f, w, h));
                g2->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
                g2->setPosition(x + 2.0f + px, y + 17.0f);
                GameLayer::shared()->addChild(0xb, g2);
                GameUtils::setAnimeFlashing(g2, getStopAnimeList(), getFlashAnimeList(), false);
            } else {
                float need = GameUtils::getNeedUnitExp(m_340->getUnitID(), lv + 1);
                float w = CommonUtils::getPercent(need, addExp) * size.width / 100.0f;
                float px = 0.0f;
                GameSprite* g = GameSprite::init(BaseScene::getTextureForResource("unit_mix_bar_gauge2.png"), cocos2d::CCRect(px, 0.0f, w, h));
                g->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
                g->setPosition(x + 2.0f + px, y + 17.0f);
                GameLayer::shared()->addChild(0xb, g);
                GameSprite* g2 = GameSprite::init(BaseScene::getTextureForResource("unit_mix_bar_gauge3.png"), cocos2d::CCRect(px, 0.0f, w, h));
                g2->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
                g2->setPosition(x + 2.0f + px, y + 17.0f);
                GameLayer::shared()->addChild(0xb, g2);
                GameUtils::setAnimeFlashing(g2, getStopAnimeList(), getFlashAnimeList(), false);
            }
            break;
        }
        }

        std::string head = "";
        std::string rest = "";
        if (isMax) {
            head = getText("NEXT_LV_REST_NEO") + " ";
            rest = "----";
        } else {
            int need;
            if (lv != curLv) {
                need = GameUtils::getNeedUnitExp(m_340->getUnitID(), lv + 1);
                need -= addExp;
            } else {
                need = restNeed(this);
                need -= addExp;
            }
            head = getText("NEXT_LV_REST_NEO") + " ";
            rest = CommonUtils::IntToString(need);
        }
        StringLabelList* list = GraphicUtils::drawString(0xb, rest.c_str(), x + 104.5f, y + 30.0f, getSystemColor("WHITE_LABEL"), 3, 10);
        int w = list->getStringWidth();
        GraphicUtils::drawString(0xb, head, x + 104.5f - w, y + 30.0f, getSystemColor("INFO_LABEL"), 3, 10);
    }
}
int UnitMixMainScene::getMixPrice() {
    return GameUtils::getMixGold(m_340, UserState::shared()->getUserUnitList());
}
int UnitMixMainScene::getMixExp() {
    return GameUtils::getMixExp(m_340, UserState::shared()->getUserUnitList());
}
void UnitMixMainScene::checkReachLevel(int* a, int* b, bool* c) {
    if (mixUnitTypeChangeCheck()) {
        *a = 1;
        *b = 0;
        *c = false;
        return;
    }
    bool flag = false; int rest = 0; int need = 0; int lv = 0; int exp = 0;
    exp = GameUtils::getMixExp(m_340, UserState::shared()->getUserUnitList());
    lv = m_340->getUnitLv();
    need = GameUtils::getRestUnitExp(m_340);
    rest = need;
    while (true) {
        if (need < 0 || rest < 0) { flag = true; exp = -1; break; }
        int d = exp - need; if (d < 0) break; exp = d; lv++;
        rest = need; need = GameUtils::getNeedUnitExp(m_340->getUnitID(), lv + 1);
        if (need < 0) flag = true; else rest = need;
    }
    *a = lv;
    *b = exp;
    *c = flag;
}
void UnitMixMainScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    ScriptEngine::shared()->setGameScene(this);
    setLongTouchEnable(true);
    setFooter();
    slideInFooter();
    GameUtils::resetAnimeFlashing(getStopAnimeList(), getFlashAnimeList());
    SuperAnimList::shared()->visible();
    setBgDLCAnimeVisible(FileLoader::shared()->getConnectStartFlag());
    bool vis = m_34c;
    ScrlLayer* layer = GameLayer::shared()->getLayer(0xd);
    if (vis) {
        layer->setActive(true);
        GameLayer::shared()->getLayer(0xd)->setVisible(true);
    } else {
        layer->setActive(false);
        GameLayer::shared()->getLayer(0xd)->setVisible(false);
    }
    if (m_35c) {
        setInitMask();
        m_178 |= 4;
        changeStepScene(0x83);
    }
    if (m_170 & 1)
        return;
    GameLayer::shared()->clearWork();
    slideInHeader();
    slideInFooter();
}
void UnitMixMainScene::setInitMask()
{
    cocos2d::_ccColor3B c = {0, 0, 0};
    GraphicUtils::fillRect(0x43, 0.0f, 0.0f, 320.0f, 480.0f, c);
}
void UnitMixMainScene::onSceneInvisible()
{
    if (m_35c) {
        GameLayer::shared()->clear(0x15);
        GameLayer::shared()->clear(0x43);
    }
    setBbStop();
    GameScene::onSceneInvisible();
    SuperAnimList::shared()->removeAllNonCharAnime();
}
void UnitMixMainScene::delInitMask()
{
    GameLayer::shared()->clear(0x15);
    GameLayer::shared()->clear(0x43);
}
void UnitMixMainScene::setBbStop()
{
    for (unsigned int i = 0; i < 5; i++) {
        cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
        if (i < list->count()) {
            UserUnitInfo* u = list->getObjectAtIndex(i);
            if (u) {
                std::string key1 = ("bbup" + u->getUserUnitID()) + "key";
                std::string key2 = "bbup" + u->getUserUnitID();
                GameSprite* s = getCacheSprite(key1, key2);
                if (s)
                    s->stopAllActions();
            }
        }
    }
}
void UnitMixMainScene::initSubHeader()
{
    setSubHeader(getText("UNIT_MIX"));
}
void UnitMixMainScene::updateEvent()
{
    if (m_33c)
        ScriptEngine::shared()->process();
    if (m_338 == 1) {
        bool ok = mixUnitRareCheck();
        if (!ok)
            ok = mixUnitStatusUpCheck();
        if (!ok)
            ok = mixUnitDoubleSphereCheck();
        if (ok) {
            GameScene::playOkSe();
            setMixUnitConfirm();
        } else {
            m_338 = 2;
        }
    }
    if (m_338 == 2) {
        if (FUNC_UNIT_VIRTUALLY && GameUtils::feUnitCheck(m_340, false)) {
            if (!GameUtils::mixFeBpCheck(m_340, m_358, true))
                changeConfirmScene(0xd, getText("UNIT_MIX_CONFIRM_FE_OVER"));
            else
                m_338 = 3;
        } else {
            if (mixBBUpCheck())
                changeConfirmScene(0xc, getText("UNIT_MIX_CONFIRM_BBUP_OVER"));
            else
                m_338 = 3;
        }
    }
    if (m_338 == 3) {
        if (mixUnitAddExSkill())
            changeConfirmScene(9, getText("UNIT_MIX_CONFIRM_ELEM_EXTRA"));
        else
            m_338 = 4;
    }
    if (m_338 == 4) {
        if (mixOverRideExSkill())
            changeConfirmScene(0xa, getText("UNIT_MIX_CONFIRM_BASE_EXTRA_OVERRIDE"));
        else
            m_338 = 5;
    }
    if (m_338 == 5) {
        if (mixAbsorbExSkill())
            changeConfirmScene(0xb, getText("UNIT_MIX_CONFIRM_ELEM_EXTRA_ABSORB"));
        else
            m_338 = 6;
    }
    if (m_338 == 6) {
        if (sellUnitNaviCheck())
            changeConfirmScene(8, getText("NAVI_UNIT_MIX_ELEM_CONFIRM_TITLE"), getText("NAVI_UNIT_MIX_ELEM_CONFIRM"), true);
        else
            m_338 = 7;
    }
    if (m_338 == 7) {
        SoundPlayer::shared()->playLocalSe("bf309_se_union_act.mp3");
        if (removeSphereCheck())
            removeEqpSphere();
        UserState::shared()->setUserUnitExSkillID(m_340->getExtraPassiveSkillID2());
        changeSceneWithSceneID(0x86);
    }
}
bool UnitMixMainScene::mixUnitRareCheck()
{
    for (unsigned int i = 0; i < UserState::shared()->getUserUnitList()->count(); i++) {
        UserUnitInfo* u = UserState::shared()->getUserUnitList()->getObjectAtIndex(i);
        UnitMst* m = UnitMstList::shared()->getObject(u->getUnitID());
        if (!m)
            return false;
        if (m->getRare() < m_348)
            continue;
        if (m->getKind() == 1)
            continue;
        return true;
    }
    return false;
}
bool UnitMixMainScene::mixUnitStatusUpCheck() {
    for (unsigned int i = 0; i < ((cocos2d::CCMutableArray<UserUnitInfo*>*)UserState::shared()->getUserUnitList())->count(); i++) {
        UserUnitInfo* u = ((cocos2d::CCMutableArray<UserUnitInfo*>*)UserState::shared()->getUserUnitList())->getObjectAtIndex(i);
        if (u->getExtHp() || u->getExtAtk() || u->getExtDef() || u->getExtHeal()) {
            return true;
        }
    }
    return false;
}
bool UnitMixMainScene::mixUnitDoubleSphereCheck()
{
    for (unsigned int i = 0; i < UserState::shared()->getUserUnitList()->count(); i++) {
        UserUnitInfo* u = UserState::shared()->getUserUnitList()->getObjectAtIndex(i);
        bool ne;
        {
            std::string s = u->getEquipItemFrameID2();
            ne = s != "-1";
        }
        if (ne)
            return true;
    }
    return false;
}
void UnitMixMainScene::setMixUnitConfirm()
{
    if (mixUnitTypeChangeCheck()) {
        std::string id = getUnitTypeChangeConfirmTextID();
        changeConfirmScene(14, getText(id));
        return;
    }
    if (!mixUnitRareCheck()) {
        bool su = mixUnitStatusUpCheck();
        bool ds = mixUnitDoubleSphereCheck();
        if (su) {
            if (ds)
                changeConfirmScene(6, getText("UNIT_MIX_CONFIRM_STATUS_SPHERE"));
            else
                changeConfirmScene(2, getText("UNIT_MIX_CONFIRM_STATUS"));
        } else if (ds) {
            changeConfirmScene(3, getText("UNIT_MIX_CONFIRM_SPHERE"));
        }
    } else if (mixUnitDbbFusedCheck()) {
        ParamList::shared()->setValue("rare", m_348);
        changeConfirmScene(7, getText("UNIT_MIX_CONFIRM_RARE_DBB_FUSED"));
    } else {
        if (mixUnitStatusUpCheck() && mixUnitDoubleSphereCheck()) {
            ParamList::shared()->setValue("rare", m_348);
            changeConfirmScene(7, getText("UNIT_MIX_CONFIRM_RARE_STATUS_SPHERE"));
        } else if (mixUnitStatusUpCheck()) {
            ParamList::shared()->setValue("rare", m_348);
            changeConfirmScene(4, getText("UNIT_MIX_CONFIRM_RARE_STATUS"));
        } else if (mixUnitDoubleSphereCheck()) {
            ParamList::shared()->setValue("rare", m_348);
            changeConfirmScene(5, getText("UNIT_MIX_CONFIRM_RARE_SPHERE"));
        } else {
            ParamList::shared()->setValue("rare", m_348);
            changeConfirmScene(1, getText("UNIT_MIX_CONFIRM_RARE"));
        }
    }
}
bool UnitMixMainScene::mixBBUpCheck()
{
    bool extra = m_340->isHaveExtraSkill();
    int maxLv = UnitSkillLevelMstList::shared()->getMaxLevel(m_340->getSkillID());
    int lv = m_340->getSkillLv();
    if (extra) {
        maxLv = UnitSkillLevelMstList::shared()->getMaxLevel(m_340->getExtraSkillID());
        lv = m_340->getExtraSkillLv();
    }
    int total = lv;
    for (unsigned int i = 0; i < UserState::shared()->getUserUnitList()->count(); i++) {
        UserUnitInfo* u = UserState::shared()->getUserUnitList()->getObjectAtIndex(i);
        if (!u) continue;
        if (GameUtils::isBbUp((UserUnitInfo*)m_340, u) != 2) continue;
        UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
        int sum = mst->getSkillUpAdjust() + total;
        bool bad = total > 9;
        if (sum < 10) bad = true;
        if (extra) bad = true;
        total = sum;
        if (bad) continue;
        UnitMst* m2 = UnitMstList::shared()->getObject(m_340->getUnitID());
        bool flag;
        {
        std::string e1 = m2->getExtraSkillID();
        if (e1.length() == 0) flag = true;
        else { std::string e2 = m2->getExtraSkillID(); flag = e2.length() == 1 && e2[0] == '0'; }
        }
        total = sum + !flag;
    }
    bool over = total > maxLv;
    if (!extra && over) {
        UnitMst* m = UnitMstList::shared()->getObject(m_340->getUnitID());
        if (m) {
        bool flag = false;
        {
        std::string e1 = m->getExtraSkillID();
        if (e1.length() == 0) {
            flag = true;
        } else {
            std::string e2 = m->getExtraSkillID();
            if (e2.length() == 1 && e2[0] == '0') flag = true;
        }
        }
        bool ok = total - 10 > maxLv;
        if (flag) ok = true;
        if (ok) return true;
        }
        return false;
    }
    return over;
}
bool UnitMixMainScene::mixUnitAddExSkill()
{
    for (unsigned int i = 0; i < UserState::shared()->getUserUnitList()->count(); i++) {
        UserUnitInfo* u = UserState::shared()->getUserUnitList()->getObjectAtIndex(i);
        bool flag;
        {
            std::string s1 = u->getExtraPassiveSkillID2();
            if (s1.empty()) {
                flag = false;
            } else {
                std::string s2 = u->getExtraPassiveSkillID2();
                flag = s2 != "0";
            }
        }
        if (flag)
            return true;
    }
    return false;
}
bool UnitMixMainScene::mixOverRideExSkill()
{
    for (unsigned int i = 0; i < UserState::shared()->getUserUnitList()->count(); i++) {
        UserUnitInfo* u = UserState::shared()->getUserUnitList()->getObjectAtIndex(i);
        bool flag;
        {
            std::string s1 = u->getAddExtraPassiveSkillID();
            if (s1.empty()) {
                flag = false;
            } else {
                std::string s2 = u->getAddExtraPassiveSkillID();
                flag = s2 != "0";
            }
        }
        if (flag) {
        bool flag2;
        {
            std::string s1 = m_340->getExtraPassiveSkillID2();
            if (s1.empty()) {
                flag2 = false;
            } else {
                std::string s2 = m_340->getExtraPassiveSkillID2();
                flag2 = s2 != "0";
            }
        }
        flag = flag2;
        }
        if (flag)
            return true;
    }
    return false;
}
bool UnitMixMainScene::mixAbsorbExSkill()
{
    for (unsigned int i = 0; i < UserState::shared()->getUserUnitList()->count(); i++) {
        UserUnitInfo* u = UserState::shared()->getUserUnitList()->getObjectAtIndex(i);
        bool ok = !m_340->getExtraPassiveSkillID2().empty() || m_340->getExtraPassiveSkillID2() != "0";
        if (!ok)
            continue;
        if (UnitExtMstList::shared()->isExtraSkillAbsUnit(u->getUnitID()))
            return true;
    }
    return false;
}
bool UnitMixMainScene::sellUnitNaviCheck()
{
    if (UserState::shared()->getUserUnitList()->count() == 0)
        return false;
    size_t i = 0;
    do {
        cocos2d::CCMutableArray<UserUnitInfo*>* l = UserState::shared()->getUserUnitList();
        UserUnitInfo* u = i < l->count() ? l->begin()[i] : nullptr;
        int ct = UnitMstList::shared()->getObject(u->getUnitID())->getCautionType();
        if (ct == 1)
            return true;
    } while (++i < UserState::shared()->getUserUnitList()->count());
    return false;
}
bool UnitMixMainScene::removeSphereCheck()
{
    bool ret = false;
    for (unsigned int i = 0; i < UserState::shared()->getUserUnitList()->count(); i++) {
        UserUnitInfo* u = UserState::shared()->getUserUnitList()->getObjectAtIndex(i);
        UnitExtMst* first = UnitExtMstList::shared()->getObject(u->getUnitID());
        if (!first) continue;
        UnitExtMst* ext = UnitExtMstList::shared()->getObject(u->getUnitID());
        if (!ext->isExtraSkillFlgAbsUnit()) continue;
        {
            std::string p = m_340->getExtraPassiveSkillID();
            if (p.length() != 0) {
                ExtraPassiveSkillMst* m = ExtraPassiveSkillMstList::shared()->getObject(p);
                if (m) {
                    std::vector<int> ids = m->getProcessIDList();
                    for (size_t j = 0; ids.size() > j; j++) {
                        ret |= (ids[j] == 99);
                    }
                }
            }
        }
        {
            std::string p = m_340->getExtraPassiveSkillID2();
            if (p.length() != 0) {
                ExtraPassiveSkillMst* m = ExtraPassiveSkillMstList::shared()->getObject(p);
                if (m) {
                    std::vector<int> ids = m->getProcessIDList();
                    for (size_t j = 0; ids.size() > j; j++) {
                        ret |= (ids[j] == 99);
                    }
                }
            }
        }
    }
    return ret;
}
void UnitMixMainScene::removeEqpSphere()
{
    m_340->removeEquip();
    m_340->changeEquipItem();
    UserUnitInfo* n = new UserUnitInfo();
    n->setUserUnitID(m_340->getUserUnitID());
    n->setEquipItemFrameID(m_340->getEquipItemFrameID());
    n->setEquipItemID(m_340->getEquipItemID());
    n->setEquipItemFrameID2(m_340->getEquipItemFrameID2());
    n->setEquipItemID2(m_340->getEquipItemID2());
    UserState::shared()->addChgUserUnitInfoList(n);
    ItemSphereEqpRequest* r = new ItemSphereEqpRequest();
    accessPhp(r);
}
bool UnitMixMainScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchBegan(t, e);
    if (m_33c) {
        ScriptEngine::shared()->touchBegan(t, e);
        return true;
    }
    if (isTouchObject(-2000, t)) {
        setBbStop();
        UserState::shared()->removeAllUserUnitList();
        m_230 |= 1;
        playCancelSe();
        changeStepScene(0x82);
        return true;
    }
    if (isTouchObject(10000001, t)) {
        m_230 |= 1;
        playOkSe();
        UserState::shared()->removeDopingUserUnitList();
        if (UserState::shared()->getUserUnitList()->count() >= 6)
            UserState::shared()->removeAllUserUnitList();
        changeStepScene(0x82);
        return true;
    }
    if (isTouchObject(10000002, t)) {
        if (UserState::shared()->getUserUnitList()->count() != 0) {
            playOkSe();
            changeStatusLayer();
        }
        return true;
    }
    if (isTouchObject(10000000, t)) {
        if (isMix()) {
            if (mixStatusUpCheck())
                changeNoticeScene(201, getText("UNIT_MIX_NOT_STATUS"), true, -1);
            else
                m_338 = 1;
        } else {
            playOkSe();
        }
    }
    return true;
}
void UnitMixMainScene::clearElemUnitMaxMix()
{
    if (UserState::shared()->getUserUnitList()->count() >= 6)
        UserState::shared()->removeAllUserUnitList();
}
__attribute__((noinline)) void UnitMixMainScene::changeStatusLayer()
{
    bool on = m_34c == false;
    m_34c = on;
    GameLayer::shared()->getLayer(13)->setActive(on);
    GameLayer::shared()->getLayer(13)->setVisible(m_34c);
    setBbUpVisible(m_34c == false);
}
static inline bool isRealSkillId(const std::string& s)
{
    return s.length() != 1 || s[0] != '0';
}
static inline UserUnitInfo* unitAt(cocos2d::CCMutableArray<UserUnitInfo*>* l, size_t i)
{
    return i < l->count() ? l->begin()[i] : nullptr;
}
bool UnitMixMainScene::isMix()
{
    if (!GameUtils::getMixExp(static_cast<UserUnitInfo*>(m_340), UserState::shared()->getUserUnitList())) {
        changeNoticeScene(201, getText("UNIT_MIX_NOT_SELECT"), true, -1);
        return false;
    }
    int zel = UserTeamInfo::shared()->getZel();
    if (zel < GameUtils::getMixGold(static_cast<UserUnitInfo*>(m_340), UserState::shared()->getUserUnitList())) {
        changeNoticeScene(201, getText("UNIT_MIX_SHORTAGE_PRICE"), true, -1);
        return false;
    }
    UnitMst* mst = UnitMstList::shared()->getObject(m_340->getUnitID());
    if (!mst) return false;
    UnitSkillMst* skill = UnitSkillMstList::shared()->getObject(m_340->getSkillID());
    if (!skill) return false;
    int maxLevel = UnitSkillLevelMstList::shared()->getMaxLevel(skill->getSkillID());
    int extra;
    {
        std::string e1 = m_340->getExtraSkillID();
        extra = e1.length() != 0 && isRealSkillId(m_340->getExtraSkillID());
    }
    if (extra) {
        maxLevel = UnitSkillLevelMstList::shared()->getMaxLevel(m_340->getExtraSkillID());
        if (m_340->getUnitLv() == mst->getMaxLv() && m_340->getExtraSkillLv() == maxLevel) {
            bool check;
            {
                std::string frame = m_340->getEquipItemFrameID2();
                check = frame != "-1";
            }
            if (check && mixStatusUpCheck()) {
                changeNoticeScene(201, getText("UNIT_MIX_NOT_STATUS"), true, -1);
                return false;
            }
        }
    } else {
        if (m_340->getUnitLv() == mst->getMaxLv() && m_340->getSkillLv() == maxLevel) {
            bool check;
            {
                std::string frame = m_340->getEquipItemFrameID2();
                check = frame != "-1";
            }
            if (check && mixStatusUpCheck()) {
                changeNoticeScene(201, getText("UNIT_MIX_NOT_STATUS"), true, -1);
                return false;
            }
        }
    }
    if (doubleSphereCheck()) {
        if (!FUNC_UNIT_VIRTUALLY || !GameUtils::feUnitCheck(static_cast<UserUnitInfo*>(m_340), true)) {
            changeNoticeScene(201, getText("UNIT_MIX_NOT_SPHERE"), true, -1);
        }
    }
    std::vector<std::string> eggs = CommonUtils::split(DefineMst::shared()->getEggUnit(), ",");
    int multi = 0;
    for (int i = 0; i < UserState::shared()->getUserUnitList()->count(); i++) {
        UserUnitInfo* unit = unitAt(UserState::shared()->getUserUnitList(), i);
        if (!unit) return false;
        UnitMst* um = UnitMstList::shared()->getObject(unit->getUnitID());
        if (!um) return false;
        for (size_t k = 0; eggs.size() > k; k++) {
            if (eggs[k] == um->getUnitID()) {
                if (multi >= 1) {
                    changeNoticeScene(201, getText("UNIT_MIX_NO_MULTI_TYPE"), true, -1);
                    return false;
                }
                if (m_340->getUnitTypeID() == unit->getUnitTypeID()) {
                    changeNoticeScene(201, getText("UNIT_MIX_NO_SAME_TYPE"), true, -1);
                    return false;
                }
                multi++;
                break;
            }
        }
    }
    return true;
}
class UnitOmniEvoMst {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12();
    virtual int getMaxImpHPIncrement() const;
    virtual void s14();
    virtual int getMaxImpATKIncrement() const;
    virtual void s16();
    virtual int getMaxImpDEFIncrement() const;
    virtual void s18();
    virtual int getMaxImpRECIncrement() const;
};
static inline void addValue(int& total, int value) { total += value; }
bool UnitMixMainScene::mixStatusUpCheck()
{
    bool result = true;
    int hp = m_340->getExtHp();
    int atk = m_340->getExtAtk();
    int def = m_340->getExtDef();
    int heal = m_340->getExtHeal();
    int s0 = 0;
    int s1 = 0;
    int s2 = 0;
    int s3 = 0;
    UnitMst* mst = UnitMstList::shared()->getObject(m_340->getUnitID());
    if (mst) {
        std::vector<std::string> v1 = CommonUtils::parseList(mst->getParamMax(), ":");
        int p0 = CommonUtils::StrToInt(v1[0]);
        int p1 = CommonUtils::StrToInt(v1[1]);
        int p2 = CommonUtils::StrToInt(v1[2]);
        int p3 = CommonUtils::StrToInt(v1[3]);
        if (mst->getRare() == 8 && m_340->getOmniLevel() >= 1) {
            UnitOmniEvoMst* evo = (UnitOmniEvoMst*)UnitOmniEvoMstList::shared()->getObject(mst->getCost(), m_340->getOmniLevel());
            if (evo) {
                p0 += evo->getMaxImpHPIncrement();
                p1 += evo->getMaxImpATKIncrement();
                p2 += evo->getMaxImpDEFIncrement();
                p3 += evo->getMaxImpRECIncrement();
            }
        }
        cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
        for (unsigned int i = 0; i < list->count(); i++) {
            UserUnitInfo* u = list->getObjectAtIndex(i);
            if (!UnitExtMstList::shared()->getObject(u->getUnitID())) continue;
            std::string up = UnitExtMstList::shared()->getObject(u->getUnitID())->getParamUpExt();
            int q0, q1, q2, q3;
            {
                std::vector<std::string> v2 = CommonUtils::parseList(up, ":");
                q0 = CommonUtils::StrToInt(v2[0]);
                q1 = CommonUtils::StrToInt(v2[1]);
                q2 = CommonUtils::StrToInt(v2[2]);
                q3 = CommonUtils::StrToInt(v2[3]);
            }
            addValue(s0, q0);
            addValue(s1, q1);
            addValue(s2, q2);
            addValue(s3, q3);
        }
        if (hp + s0 > p0 || atk + s1 > p1 || def + s2 > p2 || heal + s3 > p3) {
            result = !mixStatusLimitOverCheck(static_cast<UserUnitInfo*>(m_340), s0, s1, s2, s3);
        } else {
            result = false;
        }
    }
    return result;
}
void UnitMixMainScene::touchLong(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    if (m_33c)
        return;
    GameScene::touchLong(t, e);
    if (isTouchObject(100, t)) {
        playOkSe();
        m_35c = true;
        UnitStatusInfo* s = new UnitStatusInfo((UserUnitInfo*)m_340, false, false, false);
        pushUnitDetailScene(s, 0x10, 0x11);
    }
    for (int i = 0; i < 5; i++) {
        UserUnitInfo* u = UserState::shared()->getUserUnitList()->getObjectAtIndex(i);
        if (u && isTouchObject(200 + i, t)) {
            playOkSe();
            UnitStatusInfo* s = new UnitStatusInfo(u, false);
            pushUnitDetailScene(s, 0x10, 1);
            break;
        }
    }
}
void* UnitMixMainScene::getElemUnit(int i)
{
    cocos2d::CCMutableArray<UserUnitInfo*>* l = UserState::shared()->getUserUnitList();
    if ((unsigned int)i < l->count()) return l->getObjectAtIndex(i);
    return nullptr;
}
void UnitMixMainScene::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchEnded(t, e);
    if (m_33c) return;
    if (isTouchObject(0xc8, t) || isTouchObject(0xc9, t) || isTouchObject(0xca, t) || isTouchObject(0xcb, t) || isTouchObject(0xcc, t)) {
        playOkSe();
        SuperAnimList::shared()->pause();
        UserState::shared()->setMenuMode(2);
        changeSceneWithSceneID(0x84);
    }
}
void UnitMixMainScene::confirmAnswerYes(int v)
{
    switch (v) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        m_338 = 2;
        break;
    case 8:
        m_338 = 7;
        break;
    case 9:
        m_338 = 4;
        break;
    case 10:
        m_338 = 5;
        break;
    case 11:
        m_338 = 6;
        break;
    case 12: case 13:
        m_338 = 3;
        break;
    case 14:
        UserState::shared()->setIsMysteryFrogFuse(true);
        m_338 = 7;
        break;
    default:
        break;
    }
}
void UnitMixMainScene::confirmAnswerNo(int v)
{
    int k = v - 1;
    if ((unsigned int)k < 14) m_338 = 0;
}
std::string UnitMixMainScene::getUnitKey(int i)
{
    std::string r = "elem_unit";
    r += CommonUtils::IntToString(i);
    return r;
}
void UnitMixMainScene::setMagicCircle(cocos2d::CCSpriteBatchNode* batch, std::string key, int n)
{
    LayoutCache* lc = m_208->getObject(key);
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    GameSprite* s = new GameSprite();
    s->initWithTexture(batch->getTexture());
    s->setPosition(x + w * 0.5f, y + h * 0.5f);
    s->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
    batch->addChild(s);
    TouchObject::setTouchPoint(11, x, y - h * 0.5f, w, h + h * 0.5f, n);
}
static inline GameSprite* makeStatusLabel(CCSpriteBatchNode* batch, CCRect rect)
{
    GameSprite* s = new GameSprite();
    s->initWithTexture(batch->getTexture(), rect);
    s->setAnchorPoint(CCPoint(0.0f, 1.0f));
    batch->addChild(s);
    return s;
}
static inline CCPoint getMarkSize(std::string name)
{
    CCPoint size;
    name.append(".png");
    size.x = BaseScene::getTextureForLocal(name)->getPixelsWide() / 2;
    size.y = BaseScene::getTextureForLocal(name)->getPixelsHigh() / 2;
    return size;
}
void UnitMixMainScene::setUnitStatus(int layer, std::string key, UserUnitInfo* unit)
{
    LayoutCache* cache = m_208->getObject(key);
    float x = cache->getX();
    float y = cache->getY();
    float w = cache->getWidth();
    float h = cache->getHeight();
    if (unit) unit->updateUnitStatusInfo();
    UserPartyInfo* party = (UserPartyInfo*)UserPartyInfoList::shared()->getObjectWithUserUnitID(unit->getUserUnitID());
    UnitMst* mst = UnitMstList::shared()->getObject(unit->getUnitID());
    if (!mst) return;

    CCSpriteBatchNode* markBatch = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("attribute_mark.png"), 29);
    GameLayer::shared()->addChild(layer, 0x3f2, markBatch);

    std::string lvStr = CommonUtils::IntToString(unit->getUnitLv());
    std::string hpStr = CommonUtils::LongLongToString((long long)unit->getTotalHp());
    std::string atkStr = CommonUtils::LongLongToString((long long)unit->getTotalAtk());
    std::string defStr = CommonUtils::LongLongToString((long long)unit->getTotalDef());
    std::string costStr = CommonUtils::IntToString(mst->getCost());
    std::string healStr = CommonUtils::LongLongToString(unit->getTotalHeal());

    int lvW = fontHalfLen(lvStr, 11);
    int atkW = fontHalfLen(atkStr, 11);
    int col1 = lvW > atkW ? lvW : atkW;
    int hpW = fontHalfLen(hpStr, 11);
    int defW = fontHalfLen(defStr, 11);
    int col2 = hpW > defW ? hpW : defW;
    int x3 = col1 + 0x2b + col2 + 3 + 2.0f;
    int text4 = x3 + 17 + 2.0f;
    int text3 = x3 + 31;
    int costW = fontHalfLen(costStr, 11);
    int x2 = col1 + 26;
    int healW = fontHalfLen(healStr, 11);
    int right = costW + 14 > healW ? costW + text3 : healW + text4;
    int width = right + 6 + 3.0f;

    float cx = x + w * 0.5f;
    int px = cx - width / 2;
    if (px <= 8) px = 8;
    float cy = y + h * 0.5f;
    if (px + width > 320) px = 320 - width;
    int py = cy - 2.0f;

    GameUtils::setStatusFrame(layer, px, py, width, 3, 0x3e8);

    CCSpriteBatchNode* batch = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("status_char_short.png"), 29);
    GameLayer::shared()->addChild(layer, 0x3e9, batch);

    GameSprite* lvIcon = makeStatusLabel(batch, CCRect(0, 0, 14, 15));
    GameSprite* hpIcon = makeStatusLabel(batch, CCRect(0, 15, 14, 15));
    GameSprite* atkIcon = makeStatusLabel(batch, CCRect(0, 30, 14, 15));
    GameSprite* defIcon = makeStatusLabel(batch, CCRect(0, 45, 14, 15));
    GameSprite* costIcon = makeStatusLabel(batch, CCRect(0, 75, 28, 15));
    GameSprite* healIcon = makeStatusLabel(batch, CCRect(0, 60, 14, 15));

    lvIcon->setPosition(px + 6, py + 2.0f);
    hpIcon->setPosition(px + x2, py + 2.0f);
    costIcon->setPosition(px + x3, py + 2.0f);
    atkIcon->setPosition(px + 6, py + 15);
    defIcon->setPosition(px + x2, py + 15);
    healIcon->setPosition(px + x3, py + 15);

    StringLabelList* lvLabel = GraphicUtils::drawStringSingleLineFixLineSpace(layer, lvStr.c_str(), px + 0x17, py + 3.0f, ccc3(255, 255, 255), 1, 11);
    StringLabelList* hpLabel = GraphicUtils::drawStringSingleLineFixLineSpace(layer, hpStr.c_str(), px + (col1 + 0x2b), py + 3.0f, ccc3(255, 255, 255), 1, 11);
    StringLabelList* costLabel = GraphicUtils::drawStringSingleLineFixLineSpace(layer, costStr.c_str(), px + text3, py + 3.0f, ccc3(255, 255, 255), 1, 11);
    StringLabelList* atkLabel = GraphicUtils::drawStringSingleLineFixLineSpace(layer, atkStr.c_str(), px + 0x17, py + 15 + 1.0f, ccc3(255, 255, 255), 1, 11);
    StringLabelList* defLabel = GraphicUtils::drawStringSingleLineFixLineSpace(layer, defStr.c_str(), px + (col1 + 0x2b), py + 15 + 1.0f, ccc3(255, 255, 255), 1, 11);
    StringLabelList* healLabel = GraphicUtils::drawStringSingleLineFixLineSpace(layer, healStr.c_str(), px + text4, py + 15 + 1.0f, ccc3(255, 255, 255), 1, 11);

    lvLabel->setZorder(0x3e9);
    hpLabel->setZorder(0x3e9);
    costLabel->setZorder(0x3e9);
    atkLabel->setZorder(0x3e9);
    defLabel->setZorder(0x3e9);
    healLabel->setZorder(0x3e9);

    GameSprite* elem = (GameSprite*)GameUtils::getElementIcon(markBatch, unit->getElement(), 20.0f, 20.0f);
    elem->setAnchorPoint(CCPoint(0.5f, 0.5f));
    elem->setPosition(px, py);
    elem->setScale(1.4f);
    markBatch->addChild(elem);

    if (party && party->isLeader()) {
        CCPoint size = getMarkSize("LeaderMark4_118x32");
        float ox = 0.0f;
        float ax = cx + ox + size.x * 0.5f;
        float ay = cy - size.y * 0.5f;
        SuperAnimEx* anim = SuperAnimList::shared()->addAnime(layer, CommonUtils::getLocalPath("LeaderMark4.sam"), ax, ay);
        anim->setVisible(true);
        GameLayer::shared()->addChild(layer, anim);
    }
}
int UnitMixMainScene::fontHalfLen(std::string s, int n)
{
    size_t len = s.length();
    return (n / 2) * (int)len;
}
GameSprite* UnitMixMainScene::setUnitStatusLabel(cocos2d::CCSpriteBatchNode* batch, cocos2d::CCRect rect)
{
    GameSprite* s = new GameSprite();
    s->initWithTexture(batch->getTexture(), rect);
    s->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
    batch->addChild(s);
    return s;
    return s;
}
cocos2d::CCPoint UnitMixMainScene::imgSize(std::string s, bool local)
{
    cocos2d::CCPoint r;
    s += ".png";
    if (local) {
        r.x = (float)((unsigned int)BaseScene::getTextureForLocal(s)->getPixelsWide() >> 1);
        r.y = (float)((unsigned int)BaseScene::getTextureForLocal(s)->getPixelsHigh() >> 1);
    } else {
        r.x = (float)((unsigned int)BaseScene::getTextureForResource(s)->getPixelsWide() >> 1);
        r.y = (float)((unsigned int)BaseScene::getTextureForResource(s)->getPixelsHigh() >> 1);
    }
    return r;
}
void UnitMixMainScene::setBbUp(std::string key, UserUnitInfo* u)
{
    int t = GameUtils::isBbUp((UserUnitInfo*)m_340, u);
    if (FUNC_UNIT_VIRTUALLY)
        t = GameUtils::bbUpTypeFeChange(t, (UserUnitInfo*)m_340, u);
    if (t == 0)
        return;
    LayoutCache* lc = m_208->getObject(key);
    std::string k1;
    if (t == 1) {
        k1 = "BBUPbatch1";
    } else {
        switch (t) {
        case 2: k1 = "BBUPbatch2"; break;
        case 3: k1 = "DoubleSphere"; break;
        case 4: k1 = "ParamUpHp"; break;
        case 5: k1 = "ParamUpAtk"; break;
        case 6: k1 = "ParamUpDef"; break;
        case 7: k1 = "ParamUpHeal"; break;
        case 8: k1 = "ParamUpAll"; break;
        case 9: k1 = "ExSkillGive"; break;
        case 10: k1 = "ExSkillAbs"; break;
        case 11: k1 = "FEUPMaybe"; break;
        case 12: k1 = "FEUPCertainty"; break;
        default:
            if (t == 0x2711) k1 = "SPMAXUP_OMNIEMPEROR";
            else if (t == 0x2712) k1 = "DBBFuseUnlock";
            else if (t >= 0x271a && t <= 0x2720) k1 = "UnitTypeChange";
            break;
        }
    }
    cocos2d::CCSpriteBatchNode* bn = GameScene::getCacheBatchNode(k1, std::string());
    if (!bn) {
        std::string k2;
        if (t == 1) {
            k2 = "bbup1_icon.png";
        } else {
            switch (t) {
            case 2: k2 = "bbup2_icon.png"; break;
            case 3: k2 = "s_frame_icon.png"; break;
            case 4: k2 = "hpup_icon.png"; break;
            case 5: k2 = "attackup_icon.png"; break;
            case 6: k2 = "defenseup_icon.png"; break;
            case 7: k2 = "recoveryup_icon.png"; break;
            case 8: k2 = "allup_icon.png"; break;
            case 9: k2 = "ex_learning_icon.png"; break;
            case 10: k2 = "ex_extraction_icon.png"; break;
            case 11: k2 = "spup1_icon.png"; break;
            case 12: k2 = "spup2_icon.png"; break;
            default:
                if (t == 0x2711) k2 = "spmaxup_icon.png";
                else if (t == 0x2712) k2 = "dbb_unlock_icon.png";
                else if (t >= 0x271a && t <= 0x2720) k2 = "type_change_icon.png";
                break;
            }
        }
        cocos2d::CCTexture2D* tex = CommonUtils::getTextureForResource(k2);
        bn = cocos2d::CCSpriteBatchNode::createWithTexture(tex, 0x1d);
        GameLayer::shared()->addChild(14, 1000, bn);
        GameScene::setCacheBatchNode(k1, std::string(), bn);
    }
    std::string k3 = "bbup" + u->getUserUnitID() + "key";
    std::string k4 = "bbup" + u->getUserUnitID();
    GameSprite* sprite = GameScene::getCacheSprite(k3, k4);
    if (!sprite) {
        sprite = new GameSprite();
        sprite->initWithTexture(bn->getTexture());
        bn->addChild(sprite);

        sprite->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        float px = lc->getX() + lc->getWidth() * 0.5f;
        float py = lc->getY() + lc->getHeight() * 0.5f;
        sprite->setPosition(px, py + 15.0f);
        GameScene::setCacheSprite(k3, k4, sprite);
    }
}
void UnitMixMainScene::setBbUpVisible(bool v) {
    for (unsigned int i = 0; i < 5; i++) {
        cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
        if (i >= list->count()) continue;
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (!u) continue;
        std::string key = "bbup" + u->getUserUnitID() + "key";
        std::string name = "bbup" + u->getUserUnitID();
        GameSprite* s = getCacheSprite(key, name);
        if (s) {
            s->stopAllActions();
            if (v) {
                s->setVisible(true);
                s->setOpacity(0xff);
                s->runAction((cocos2d::CCAction*)GameUtils::createFlashingAnime(false));
            } else {
                s->setVisible(false);
            }
        }
    }
}
bool UnitMixMainScene::doubleSphereCheck() {
    cocos2d::CCMutableArray<UnitExtMst*>* exts = (cocos2d::CCMutableArray<UnitExtMst*>*)UnitExtMstList::shared()->getList();
    cocos2d::CCMutableArray<UserUnitInfo*>* users = UserState::shared()->getUserUnitList();
    int cnt = 0;
    for (unsigned int j = 0; j < exts->count(); j++) {
        UnitExtMst* e = exts->getObjectAtIndex(j);
        for (unsigned int k = 0; k < users->count(); k++) {
            UserUnitInfo* u = users->getObjectAtIndex(k);
            if (u->getUnitID() == e->getUnitID() && e->getDoubleSphereTrigger()) {
                bool ok = m_340->getEquipItemFrameID2() == "-1";
                if (!(ok && cnt < 1)) return true;
                cnt++;
            }
        }
    }
    return false;
}
bool UnitMixMainScene::mixUnitTypeChangeCheck() {
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        UnitMst* m = UnitMstList::shared()->getObject(u->getUnitID());
        if (m->getKind() >= 0x271a) {
            if (m->getKind() < 0x2721) return true;
        }
    }
    return false;
}
static inline const char* findKey(cocos2d::CCMutableArray<UserUnitInfo*>* list) {
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        UnitMst* m = UnitMstList::shared()->getObject(u->getUnitID());
        switch (m->getKind()) {
            case 10010: return "UNIT_MIX_CONFIRM_MYSTERY_RANDOM";
            case 10011: return "UNIT_MIX_CONFIRM_MYSTERY_LORD";
            case 10012: return "UNIT_MIX_CONFIRM_MYSTERY_ANIMA";
            case 10013: return "UNIT_MIX_CONFIRM_MYSTERY_BREAKER";
            case 10014: return "UNIT_MIX_CONFIRM_MYSTERY_GUARDIAN";
            case 10015: return "UNIT_MIX_CONFIRM_MYSTERY_ORACLE";
            case 10016: return "UNIT_MIX_CONFIRM_MYSTERY_REX";
        }
    }
    return "UNIT_MIX_CONFIRM_MYSTERY_RANDOM";
}
std::string UnitMixMainScene::getUnitTypeChangeConfirmTextID() {
    return findKey(UserState::shared()->getUserUnitList());
}
bool UnitMixMainScene::mixUnitDbbFusedCheck() {
    for (unsigned int i = 0; i < UserState::shared()->getUserUnitList()->count(); i++) {
        UserUnitInfo* u = UserState::shared()->getUserUnitList()->getObjectAtIndex(i);
        if (u) {
            UserUnitDbbInfoList* dbb = UserUnitDbbInfoList::shared();
            UserUnitDbbInfo* d = dbb->objectForKey(u->getUserUnitID());
            if (d) return true;
        }
    }
    return false;
}
bool UnitMixMainScene::mixStatusLimitOverCheck(UserUnitInfo* u, int a2, int a3, int a4, int a5)
{
    int limHp = u->getLimitOverHp();
    int limAtk = u->getLimitOverAtk();
    int limDef = u->getLimitOverDef();
    int limHeal = u->getLimitOverHeal();
    if (!(limHp | limAtk | limDef | limHeal))
        return false;

    int hpE = u->getExtHp();
    int atkE = u->getExtAtk();
    int defE = u->getExtDef();
    int healE = u->getExtHeal();

    UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
    if (!mst)
        return true;

    std::vector<std::string> v = CommonUtils::parseList(mst->getParamMax(), ":");
    int hpMax = CommonUtils::StrToInt(v[0]);
    int atkMax = CommonUtils::StrToInt(v[1]);
    int defMax = CommonUtils::StrToInt(v[2]);
    int healMax = CommonUtils::StrToInt(v[3]);

    do {
        if (hpE + a2 > hpMax + limHp)
            break;
        if (atkE + a3 > atkMax + limAtk)
            break;
        if (defE + a4 > defMax + limDef)
            break;
        if (healE + a5 <= healMax + limHeal)
            return true;
    } while (0);
    return false;
}
bool UnitMixMainScene::mixElemUnitDoubleSPhereCheck()
{
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (u->getEquipItemFrameID2() == "-1")
            return true;
    }
    return false;
}
bool UnitMixMainScene::mixElemUnitStatusUpCheck()
{
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (u->getExtHp())
            return true;
        if (u->getExtAtk())
            return true;
        if (u->getExtDef())
            return true;
        if (u->getExtHeal())
            return true;
    }
    return false;
}
void UnitMixMainScene::scriptEvent(std::string const& a, std::string const& b)
{
    if (a == "change_unit_mix_elem_scene") {
        UserState::shared()->setMenuMode(2);
        changeSceneWithSceneID(0x84);
    }
    if (a == "change_unit_mix_action_scene")
        changeSceneWithSceneID(0x86);
}
bool UnitMixMainScene::isFinishedScriptEvent(std::string const& a, std::string const& b)
{
    if (a == "change_unit_mix_main_scene")
        return !isSlideOutLayer();
    if (a == "change_unit_mix_elem_scene") {
        isSlideOutLayer();
        return false;
    }
    if (a == "change_unit_mix_main_scene2")
        return !isSlideOutLayer();
    if (a == "change_unit_mix_action_scene") {
        isSlideOutLayer();
        return false;
    }
    return false;
}
bool UnitMixMainScene::checkForUnitTypeChangeMat(int* a, int* b, bool* c)
{
    if (mixUnitTypeChangeCheck()) {
        *a = 1;
        *b = 0;
        *c = false;
        return true;
    }
    return false;
}
void UnitMixMainScene::onBackPressedTutorial()
{
    if (m_33c)
        ScriptEngine::shared()->onBackButtonPressedTutorial();
}
