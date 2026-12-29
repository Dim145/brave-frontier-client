// UnitMixPlayScene: functions in the order of the library
#include "UnitMixPlayScene.hpp"
#include "BaseScene.hpp"
#include "BitmapLabelEx.hpp"
#include "CommonScriptEngine.hpp"
#include "CommonUtils.hpp"
#include "CrashlyticsUtil.hpp"
#include "DailyTaskBonusMst.hpp"
#include "DailyTaskBonusMstList.hpp"
#include "DailyTaskMst.hpp"
#include "DailyTaskMstList.hpp"
#include "DbbMstList.hpp"
#include "DefineMst.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeList.hpp"
#include "ExtraPassiveSkillMst.hpp"
#include "ExtraPassiveSkillMstList.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "MixResultStatus.hpp"
#include "ParamList.hpp"
#include "ParticleAnimeList.hpp"
#include "ProgressBarEx.hpp"
#include "ScriptEngine.hpp"
#include "ScrlLayer.hpp"
#include "SoundPlayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabel.hpp"
#include "StringLabelList.hpp"
#include "SuperAnim.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "UICacheList.hpp"
#include "UnitCommentMst.hpp"
#include "UnitCommentMstList.hpp"
#include "UnitDetailUserUnitScene.hpp"
#include "UnitEvoMst.hpp"
#include "UnitEvoMstList.hpp"
#include "UnitEvoPlayScene.hpp"
#include "UnitExtMst.hpp"
#include "UnitExtMstList.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitOmniEvoDupSelectionScene.hpp"
#include "UnitOpeResult.hpp"
#include "UnitSkillLevelMstList.hpp"
#include "UnitSkillMst.hpp"
#include "UnitSkillMstList.hpp"
#include "UnitStatusInfo.hpp"
#include "UnitTypeMst.hpp"
#include "UnitTypeMstList.hpp"
#include "UserDebugInfo.hpp"
#include "UserInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
#include "Utils.hpp"
#include <cstring>
#include <stdlib.h>
#include <string.h>
using namespace cocos2d;

UnitMixPlayScene::UnitMixPlayScene() : GameScene("UnitMixPlayScene") {
    m_348 = new cocos2d::CCMutableArray<MixResultStatus*>();
    m_4c8 = -1;
    m_480 = false;
    m_488 = nullptr;
    m_490 = 0;
    m_494 = -1;
    m_4e8 = 0;
    m_3e4 = false;
    m_3e5 = false;
    m_404 = false;
    m_498 = nullptr;
    m_4a0[0] = nullptr;
    m_4a0[1] = nullptr;
    m_4a0[2] = nullptr;
    m_4a0[3] = nullptr;
    m_4a0[4] = nullptr;
    m_418 = nullptr;
    m_420 = nullptr;
    m_428 = nullptr;
    m_430 = nullptr;
    m_438 = nullptr;
    m_440 = nullptr;
    m_448 = nullptr;
    m_450 = nullptr;
    m_458 = nullptr;
    m_460 = nullptr;
    m_468 = nullptr;
    m_470 = nullptr;
    m_478 = nullptr;
    m_370 = 0;
    m_374 = 0;
    m_378 = 0;
    m_37c = 0;
    m_380 = 0;
    m_384 = 0;
    m_388 = 0;
    m_38c = 0;
    m_390 = 0;
    m_394 = 0;
    m_398 = 0;
    m_39c = 0;
    m_3c4 = 0;
    m_3c8 = 0;
    m_3cc = 0;
    m_3d0 = 0;
    m_4f0 = nullptr;
    m_4f8 = 0;
    m_4fc = 0;
    m_500 = 0;
    m_504 = 0;
    m_508 = 0;
    m_50c = 0;
}
UnitMixPlayScene::~UnitMixPlayScene() {
    clearDummy();
    UserState::shared()->removeAllUserUnitList();
    UserState::shared()->setUserUnitExSkillID(std::string());
    if (m_428) m_428->release();
    if (m_430) m_430->release();
    if (m_438) m_438->release();
    if (m_420) m_420->release();
    if (m_450) m_450->release();
    if (m_440) m_440->release();
    if (m_448) m_448->release();
    if (m_458) m_458->release();
    if (m_460) m_460->release();
    if (m_468) m_468->release();
    if (m_470) m_470->release();
    if (m_478) m_478->release();
    m_348->release();
}
void UnitMixPlayScene::clearDummy() {
    GameLayer::shared()->clear(6);
}
void UnitMixPlayScene::initConnect() { m_170 &= 4294963199; }
void UnitMixPlayScene::downloadFiles() { m_170 &= 4294959103; }
void UnitMixPlayScene::loadFiles() { m_170 &= 4294950911; }
extern bool FUNC_UNIT_VIRTUALLY;
static bool isUnitTypeChanged();
void UnitMixPlayScene::initialize()
{
    if (UserInfo::shared()->isTutoPlaying()) {
        m_480 = true;
    }
    m_4d0 = cocos2d::CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("num32_font.png"), 29);
    m_4d8 = cocos2d::CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("num32_font.png"), 29);
    m_4d0->retain();
    m_4d8->retain();
    GameLayer::shared()->addChild(8, 10, m_4d0);
    GameLayer::shared()->addChild(13, 10, m_4d8);
    GameScene::setMask("BgMask", 2, 0.0f, GameLayer::getOffsetY(), (float)BaseScene::getScreenWidth(), (float)BaseScene::getScreenHeight(), cocos2d::ccc3(0, 0, 0), -1);
    m_338 = UserUnitInfoList::shared()->getObjectWithUserUnitID(UserState::shared()->getSelectUserUnitID());
    parseMixResult();
    int cnt = m_3b4;
    m_350 = m_358;
    m_354 = m_35c;
    m_36c = m_368;
    if (cnt >= 1) {
        m_3bc = cnt;
        m_3a8 = UnitSkillLevelMstList::shared()->getMaxLevel(m_338->getExtraSkillID());
        m_3ac = m_3b4;
        m_3b0 = m_3b8;
    } else {
        m_3bc = m_3ac;
        m_3a8 = UnitSkillLevelMstList::shared()->getMaxLevel(m_338->getSkillID());
    }
    m_3c0 = m_3bc;
    if (FUNC_UNIT_VIRTUALLY) {
        m_3cc = m_3c4;
        m_3d0 = m_3c4;
        m_500 = m_4f8;
        m_504 = m_4f8;
        m_404 = feReleaseCheck();
    }
    loadLayout("layout_unit_mix_play.csv");
    setBaseUnit();
    setElemUnit();
    m_3e4 = getExSkillFlg(1);
    m_3e5 = getExSkillFlg(2);
    setImg("lvup_label", 3, 8, 0, 0, 5);
    LayoutCache* lc = m_208->getObject(std::string("exp_bar"));
    m_410 = new ProgressBarEx();
    m_410->autorelease();
    m_410->setBase(BaseScene::getTextureForResource("dl_bar_frame.png"));
    m_410->setBar(BaseScene::getTextureForResource("dl_bar.png"));
    m_410->setPosition(lc->getX(), lc->getY());
    m_410->setBarOffset(3.5f, 0.0f);
    m_410->addLayer(8);
    float per = GameUtils::getRestUnitExpPer(m_338);
    m_410->setPercent(per);
    addChild(m_410);
    LayoutCache* rl = m_208->getObject(std::string("rest_exp"));
    {
    std::string rest = getText("REST");
    rest += " ";
    rest += GameUtils::getRestUnitExpForString(m_338);
    int ix = (int)(rl->getX() + rl->getWidth());
    m_408 = GraphicUtils::drawStringSingleLineFixLineSpace(8, rest.c_str(), (float)ix, rl->getY(), cocos2d::ccc3(255, 255, 255), 3, rl->getFontSize());
    }
    m_4e0 = nullptr;
    if (m_400) {
        LayoutCache* bc = m_208->getObject(std::string("bonus_text"));
        std::string bonus = getText("UNIT_MIX_BONUS_TEXT1");
        float rate = DefineMst::shared()->getUnitMixGreatExpRate();
        if (m_400 == 2) {
            bonus = getText("UNIT_MIX_BONUS_TEXT2");
            rate = DefineMst::shared()->getUnitMixSuperExpRate();
        }
        ParamList::shared()->setValue("bonus", CommonUtils::FloatToString(rate, -1));
        m_4e0 = GraphicUtils::drawString(8, bonus, bc->getX(), bc->getY(), bc->getWidth(), bc->getHeight(), GameScene::getSystemColor("INFO_LABEL"), 2, bc->getFontSize());
        cocos2d::CCFiniteTimeAction* out = cocos2d::CCFadeOut::create(0.8f);
        cocos2d::CCFiniteTimeAction* in = cocos2d::CCFadeIn::create(0.8f);
        cocos2d::CCFiniteTimeAction* delay = cocos2d::CCDelayTime::create(0.2f);
        cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(out, in, delay, nullptr);
        cocos2d::CCAction* rep = cocos2d::CCRepeatForever::create((cocos2d::CCActionInterval*)seq);
        m_4e0->runStringAction(rep);
    }
    setRestExp();
    bool show = isUnitTypeChanged();
    m_510 = show;
    if (show) {
        setNowType(m_350);
    } else {
        setNowStatus(m_350, false);
    }
    GameLayer::shared()->setPosition(8, (float)-BaseScene::getScreenWidth(), 0.0f);
    GameLayer::shared()->setVisible(13, false);
    m_4e8 = 0;
    m_340 = 0;
}
extern bool FUNC_LIMIT_OVER;
void UnitMixPlayScene::parseMixResult()
{
    {
        std::string status = UnitOpeResult::shared()->getLvupStatus();
        if (status.length() == 0) {
            std::string lv = CommonUtils::IntToString(m_338->getUnitLv());
            std::string hp = CommonUtils::LongLongToString(m_338->getHp());
            std::string atk = CommonUtils::LongLongToString(m_338->getTotalAtk());
            std::string def = CommonUtils::LongLongToString(m_338->getTotalDef());
            std::string heal = CommonUtils::LongLongToString(m_338->getTotalHeal());
            status = lv + ":" + hp + ":" + atk + ":" + def + ":" + heal;
        }

        std::string str = status.c_str();
        std::vector<std::string> list;
        list.push_back(std::string(strtok((char*)str.c_str(), ",")));
        while (char* p = strtok(NULL, ",")) {
            list.push_back(p);
        }
        for (int i = 0; i < list.size(); i++) {
            char* buf = strdup(list[i].c_str());
            MixResultStatus* data = new MixResultStatus;
            data->setLv(CommonUtils::StrToInt(strtok(buf, ":")));
            data->setHp(CommonUtils::StrToInt(strtok(NULL, ":")));
            data->setAtk(CommonUtils::StrToInt(strtok(NULL, ":")));
            data->setDef(CommonUtils::StrToInt(strtok(NULL, ":")));
            data->setHeal(CommonUtils::StrToInt(strtok(NULL, ":")));
            m_348->addObject(data);
            free(buf);
        }
    }

    {
        std::string up = UnitOpeResult::shared()->getParamUpState();
        if (up.length() == 0) {
            m_370 = 0;
            m_374 = 0;
            m_378 = 0;
            m_37c = 0;
                } else {
            std::vector<std::string> v = CommonUtils::parseList(up, ":");
            int lv = CommonUtils::StrToInt(v[0]);
            MixResultStatus* data = NULL;
            for (unsigned int i = 0; i < m_348->count(); i++) {
                MixResultStatus* s = m_348->getObjectAtIndex(i);
                if (s->getLv() == lv) {
                    data = s;
                    break;
                }
            }
            m_370 = CommonUtils::StrToInt(v[1]) > data->getHp() ? CommonUtils::StrToInt(v[1]) : 0;
            m_374 = CommonUtils::StrToInt(v[2]) > data->getAtk() ? CommonUtils::StrToInt(v[2]) : 0;
            m_378 = CommonUtils::StrToInt(v[3]) > data->getDef() ? CommonUtils::StrToInt(v[3]) : 0;
            m_37c = CommonUtils::StrToInt(v[4]) > data->getHeal() ? CommonUtils::StrToInt(v[4]) : 0;
        }
    }

    if (FUNC_LIMIT_OVER) {
        {
            std::string before = UnitOpeResult::shared()->getBeforeLimitOverParam();
            if (before.length() == 0) {
                m_380 = 0;
                m_384 = 0;
                m_388 = 0;
                m_38c = 0;
                        } else {
                std::vector<std::string> v = CommonUtils::parseList(before, ":");
                m_380 = CommonUtils::StrToInt(v[1]);
                m_384 = CommonUtils::StrToInt(v[2]);
                m_388 = CommonUtils::StrToInt(v[3]);
                m_38c = CommonUtils::StrToInt(v[4]);
            }
        }
        {
            std::string after = UnitOpeResult::shared()->getAfterLimitOverParam();
            if (after.length() == 0) {
                m_390 = 0;
                m_394 = 0;
                m_398 = 0;
                m_39c = 0;
                        } else {
                std::vector<std::string> v = CommonUtils::parseList(after, ":");
                m_390 = CommonUtils::StrToInt(v[1]);
                m_394 = CommonUtils::StrToInt(v[2]);
                m_398 = CommonUtils::StrToInt(v[3]);
                m_39c = CommonUtils::StrToInt(v[4]);
            }
        }
    }

    m_358 = UnitOpeResult::shared()->getBeforeLv();
    m_360 = UnitOpeResult::shared()->getAfterLv();
    if (m_358 != m_360) {
        UnitMst* mst = UnitMstList::shared()->getObject(m_338->getUnitID());
        if (mst) {
            for (int i = m_358; i < m_360; ) {
                i++;
                if (mst->getMaxLv() > i) {
                    Utils::getLevelUpEvent(i);
                }
            }
            if (mst->getRare() > 2 && mst->getMaxLv() == m_360) {
                std::string img = CommonUtils::getResourceUrl(false) + "/unit/img/" + GameUtils::getUnitIllsImageDef(mst->getUnitID(), "thum");
                Utils::fbPostStoryUnitLevelUp(mst->getUnitName(), CommonUtils::IntToString(m_360), img);
            }
        }
    }

    m_35c = UnitOpeResult::shared()->getBeforeExp();
    m_364 = UnitOpeResult::shared()->getAfterExp();
    m_368 = UnitOpeResult::shared()->getExp();
    m_3ac = UnitOpeResult::shared()->getBeforeSkillLv();
    m_3b0 = UnitOpeResult::shared()->getAfterSkillLv();
    m_3b4 = UnitOpeResult::shared()->getBeforeExtraSkillLv();
    m_3b8 = UnitOpeResult::shared()->getAfterExtraSkillLv();
    m_3d4 = UnitOpeResult::shared()->getBeforeEqpFrameID();
    m_3d8 = UnitOpeResult::shared()->getAfterEqpFrameID();
    m_3dc = UnitOpeResult::shared()->getBeforeEqpFrameID2();
    m_3e0 = UnitOpeResult::shared()->getAfterEqpFrameID2();
    m_3e8 = UserState::shared()->getUserUnitExSkillID();
    m_400 = UnitOpeResult::shared()->getSuccessType();
    if (FUNC_UNIT_VIRTUALLY) {
        m_3c4 = UnitOpeResult::shared()->getBeforeFeBP() + m_338->getFeUsedBP();
        m_3c8 = UnitOpeResult::shared()->getAfterFeBP() + m_338->getFeUsedBP();
        m_4f8 = UnitOpeResult::shared()->getBeforeMaxFeBP();
        m_4fc = UnitOpeResult::shared()->getAfterMaxFeBP();
    }
    m_508 = UnitOpeResult::shared()->getBeforeDbbSkillLevel();
    m_50c = UnitOpeResult::shared()->getAfterDbbSkillLevel();
    m_510 = isUnitTypeChanged();
}
static bool isUnitTypeChanged()
{
    UserUnitInfo* unit = UserUnitInfoList::shared()->getObjectWithUserUnitID(UserState::shared()->getSelectUserUnitID());
    if (!unit) return false;
    UnitTypeMst* before = UnitTypeMstList::shared()->getObject(UserState::shared()->getUnitTypeID());
    UnitTypeMst* after = UnitTypeMstList::shared()->getObject(unit->getUnitTypeID());
    if (!before || !after) return false;
    if (before->getUnitTypeID() != after->getUnitTypeID()) return true;
    return UserState::shared()->getIsMysteryFrogFuse();
}
bool UnitMixPlayScene::feReleaseCheck() {
    if (!FUNC_UNIT_VIRTUALLY || !m_338) return false;
    UnitMst* mst = UnitMstList::shared()->getObject(m_338->getUnitID());
    if (!mst || mst->getRare() < 8) return false;
    if (m_358 == mst->getMaxLv() && m_3b4 == 10) return true;
    return false;
}
void UnitMixPlayScene::setBaseUnit() {
    LayoutCache* lc = m_208->getObject("base_unit");
    EdgeAnime* anime = GameUtils::getUnitWaitAnime(5, m_338->getUnitID());
    float px = lc->getX();
    px = px + lc->getWidth() * 0.5f;
    float py = lc->getY();
    py = py + lc->getHeight() * 0.5f;
    anime->setPosition(px, py);
    anime->setZorder((int)anime->getAnimeY());
    anime->setAnimeSlow(1.6f);
    setCacheAnime("unit", "base_unit", anime);
    EdgeAnimeList::shared()->addAnime(anime);
}
static inline std::string elemKey(int i) {
    std::string k = "elem_unit";
    k += CommonUtils::IntToString(i);
    return k;
}
void UnitMixPlayScene::setElemUnit() {
    for (unsigned int i = 0; i < 5; i++) {
        std::string key = elemKey(i);
        LayoutCache* lc = m_208->getObject(key);
        cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
        if (i < list->count()) {
            UserUnitInfo* u = list->getObjectAtIndex(i);
            if (u) {
                EdgeAnime* anime = GameUtils::getUnitWaitAnime(5, u->getUnitID());
                float px = lc->getX();
                px = px + lc->getWidth() * 0.5f;
                float py = lc->getY();
                py = py + lc->getHeight() * 0.5f;
                anime->setPosition(px, py);
                anime->setZorder((int)anime->getAnimeY());
                anime->setAnimeSlow(1.6f);
                setCacheAnime(key, "unit_anime", anime);
                EdgeAnimeList::shared()->addAnime(anime);
            }
        }
    }
}
bool UnitMixPlayScene::getExSkillFlg(int t)
{
    bool flag = false;
    for (int i = 0; i < 5; i++) {
        cocos2d::CCMutableArray<UserUnitInfo*>* units = UserState::shared()->getUserUnitList();
        
        UserUnitInfo* u = units->getObjectAtIndex(i);
        if (!u)
            continue;
        if (!UnitExtMstList::shared()->getObject(u->getUnitID()))
            continue;
        UnitExtMst* e = UnitExtMstList::shared()->getObject(u->getUnitID());
        if (!e)
            continue;
        switch (t) {
        case 1:
            if (!e->isExtraSkillFlgGiveUnit())
                break;
            if (m_338->getExtraPassiveSkillID2() != "0" && !m_338->getExtraPassiveSkillID2().empty())
                flag |= e->isExtraSkillFlgGiveUnit();
            break;
        case 2:
            if (m_338->getExtraPassiveSkillID2() == "0" || m_338->getExtraPassiveSkillID2().empty())
                flag |= e->isExtraSkillFlgAbsUnit();
            break;
        }
    }
    return flag;
}
GameSprite* UnitMixPlayScene::setImg(std::string key, int a, int b, int c, int d, int e)
{
    LayoutCache* lc = m_208->getObject(key);
    float px = lc->getX();
    float py = lc->getY();
    GameSprite* spr = GameUtils::getStatusCaption(1, a);
    spr->setPosition(px + (float)c, py + (float)d);
    GameLayer::shared()->addChild(b, e, spr);
    return spr;
}
void UnitMixPlayScene::setRestExp()
{
    int restExp = GameUtils::getRestUnitExp(m_338->getUnitID(), m_350, m_354);
    std::string text = "";
    float per = 0.0f;
    if (restExp >= 1) {
        text = CommonUtils::IntToString(restExp);
        per = GameUtils::getRestUnitExpPer(m_338->getUnitID(), m_350, m_354);
    } else {
        text = "-----";
        UnitMst* mst = UnitMstList::shared()->getObject(m_338->getUnitID());
        if (mst && mst->getMaxLv() != m_350) {
            text = "0";
            per = GameUtils::getRestUnitExpPer(m_338->getUnitID(), m_350, m_354);
        }
    }
    m_408->changeString(text, false);
    m_410->setPercent(per);
    m_490 = (m_490 + 1) % 10;
    if (m_490 == 0)
        SoundPlayer::shared()->playLocalSe("bf254_se_exp_up.mp3");
}
void UnitMixPlayScene::setNowType(int type)
{
    std::string keyA = "now_st";
    UnitMst* unit = UnitMstList::shared()->getObject(m_338->getUnitID());
    if (unit) {
        std::string unitName = unit->getUnitName();
        LayoutCache* lc = m_208->getObject("unit_name");
        float x = lc->getX();
        float y = lc->getY();
        float w = lc->getWidth();
        float h = lc->getHeight();
        int fontSize = lc->getFontSize();
        StringLabelList* label = GraphicUtils::drawString(8, unitName.c_str(), x + 12.0f, y, w, h,
                                                          GameScene::getSystemColor("WHITE_LABEL"), 2, fontSize);
        int hw = label->getStringWidth() / 2;
        cocos2d::CCSpriteBatchNode* batch = cocos2d::CCSpriteBatchNode::createWithTexture(
            BaseScene::getTextureForResource("attribute_mark.png"), 29);
        GameLayer::shared()->addChild(8, 1, batch);
        float px = x + w * 0.5f;
        px = px - (float)hw;
        px = px - 25.0f;
        px = px + 12.0f;
        int ipx = (int)px;
        GameSprite* icon = (GameSprite*)GameUtils::getElementIcon(batch, unit->getElement(), 20.0f, 20.0f);
        icon->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
        icon->setPosition((float)ipx, y);
        icon->setScale(1.5f);
        batch->addChild(icon);
        LayoutCache* sf = m_208->getObject("status_frame");
        std::string frameImg = "status_window.png";
        GameSprite* frame = GameSprite::init(CommonUtils::getTextureForResource(frameImg));
        frame->setPosition(sf->getX(), sf->getY());
        GameLayer::shared()->addChild(8, frame);
        setImg("lv_label", 2, 8, 30, 0, 5);
        std::string lvText;
        lvText += CommonUtils::IntToString(type);
        lvText += "/";
        lvText += CommonUtils::IntToString(unit->getMaxLv());
        LayoutCache* lc2 = m_208->getObject("now_lv");
        float ly = lc2->getY();
        float lh = lc2->getHeight();
        float lx = lc2->getX();
        float lw = lc2->getWidth();
        float f1 = ly - lh * 0.3f * 0.25f;
        float f0 = lx + lw + 30.0f;
        setStatusNum(type, keyA, std::string("lv_num"), f0, f1, cocos2d::CCPoint(1.0f, 0.0f), lvText, cocos2d::ccc3(255, 255, 255), 0.7f);
        keyA.assign("convert_type");
        std::string nowType = "now_type";
        StringLabelList* sl = getCacheStringLabelList(keyA, nowType);
        if (!sl) {
            std::string tn = "";
            UnitTypeMst* utm = UnitTypeMstList::shared()->getObject(UserState::shared()->getUnitTypeID());
            if (utm) {
                std::string utn = utm->getUnitTypeName();
                tn += utn;
            }
            sl = GraphicUtils::drawStringSingleLineFixLineSpace(8, tn.c_str(), BaseScene::getScreenWidth() / 2 - 20.0f, 72.0f,
                                                                GameScene::getSystemColor("WHITE_LABEL"), 3, 30);
            setCacheStringLabelList(keyA, nowType, sl);
        }
        sl->setVisible(true);
    }
}
static inline MixResultStatus* findStatus(cocos2d::CCMutableArray<MixResultStatus*>* const& list, int lv)
{
    for (unsigned int i = 0; i < list->count(); i++) {
        MixResultStatus* s = list->getObjectAtIndex(i);
        if (s->getLv() == lv) return s;
    }
    return NULL;
}
void UnitMixPlayScene::setNowStatus(int lv, bool flg)
{
    std::string type = "now_st";

    MixResultStatus* status = findStatus(m_348, lv);
    if (!status) return;

    if (flg) {
        if (m_370) status->setHp(m_370);
        if (m_374) status->setAtk(m_374);
        if (m_378) status->setDef(m_378);
        if (m_37c) status->setHeal(m_37c);
    }

    UnitMst* mst = UnitMstList::shared()->getObject(m_338->getUnitID());
    if (!mst) return;

    std::string name = mst->getUnitName();
    LayoutCache* layout = m_208->getObject("unit_name");
    float x = layout->getX();
    float y = layout->getY();
    float w = layout->getWidth();
    float h = layout->getHeight();
    int fontSize = layout->getFontSize();
    StringLabelList* label = GraphicUtils::drawString(8, name.c_str(), x + 12.0f, y, w, h, GameScene::getSystemColor("WHITE_LABEL"), 2, fontSize);
    int labelWidth = label->getStringWidth() / 2;

    cocos2d::CCSpriteBatchNode* batch = cocos2d::CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("attribute_mark.png"), 29);
    GameLayer::shared()->addChild(8, 1, batch);
    int iconX = x + w * 0.5f - labelWidth - 25.0f + 12.0f;
    GameSprite* icon = (GameSprite*)GameUtils::getElementIcon(batch, mst->getElement(), 20.0f, 20.0f);
    icon->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
    icon->setPosition(iconX, y);
    icon->setScale(1.5f);
    batch->addChild(icon);

    LayoutCache* frameLayout = m_208->getObject("status_frame");
    std::string file = "status_window.png";
    if (m_404) file = "status_window2.png";
    GameSprite* frame = GameSprite::init(CommonUtils::getTextureForResource(file));
    frame->setPosition(frameLayout->getX(), frameLayout->getY());
    GameLayer::shared()->addChild(8, frame);

    setImg("lv_label", 2, 8, 0, 0, 5);
    setImg("hp_label", 4, 8, 0, 0, 5);
    if (m_3b4 >= 1) {
        setImg("bblv_label", 10, 8, 0, 0, 5);
    } else {
        setImg("bblv_label", 9, 8, 0, 0, 5);
    }
    setImg("atk_label", 5, 8, 0, 0, 5);
    setImg("def_label", 6, 8, 0, 0, 5);
    setImg("heal_label", 7, 8, 0, 0, 5);
    if (FUNC_UNIT_VIRTUALLY && m_404) {
        setImg("febp_label", 11, 8, 0, 0, 5);
    }

    {
        std::string str = "";
        str += CommonUtils::IntToString(lv);
        str += "/";
        str += CommonUtils::IntToString(mst->getMaxLv());
        LayoutCache* l = m_208->getObject("now_lv");
        size_t len = str.length();
        float scale = 5.0f / len * 0.7f;
        if (len < 6) scale = 0.7f;
        float py = l->getY() + l->getHeight() * (1.0f - scale) * -0.25f;
        float px = l->getX() + l->getWidth();
        setStatusNum(8, type, "lv_num", px, py, cocos2d::CCPoint(1.0f, 0.0f), str, cocos2d::ccc3(0xff, 0xff, 0xff), scale);
    }

    setStatusNum(8, type, "hp_num", m_208->getObject("now_hp"), CommonUtils::IntToString(status->getHp()));
    setStatusNum(8, type, "def_num", m_208->getObject("now_def"), CommonUtils::IntToString(status->getDef()));

    {
        std::string str = "";
        str += CommonUtils::IntToString(m_3bc);
        str += "/";
        str += CommonUtils::IntToString(m_3a8);
        setStatusNum(8, type, "bblv_num", m_208->getObject("now_bblv"), str);
    }

    if (FUNC_UNIT_VIRTUALLY && m_404) {
        int bp = m_338->getFeMaxUsableBP();
        if (m_4f8 < m_4fc) bp = m_500;
        std::string str = "";
        str += CommonUtils::IntToString(m_3cc);
        str += "/";
        str += CommonUtils::IntToString(bp);
        setStatusNum(8, type, "febp_num", m_208->getObject("now_febp"), str);
    }

    setStatusNum(8, type, "atk_num", m_208->getObject("now_atk"), CommonUtils::IntToString(status->getAtk()));
    setStatusNum(8, type, "heal_num", m_208->getObject("now_heal"), CommonUtils::IntToString(status->getHeal()));
}
void UnitMixPlayScene::setLayoutControl(LayoutControl* lc)
{
    if (FUNC_UNIT_VIRTUALLY && m_404) {
        std::string id = lc->getCustomID();
        if (id == "lvup_label") lc->setY(lc->getY() + 15.0f);
        if (id == "rest_exp") lc->setY(lc->getY() + 15.0f);
        if (id == "exp_bar") lc->setY(lc->getY() + 15.0f);
        if (id == "bonus_text") lc->setY(lc->getY() + 15.0f);
        if (id == "level_up") lc->setY(lc->getY() + 15.0f);
    }
    std::string id = lc->getCustomID();
    float off = GameLayer::getOffsetY();
    if (off != 0.0f) {
        if (id.compare("skip_btn") == 0) lc->setY(lc->getY() - off);
        else if (id.compare("unit_comment") == 0) lc->setHeight(lc->getHeight() - off);
    }
    m_208->addObject(lc);
}
void UnitMixPlayScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    ScriptEngine::shared()->setGameScene(this);
    if (!(m_170 & 1)) {
        GameLayer::shared()->clear(0x41);
        GameLayer::shared()->clearWork();
        slideOutHeader();
        slideOutTicker();
    }
}
void UnitMixPlayScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void UnitMixPlayScene::initSubHeader() {  }
static inline void setSkipButton(GameScene* scene, bool flag) {
    SpriteButton* btn = scene->getCacheSpriteButton("skip_btn", "");
    btn->setIsVisible(flag);
    btn->setIsEnable(flag);
}
static inline std::string elemKey_bf36(int i) {
    std::string key = "elem_unit";
    key += CommonUtils::IntToString(i);
    return key;
}
void UnitMixPlayScene::updateEvent() {
    if (m_340 == 0) {
        m_344 = 0;
        LayoutCache* lc = m_208->getObject("base_unit");
        float x = lc->getX();
        float w = lc->getWidth();
        float y = lc->getY();
        float h = lc->getHeight();
        int ix = x + w * 0.5f; int iy = y + h * 0.5f; float px = ix; float py = iy;
        std::string path = CommonUtils::getLocalPath("ConvCircleSet.sam");
        std::string addPath = CommonUtils::getLocalPath("ConvCircleSetAdd.sam");
        m_488 = SuperAnimList::shared()->addAnime(3, path, px, py, 0, 0, addPath, 0xb);
        std::string circlePath = CommonUtils::getLocalPath("ConvCircleAdd.sam");
        m_498 = SuperAnimList::shared()->addAnime(3, circlePath, px, py);
        m_498->setScale(0.0f);
        for (int i = 0; i < 5; i++) {
            std::string key = elemKey_bf36(i);
            EdgeAnime* anime = getCacheAnime(key, "unit_anime");
            if (anime) {
                float ax = anime->getAnimeX();
                float ay = anime->getAnimeY();
                m_4a0[i] = SuperAnimList::shared()->addAnime(3, circlePath, (int)ax, (int)ay);
                m_4a0[i]->setScale(0.0f);
            }
        }
        m_4e8 = 0;
        m_340 = 1;
    }
    if (m_340 == 1) {
        if (m_488) {
            bool conv = false;
            int frame = ((SuperAnim::SuperAnimNode*)m_488)->GetCurFrame();
            bool fin = m_488->isFinished();
            if (frame < 0x9b && fin) {
                m_4e8 = 0x9b;
                frame = 0x9b;
            }
            if (frame < 0x9b) {
                switch (m_4e8) {
                case 0:
                    if (frame >= 0x14) { m_4e8 = 0x14; frame = 0x14; }
                    break;
case 0x14:
                    if (frame >= 0x3c) { m_4e8 = 0x3c; frame = 0x3c; }
                    break;
case 0x3c:
                    if (frame >= 0x6e) { m_4e8 = 0x6e; frame = 0x6e; }
                    break;
case 0x6e:
                    if (frame >= 0x82) { m_4e8 = 0x82; frame = 0x82; }
                    break;
                }
                switch (frame) {
                case 0x14:
                    if (m_498) m_498->setScale(0.75f);
                    for (int i = 0; i < 5; i++) {
                        if (m_4a0[i]) m_4a0[i]->setScale(0.75f);
                    }
                    break;
                case 0x3c:
                    for (unsigned int i = 0; i < 5; i++) {
                        std::string key = "elem_unit"; key += CommonUtils::IntToString(i);
                        cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
                        if (i < list->count()) {
                            UserUnitInfo* unit = list->getObjectAtIndex(i);
                            if (unit) {
                                EdgeAnime* anime = getCacheAnime(key, "unit_anime");
                                cocos2d::CCPoint pos = cocos2d::CCDirector::sharedDirector()->convertToGL(ccp(anime->getAnimeX(), anime->getAnimeY()));
                                anime->runEdgeAction(cocos2d::CCSequence::create(cocos2d::CCDelayTime::create(0.5f), cocos2d::CCScaleTo::create(0.8f, 0.0f, 2.5f), NULL));
                                float ex = anime->getAnimeX();
                                float ey = anime->getAnimeY() - 40.0f;
                                float ey2 = anime->getAnimeY();
                                std::string prt = CommonUtils::getLocalPath("effect_prt_500.plist");
                                int ix = ex;
                                int iy = ey;
                                int iy2 = ey2;
                                std::string prt2 = CommonUtils::getLocalPath("effect_prt_500_2.plist");
                                ParticleAnime* p1 = (ParticleAnime*)playParticle(10, ix, iy, 10, prt);
                                ParticleAnime* p2 = (ParticleAnime*)playParticle(3, ix, iy2, 10, prt2);
                                setCacheParticleAnime("partic", "anim1_" + CommonUtils::IntToString(i), p1);
                                setCacheParticleAnime("partic", "anim2_" + CommonUtils::IntToString(i), p2);
                                m_494 = 0x3c;
                            }
                        }
                    }
                    SoundPlayer::shared()->playLocalSe("bf110_zin_union011.mp3");
                    break;
                case 0x6e:
                    SoundPlayer::shared()->playLocalSe("bf110_zin_union021.mp3");
                    break;
                case 0x82: {
                    if (m_498) m_498->setScale(0.0f);
                    for (int i = 0; i < 5; i++) {
                        if (m_4a0[i]) m_4a0[i]->setScale(0.0f);
                    }
                    EdgeAnime* anime = getCacheAnime("unit", "base_unit");
                    if (anime) {
                        int ax = anime->getAnimeX();
                        int ay = anime->getAnimeY();
                        playParticle(10, ax, ay, 10, CommonUtils::getLocalPath("eff_page_202_9.plist"));
                        playParticle(10, ax, ay, 10, CommonUtils::getLocalPath("eff_page_202_10.plist"));
                    }
                    break;
                }
                }
            } else {
                convEndCircle();
                conv = true;
                frame = 0x9b;
            }
            if (m_494 != -1) {
                int v = 0xff - (frame - m_494) * 10;
                int opacity = v < 0 ? 0 : v;
                for (int i = 0; i < 5; i++) {
                    std::string key = elemKey_bf36(i);
                    EdgeAnime* anime = getCacheAnime(key, "unit_anime");
                    if (anime) anime->setOpacity(opacity);
                }
                if (v < 0) m_494 = -1;
            }
            if (m_488->isFinished() || conv) m_340 = 4;
        }
        if (!m_488) m_340 = 4;
    }
    if (m_340 == 4) {
        std::string se = "";
        ConvSuccessSet();
        m_340 = 5; m_344 = 100;
    }
    if (m_340 == 5) {
        int n = m_344 - 1;
        if (n >= 0) { m_344 = n; return; }
        bool end = true;
        if (m_418) {
            int cur = reinterpret_cast<SuperAnim::SuperAnimNode*>(m_418)->GetCurFrame();
            int old = m_4c8;
            m_4c8 = cur;
            if (m_418->isFinished()) m_418->setEnable(false);
            else if (cur != old) end = false;
        }
        if (end) m_340 = 6;
    }
    if (m_340 == 6) {
        setUnitComment();
        m_340 = 7;
    }
    if (m_340 == 7) {
        CommonScriptEngine::shared()->process();
        m_340 = 8;
    }
    if (m_340 == 8) {
        slideInLayerFromLeft(8, 0.6f, 0.0f);
        m_340 = 9;
    }
    if (m_340 == 9) {
        if (!isSlideLayer(8)) {
            LayoutCache* lc = m_208->getObject("skip_btn");
            float x = lc->getX() + 0.0f;
            float y = lc->getY() - 2.0f;
            SpriteButton* btn = SpriteButton::initForChangeSprite(0xf, x, y, 0,
                BaseScene::getTextureForResource("sub_square2_btn1.png"),
                BaseScene::getTextureForResource("skip_btn_label1.png"),
                BaseScene::getTextureForResource("sub_square2_btn2.png"),
                BaseScene::getTextureForResource("skip_btn_label2.png"));
            setCacheSpriteButton("skip_btn", "", btn);
            m_340 = 10;
        }
    }
    if (m_340 == 10) {
        if (m_510) {
            m_340 = 0xb;
            m_344 = 30;
        } else {
            m_340 = 0xf;
        }
    }
    if (m_340 == 0xb) {
        if (m_344 > 0) { m_344--; return; }
        m_4f0 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("UnitTypeChange.sam"), BaseScene::getScreenWidth() / 2,
            BaseScene::getScreenHeight() * 0.37 + 0.0, CommonUtils::getLocalPath("UnitTypeChangeAdd.sam"));
        m_4f0->setScale(m_4f0->getScale() * 0.9);
        GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
        GameLayer::shared()->setVisible(13, true);
        setAfterType(0, m_360);
        m_340 = 0xc;
    }
    if (m_340 == 0xc) {
        if (m_4f0->isFinished()) { m_340 = 0xd; return; }
    }
    if (m_340 == 0xd) {
        m_340 = 0xe;
    }
    if (m_340 == 0xe) {
        if (!isSlideLayer(10)) {
            setSkipButton(this, false);
            m_340 = 0x42;
        }
    }
    if (m_340 == 0xf) {
        m_340 = 0x10;
        m_344 = 30;
    }
    if (m_340 == 0x10) {
        if (m_344 > 0) { m_344--; return; }
        int need = GameUtils::getNeedUnitExp(m_338->getUnitID(), m_350 + 1);
        if (need >= 0) {
            int step = CommonUtils::calcPercent(need, 2.0);
            if (step < 1) step = 1;
            for (unsigned int i = 0; i < step; i++) {
                int next = GameUtils::getNeedUnitExp(m_338->getUnitID(), m_350 + 1);
                m_36c--;
                m_354++;
                if (m_354 >= next) {
                    setRestExp();
                    m_340 = 0x12;
                    return;
                }
                if (m_36c <= 0) {
                    m_340 = 0x11;
                    break;
                }
            }
            setRestExp();
        } else {
            m_354 = 0;
            setRestExp();
            m_340 = 0x11;
            return;
        }
    }
    if (m_340 == 0x11) {
        m_340 = 0x17;
    }
    if (m_340 == 0x12) {
        setRestExp();
        m_354 = 0;
        m_350++;
        if (m_420) m_420->release();
        LayoutCache* lc = m_208->getObject("level_up");
        float x = lc->getX();
        float y = lc->getY();
        float w = lc->getWidth();
        float h = lc->getHeight();
        m_420 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("LevelUp.sam"), x + w * 0.5f, y + h * 0.5f);
        m_420->retain();
        setNowStatus(m_350 - 1, false);
        setAfterStatus(m_350 - 1, m_350);
        GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
        GameLayer::shared()->setVisible(13, true);
        SoundPlayer::shared()->playLocalSe("bf111_zin_unit_lvup.mp3");
        m_340 = 0x13;
        m_344 = 50;
    }
    if (m_340 == 0x13) {
        if (m_344 > 0) m_344--;
        else m_344 = 0;
        if (m_344 == 0) m_340 = 0x14;
    }
    if (m_340 == 0x15) {
        slideOutLayerToLeft(10, 0.3f, 0.0f);
        setNowStatus(m_350, false);
        GameLayer::shared()->setVisible(13, false);
        m_340 = 0x16;
        m_344 = 0;
    }
    if (m_340 == 0x16) {
        if (!isSlideLayer(10)) {
            m_340 = 0x10;
            m_420->setEnable(false);
        }
    }
    if (m_340 == 0x17) {
        if (m_370 > 0 || m_374 > 0 || m_378 > 0 || m_37c > 0) {
            setSkipButton(this, true);
            m_340 = 0x18;
            m_344 = 30;
        } else {
            setSkipButton(this, false);
            m_340 = 0x1d;
        }
    }
    if (m_340 == 0x18) {
        if (m_344 > 0) { m_344--; return; }
        LayoutCache* lc = m_208->getObject("level_up");
        float x = lc->getX();
        float y = lc->getY();
        float w = lc->getWidth();
        float h = lc->getHeight();
        m_428 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("StatusUpNorm.sam"), x + w * 0.5f, y + h * 0.5f,
            CommonUtils::getLocalPath("StatusUpAdd.sam"));
        m_428->retain();
        setParamUpStatus();
        GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
        GameLayer::shared()->setVisible(13, true);
        m_340 = 0x19;
    }
    if (m_340 == 0x19) {
        if (--m_344 < 0) m_344 = 0;
        if (m_344 == 0) m_340 = 0x1a;
    }
    if (m_340 == 0x1b) {
        slideOutLayerToLeft(10, 0.3f, 0.0f);
        setNowStatus(m_360, true);
        GameLayer::shared()->setVisible(13, false);
        m_340 = 0x1c;
        m_344 = 0;
    }
    if (m_340 == 0x1c) {
        if (!isSlideLayer(10)) {
            m_340 = 0x1d;
            m_428->setEnable(false);
        }
    }
    if (m_340 == 0x1d) {
        if (m_390 > m_380 || m_394 > m_384 || m_398 > m_388 || m_39c > m_38c) {
            setSkipButton(this, true);
            m_340 = 0x1e;
            m_344 = 30;
        } else {
            setSkipButton(this, false);
            m_340 = 0x23;
        }
    }
    if (m_340 == 0x1e) {
        if (m_344 > 0) { m_344--; return; }
        LayoutCache* lc = m_208->getObject("level_up");
        float x = lc->getX();
        float y = lc->getY();
        float w = lc->getWidth();
        float h = lc->getHeight();
        m_430 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("BraveBurstLevelUp.sam"), x + w * 0.5f, y + h * 0.5f, 0, 10,
            CommonUtils::getLocalPath("BraveBurstLevelUpAdd.sam"));
        m_430->retain();
        GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
        m_340 = 0x1f;
    }
    if (m_340 == 0x1f) {
        if (--m_344 < 0) m_344 = 0;
        if (m_344 == 0) m_340 = 0x20;
    }
    if (m_340 == 0x21) {
        slideOutLayerToLeft(10, 0.3f, 0.0f);
        setNowStatus(m_360, true);
        GameLayer::shared()->setVisible(13, false);
        m_340 = 0x22;
        m_344 = 0;
    }
    if (m_340 == 0x22) {
        if (!isSlideLayer(10)) {
            m_340 = 0x23;
            m_430->setEnable(false);
        }
    }
    if (m_340 == 0x23) {
        if (m_3dc == -1 && m_3e0 != -1) {
            setSkipButton(this, true);
            m_340 = 0x24;
            m_344 = 30;
        } else {
            setSkipButton(this, false);
            m_340 = 0x34;
        }
    }
    if (m_340 == 0x24) {
        if (m_344 > 0) { m_344--; return; }
        LayoutCache* lc = m_208->getObject("level_up");
        float x = lc->getX();
        float y = lc->getY();
        float w = lc->getWidth();
        float h = lc->getHeight();
        m_438 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("SpherePlusNorm.sam"), x + w * 0.5f, y + h * 0.5f, 0, 10,
            CommonUtils::getLocalPath("SpherePlusAdd.sam"));
        m_438->retain();
        GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
        m_340 = 0x25;
    }
    if (m_340 == 0x25) {
        if (--m_344 < 0) m_344 = 0;
        if (m_344 == 0) m_340 = 0x26;
    }
    if (m_340 == 0x27) {
        slideOutLayerToLeft(10, 0.3f, 0.0f);
        m_340 = 0x28;
        m_344 = 0;
    }
    if (m_340 == 0x28) {
        if (!isSlideLayer(10)) {
            m_340 = 0x34;
            m_438->setEnable(false);
        }
    }
    if (m_340 == 0x34) {
        if (m_3e4) {
            setSkipButton(this, true);
            m_340 = 0x35;
            m_344 = 30;
        } else {
            setSkipButton(this, false);
            m_340 = 0x3b;
        }
    }
    if (m_340 == 0x35) {
        if (m_344 > 0) { m_344--; return; }
        LayoutCache* lc = m_208->getObject("level_up");
        float x = lc->getX();
        float y = lc->getY();
        float w = lc->getWidth();
        float h = lc->getHeight();
        m_440 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("ExtraSkillPlus.sam"), x + w * 0.5f, y + h * 0.5f + 20.0f, 0, 10,
            CommonUtils::getLocalPath("ExtraSkillPlusAdd.sam"));
        m_440->retain();
        GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
        m_340 = 0x36;
    }
    if (m_340 == 0x36) {
        if (m_440->isFinished()) {
            GameLayer::shared()->getLayer(7)->setVisible(false);
            addExtraSkillText();
        }
    }
    if (m_340 == 0x37) {
        if (isSlideLayer(10)) return;
        setSkipButton(this, false);
        m_340 = 0x38;
    }
    if (m_340 == 0x39) {
        slideOutLayerToLeft(10, 0.3f, 0.0f);
        m_340 = 0x3a;
    }
    if (m_340 == 0x3a) {
        if (!isSlideLayer(10)) m_340 = 0x3b;
    }
    if (m_340 == 0x3b) {
        if (m_3e5) {
            setSkipButton(this, true);
            m_340 = 0x3c;
            m_344 = 30;
        } else {
            setSkipButton(this, false);
            m_340 = 0x29;
        }
    }
    if (m_340 == 0x3c) {
        if (m_344 > 0) { m_344--; return; }
        LayoutCache* lc = m_208->getObject("level_up");
        float x = lc->getX();
        float y = lc->getY();
        float w = lc->getWidth();
        float h = lc->getHeight();
        m_448 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("ExtraSkillMinus.sam"), x + w * 0.5f, y + h * 0.5f + 20.0f, 0, 10,
            CommonUtils::getLocalPath("ExtraSkillMinusAdd.sam"));
        m_448->retain();
        GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
        m_340 = 0x3d;
    }
    if (m_340 == 0x3d) {
        if (m_448->isFinished()) {
            GameLayer::shared()->getLayer(7)->setVisible(false);
            absExtraSkillText();
        }
    }
    if (m_340 == 0x3e) {
        if (isSlideLayer(10)) return;
        setSkipButton(this, false);
        m_340 = 0x3f;
    }
    if (m_340 == 0x40) {
        slideOutLayerToLeft(10, 0.3f, 0.0f);
        m_340 = 0x41;
    }
    if (m_340 == 0x41) {
        if (!isSlideLayer(10)) {
            m_340 = 0x29;
            GameLayer::shared()->getLayer(7)->setVisible(true);
            GameLayer::shared()->clear(9);
        }
    }
    if (m_340 == 0x29) {
        GameLayer::shared()->clear(9);
        ScrlLayer* layer = GameLayer::shared()->getLayer(10);
        if (layer) layer->clearClip();
        GameLayer::shared()->getLayer(7)->setVisible(true);
        if (m_3ac < m_3b0) {
            setSkipButton(this, true);
            m_340 = 0x2a;
            m_344 = 30;
        } else if (FUNC_UNIT_VIRTUALLY && m_3c4 < m_3c8 && m_404) {
            setSkipButton(this, true);
            m_340 = 0x2f;
            m_344 = 30;
        } else {
            setSkipButton(this, false);
            m_340 = 0x42;
        }
    }
    if (m_340 == 0x2a) {
        if (m_344 > 0) { m_344--; return; }
        m_3c0 = m_3b0;
        m_450 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("BraveBurstLevelUp.sam"), BaseScene::getScreenWidth() / 2,
            BaseScene::getScreenHeight() / 2, CommonUtils::getLocalPath("BraveBurstLevelUpAdd.sam"));
        m_450->retain();
        setBBUpStatus();
        GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
        GameLayer::shared()->setVisible(13, true);
        m_340 = 0x2b;
    }
    if (m_340 == 0x2b) {
        if (m_450->isFinished()) m_340 = 0x2c;
    }
    if (m_340 == 0x2d) {
        m_3bc = m_3b0;
        setNowStatus(m_360, true);
        GameLayer::shared()->setVisible(13, false);
        slideOutLayerToLeft(10, 0.3f, 0.0f);
        m_340 = 0x2e;
    }
    if (m_340 == 0x2e) {
        if (!isSlideLayer(10)) {
            setSkipButton(this, false);
            m_340 = 0x42;
        }
    }
    if (m_340 == 0x2f) {
        int n = m_344 - 1;
        if (n >= 0) { m_344 = n; return; }
        m_3d0 = m_3c8;
        m_504 = m_4fc;
        if (m_4f8 != m_4fc) {
            m_468 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("SPPlus.sam"), BaseScene::getScreenWidth() / 2,
                BaseScene::getScreenHeight() / 2, CommonUtils::getLocalPath("SPPlusAdd.sam"));
            m_468->setPosition(m_468->getAnmX(), m_468->getAnmY() + m_468->getContentSize().height * -0.25f);
        } else {
            m_468 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("Spkakutoku.sam"), BaseScene::getScreenWidth() / 2,
                BaseScene::getScreenHeight() / 2, CommonUtils::getLocalPath("SpkakutokuAdd.sam"));
        }
        m_468->retain();
        setFePointStatus();
        GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
        GameLayer::shared()->setVisible(13, true);
        m_340 = 0x30;
    }
    if (m_340 == 0x30) {
        if (m_468->isFinished()) m_340 = 0x31;
    }
    if (m_340 == 0x32) {
        m_3cc = m_3c8;
        m_500 = m_4fc;
        setNowStatus(m_360, true);
        GameLayer::shared()->setVisible(13, false);
        slideOutLayerToLeft(10, 0.3f, 0.0f);
        m_340 = 0x33;
    }
    if (m_340 == 0x33) {
        if (!isSlideLayer(10)) {
            setSkipButton(this, false);
            m_340 = 0x42;
        }
    }
    if (m_340 == 0x44) {
        int n = m_344 - 1;
        if (n >= 0) { m_344 = n; return; }
        EdgeAnime* dummy = getCacheAnime("unit", "base_unit_dummy");
        if (dummy) dummy->setIsVisible(false);
        m_488 = NULL;
        LayoutCache* lc = m_208->getObject("base_unit");
        float x = lc->getX();
        float w = lc->getWidth();
        float y = lc->getY();
        float h = lc->getHeight();
        std::string path = CommonUtils::getLocalPath("ConvCircleSetAdd.sam");
        m_488 = SuperAnimList::shared()->addAnime(0xb, path, (int)(x + w * 0.5f), (int)(y + h * 0.5f));
        ((SuperAnim::SuperAnimNode*)m_488)->setBlendAdd();
        if (m_420) m_420->setVisible(false);
        if (m_450) m_450->setVisible(false);
        if (m_428) m_428->setVisible(false);
        if (m_430) m_430->setVisible(false);
        if (m_438) m_438->setVisible(false);
        if (m_440) m_440->setVisible(false);
        if (m_448) m_448->setVisible(false);
        if (m_468) m_468->setVisible(false);
        if (m_4f0) m_4f0->setVisible(false);
        m_340 = 0x45;
    }
    if (m_340 == 0x45) {
        if (m_488 && m_488->isFinished()) m_340 = 0x46;
        if (m_340 == 0x46) {
            std::string path = CommonUtils::getLocalPath("SuperBraveBurstLevelUpAwakening.sam");
            std::string addPath = CommonUtils::getLocalPath("SuperBraveBurstLevelUpAwakeningAdd.sam");
            m_458 = SuperAnimList::shared()->addAnime(7, path, BaseScene::getScreenWidth() / 2, BaseScene::getScreenHeight() / 2, 0, 100, addPath);
            m_458->retain();
        }
    }
    if (m_340 == 0x47) ubbEffectShake();
    if (m_340 == 0x48) ubbEffectGet();
    if (m_340 == 0x49) ubbEffectEnd();
    if (m_340 == 0x4c) efReleaseEffectShake();
    if (m_340 == 0x4d) efReleaseEffectGet();
    if (m_340 == 0x4e) {
        if (m_470 && m_470->isFinished()) m_340 = 0x4f;
    }
    if (m_340 == 0x55) dbbEffectShake();
    if (m_340 == 0x56) dbbEffectGet();
    if (m_340 == 0x57) {
        if (m_478 && m_478->isFinished()) m_340 = 0x58;
    }
    if (m_340 == 0x42) {
        if (m_480) m_340 = 0x43;
    }
    if (m_340 == 0x43) {
        ScriptEngine::shared()->process();
    }
}
std::string UnitMixPlayScene::getUnitKey(int i)
{
    std::string r = "elem_unit";
    r += CommonUtils::IntToString(i);
    return r;
}
void* UnitMixPlayScene::getElemUnit(int i)
{
    cocos2d::CCMutableArray<UserUnitInfo*>* l = UserState::shared()->getUserUnitList();
    if ((unsigned int)i < l->count()) return l->getObjectAtIndex(i);
    return nullptr;
}
void UnitMixPlayScene::convEndCircle()
{
    SuperAnimList::shared()->removeAllNonCharAnime();
    LayoutCache* lc = m_208->getObject(std::string("base_unit"));
    float x = lc->getX();
    float w = lc->getWidth();
    float y = lc->getY();
    float h = lc->getHeight();
    std::string p1 = CommonUtils::getLocalPath(std::string("ConvEndCircle.sam"));
    std::string p2 = CommonUtils::getLocalPath(std::string("ConvEndCircleAdd.sam"));
    int ix = x + w * 0.5f;
    int iy = y + h * 0.5f;
    #define cx (float)ix
    #define cy (float)iy
    SuperAnimList::shared()->addAnime(3, p1, cx, cy, p2);
    std::string p3 = CommonUtils::getLocalPath(std::string("ConvCircleAdd.sam"));
    SuperAnimEx* s = SuperAnimList::shared()->addAnime(3, p3, cx, cy);
    if (s) s->setScale(0.75f);
}
void UnitMixPlayScene::ConvSuccessSet()
{
    std::string sam = "";
    std::string samAdd = "";
    switch (m_400) {
    case 0:
        sam = "ConvSuccess.sam";
        samAdd = "ConvSuccessAdd.sam";
        break;
    case 1:
        sam = "ConvSuccessBig.sam";
        samAdd = "ConvSuccessBigAdd.sam";
        break;
    case 2:
        sam = "ConvSuccessSuper.sam";
        samAdd = "ConvSuccessSuperAdd.sam";
        break;
    }
    m_418 = SuperAnimList::shared()->addAnime(11, CommonUtils::getLocalPath(sam),
        BaseScene::getScreenWidth() / 2, BaseScene::getScreenHeight() / 2 - 64.0f,
        CommonUtils::getLocalPath(samAdd));
}
void UnitMixPlayScene::setUnitComment()
{
    LayoutCache* lc = m_208->getObject("unit_comment");
    cocos2d::CCRect rect(lc->getX(), lc->getY(), lc->getWidth(), lc->getHeight());
    UnitCommentMstList* list = UnitCommentMstList::shared();
    UnitCommentMst* mst = (UnitCommentMst*)list->getObjectWithKey(m_338->getUnitID());
    std::string script = GameUtils::getScriptText("<anchor=center>" + mst->getCommentMix());
    ScriptEngine* engine = CommonScriptEngine::shared();
    engine->initEngine(7, rect, 16, 5, 8, GameScene::getSystemColor("WHITE_LABEL"), script);
    CommonScriptEngine::shared()->setMsgWaitAnimeEnable(false);
    CommonScriptEngine::shared()->skipSet();
}
void UnitMixPlayScene::setAfterType(int, int lv)
{
    std::string key = "after_st";
    m_210->setIsVisible(key, false);
    MixResultStatus* after = nullptr;
    for (unsigned int i = 0; i < m_348->count(); i++) {
        MixResultStatus* st = m_348->getObjectAtIndex(i);
        if (st->getLv() == lv) {
            after = st;
            break;
        }
    }
    UnitMst* unit = UnitMstList::shared()->getObject(m_338->getUnitID());
    if (after == nullptr) {
        CrashlyticsUtil::crashlyticsCustomLog("after_st is NULL in UnitMixPlayScene::setAfterStatus", "NULL");
        return;
    }
    if (unit == nullptr) {
        CrashlyticsUtil::crashlyticsCustomLog("unit_mst is NULL in UnitMixPlayScene::setAfterStatus", "NULL");
        return;
    }
    {
    LayoutCache* lay = m_208->getObject("after_lv");
    int w = lay->getWidth();
    std::string s = "";
    s += "/";
    s += CommonUtils::IntToString(unit->getMaxLv());
    float y = lay->getY();
    float h = lay->getHeight();
    float ny = h * -0.3f; ny = y + ny * 0.25f;
    void* p1 = setStatusNum(0, key, std::string("maxlv_num"), lay->getX() + (float)w + 60.0f, ny, cocos2d::CCPoint(1.0f, 0.0f), s, cocos2d::ccc3(255, 255, 255), 0.7f);
    BitmapLabelEx* lbl = (BitmapLabelEx*)p1;
    float x2 = lay->getX();
    float wl = lbl->getWidth();
    std::string s2 = "";
    s2 += CommonUtils::IntToString(after->getLv());
    setStatusNum(0, key, std::string("uplv_num"), x2 - wl + (float)w + 60.0f, ny, cocos2d::CCPoint(1.0f, 0.0f), s2, cocos2d::ccc3(0, 0x96, 0xdc), 0.7f);
    LayoutCache* arrow = m_208->getObject("lv_arrow");
    setArrow(13, key, std::string("lv_arrow"), arrow->getX() + 50.0f, arrow->getY(), 12.0f, 12.0f);
    }
    key = "convert_type";
    std::string at = "after_type";
    StringLabelList* list = GameScene::getCacheStringLabelList(key, at);
    if (list == nullptr) {
        std::string name = "";
        UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(UserState::shared()->getSelectUserUnitID());
        if (u != nullptr) {
            UnitTypeMst* t = UnitTypeMstList::shared()->getObject(u->getUnitTypeID());
            if (t != nullptr) {
                name += t->getUnitTypeName();
            }
        }
        list = GraphicUtils::drawStringSingleLineFixLineSpace(13, name.c_str(), (float)(BaseScene::getScreenWidth() / 2) + 20.0f, 72.0f, cocos2d::ccc3(0, 0x96, 0xdc), 1, 30);
        GameScene::setCacheStringLabelList(key, at, list);
    }
    list->setVisible(true);
    at = "convert_arrow";
    GameSprite* arrowSp = GameScene::getCacheSprite(key, at);
    if (arrowSp == nullptr) {
        arrowSp = GameSprite::init(BaseScene::getTextureForResource("arrow_right.png"));
        arrowSp->setAnchorPoint(cocos2d::CCPoint(0.5f, 1.0f));
        arrowSp->setPosition((float)(BaseScene::getScreenWidth() / 2), 74.0f);
        arrowSp->setSize(25.0f, 25.0f);
        GameScene::setCacheSprite(key, at, arrowSp);
        GameLayer::shared()->addChild(13, arrowSp);
    }
    arrowSp->setVisible(true);
}
static inline MixResultStatus* findStatus(UnitMixPlayScene* self, int lv)
{
    for (unsigned int i = 0; i < self->m_348->count(); i++) {
        MixResultStatus* st = self->m_348->getObjectAtIndex(i);
        if (st->getLv() == lv) return st;
    }
    return nullptr;
}
void UnitMixPlayScene::setAfterStatus(int nowLv, int afterLv)
{
    std::string after = "after_st";
    m_210->setIsVisible(after, false);

    MixResultStatus* nowSt = findStatus(this, nowLv);
    MixResultStatus* afterSt = findStatus(this, afterLv);
    UnitMst* mst = UnitMstList::shared()->getObject(m_338->getUnitID());

    if (!nowSt) {
        CrashlyticsUtil::crashlyticsCustomLog("now_st is NULL in UnitMixPlayScene::setAfterStatus", "NULL");
        return;
    }
    if (!afterSt) {
        CrashlyticsUtil::crashlyticsCustomLog("after_st is NULL in UnitMixPlayScene::setAfterStatus", "NULL");
        return;
    }
    if (!mst) {
        CrashlyticsUtil::crashlyticsCustomLog("unit_mst is NULL in UnitMixPlayScene::setAfterStatus", "NULL");
        return;
    }

    if (nowSt->getLv() < afterSt->getLv()) {
        LayoutCache* layout = m_208->getObject("after_lv");
        int width = layout->getWidth();
        std::string maxStr = "";
        maxStr += "/";
        maxStr += CommonUtils::IntToString(mst->getMaxLv());
        size_t len = maxStr.length();
        float scale = 3.0f / len * 0.5f;
        if (len < 4) scale = 0.5f;
        float inv = 1.0f - scale; float y = layout->getY(); float h = layout->getHeight();
        float py = y - 1.0f + h * inv * -0.25f;
        BitmapLabelEx* label = (BitmapLabelEx*)setStatusNum(0, after, "maxlv_num", layout->getX() + static_cast<int>(width), py, cocos2d::CCPoint(1.0f, 0.0f), maxStr, cocos2d::ccc3(255, 255, 255), scale);

        float lx = layout->getX();
        float lw = label->getWidth();
        std::string lvStr = "";
        lvStr += CommonUtils::IntToString(afterSt->getLv());
        size_t lvLen = lvStr.length();
        float lvScale = 2.0f / lvLen * 0.7f;
        if (lvLen < 3) lvScale = 0.7f;
        float ly = layout->getY();
        float lh = layout->getHeight();
        float lvInv = 1.0f - lvScale;
        setStatusNum(0, after, "uplv_num", lx - lw + (int)width, ly + lh * lvInv * -0.25f, cocos2d::CCPoint(1.0f, 0.0f), lvStr, cocos2d::ccc3(0, 150, 220), lvScale);

        LayoutCache* arrow = m_208->getObject("lv_arrow");
        setArrow(13, after, "lv_arrow", arrow->getX(), arrow->getY(), 12.0f, 12.0f);
    }

#define STATUS(getter, afterName, numName, arrowName) \
    if (nowSt->getter() < afterSt->getter()) { \
        LayoutCache* layout = m_208->getObject(afterName); \
        int width = layout->getWidth(); \
        setStatusNum(0, after, numName, layout->getX() + (int)width, layout->getY(), cocos2d::CCPoint(1.0f, 0.0f), CommonUtils::IntToString(afterSt->getter()), cocos2d::ccc3(0, 150, 220)); \
        LayoutCache* arrow = m_208->getObject(arrowName); \
        setArrow(13, after, arrowName, arrow->getX(), arrow->getY(), arrow->getWidth(), arrow->getHeight()); \
    }

    STATUS(getHp, "after_hp", "hp_num", "hp_arrow")
    STATUS(getDef, "after_def", "def_num", "def_arrow")
    STATUS(getAtk, "after_atk", "atk_num", "atk_arrow")
    STATUS(getHeal, "after_heal", "heal_num", "heal_arrow")
}
void UnitMixPlayScene::setParamUpStatus()
{
    setNowStatus(m_360, false);
    std::string key = "after_st";
    m_210->setIsVisible(key, false);
    if (m_370 >= 1) {
        LayoutCache* lc = m_208->getObject("after_hp");
        int wd = lc->getWidth();
        setStatusNum(0, key, "hp_num", lc->getX() + wd, lc->getY(), cocos2d::CCPoint(1.0f, 0.0f), CommonUtils::IntToString(m_370), cocos2d::ccc3(255, 166, 0));
        LayoutCache* lc2 = m_208->getObject("hp_arrow");
        setArrow(13, key, "hp_arrow", lc2->getX(), lc2->getY(), lc2->getWidth(), lc2->getHeight());
    }
    if (m_378 >= 1) {
        LayoutCache* lc = m_208->getObject("after_def");
        int wd = lc->getWidth();
        setStatusNum(0, key, "def_num", lc->getX() + wd, lc->getY(), cocos2d::CCPoint(1.0f, 0.0f), CommonUtils::IntToString(m_378), cocos2d::ccc3(255, 166, 0));
        LayoutCache* lc2 = m_208->getObject("def_arrow");
        setArrow(13, key, "def_arrow", lc2->getX(), lc2->getY(), lc2->getWidth(), lc2->getHeight());
    }
    if (m_374 >= 1) {
        LayoutCache* lc = m_208->getObject("after_atk");
        int wd = lc->getWidth();
        setStatusNum(0, key, "atk_num", lc->getX() + wd, lc->getY(), cocos2d::CCPoint(1.0f, 0.0f), CommonUtils::IntToString(m_374), cocos2d::ccc3(255, 166, 0));
        LayoutCache* lc2 = m_208->getObject("atk_arrow");
        setArrow(13, key, "atk_arrow", lc2->getX(), lc2->getY(), lc2->getWidth(), lc2->getHeight());
    }
    if (m_37c >= 1) {
        LayoutCache* lc = m_208->getObject("after_heal");
        int wd = lc->getWidth();
        setStatusNum(0, key, "heal_num", lc->getX() + wd, lc->getY(), cocos2d::CCPoint(1.0f, 0.0f), CommonUtils::IntToString(m_37c), cocos2d::ccc3(255, 166, 0));
        LayoutCache* lc2 = m_208->getObject("heal_arrow");
        setArrow(13, key, "heal_arrow", lc2->getX(), lc2->getY(), lc2->getWidth(), lc2->getHeight());
    }
}
void UnitMixPlayScene::addExtraSkillText()
{
    LayoutCache* lc = m_208->getObject("unit_comment");
    float y = lc->getY();
    int sw = CommonUtils::getScreenWidth();
    ScrlLayer* layer = GameLayer::shared()->getLayer(10);
    if (layer) {
        layer->setClip(0.0f, 0.0f, (float)CommonUtils::getScreenWidth(), (float)(BaseScene::getScreenHeight() / 2));
    }
    
    cocos2d::_ccColor3B color = GameScene::getSystemColor("INFO_LABEL");
    
    std::string skill = getAddExtraSkill();
    if (!skill.empty()) {
        std::string v = getText("UNIT_MIX_EFFECT_UBB_GET1") + skill + getText("UNIT_MIX_EFFECT_UBB_GET2");
float y1 = (int)y + 10.0f; int w = sw - 50; ubbTextEffectSet(9, getText("UNIT_MIX_EFFECT_EXPASSIVE_NAME"), color, 25.0f, (int)y1, w, 14, true);ubbTextEffectSet(9, v, color, 25.0f, (int)((int)y + 30.0f), w, 14, false);
    }
    m_340 = 0x37;
}
void UnitMixPlayScene::absExtraSkillText()
{
    LayoutCache* lc = m_208->getObject("unit_comment");
    float y = lc->getY();
    int sw = CommonUtils::getScreenWidth();
    ScrlLayer* layer = GameLayer::shared()->getLayer(10);
    if (layer) {
        layer->setClip(0.0f, 0.0f, (float)CommonUtils::getScreenWidth(), (float)(BaseScene::getScreenHeight() / 2));
    }
    
    cocos2d::_ccColor3B color = GameScene::getSystemColor("INFO_LABEL");
    
    std::string skill = getAbsExtraSkill();
    if (!skill.empty()) {
        std::string v = getText("UNIT_MIX_EFFECT_UBB_GET1") + skill + getText("UNIT_MIX_EFFECT_EX_ABS");
float y1 = (int)y + 10.0f; int w = sw - 50; ubbTextEffectSet(9, getText("UNIT_MIX_EFFECT_EXPASSIVE_NAME"), color, 25.0f, (int)y1, w, 14, true);ubbTextEffectSet(9, v, color, 25.0f, (int)((int)y + 30.0f), w, 14, false);
    }
    m_340 = 62;
}
void UnitMixPlayScene::setBBUpStatus()
{
    setNowStatus(m_360, true); std::string afterSt = "after_st";
    m_210->setIsVisible(afterSt, false);
    if (m_3bc < m_3c0) {
        LayoutCache* lc = m_208->getObject("after_bblv");
        float w = lc->getWidth();
        std::string txt;
        txt += "/";
        txt += CommonUtils::IntToString(m_3a8);
        BitmapLabelEx* lbl = setStatusNum(0, afterSt, "maxskilllv_num", lc->getX() + (float)(int)w, lc->getY() - 1.0f, cocos2d::CCPoint(1.0f, 0.0f), txt, cocos2d::ccc3(0xff, 0xff, 0xff), 0.5f);
        float lx = lc->getX();
        float lw = lbl->getWidth();
        std::string t2;
        t2 += CommonUtils::IntToString(m_3c0);
        setStatusNum(0, afterSt, "upskilllv_num", lx - lw + (float)(int)w, lc->getY(), cocos2d::CCPoint(1.0f, 0.0f), t2, cocos2d::ccc3(0x00, 0x96, 0xdc));
        LayoutCache* arrow = m_208->getObject("bblv_arrow");
        setArrow(13, afterSt, "bblv_arrow", arrow->getX(), arrow->getY(), arrow->getWidth(), arrow->getHeight());
    }
}
void UnitMixPlayScene::setFePointStatus()
{
    setNowStatus(m_360, true);
    std::string k1 = "after_st";
    m_210->setIsVisible(k1, false);
    if (m_3cc < m_3d0) {
        UserUnitInfo* ui = m_338;
        int a = m_500;
        int b = m_504;
        int maxBP = ui->getFeMaxUsableBP();
        LayoutCache* lc = m_208->getObject("after_febp");
        int wd = (int)lc->getWidth();
        if (a < b)
            wd = (int)((float)wd * 1.3f);
        std::string sfx = "/" + CommonUtils::IntToString(maxBP);
        BitmapLabelEx* lbl = (BitmapLabelEx*)setStatusNum(0, k1, "maxfebp_num", lc->getX() + (float)wd, lc->getY() - 1.0f, cocos2d::CCPoint(1.0f, 0.0f), sfx,
                     a < b ? cocos2d::ccc3(0, 150, 220) : cocos2d::ccc3(255, 255, 255),
                     a < b ? 0.7f : 0.5f);
        float fx = lc->getX() - lbl->getWidth();
        std::string up = CommonUtils::IntToString(m_3d0);
        setStatusNum(0, k1, "upfebp_num", fx + (float)wd, lc->getY(), cocos2d::CCPoint(1.0f, 0.0f), up, cocos2d::ccc3(0, 150, 220));
        LayoutCache* arr = m_208->getObject("febp_arrow");
        setArrow(13, k1, "febp_arrow", arr->getX(), arr->getY(), arr->getWidth(), arr->getHeight());
    }
}
void UnitMixPlayScene::ubbEffectShake()
{
    int n = m_344 - 1;
    if (n >= 0) {
        m_344 = n;
        return;
    }
    EdgeAnime* ea = getCacheAnime("unit", "base_unit_dummy");
    if (ea)
        ea->setIsVisible(false);
    m_488 = nullptr;
    LayoutCache* lc = m_208->getObject("base_unit");
    float x = lc->getX();
    float w = lc->getWidth();
    float y = lc->getY();
    float h = lc->getHeight();
    std::string path = CommonUtils::getLocalPath("UBBAwakeningAdd.sam");
    SuperAnimList* list = SuperAnimList::shared();
    m_488 = list->addAnime(11, path, (float)(int)(x + w * 0.5f), (float)(int)(y + h * 0.5f));
    ((SuperAnim::SuperAnimNode*)m_488)->setBlendAdd();
    if (m_420) m_420->setVisible(false);
    if (m_450) m_450->setVisible(false);
    if (m_428) m_428->setVisible(false);
    if (m_430) m_430->setVisible(false);
    if (m_438) m_438->setVisible(false);
    if (m_458) m_458->setVisible(false);
    if (m_440) m_440->setVisible(false);
    if (m_448) m_448->setVisible(false);
    if (m_468) m_468->setVisible(false);
    m_340 = 72;
}
void UnitMixPlayScene::ubbEffectGet()
{
    if (m_488 && m_488->isFinished())
        m_340 = 0x49;
    if (m_340 == 0x49) {
        std::string path1 = CommonUtils::getLocalPath("UltimateBraveBurstAwakening.sam");
        std::string path2 = CommonUtils::getLocalPath("UltimateBraveBurstAwakeningAdd.sam");
        m_460 = SuperAnimList::shared()->addAnime(10, path1, (float)(BaseScene::getScreenWidth() / 2), (float)(BaseScene::getScreenHeight() / 2), 0, 100, path2);
        m_460->retain();
    }
}
void UnitMixPlayScene::ubbEffectEnd()
{
    if (m_460 && ((SuperAnimEx*)m_460)->isFinished()) {
        LayoutCache* lc = m_208->getObject("unit_comment");
        float y = lc->getY();
        int sw = CommonUtils::getScreenWidth();
        ScrlLayer* layer = GameLayer::shared()->getLayer(10);
        if (layer) {
            float fw = (float)CommonUtils::getScreenWidth();
            layer->setClip(0.0f, 0.0f, fw, (float)(BaseScene::getScreenHeight() / 2));
        }
        int yi = (int)y;
        int xw = sw - 50;
        cocos2d::_ccColor3B color = GameScene::getSystemColor("INFO_LABEL");
        y = (float)yi;
        std::string ubb = getUbbName();
        if (!ubb.empty()) {
            std::string a = getText("UNIT_MIX_EFFECT_UBB_GET1") + ubb + getText("UNIT_MIX_EFFECT_UBB_GET2");
            ubbTextEffectSet(8, getText("UNIT_MIX_EFFECT_UBB_NAME"), color, 25.0f, (float)(int)(y + 10.0f), xw, 14, true);
            ubbTextEffectSet(8, a, color, 25.0f, (float)(int)(y + 30.0f), xw, 14, false);
        }
        {
            std::string e = getExtraPassive();
            if (!e.empty()) {
                std::string b = getText("UNIT_MIX_EFFECT_UBB_GET1") + e + getText("UNIT_MIX_EFFECT_UBB_GET2");
                ubbTextEffectSet(8, getText("UNIT_MIX_EFFECT_EXPASSIVE_NAME"), color, 25.0f, (float)(int)(y + 50.0f), xw, 14, true);
                ubbTextEffectSet(8, b, color, 25.0f, (float)(int)(y + 70.0f), xw, 14, false);
            }
            m_340 = 74;
        }
    }
}
void UnitMixPlayScene::efReleaseEffectShake()
{
    int n = m_344 - 1;
    if (n >= 0) {
        m_344 = n;
        return;
    }
    EdgeAnime* ea = getCacheAnime("unit", "base_unit_dummy");
    if (ea)
        ea->setIsVisible(false);
    m_488 = nullptr;
    LayoutCache* lc = m_208->getObject("base_unit");
    float x = lc->getX();
    float w = lc->getWidth();
    float y = lc->getY();
    float h = lc->getHeight();
    std::string path = CommonUtils::getLocalPath("SpUnlocking1Add.sam");
    SuperAnimList* list = SuperAnimList::shared();
    m_488 = list->addAnime(11, path, (float)(int)(x + w * 0.5f), (float)(int)(y + h * 0.5f));
    ((SuperAnim::SuperAnimNode*)m_488)->setBlendAdd();
    if (m_420) m_420->setVisible(false);
    if (m_450) m_450->setVisible(false);
    if (m_428) m_428->setVisible(false);
    if (m_430) m_430->setVisible(false);
    if (m_438) m_438->setVisible(false);
    if (m_458) m_458->setVisible(false);
    if (m_440) m_440->setVisible(false);
    if (m_448) m_448->setVisible(false);
    if (m_468) m_468->setVisible(false);
    m_340 = 0x4d;
}
void UnitMixPlayScene::efReleaseEffectGet()
{
    if (m_488 && m_488->isFinished())
        m_340 = 0x4e;
    if (m_340 == 0x4e) {
        std::string path1 = CommonUtils::getLocalPath("SpUnlocking2.sam");
        std::string path2 = CommonUtils::getLocalPath("SpUnlocking2Add.sam");
        m_470 = SuperAnimList::shared()->addAnime(10, path1, (float)(BaseScene::getScreenWidth() / 2), (float)(BaseScene::getScreenHeight() / 2), 0, 100, path2);
        m_470->retain();
    }
}
void UnitMixPlayScene::efReleaseEffectEnd()
{
    if (m_470 && m_470->isFinished())
        m_340 = 0x4f;
}
void UnitMixPlayScene::dbbEffectShake()
{
    int n = m_344 - 1;
    if (n >= 0) {
        m_344 = n;
        return;
    }
    EdgeAnime* ea = getCacheAnime("unit", "base_unit_dummy");
    if (ea)
        ea->setIsVisible(false);
    m_488 = nullptr;
    LayoutCache* lc = m_208->getObject("base_unit");
    float x = lc->getX();
    float w = lc->getWidth();
    float y = lc->getY();
    float h = lc->getHeight();
    std::string path = CommonUtils::getLocalPath("UBBAwakeningAdd.sam");
    SuperAnimList* list = SuperAnimList::shared();
    m_488 = list->addAnime(11, path, (float)(int)(x + w * 0.5f), (float)(int)(y + h * 0.5f));
    ((SuperAnim::SuperAnimNode*)m_488)->setBlendAdd();
    if (m_420) m_420->setVisible(false);
    if (m_450) m_450->setVisible(false);
    if (m_428) m_428->setVisible(false);
    if (m_430) m_430->setVisible(false);
    if (m_438) m_438->setVisible(false);
    if (m_458) m_458->setVisible(false);
    if (m_440) m_440->setVisible(false);
    if (m_448) m_448->setVisible(false);
    if (m_468) m_468->setVisible(false);
    m_340 = 0x56;
}
void UnitMixPlayScene::dbbEffectGet() {
    if (m_488 && m_488->isFinished()) m_340 = 0x57;
    if (m_340 == 0x57) {
        std::string path1 = CommonUtils::getLocalPath("DualBraveBurstUnlock.sam");
        std::string path2 = CommonUtils::getLocalPath("DualBraveBurstUnlockAdd.sam");
        m_478 = SuperAnimList::shared()->addAnime(10, path1, BaseScene::getScreenWidth() / 2, BaseScene::getScreenHeight() / 2, 0, 100, path2);
        m_478->retain();
    }
}
void UnitMixPlayScene::dbbEffectEnd() {
    if (m_478 && m_478->isFinished()) m_340 = 0x58;
}
void UnitMixPlayScene::setArrow(int z, std::string a, std::string b, float fa, float fb, float fc, float fd) {
    GameSprite* s = getCacheSprite(a, b);
    if (!s) {
        s = GameSprite::init(BaseScene::getTextureForResource("arrow_right.png"));
        s->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        s->setPosition(fc * 0.5f + fa, fd * 0.5f + fb - 1.0f);
        s->setSize(fc, fd);
        setCacheSprite(a, b, s);
        GameLayer::shared()->addChild(z, s);
    }
    s->setVisible(true);
}
SuperAnimEx* UnitMixPlayScene::setMagicCircle(float a, float b, float c, float d) {
    return SuperAnimList::shared()->addAnime(2, CommonUtils::getLocalPath("ConvCircleBlue.sam"), c * 0.5f + a, d * 0.5f + b);
}
void* UnitMixPlayScene::getResultStatus(int lv)
{
    for (unsigned int i = 0; i < m_348->count(); i++) {
        MixResultStatus* s = m_348->getObjectAtIndex(i);
        if (s->getLv() == lv) return s;
    }
    return nullptr;
}
BitmapLabelEx* UnitMixPlayScene::setStatusNum(int id, std::string key1, std::string key2, float x, float y, cocos2d::CCPoint p, std::string text, cocos2d::_ccColor3B color, float f)
{
    BitmapLabelEx* lbl = getCacheBitmapLabelEx(key1, key2);
    if (!lbl) {
        if (key1 != "after_st") {
            lbl = (BitmapLabelEx*)setBitmapLabel("num32_font.fnt", m_4d0, text, x, y, p, f);
        } else {
            lbl = (BitmapLabelEx*)setBitmapLabel("num32_font.fnt", m_4d8, text, x, y, p, f);
        }
        setCacheBitmapLabelEx(key1, key2, lbl);
    } else {
        lbl->updateString(text.c_str());
    }
    lbl->setColor(color);
    lbl->_setZOrder(5);
    lbl->setUIPosition(x, y + 10.0f);
    lbl->setVisible(true);
    return lbl;
}
BitmapLabelEx* UnitMixPlayScene::setStatusNum(int id, std::string a, std::string b, LayoutCache* lc, std::string c) {
    return setStatusNum(id, a, b, lc, c, cocos2d::ccc3(255, 255, 255));
}
BitmapLabelEx* UnitMixPlayScene::setStatusNum(int id, std::string key1, std::string key2, float x, float y, cocos2d::CCPoint p, std::string text, cocos2d::_ccColor3B color)
{
    return setStatusNum(id, key1, key2, x, y, p, text, color, 0.7f);
}
BitmapLabelEx* UnitMixPlayScene::setStatusNum(int id, std::string key1, std::string key2, LayoutCache* lc, std::string text, cocos2d::_ccColor3B color)
{
    return setStatusNum(id, key1, key2, lc->getX() + lc->getWidth(), lc->getY(), cocos2d::CCPoint(1.0f, 0.0f), text, color);
}
void UnitMixPlayScene::setStatusLabel(int id, std::string key1, std::string key2, LayoutCache* lc, std::string text, cocos2d::_ccColor3B color)
{
    StringLabelList* list = getCacheStringLabelList(key1, key2);
    if (!list) {
        list = GraphicUtils::drawStringSingleLineFixLineSpace(id, std::string(text.c_str()), lc->getX(), lc->getY(), color, 1, lc->getFontSize());
        setCacheStringLabelList(key1, key2, list);
    }
    list->setVisible(true);
}
void UnitMixPlayScene::changeNextScene()
{
    if (m_4e0) {
        GameLayer::shared()->clear(8);
    }
    if (m_440) m_440->deleteAnime();
    if (m_448) m_448->deleteAnime();
    if (m_458) m_458->deleteAnime();
    if (m_460) m_460->deleteAnime();
    if (m_470) m_470->deleteAnime();
    if (m_478) m_478->deleteAnime();
    if (UserDebugInfo::shared()->isDebugMode(0)) {
        changeSceneWithSceneID(0x87);
        return;
    }
    if (ubbNewGetCheck()) {
        UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(UserState::shared()->getSelectUserUnitID());
        pushUnitDetailScene(new UnitStatusInfo(info, false, false), 0x10, 1);
        return;
    }
    if (m_3b4 == 0) {
        if (m_3b8 >= 1) {
            UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(UserState::shared()->getSelectUserUnitID());
            pushUnitDetailScene(new UnitStatusInfo(info, false, false), 0x10, 1);
            return;
        }
    }
    if (getExSkillFlg(1)) {
        UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(UserState::shared()->getSelectUserUnitID());
        pushUnitDetailScene(new UnitStatusInfo(info, false, false), 0x10, 1);
        return;
    }
    UnitMst* mst = UnitMstList::shared()->getObject(m_338->getUnitID());
    if (!mst) return;
    UnitSkillMst* sm = UnitSkillMstList::shared()->getObject(m_338->getSkillID());
    if (!sm) return;
    int maxLv = UnitSkillLevelMstList::shared()->getMaxLevel(sm->getSkillID());
    UnitEvoMst* evo = UnitEvoMstList::shared()->getObjectWithUnitID(m_338->getUnitID());
    bool hasExtra = !m_338->getExtraSkillID().empty() && m_338->getExtraSkillID() != "0";
    if (hasExtra) {
        maxLv = UnitSkillLevelMstList::shared()->getMaxLevel(m_338->getExtraSkillID());
        if (m_338->getUnitLv() == mst->getMaxLv() && m_338->getExtraSkillLv() == maxLv) {
            int r = 0;
            {
                std::string eq = m_338->getEquipItemID2();
                if (eq != "-1") r = mixStatusLimitCheck();
            }
            if (evo != nullptr && r) {
                UserState::shared()->setSelectUserUnitID(m_338->getUserUnitID());
                changeConfirmScene(1, getText("UNIT_MIX_MAX_LEVEL_EVO"));
                return;
            }
        }
    } else {
        if (m_338->getUnitLv() == mst->getMaxLv() && m_338->getSkillLv() == maxLv) {
            int r = 0;
            {
                std::string eq = m_338->getEquipItemID2();
                if (eq != "-1") r = mixStatusLimitCheck();
            }
            if (evo != nullptr && r) {
                UserState::shared()->setSelectUserUnitID(m_338->getUserUnitID());
                changeConfirmScene(1, getText("UNIT_MIX_MAX_LEVEL_EVO"));
                return;
            }
        }
    }
    int lv = m_338->getUnitLv();
    int mx = mst->getMaxLv();
    if (evo != nullptr && lv == mx) {
        UserState::shared()->setSelectUserUnitID(m_338->getUserUnitID());
        changeConfirmScene(0, getText("UNIT_MIX_MAX_LEVEL_EVO"));
        return;
    }
    changeSceneWithSceneID(0x83);
}
bool UnitMixPlayScene::ubbNewGetCheck() {
    if (m_338) {
        UnitMst* mst = UnitMstList::shared()->getObject(m_338->getUnitID());
        if (mst && m_3b4 != 10 && m_3b8 == 10) {
            std::string skill = mst->getUltimateSkillID();
            if (skill.length() > 0) {
                UnitSkillMst* sk = UnitSkillMstList::shared()->getObject(skill); if (sk) return true;
            }
        }
    }
    return false;
}
bool UnitMixPlayScene::mixStatusLimitCheck() {
    int hp = m_338->getExtHp();
    int atk = m_338->getExtAtk();
    int def = m_338->getExtDef();
    int heal = m_338->getExtHeal();
    UnitMst* mst = UnitMstList::shared()->getObject(m_338->getUnitID());
    if (!mst)
        return 1;
    std::vector<std::string> v = CommonUtils::parseList(mst->getParamMax(), ":");
    int a = CommonUtils::StrToInt(v[0]);
    int b = CommonUtils::StrToInt(v[1]);
    int c = CommonUtils::StrToInt(v[2]);
    int d = CommonUtils::StrToInt(v[3]);
    return hp == a && atk == b && def == c && heal == d && mixStatusLimitOverCheck();
}
static inline EdgeAnime* elemC(GameScene* s, std::string& name, int i) { name += CommonUtils::IntToString(i); return s->getCacheAnime(name, "unit_anime"); }
static inline bool checkTaskBonus(UnitMixPlayScene* scene)
{
    if (scene->m_340 != 82)
        return false;
    if (DailyTaskMstList::shared()->getTaskCompleteCount() >= 3)
        return true;
    scene->m_340 = 89;
    return false;
}
bool UnitMixPlayScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchBegan(touch, event);
    if (m_340 >= 1 && m_340 <= 3) {
        for (int i = 0; i < 5; i++) {
            std::string name = "elem_unit";
            EdgeAnime* anime = elemC(this, name, i);
            if (anime) {
                if (anime->isRunnningActions())
                    anime->stopEdgeActions();
                anime->setOpacity(0);
            }
        }
        ParticleAnimeList::shared()->removeAllAnime();
        GameLayer::shared()->clear(3);
        GameLayer::shared()->clear(10);
        GameLayer::shared()->clear(11);
        convEndCircle();
        SoundPlayer::shared()->stopSe();
        m_340 = 4;
    } else if (isTouchObject(0, touch)) {
        GameLayer::shared()->clear(11);
        int level;
        if (m_510) {
            int state = m_340;
            playOkSe();
            if (state <= 11) {
                m_344 = 0;
                m_340 = 11;
            } else {
                m_340 = 66;
            }
        } else if ((level = m_338->getUnitLv()) == m_350 && (m_370 > 0 || m_374 > 0 || m_378 > 0 || m_37c > 0) && m_340 <= 26) {
            if (m_428)
                m_428->setEnable(false);
            setParamUpStatus();
            GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
            GameLayer::shared()->setVisible(13, true);
            m_370 = 0;
            m_374 = 0;
            m_378 = 0;
            m_37c = 0;
            m_340 = 29;
        } else if (level != m_350) {
            if (m_420)
                m_420->setEnable(false);
            GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
            SoundPlayer::shared()->playLocalSe("bf111_zin_unit_lvup.mp3");
            int lv = m_338->getUnitLv();
            setNowStatus(m_350, false);
            m_3c0 = m_3b0;
            m_3d0 = m_3c8;
            m_504 = m_4fc;
            setAfterStatus(m_350, lv);
            GameLayer::shared()->setVisible(13, true);
            m_340 = 23;
        } else if ((m_390 > m_380 || m_394 > m_384 || m_398 > m_388 || m_39c > m_38c) && m_340 <= 26) {
            if (m_430)
                m_430->setEnable(false);
            m_390 = 0;
            m_394 = 0;
            m_398 = 0;
            m_39c = 0;
            GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
            m_340 = 35;
        } else if (m_3dc == -1 && m_3e0 != -1 && m_340 <= 38) {
            if (m_438)
                m_438->setEnable(false);
            m_3dc = 0;
            GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
            m_340 = 52;
        } else if (m_3e4 && m_340 >= 53 && m_340 <= 56) {
            m_3e4 = false;
            if (m_440)
                m_440->setEnable(false);
            GameLayer::shared()->clear(9);
            GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
            m_340 = 59;
        } else if (m_3e5 && m_340 >= 60 && m_340 <= 63) {
            m_3e5 = false;
            if (m_448)
                m_448->setEnable(false);
            GameLayer::shared()->clear(9);
            GameLayer::shared()->setPosition(10, 0.0f, 0.0f);
            m_340 = 41;
        } else if (m_3ac < m_3b0 && m_340 <= 44) {
            GameLayer::shared()->setVisible(10, false);
            m_3ac = m_3b0;
            playOkSe();
            if (m_450)
                m_450->setEnable(false);
            setNowStatus(m_338->getUnitLv(), true);
            m_3c0 = m_3b0;
            setBBUpStatus();
            GameLayer::shared()->setVisible(13, true);
            m_340 = 66;
        } else if (m_3c4 < m_3c8 && m_340 <= 49 && m_404) {
            GameLayer::shared()->setVisible(10, false);
            m_3c4 = m_3c8;
            playOkSe();
            if (m_450)
                m_450->setEnable(false);
            setNowStatus(m_338->getUnitLv(), true);
            m_3d0 = m_3c4;
            m_504 = m_4f8;
            setFePointStatus();
            GameLayer::shared()->setVisible(13, true);
            m_340 = 66;
        } else {
            GameLayer::shared()->setVisible(10, false);
            playOkSe();
            setNowStatus(m_338->getUnitLv(), true);
            m_3c0 = m_3b0;
            m_3d0 = m_3c8;
            m_504 = m_4fc;
            setBBUpStatus();
            GameLayer::shared()->setVisible(13, true);
            m_340 = 66;
        }
        SoundPlayer::shared()->stopSe();
        m_350 = m_338->getUnitLv();
        m_354 = m_338->getExp();
        setRestExp();
        SpriteButton* button = getCacheSpriteButton("skip_btn", "");
        button->setIsVisible(false);
        button->setIsEnable(false);
    } else {
        switch (m_340) {
        case 7:
            m_340 = 8;
            break;
        case 67:
            ScriptEngine::shared()->touchBegan(touch, event);
            break;
        case 38:
            m_340 = 39;
            break;
        case 44:
            m_340 = 45;
            break;
        case 32:
            m_340 = 33;
            break;
        case 26:
            m_340 = 27;
            break;
        case 20:
            SoundPlayer::shared()->stopSe();
            m_340 = 21;
            break;
        case 49:
            m_340 = 50;
            break;
        case 56:
            m_340 = 57;
            break;
        case 66:
            m_340 = 80;
            break;
        case 63:
            m_340 = 64;
            break;
        }
        if (m_340 == 80) {
            bool complete = false;
            for (int i = 0; i < DailyTaskMstList::shared()->getCount(); i++) {
                DailyTaskMst* task = DailyTaskMstList::shared()->getObject(i);
                if (task && task->getTypeKey() == "PU") {
                    int count = task->getTaskCount();
                    if (DailyTaskMstList::shared()->getPreviousPowerUpCount() < count && task->getTimesCompleted() >= count) {
                        displayDailyTaskPopupTaskComplete(task);
                        complete = true;
                    }
                }
            }
            if (!complete)
                m_340 = 89;
        }
        if (checkTaskBonus(this)) {
            std::string bonus = getText("DAILYTASK_TASK_COMPLETE_BONUS");
            std::string bonus2 = getText("DAILYTASK_TASK_COMPLETE_BONUS2");
            std::string complete2 = getText("DAILYTASK_TASK_COMPLETE2");
            std::string complete3 = getText("DAILYTASK_TASK_COMPLETE3");
            std::string points = "";
            DailyTaskBonusMst* mst = DailyTaskBonusMstList::shared()->getObject(0);
            if (mst)
                points = CommonUtils::IntToString(mst->getBonusBravePoints());
            std::string msg = "<center>" + bonus + "</center><br>";
            msg += "<center>" + bonus2 + "</center><br>";
            msg += "<center>" + complete2 + points + "BP</center><br>";
            msg += "<center>" + complete3;
            msg += CommonUtils::IntToString(UserTeamInfo::shared()->getBravePointsCurrent()) + "</center><br>";
            changeNoticeScene(3, msg, true, -1);
            m_340 = 83;
        }
        if (m_340 == 89) {
            if (m_3b4 == 0 && m_3b8 > 0)
                sbbEffectStart();
            else if (ubbNewGetCheck())
                ubbEffectStart();
            else
                m_340 = 70;
        }
        if (m_340 == 70) {
            if (ubbNewGetCheck())
                ubbEffectStart();
            else
                m_340 = 75;
        }
        if (m_340 == 73 || m_340 == 74)
            m_340 = 75;
        if (m_340 == 78 || m_340 == 79)
            m_340 = 84;
        if (m_340 == 75) {
            if (feReleaseNewCheck())
                efReleaseEffectStart();
            else
                m_340 = 84;
        }
        if (m_340 == 87 || m_340 == 88)
            changeNextScene();
        if (m_340 == 84) {
            if (dbbReleaseNewCheck())
                dbbEffectStart();
            else
                changeNextScene();
        }
    }
    return true;
}
void UnitMixPlayScene::displayDailyTaskPopupTaskComplete(DailyTaskMst* task)
{
    std::string a = getText("DAILYTASK_TASK_COMPLETE");
    std::string b = getText("DAILYTASK_TASK_COMPLETE2");
    std::string c = getText("DAILYTASK_TASK_COMPLETE3");
    int bp = UserTeamInfo::shared()->getBravePointsCurrent();
    if (DailyTaskMstList::shared()->getTaskCompleteCount() >= 3) {
        DailyTaskBonusMst* m = DailyTaskBonusMstList::shared()->getObject(0);
        if (m) {
            bp -= m->getBonusBravePoints();
        } else {
            bp -= 20;
        }
    }
    std::string s1 = "<center>" + a + "</center><br>";
    s1 += "<center>" + task->getTypeTitle() + "</center><br>";
    s1 += "<center>" + task->getTypeDescription() + "</center><br><br><br><br>";
    s1 += "<center>" + b;
    s1 += CommonUtils::IntToString(task->getTaskBravePoints()) + "BP</center><br>";
    s1 += "<center>" + c;
    s1 += CommonUtils::IntToString(bp) + "</center><br>";
    changeNoticeScene(2, s1, true, -1);
    m_340 = 0x51;
}
void UnitMixPlayScene::sbbEffectStart() {
    GameLayer::shared()->clear(7);
    GameLayer::shared()->clear(8);
    GameLayer::shared()->clear(0xa);
    GameLayer::shared()->clear(0xd);
    GameLayer::shared()->clear(9);
    setUnitShake();
    m_340 = 0x44;
}
void UnitMixPlayScene::ubbEffectStart()
{
    GameLayer::shared()->clear(7);
    GameLayer::shared()->clear(8);
    GameLayer::shared()->clear(0xa);
    GameLayer::shared()->clear(0xd);
    GameLayer::shared()->clear(9);
    setUnitShake();
    m_340 = 0x47;
}
bool UnitMixPlayScene::feReleaseNewCheck() {
    if (FUNC_UNIT_VIRTUALLY && m_338) {
        UnitMst* mst = UnitMstList::shared()->getObject(m_338->getUnitID());
        if (mst && mst->getRare() >= 8 && m_338->getFeUsedBP() <= 0 && m_350 == mst->getMaxLv() && m_3b8 == 10) {
            if (m_3b4 != 10)
                return true;
            if (m_358 != mst->getMaxLv())
                return true;
        }
    }
    return false;
}
void UnitMixPlayScene::efReleaseEffectStart()
{
    GameLayer::shared()->clear(7);
    GameLayer::shared()->clear(8);
    GameLayer::shared()->clear(0xa);
    GameLayer::shared()->clear(0xd);
    GameLayer::shared()->clear(9);
    setUnitShake();
    m_340 = 0x4c;
}
static inline bool hasItems(const std::vector<void*>& v) {
    return v.end() != v.begin();
}
bool UnitMixPlayScene::dbbReleaseNewCheck() {
    bool r = false;
    if (m_338) {
        UnitMst* mst = UnitMstList::shared()->getObject(m_338->getUnitID());
        if (mst && m_3b8 == 10) {
            if (m_508 == 0) {
                if (m_50c >= 1 && mst->getRare() >= 8) {
                    r = hasItems(DbbMstList::shared()->getDbbMstListByUnitId(m_338->getUnitID()));
                }
            }
        }
    }
    return r;
}
void UnitMixPlayScene::dbbEffectStart()
{
    GameLayer::shared()->clear(7);
    GameLayer::shared()->clear(8);
    GameLayer::shared()->clear(0xa);
    GameLayer::shared()->clear(0xd);
    GameLayer::shared()->clear(9);
    setUnitShake();
    m_340 = 0x55;
}
void UnitMixPlayScene::scriptEvent(const std::string& ev, const std::string& other) {
    if (ev.size() == 0x16 && memcmp(ev.data(), "change_tuto_step_scene", 0x16) == 0) {
        GameLayer::shared()->clearWork();
        changeSceneWithSceneID(950);
    }
}
bool UnitMixPlayScene::isFinishedScriptEvent(const std::string& ev, const std::string& other) {
    return ev.size() == 0x1c && memcmp(ev.data(), "change_unit_mix_action_scene", 0x1c) == 0;
}
void UnitMixPlayScene::setUnitShake()
{
    LayoutCache* lc = m_208->getObject("base_unit");
    EdgeAnime* anime = getCacheAnime("unit", "base_unit_dummy");
    if (!anime) {
        anime = GameUtils::getUnitWaitAnime(6, m_338->getUnitID());
        anime->setPosition(lc->getX() + lc->getWidth() * 0.5f, lc->getY() + lc->getHeight() * 0.5f);
        anime->setZorder((int)(anime->getAnimeY() + 1.0f));
        anime->setAnimeSlow(1.6f);
        anime->setOpacity(0);
        anime->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        EdgeAnimeList::shared()->addAnime(anime);
        setCacheAnime("unit", "base_unit_dummy", anime);
    }
    anime->setIsVisible(true);
    anime->stopEdgeActions();
    anime->setScale(UserState::shared()->getUnitScale());
    float s = UserState::shared()->getUnitScale() * 1.5f;
    cocos2d::CCFiniteTimeAction* scale1 = cocos2d::CCScaleTo::create(0.5f, s, s);
    float sx = UserState::shared()->getUnitScale();
    float sy = UserState::shared()->getUnitScale();
    cocos2d::CCFiniteTimeAction* scale2 = cocos2d::CCScaleTo::create(0.5f, sx, sy);
    cocos2d::CCFiniteTimeAction* fade1 = cocos2d::CCFadeTo::create(0.5f, 120);
    cocos2d::CCFiniteTimeAction* fade2 = cocos2d::CCFadeTo::create(0.5f, 0);
    cocos2d::CCFiniteTimeAction* spawn1 = cocos2d::CCSpawn::create(scale1, fade1, NULL);
    cocos2d::CCFiniteTimeAction* spawn2 = cocos2d::CCSpawn::create(scale2, fade2, NULL);
    cocos2d::CCFiniteTimeAction* delay = cocos2d::CCDelayTime::create(0.5f);
    cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(spawn1, spawn2, delay, NULL);
    anime->runEdgeAction(cocos2d::CCRepeat::create(seq, 2));
    m_344 = 60;
}
void UnitMixPlayScene::messageEvent(const std::string& event)
{
    if (event == "UNIT_DETAIL_BACK") {
        UnitMst* unit = UnitMstList::shared()->getObject(m_338->getUnitID());
        if (unit) {
            UnitSkillMst* skill = UnitSkillMstList::shared()->getObject(m_338->getSkillID());
            if (skill) {
                changeSceneWithSceneID(0x83);
            }
        }
    }
}
bool UnitMixPlayScene::mixStatusLimitOverCheck()
{
    if (!FUNC_LIMIT_OVER) {
        return 1;
    }
    int limHp = m_338->getLimitOverHp();
    int limAtk = m_338->getLimitOverAtk();
    int limDef = m_338->getLimitOverDef();
    int limHeal = m_338->getLimitOverHeal();
    if (!(limHp | limAtk | limDef | limHeal)) {
        return 0;
    }
    int extHp = m_338->getExtHp();
    int extAtk = m_338->getExtAtk();
    int extDef = m_338->getExtDef();
    int extHeal = m_338->getExtHeal();
    UnitMst* unit = UnitMstList::shared()->getObject(m_338->getUnitID());
    if (!unit) {
        return 1;
    }
    std::vector<std::string> ps = CommonUtils::parseList(unit->getParamMax(), ":");
    int p0 = CommonUtils::StrToInt(ps[0]);
    int p1 = CommonUtils::StrToInt(ps[1]);
    int p2 = CommonUtils::StrToInt(ps[2]);
    int p3 = CommonUtils::StrToInt(ps[3]);
    bool ok = (extHp >= p0 + limHp) & (extAtk >= p1 + limAtk) & (extDef >= p2 + limDef) & (extHeal >= p3 + limHeal);
    return ok;
}
std::string UnitMixPlayScene::getAddExtraSkill()
{
    std::string ret = "";
    ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(m_338->getExtraPassiveSkillID2());
    if (mst) {
        ret = mst->getSkillName();
    }
    return ret;
}
void UnitMixPlayScene::ubbTextEffectSet(int z, std::string text, cocos2d::_ccColor3B color, float x, float y, int n, int w5, bool flag)
{
    StringLabel* label = (StringLabel*)StringLabel::init(text.c_str(), color, w5);
    if (!label)
        return;
    if (flag) {
        label->setAnchorPoint(cocos2d::CCPoint(0, 1));
    } else {
        x += n;
        label->setAnchorPoint(cocos2d::CCPoint(1, 1));
    }
    GameLayer::shared()->addChild(z, label);
    cocos2d::CCDirector* d = cocos2d::CCDirector::sharedDirector();
    float w = BaseScene::getScreenWidth();
    cocos2d::CCPoint pos = d->convertToGL(cocos2d::CCPoint(x + w, y));
    cocos2d::CCPoint end = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(x, y));
    label->cocos2d::CCSprite::setPosition(pos);
    label->runAction(cocos2d::CCSequence::create(cocos2d::CCEaseOut::create(cocos2d::CCMoveTo::create(0.3f, end), 2.0f), cocos2d::CCDelayTime::create(0.2f), NULL));
}
std::string UnitMixPlayScene::getAbsExtraSkill()
{
    std::string s = "";
    ExtraPassiveSkillMst* m = ExtraPassiveSkillMstList::shared()->getObject(UserState::shared()->getUserUnitExSkillID());
    if (m)
        s = m->getSkillName();
    return s;
}
std::string UnitMixPlayScene::getUbbName()
{
    std::string s = "";
    UnitMst* m = UnitMstList::shared()->getObject(m_338->getUnitID());
    if (m) {
        UnitSkillMst* sk = UnitSkillMstList::shared()->getObject(m->getUltimateSkillID());
        if (sk)
            s = sk->getSkillName();
    }
    return s;
}
std::string UnitMixPlayScene::getExtraPassive()
{
    std::string s = "";
    UnitMst* m = UnitMstList::shared()->getObject(m_338->getUnitID());
    if (m) {
        ExtraPassiveSkillMst* sk = ExtraPassiveSkillMstList::shared()->getObject(m->getExtraPassiveSkillID());
        if (sk)
            s = sk->getSkillName();
    }
    return s;
}
void UnitMixPlayScene::confirmAnswerYes(int n)
{
    if ((unsigned int)n <= 1u)
        changeSceneWithSceneID(318);
}
void UnitMixPlayScene::confirmAnswerNo(int n)
{
    if (n == 0)
        changeSceneWithSceneID(131);
    else if (n == 1)
        changeSceneWithSceneID(130);
}
void UnitMixPlayScene::noticeOK(int n)
{
    GameScene::noticeOK(n);
    if (n == 2)
        m_340 = 0x52;
    else if (n == 3)
        m_340 = 0x59;
}
void UnitMixPlayScene::onBackPressedTutorial()
{
    if (m_340 == 0x43)
        ScriptEngine::shared()->onBackButtonPressedTutorial();
}
