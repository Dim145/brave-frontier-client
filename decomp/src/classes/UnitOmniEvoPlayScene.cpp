// UnitOmniEvoPlayScene: functions in the order of the library
#include "UnitOmniEvoPlayScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeList.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "SoundPlayer.hpp"
#include "SuperAnim.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "UICacheList.hpp"
#include "UnitDetailCommentScene.hpp"
#include "UnitEvoDetailScene.hpp"
#include "UnitEvoPlayScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitOmniEvoDupSelectionScene.hpp"
#include "UnitOmniEvoScene.hpp"
#include "UnitOmniEvoSelectedMatList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitOmniEvoPlayScene::UnitOmniEvoPlayScene()
    : GameScene("UnitOmniEvoPlayScene")
{
    m_370 = nullptr;
    m_338 = "";
    m_368 = nullptr;
    m_350 = nullptr;
    m_358 = nullptr;
    m_338 = UnitOmniEvoSelectedMatList::shared()->getSelectedBaseUserUnitID();
    m_350 = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_338);
    if (m_350) {
        m_358 = UnitMstList::shared()->getObject(m_350->getUnitID());
    }
}
UnitOmniEvoPlayScene::~UnitOmniEvoPlayScene() {
}
void UnitOmniEvoPlayScene::initConnect() { m_170 &= 4294963199; }
void UnitOmniEvoPlayScene::downloadFiles() { m_170 &= 4294959103; }
void UnitOmniEvoPlayScene::loadFiles() { m_170 &= 4294950911; }
void UnitOmniEvoPlayScene::initialize()
{
    updateHeader();
    GameScene::setMask(std::string("BgMask"), 2, 0.0f, GameLayer::getOffsetY(), (float)BaseScene::getScreenWidth(), (float)BaseScene::getScreenHeight(), cocos2d::ccc3(0, 0, 0), -1);
    loadLayout("layout_unit_evo_play.csv");
    setBaseUnit();
    m_360 = 2;
}
void UnitOmniEvoPlayScene::setBaseUnit()
{
    LayoutCache* lc = m_208->getObject(std::string("base_unit"));
    EdgeAnime* ea = GameUtils::getUnitWaitAnime(3, m_358->getUnitID());
    float px = lc->getX() + lc->getWidth() * 0.5f;
    float py = lc->getY() + lc->getHeight() * 0.5f;
    ea->setPosition(px, py);
    ea->setZorder((int)ea->getAnimeY());
    ea->setAnimeSlow(1.6f);
    EdgeAnimeList::shared()->addAnime(ea);
    m_210->setAnime(std::string("base"), std::string("unit_anime"), ea);
}
void UnitOmniEvoPlayScene::setLayoutControl(LayoutControl* a0) { m_208->addObject(a0); }
void UnitOmniEvoPlayScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    if (m_170 & 1)
        return;
    GameLayer::shared()->clear(0x41);
    GameLayer::shared()->clearWork();
    slideOutHeader();
    slideOutTicker();
}
void UnitOmniEvoPlayScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void UnitOmniEvoPlayScene::initSubHeader() {  }
extern bool FUNC_UNIT_VIRTUALLY;
void UnitOmniEvoPlayScene::updateEvent()
{
    if (FUNC_UNIT_VIRTUALLY) {
        if (m_360 == 2) {
            LayoutCache* lc = m_208->getObject("base_unit");
            float x = lc->getX();
            float w = lc->getWidth();
            float y = lc->getY();
            float h = lc->getHeight();
            std::string addBack = CommonUtils::getLocalPath("EvolutionCircleGensoAddBack.sam");
            std::string front = CommonUtils::getLocalPath("EvolutionCircleGensoAddFront.sam");
            m_370 = SuperAnimList::shared()->addAnime(2, addBack, (float)(int)(x + w * 0.5f), (float)(int)(y + h * 0.5f), 0, 0, front, 5);
            SoundPlayer::shared()->playLocalSe("bf315_zin_act_evo8.mp3");
            m_360 = 3;
        }
        if (m_360 == 3) {
            if (m_370) {
                int f = ((SuperAnim::SuperAnimNode*)m_370)->GetCurFrame();
                bool fill = false;
                if (f >= 0x79) {
                    EdgeAnime* ea = getCacheAnime("base", "unit_anime");
                    if (ea) {
                        ea->setOpacity(0);
                    }
                    fill = true;
                } else if (f >= 0x6f) {
                    fill = true;
                }
                if (fill) {
                    if (m_368 == nullptr) {
                        float oy = GameLayer::getOffsetY();
                        float sw = BaseScene::getScreenWidth();
                        float sh = BaseScene::getScreenHeight();
                        m_368 = GraphicUtils::fillRect(4, 0.0f, oy, sw, sh, cocos2d::ccc3(255, 255, 255));
                        m_368->setOpacity(0);
                        cocos2d::CCDelayTime* d = cocos2d::CCDelayTime::create(0.0f);
                        cocos2d::CCFadeIn* fi = cocos2d::CCFadeIn::create(0.5f);
                        cocos2d::CCAction* seq = cocos2d::CCSequence::create(d, fi, NULL);
                        m_368->runAction(seq);
                    }
                }
            }
            if (m_370->isFinished()) {
                m_360 = 0x10;
            }
        }
    }
    if (m_360 == 0x10) {
        EdgeAnime* ea = getCacheAnime("base", "unit_anime");
        if (ea) {
            ea->setOpacity(0);
        }
        GameLayer::shared()->clear(3);
        GameLayer::shared()->clear(2);
        UnitDetailCommentScene* s = new UnitDetailCommentScene();
        s->setParamUnitEvoResult(m_350, 7, true, true);
        pushScene(s, false);
    }
}
bool UnitOmniEvoPlayScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchBegan(touch, event);
    return true;
}
