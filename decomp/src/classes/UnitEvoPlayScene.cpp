// UnitEvoPlayScene: functions in the order of the library
#include "UnitEvoPlayScene.hpp"
#include "AchievementMgr.hpp"
#include "BasePartyInfoList.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "CrashlyticsUtil.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeList.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "ParticleAnime.hpp"
#include "ParticleAnimeList.hpp"
#include "ScriptEngine.hpp"
#include "SoundPlayer.hpp"
#include "SuperAnim.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "UICacheList.hpp"
#include "UnitCommentMst.hpp"
#include "UnitCommentMstList.hpp"
#include "UnitDetailCommentScene.hpp"
#include "UnitEvoDetailScene.hpp"
#include "UnitEvoInfo.hpp"
#include "UnitEvoInfoList.hpp"
#include "UnitEvoMst.hpp"
#include "UnitEvoMstList.hpp"
#include "UnitMixPlayScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitOmniEvoDupSelectionScene.hpp"
#include "UnitOmniEvoPlayScene.hpp"
#include "UnitOmniEvoScene.hpp"
#include "UserPartyDeckList.hpp"
#include "UserPartyInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
#include "Utils.hpp"
#include <cstring>
using namespace cocos2d;

UnitEvoPlayScene::UnitEvoPlayScene() : GameScene("UnitEvoPlayScene")
{
    m_3a8 = 0;
    m_3b0 = nullptr;
    m_3b8 = -1;
    m_3c0 = nullptr;
    m_3c8[0] = nullptr;
    m_3c8[1] = nullptr;
    m_3c8[2] = nullptr;
    m_3c8[3] = nullptr;
    m_3c8[4] = nullptr;
}
UnitEvoPlayScene::~UnitEvoPlayScene() {
}
void UnitEvoPlayScene::initConnect() { m_170 &= 4294963199; }
void UnitEvoPlayScene::downloadFiles() { m_170 &= 4294959103; }
void UnitEvoPlayScene::loadFiles() { m_170 &= 4294950911; }
extern bool FUNC_UNIT_VIRTUALLY;
void UnitEvoPlayScene::initialize()
{
    updateHeader();
    {
        std::string name = "BgMask";
        float offY = GameLayer::getOffsetY();
        float w = (float)BaseScene::getScreenWidth();
        float h = (float)BaseScene::getScreenHeight();
        GameScene::setMask(name, 2, 0.0f, offY, w, h, cocos2d::_ccColor3B(), -1);
    }
    loadLayout("layout_unit_evo_play.csv");
    m_348 = UnitEvoInfoList::shared()->getObject(0);
    m_368 = m_348->getEvolutionType();
    setBaseUnit();
    setElemUnit();
    getEvoUnit();
    if (FUNC_UNIT_VIRTUALLY && m_338->count() > 5)
        m_36c = 2;
    else
        m_36c = 0;
}
void UnitEvoPlayScene::setBaseUnit()
{
    LayoutCache* lc = m_208->getObject(std::string("base_unit"));
    EdgeAnime* ea = GameUtils::getUnitWaitAnime(3, m_348->getUnitIDBefore());
    float px = lc->getX() + lc->getWidth() * 0.5f;
    float py = lc->getY() + lc->getHeight() * 0.5f;
    ea->setPosition(px, py);
    ea->setZorder((int)ea->getAnimeY());
    ea->setAnimeSlow(1.6f);
    EdgeAnimeList::shared()->addAnime(ea);
    m_210->setAnime(std::string("base"), std::string("unit_anime"), ea);
}
extern bool FUNC_EVO_ELEM_ITEM;
void UnitEvoPlayScene::setElemUnit()
{
    getElemUnit();
    if (FUNC_UNIT_VIRTUALLY) {
        if (m_338->count() > 5) return;
    }
    UnitEvoMstList* mstList = UnitEvoMstList::shared();
    void* mst = mstList->getObjectWithUnitID(m_348->getUnitIDBefore());
    if (mst == NULL) {
        changeNoticeScene(getText((char const*)"UNITEVOMST_MISSING_ERROR"));
    }
    for (unsigned int i = 0; i < 5; i++) {
        std::string name = "elem_unit";
        name += CommonUtils::IntToString(i);
        LayoutCache* lc = m_208->getObject(name);
        if (i < m_338->count()) {
            if (FUNC_EVO_ELEM_ITEM) {
                cocos2d::CCString* s = (i < m_340->count()) ? m_340->getObjectAtIndex(i) : NULL;
                int kind = CommonUtils::StrToInt(s->getCString());
                cocos2d::CCString* e = (i < m_338->count()) ? m_338->getObjectAtIndex(i) : NULL;
                float px = lc->getX();
                px += lc->getWidth() * 0.5f;
                float py = lc->getY();
                py += lc->getHeight() * 0.5f;
                if (kind == 1) {
                    EdgeAnime* anime = GameUtils::getUnitWaitAnime(3, e->getCString());
                    anime->setPosition(px, py);
                    anime->setZorder((int)anime->getAnimeY());
                    anime->setAnimeSlow(1.6f);
                    EdgeAnimeList::shared()->addAnime(anime);
                    m_210->setAnime(name, "unit_anime", anime);
                } else if (kind == 2) {
                    GameSprite* spr = GameUtils::getItemThumbnail(e->getCString());
                    spr->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.0f));
                    spr->setPosition(px, py);
                    GameLayer::shared()->addChild(3, spr);
                    m_210->setSprite(name, "item_anime", spr);
                }
            } else {
                EdgeAnime* anime = GameUtils::getUnitWaitAnime(3, m_338->getObjectAtIndex(i)->m_sString);
                float px = lc->getX();
                px += lc->getWidth() * 0.5f;
                float py = lc->getY();
                py += lc->getHeight() * 0.5f;
                anime->setPosition(px, py);
                anime->setZorder((int)anime->getAnimeY());
                anime->setAnimeSlow(1.6f);
                EdgeAnimeList::shared()->addAnime(anime);
                m_210->setAnime(name, "unit_anime", anime);
            }
        }
    }
}
void UnitEvoPlayScene::getEvoUnit()
{
    UnitEvoMst* evoMst = UnitEvoMstList::shared()->getObjectWithUnitID(m_348->getUnitIDBefore());
    if (!evoMst) {
        CrashlyticsUtil::crashlyticsCustomLog("UnitEvoPlayScene::getEvoUnit unitEvoMst", m_348->getUnitIDBefore());
        return;
    }
    UnitMst* beforeMst = UnitMstList::shared()->getObject(evoMst->getUnitID());
    if (!beforeMst) {
        CrashlyticsUtil::crashlyticsCustomLog("UnitEvoPlayScene::getEvoUnit beforeMst", evoMst->getUnitID());
        return;
    }
    UnitMst* afterMst = UnitMstList::shared()->getObject(evoMst->getEvoUnitID());
    if (!afterMst) {
        CrashlyticsUtil::crashlyticsCustomLog("UnitEvoPlayScene::getEvoUnit afterMst", evoMst->getEvoUnitID());
        return;
    }
    m_350 = afterMst->getUnitID();
    AchievementMgr::shared()->unitEvolved(afterMst->getRare());
    if (beforeMst->getRare() < 2) {
        return;
    }
    std::string img = CommonUtils::getResourceUrl(false) + "/unit/img/" + GameUtils::getUnitIllsImageDef(afterMst->getUnitID(), "thum");
    Utils::fbPostStoryUnitEvolve(beforeMst->getUnitName(), afterMst->getUnitName(), img);
}
void UnitEvoPlayScene::setLayoutControl(LayoutControl* a0) { m_208->addObject(a0); }
void UnitEvoPlayScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    if (m_3a8 >= 1)
        changeSceneWithSceneID(0x13d);
    m_3a8 = m_3a8 + 1;
    if (!(m_170 & 1)) {
        GameLayer::shared()->clear(0x41);
        GameLayer::shared()->clearWork();
        slideOutHeader();
        slideOutTicker();
    }
}
void UnitEvoPlayScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void UnitEvoPlayScene::initSubHeader() {  }
using namespace cocos2d;
void UnitEvoPlayScene::updateEvent() {
    ScriptEngine::shared()->process();
    if (m_36c == 0) {
        m_370 = 0;
        LayoutCache* layout = m_208->getObject("base_unit");
        float x = layout->getX();
        float w = layout->getWidth();
        float y = layout->getY();
        float h = layout->getHeight();
        std::string path = CommonUtils::getLocalPath("ConvEvolutionCircleSet.sam");
        std::string pathAdd = CommonUtils::getLocalPath("ConvEvolutionCircleSetAdd.sam");
        int cx = x + w * 0.5f;
        int cy = y + h * 0.5f;
        m_3b0 = SuperAnimList::shared()->addAnime(2, path, cx, cy, 0, 0, pathAdd, 5);
        std::string circle = CommonUtils::getLocalPath("ConvCircleAdd.sam");
        m_3c0 = SuperAnimList::shared()->addAnime(2, circle, cx, cy);
        m_3c0->setScale(0.0f);
        for (int i = 0; i < 5; i++) {
            std::string key = getUnitKey(i);
            EdgeAnime* anime = getCacheAnime(key, "unit_anime");
            if (anime) {
                int ax = anime->getAnimeX();
                int ay = anime->getAnimeY();
                m_3c8[i] = SuperAnimList::shared()->addAnime(2, circle, ax, ay);
                m_3c8[i]->setScale(0.0f);
            }
            if (FUNC_EVO_ELEM_ITEM) {
                GameSprite* sprite = getCacheSprite(key, "item_anime");
                if (sprite) {
                    int ax = sprite->getPositionX();
                    int ay = sprite->getPositionY();
                    m_3c8[i] = SuperAnimList::shared()->addAnime(2, circle, ax, ay);
                    m_3c8[i]->setScale(0.0f);
                }
            }
        }
        m_36c = 1;
    }
    if (m_36c == 1) {
        bool end = false;
        if (m_3b0) {
            int frame = ((SuperAnim::SuperAnimNode*)m_3b0)->GetCurFrame();
            switch (frame) {
            case 20:
                if (m_3c0) m_3c0->setScale(0.75f);
                for (int i = 0; i < 5; i++) {
                    if (m_3c8[i]) m_3c8[i]->setScale(0.75f);
                }
                break;
            case 60:
                for (int i = 0; i < 5; i++) {
                    std::string key = getUnitKey(i);
                    EdgeAnime* anime = getCacheAnime(key, "unit_anime");
                    if (anime) {
                        CCPoint pos = CCDirector::sharedDirector()->convertToGL(ccp(anime->getAnimeX(), anime->getAnimeY()));
                        CCMoveTo* move1 = CCMoveTo::create(0.02f, ccp(pos.x - 2.0f, pos.y));
                        CCMoveTo* move2 = CCMoveTo::create(0.02f, ccp(pos.x + 2.0f, pos.y));
                        anime->runEdgeAction(CCRepeatForever::create((CCActionInterval*)CCSequence::create(move1, move2, NULL)));
                        anime->runEdgeAction(CCSequence::create(CCDelayTime::create(0.5f), CCScaleTo::create(0.8f, 0.0f, 2.5f), NULL));
                        int x = anime->getAnimeX();
                        int y = anime->getAnimeY() - 40.0f;
                        int y2 = anime->getAnimeY();
                        std::string path = CommonUtils::getLocalPath("effect_prt_500.plist");
                        std::string path2 = CommonUtils::getLocalPath("effect_prt_500_2.plist");
                        ParticleAnime* p1 = (ParticleAnime*)playParticle(4, x, y, 10, path);
                        ParticleAnime* p2 = (ParticleAnime*)playParticle(2, x, y2, 10, path2);
                        setCacheParticleAnime("partic", "anim1_" + CommonUtils::IntToString(i), p1);
                        setCacheParticleAnime("partic", "anim2_" + CommonUtils::IntToString(i), p2);
                        m_3b8 = 60;
                    } else if (FUNC_EVO_ELEM_ITEM) {
                        GameSprite* sprite = getCacheSprite(getUnitKey(i), "item_anime");
                        if (sprite) {
                            CCPoint pos = CCDirector::sharedDirector()->convertToGL(ccp(sprite->getPositionX(), sprite->getPositionY()));
                            CCMoveTo* move1 = CCMoveTo::create(0.02f, ccp(pos.x - 2.0f, pos.y));
                            CCMoveTo* move2 = CCMoveTo::create(0.02f, ccp(pos.x + 2.0f, pos.y));
                            sprite->runAction(CCRepeatForever::create((CCActionInterval*)CCSequence::create(move1, move2, NULL)));
                            sprite->runAction(CCSequence::create(CCDelayTime::create(0.5f), CCScaleTo::create(0.8f, 0.0f, 2.5f), NULL));
                            int x = sprite->getPositionX();
                            int y = sprite->getPositionY() - 40.0f;
                            int y2 = sprite->getPositionY();
                            std::string path = CommonUtils::getLocalPath("effect_prt_500.plist");
                            std::string path2 = CommonUtils::getLocalPath("effect_prt_500_2.plist");
                            ParticleAnime* p1 = (ParticleAnime*)playParticle(4, x, y, 10, path);
                            ParticleAnime* p2 = (ParticleAnime*)playParticle(2, x, y2, 10, path2);
                            setCacheParticleAnime("partic", "anim1_" + CommonUtils::IntToString(i), p1);
                            setCacheParticleAnime("partic", "anim2_" + CommonUtils::IntToString(i), p2);
                            m_3b8 = 60;
                        }
                    }
                }
                SoundPlayer::shared()->playLocalSe("bf110_zin_union011.mp3");
                break;
            case 110:
                SoundPlayer::shared()->playLocalSe("bf110_zin_union021.mp3");
                break;
            case 130: {
                if (m_3c0) m_3c0->setScale(0.0f);
                for (int i = 0; i < 5; i++) {
                    if (m_3c8[i]) m_3c8[i]->setScale(0.0f);
                }
                EdgeAnime* anime = getCacheAnime("base", "unit_anime");
                if (anime) {
                    int x = anime->getAnimeX();
                    int y = anime->getAnimeY();
                    playParticle(4, x, y, 10, CommonUtils::getLocalPath("eff_page_203_9.plist"));
                    playParticle(4, x, y, 10, CommonUtils::getLocalPath("eff_page_203_10.plist"));
                }
                break;
            }
            case 160:
                evoEndCircle();
                end = true;
                break;
            }
            if (m_3b8 != -1) {
                int a = 0xff - (frame - m_3b8) * 10;
                int alpha = a < 0 ? 0 : a;
                for (int i = 0; i < 5; i++) {
                    std::string key = getUnitKey(i);
                    EdgeAnime* anime = getCacheAnime(key, "unit_anime");
                    if (anime) anime->setOpacity(alpha);
                    if (FUNC_EVO_ELEM_ITEM) {
                        GameSprite* sprite = getCacheSprite(getUnitKey(i), "item_anime");
                        if (sprite) sprite->setOpacity(alpha);
                    }
                }
                if (a < 0) m_3b8 = -1;
            }
            bool fin = m_3b0->isFinished(); if (end || fin) m_36c = 6;
        }
        if (!m_3b0) m_36c = 6;
    }
    if (FUNC_UNIT_VIRTUALLY) {
        if (m_36c == 2) {
            LayoutCache* layout = m_208->getObject("base_unit");
            float x = layout->getX();
            float w = layout->getWidth();
            float y = layout->getY();
            float h = layout->getHeight();
            std::string path = CommonUtils::getLocalPath("EvolutionCircleGensoAddBack.sam");
            std::string pathAdd = CommonUtils::getLocalPath("EvolutionCircleGensoAddFront.sam");
            int cx = x + w * 0.5f;
            int cy = y + h * 0.5f;
            m_3b0 = SuperAnimList::shared()->addAnime(2, path, cx, cy, 0, 0, pathAdd, 5);
            if (m_3b0) {
                SoundPlayer::shared()->playLocalSe("bf315_zin_act_evo8.mp3");
                m_36c = 3;
            } else {
                m_36c = 6;
            }
        }
        if (m_36c == 3) {
            if (m_3b0 && ((SuperAnim::SuperAnimNode*)m_3b0)->GetCurFrame() > 120) {
                EdgeAnime* anime = getCacheAnime("base", "unit_anime");
                if (anime) anime->setOpacity(0);
            }
            if (m_3b0->isFinished()) m_36c = 6;
        }
    }
    if (m_36c == 6) {
        m_378 = GraphicUtils::fillRect(4, 0.0f, GameLayer::getOffsetY(), BaseScene::getScreenWidth(), BaseScene::getScreenHeight(), ccc3(255, 255, 255));
        m_378->setOpacity(0);
        {
            CCFiniteTimeAction* fade = CCSequence::create(CCDelayTime::create(0.0f), CCFadeIn::create(0.5f), NULL);
            m_378->runAction(fade);
        }
        m_36c = 7;
        m_370 = 60;
    }
    if (m_36c == 7) {
        if (m_370 > 0) {
            m_370--;
            return;
        }
        if (m_368 == 1) {
            m_36c = 8;
        } else {
            if (m_368 == 0) m_36c = 16;
        }
    }
    if (m_36c == 8) {
        SuperAnimEx* anime = SuperAnimList::shared()->addAnime(6, CommonUtils::getLocalPath("Boss.sam"), BaseScene::getScreenWidth() / 2, 115.0f);
        anime->setScale(anime->cocos2d::CCNode::getScale());
        m_36c = 9;
        m_370 = 60;
    }
    if (m_36c == 9) {
        if (m_370 > 0) {
            m_370--;
            return;
        }
        runAction(CCSequence::create(CCDelayTime::create(2.5f), CCCallFunc::create(this, callfunc_selector(UnitEvoPlayScene::playCutin)), NULL));
        m_36c = 10;
    }
    if (m_36c == 10) {
        m_380 = GraphicUtils::fillRect(5, 0.0f, GameLayer::getOffsetY(), BaseScene::getScreenWidth(), BaseScene::getScreenHeight(), ccc3(255, 0, 0));
        m_380->setOpacity(0);
        {
            CCFiniteTimeAction* fade = CCSequence::create(CCDelayTime::create(0.0f), CCFadeIn::create(0.5f), NULL);
            m_380->runAction(fade);
        }
        m_36c = 11;
        m_370 = 30;
    }
    if (m_36c == 11) {
        if (m_370 > 0) {
            m_370--;
            return;
        }
        if (m_388) {
            m_36c = 14;
        } else {
            m_36c = 12;
        }
    }
    if (m_36c == 12) {
        m_380->setOpacity(255);
        {
            CCFiniteTimeAction* fade = CCSequence::create(CCDelayTime::create(0.0f), CCFadeOut::create(0.5f), NULL);
            m_380->runAction(fade);
        }
        m_36c = 13;
        m_370 = 30;
    }
    if (m_36c == 13) {
        if (m_370 > 0) {
            m_370--;
            return;
        }
        m_36c = 10;
    }
    if (m_36c == 14) {
        GameLayer::shared()->clear(3);
        setEvoUnit();
        m_380->setOpacity(255);
        GameLayer::shared()->removeChild(m_378);
        {
            CCFiniteTimeAction* fade = CCSequence::create(CCDelayTime::create(1.0f), CCFadeOut::create(1.5f), NULL);
            m_380->runAction(fade);
        }
        m_36c = 15;
        m_370 = 150;
    }
    if (m_36c == 15) {
        if (m_370 > 0) {
            m_370--;
            return;
        }
        m_36c = 20;
    }
    if (m_36c == 16) {
        EdgeAnime* anime = getCacheAnime("base", "unit_anime");
        if (anime) anime->setOpacity(0);
        GameLayer::shared()->clear(3);
        GameLayer::shared()->clear(2);
        UnitDetailCommentScene* scene = new UnitDetailCommentScene();
        UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_348->getUserUnitID());
        if (!info) {
            CrashlyticsUtil::crashlyticsCustomLog("UnitEvoPlayScene::updateEvent info==NULL for UUID", m_348->getUserUnitID());
        }
        scene->setParamUnitEvoResult(info, 7, true, true);
        pushScene(scene, false);
    }
    if (m_36c == 17) {
        int n = m_370 - 1;
        if (n >= 0) {
            m_370 = n;
            return;
        }
        m_36c = 18;
    }
    if (m_36c == 18) {
        setEvoUnit();
        m_378->setOpacity(255);
        {
            CCFiniteTimeAction* fade = CCSequence::create(CCDelayTime::create(0.0f), CCFadeOut::create(1.5f), NULL);
            m_378->runAction(fade);
        }
        m_36c = 19;
        m_370 = 50;
    }
    if (m_36c == 19) {
        if (m_370 > 0) {
            m_370--;
            return;
        }
        m_36c = 20;
    }
    if (m_36c == 20) {
        LayoutCache* layout = m_208->getObject("base_unit");
        float y = layout->getY() + 24.0f;
        playParticle(4, 160.0f, y, 5, CommonUtils::getLocalPath("eff_page_203_9.plist"));
        std::string anim = "";
        std::string animAdd = "";
        switch (m_368) {
        case 0:
        case 1:
            anim = "Evolution.sam";
            animAdd = "EvolutionAdd.sam";
            break;
        }
        m_3a0 = SuperAnimList::shared()->addAnime(4, CommonUtils::getLocalPath(anim), BaseScene::getScreenWidth() / 2, BaseScene::getScreenHeight() / 2 - 64.0f, CommonUtils::getLocalPath(animAdd));
        m_36c = 21;
        m_370 = 90;
    }
    if (m_36c == 21) {
        int n = m_370 - 1;
        if (n >= 0) {
            m_370 = n;
        } else if (m_3a0->isFinished()) {
            m_3a0->setEnable(false);
            m_36c = 22;
        }
    }
    if (m_36c == 22) {
        LayoutCache* layout = m_208->getObject("unit_comment");
        CCRect rect(layout->getX(), layout->getY(), layout->getWidth(), layout->getHeight());
        UnitCommentMst* mst = (UnitCommentMst*)UnitCommentMstList::shared()->getObjectWithKey(m_350);
        std::string text = GameUtils::getScriptText("<anchor=center>" + mst->getCommentEvo());
        ScriptEngine::shared()->initEngine(3, rect, 16, 5, 8, GameScene::getSystemColor("WHITE_LABEL"), text);
        m_36c = 23;
    }
    if (m_36c == 23) {
        if (ScriptEngine::shared()->isFinishedMessage()) m_36c = 24;
    }
    if (m_36c == 24) {
        setEvoStatus();
        m_36c = 25;
    }
}
std::string UnitEvoPlayScene::getUnitKey(int i)
{
    std::string r = "elem_unit";
    r += CommonUtils::IntToString(i);
    return r;
}
void UnitEvoPlayScene::evoEndCircle()
{
    LayoutCache* lc = m_208->getObject(std::string("base_unit"));
    float x = lc->getX();
    float w = lc->getWidth();
    float y = lc->getY();
    float h = lc->getHeight();
    std::string p1 = CommonUtils::getLocalPath(std::string("ConvEndCircle.sam"));
    std::string p2 = CommonUtils::getLocalPath(std::string("ConvEndCircleAdd.sam"));
    SuperAnimList* list = SuperAnimList::shared();
    list->addAnime(3, p1, (float)(int)(x + w * 0.5f), (float)(int)(y + h * 0.5f), p2);
}
void UnitEvoPlayScene::playCutin()
{
    if (m_368 == 1) {
        std::string path = "eff_page_504.plist";
        m_398 = ParticleAnime::create(CommonUtils::getLocalPath(path));
        m_398->setLayerID(7);
        m_398->setZorder(0);
        m_398->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        m_398->setScale(1.5f);
        ParticleAnime* anime = m_398;
        float cx = BaseScene::getScreenWidth() / 2;
        float cy = BaseScene::getScreenHeight() / 2 + 50.0f;
        anime->setPosition(cx, cy);
        ParticleAnimeList::shared()->addAnime(m_398);
    }
    std::string cutinImg = GameUtils::getUnitCutinImageDef(m_350);
    UnitMst* unit = UnitMstList::shared()->getObject(m_350);
    if (!unit) {
        return;
    }
    std::string buf = unit->getSkillCutinImgPosDef().c_str();
    float x = CommonUtils::StrToFloat(strtok(&buf[0], ",")) * 0.5f;
    float y = CommonUtils::StrToFloat(strtok(0, ",")) * 0.5f + 150.0f;
    float w = CommonUtils::StrToFloat(strtok(0, ",")) * 0.5f;
    float h = CommonUtils::StrToFloat(strtok(0, ",")) * 0.5f;
    m_390 = GameSprite::init(BaseScene::getTextureForLocal(cutinImg));
    m_390->setSize(w, h);
    m_390->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
    GameLayer::shared()->addChild(7, 1, m_390);
    float sw = BaseScene::getScreenWidth();
    float negw = -m_390->getWidth();
    m_390->setPosition(sw, y);
    CCMoveTo* mt1 = CCMoveTo::create(0.2f, CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(x, y)));
    CCEaseIn* e1 = CCEaseIn::create(mt1, 1.5f);
    CCMoveBy* mb = CCMoveBy::create(1.0f, cocos2d::CCPoint(-32.0f, 0.0f));
    CCMoveTo* mt2 = CCMoveTo::create(0.2f, CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(negw, y)));
    CCEaseIn* e2 = CCEaseIn::create(mt2, 1.5f);
    CCCallFunc* done = CCCallFunc::create(this, callfunc_selector(UnitEvoPlayScene::cutinExit));
    CCFiniteTimeAction* seq = CCSequence::create(e1, mb, e2, done, NULL);
    m_390->runAction(seq);
    SoundPlayer::shared()->playLocalSe("bf112_zin_unit_evolution.mp3");
}
void UnitEvoPlayScene::setEvoUnit() {
    GameLayer::shared()->clear(3);
    LayoutCache* lc = m_208->getObject("base_unit");
    std::string anm = GameUtils::getUnitAnmSAM(m_350);
    EdgeAnime* e;
    if (CommonUtils::existsLocalFile(anm)) {
        e = new EdgeAnime();
        e->initSam(3, CommonUtils::getLocalPath(anm), 2);
        e->setActiveCgs(1);
        e->setScale(1.8f);
    } else {
        e = GameUtils::getUnitWaitAnime(3, m_350);
    }
    float x = lc->getX();
    x += lc->getWidth() * 0.5f;
    float y = lc->getY();
    y += lc->getHeight() * 0.5f;
    e->setPosition(x, y);
    e->setZorder((int)e->getAnimeY());
    EdgeAnimeList::shared()->addAnime(e);
}
void UnitEvoPlayScene::setEvoStatus() {
    UnitMst* mst = UnitMstList::shared()->getObject(m_350);
    if (mst) {
        LayoutCache* layout;
        layout = m_208->getObject("lv_label");
        GraphicUtils::drawStringSingleLineFixLineSpace(6, getText("LV"), layout->getX(), layout->getY(), GameScene::getSystemColor("LV_LABEL"), 1, layout->getFontSize());
        layout = m_208->getObject("now_lv");
        {
            std::string s = "1";
            s += "/";
            s += CommonUtils::IntToString(mst->getMaxLv());
            setBitmapLabel(6, "num32_font.fnt", s, layout->getX() + layout->getWidth(), layout->getY() + 2.0f, cocos2d::CCPoint(1.0f, 0.0f), 0.6f);
        }
        layout = m_208->getObject("hp_label");
        GraphicUtils::drawStringSingleLineFixLineSpace(6, getText("HP"), layout->getX(), layout->getY(), GameScene::getSystemColor("HP_LABEL"), 1, layout->getFontSize());
        layout = m_208->getObject("now_hp");
        {
            std::string s = CommonUtils::IntToString(mst->getMinHp());
            setBitmapLabel(6, "num32_font.fnt", s, layout->getX() + layout->getWidth(), layout->getY() + 2.0f, cocos2d::CCPoint(1.0f, 0.0f), 0.6f);
        }
        layout = m_208->getObject("def_label");
        GraphicUtils::drawStringSingleLineFixLineSpace(6, getText("DEF"), layout->getX(), layout->getY(), GameScene::getSystemColor("DEF_LABEL"), 1, layout->getFontSize());
        layout = m_208->getObject("now_def");
        {
            std::string s = CommonUtils::IntToString(mst->getMinDef());
            setBitmapLabel(6, "num32_font.fnt", s, layout->getX() + layout->getWidth(), layout->getY() + 2.0f, cocos2d::CCPoint(1.0f, 0.0f), 0.6f);
        }
        layout = m_208->getObject("cost_label");
        GraphicUtils::drawStringSingleLineFixLineSpace(6, "COST", layout->getX(), layout->getY(), GameScene::getSystemColor("COST_LABEL"), 1, layout->getFontSize());
        layout = m_208->getObject("now_cost");
        {
            std::string s = CommonUtils::IntToString(mst->getCost());
            setBitmapLabel(6, "num32_font.fnt", s, layout->getX() + layout->getWidth(), layout->getY() + 2.0f, cocos2d::CCPoint(1.0f, 0.0f), 0.6f);
        }
        layout = m_208->getObject("atk_label");
        GraphicUtils::drawStringSingleLineFixLineSpace(6, getText("ATK"), layout->getX(), layout->getY(), GameScene::getSystemColor("ATK_LABEL"), 1, layout->getFontSize());
        layout = m_208->getObject("now_atk");
        {
            std::string s = CommonUtils::IntToString(mst->getMinAtk());
            setBitmapLabel(6, "num32_font.fnt", s, layout->getX() + layout->getWidth(), layout->getY() + 2.0f, cocos2d::CCPoint(1.0f, 0.0f), 0.6f);
        }
        layout = m_208->getObject("heal_label");
        GraphicUtils::drawStringSingleLineFixLineSpace(6, getText("HEL"), layout->getX(), layout->getY(), GameScene::getSystemColor("HEAL_LABEL"), 1, layout->getFontSize());
        layout = m_208->getObject("now_heal");
        {
            std::string s = CommonUtils::IntToString(mst->getMinHel());
            setBitmapLabel(6, "num32_font.fnt", s, layout->getX() + layout->getWidth(), layout->getY() + 2.0f, cocos2d::CCPoint(1.0f, 0.0f), 0.6f);
        }
        if (mst->getRare() >= 5) {
            for (int i = 0; i < UserPartyDeckList::shared()->getCount(); i++) {
                BasePartyInfoList* deck = (BasePartyInfoList*)UserPartyDeckList::shared()->getObjectAtIndex(i);
                if (deck && deck->getCount() >= 5) {
                    int num = 0;
                    for (int j = 0; j < 5; j++) {
                        UserPartyInfo* party = deck->getObjectWithOrder(j);
                        if (party) {
                            UserUnitInfo* unit = UserUnitInfoList::shared()->getObjectWithUserUnitID(party->getUserUnitID());
                            if (unit) {
                                UnitMst* m = UnitMstList::shared()->getObject(unit->getUnitID());
                                if (m) {
                                    num += m->getRare() / 5;
                                }
                            }
                        }
                    }
                    if (num >= 5) {
                        AchievementMgr::shared()->unlockAchievementAllFiveStarUnits();
                        break;
                    }
                }
            }
        }
    }
}
void UnitEvoPlayScene::cutinExit() {
    GameLayer::shared()->removeChild((cocos2d::CCNode*)m_390);
    GameLayer::shared()->clear(7);
    if (m_368 == 1) {
        ParticleAnimeList::shared()->removeAnime(m_398);
        m_388 = true;
    }
}
SuperAnimEx* UnitEvoPlayScene::setMagicCircle(float a, float b, float c, float d) {
    return SuperAnimList::shared()->addAnime(2, CommonUtils::getLocalPath("ConvCircleRed.sam"), c * 0.5f + a, d * 0.5f + b);
}
void UnitEvoPlayScene::getElemUnit() {
    UnitEvoMst* mst = UnitEvoMstList::shared()->getObjectWithUnitID(m_348->getUnitIDBefore());
    if (FUNC_EVO_ELEM_ITEM) {
        cocos2d::CCMutableArray<cocos2d::CCString*>* types = mst->getElemTypeList();
        cocos2d::CCMutableArray<cocos2d::CCString*>* ids = mst->getElemIDList();
        m_340 = types;
        m_338 = ids;
    } else {
        m_338 = mst->getElemList();
    }
}
static inline std::string elemUnitName(unsigned int i)
{
    std::string s = "elem_unit";
    s += CommonUtils::IntToString(i);
    return s;
}
bool UnitEvoPlayScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchBegan(touch, event);
    if (m_36c == 1) {
        SoundPlayer::shared()->stopSe();
        if (m_3c0) m_3c0->setScale(0);
        if (m_3c8[0]) m_3c8[0]->setScale(0);
        if (m_3c8[1]) m_3c8[1]->setScale(0);
        if (m_3c8[2]) m_3c8[2]->setScale(0);
        if (m_3c8[3]) m_3c8[3]->setScale(0);
        if (m_3c8[4]) m_3c8[4]->setScale(0);
        for (unsigned int i = 0; i < 5; i++) {
            if (i < m_338->count()) {
                EdgeAnime* anime = NULL;
                {
                    std::string s = elemUnitName(i);
                    anime = GameScene::getCacheAnime(s, "unit_anime");
                }
                if (anime) {
                    if (anime->isRunnningActions()) anime->stopEdgeActions();
                    anime->setOpacity(0);
                }
                if (FUNC_EVO_ELEM_ITEM) {
                    GameSprite* sprite = NULL;
                    {
                        std::string s = elemUnitName(i);
                        sprite = GameScene::getCacheSprite(s, "item_anime");
                    }
                    if (sprite) sprite->setOpacity(0);
                }
            }
        }
        ParticleAnimeList::shared()->removeAllAnime();
        if (m_3b0) m_3b0->setScale(0);
        GameLayer::shared()->clear(2);
        GameLayer::shared()->clear(4);
        evoEndCircle();
        m_36c = 6;
    }
    if (m_36c == 3 && FUNC_UNIT_VIRTUALLY) {
        SoundPlayer::shared()->stopSe();
        if (m_3b0) m_3b0->setScale(0);
        GameLayer::shared()->clear(2);
        GameLayer::shared()->clear(4);
        m_36c = 6;
        return true;
    }
    if (m_36c == 0x19) {
        GameScene::changeSceneWithSceneID(0x13d);
    }
    if (m_36c == 0x17) {
        if (ScriptEngine::shared()->isFinishedMessage()) {
            m_36c = 0x18;
        } else {
            ScriptEngine::shared()->touchBegan(touch, event);
        }
    }
    return true;
}
void UnitEvoPlayScene::onBackPressedTutorial()
{
    if (m_36c == 0x17) {
        if (ScriptEngine::shared()->isFinishedMessage()) {
            m_36c = 0x18;
        } else {
            ScriptEngine::shared()->onBackButtonPressedTutorial();
        }
    }
}
