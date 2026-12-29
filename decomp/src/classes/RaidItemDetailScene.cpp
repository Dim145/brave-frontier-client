// RaidItemDetailScene: functions in the order of the library
#include "RaidItemDetailScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "ItemMst.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "RaidSceneBase.hpp"
#include "ScrlLayer.hpp"
#include "UserFontSetting.hpp"
using namespace cocos2d;

RaidItemDetailScene::RaidItemDetailScene() : RaidSceneBase("RaidItemDetailScene") {
    m_4a8 = 0;
}
RaidItemDetailScene::~RaidItemDetailScene() {
    GameLayer::shared()->clear(0x42);
    GameLayer::shared()->getLayer(0x41)->setActive(true);
}
void RaidItemDetailScene::initConnect() { m_170 &= 4294963199; }
void RaidItemDetailScene::downloadFiles() { m_170 &= 4294959103; }
void RaidItemDetailScene::loadFiles() { m_170 &= 4294950911; }
void RaidItemDetailScene::initialize() {
    {
        std::string mask = "item_detail_mask";
        int id = m_48c;
        float sw = BaseScene::getScreenWidth();
        float sh = BaseScene::getScreenHeight();
        setMask(mask, id, 0.0f, 0.0f, sw, sh);
    }
    setTickerMessage("ITEM_DETAIL");
    loadLayout("layout_item_detail.csv");
    setItemInfo();
    int y = (int)(423.0f - GameLayer::getOffsetY());
    GameLayer::shared()->getLayer(0x41)->setActive(false);
    float fy = (float)y;
    float w2 = BaseScene::getScreenWidth();
    float h2 = BaseScene::getScreenHeight();
    setMask(0x42, 0.0f, fy, w2, h2);
}
void RaidItemDetailScene::setItemInfo()
{
    GameLayer::shared()->clear(m_494);
    LayoutCache* frameCache = m_208->getObject("item_detail_frame");
    float fx = frameCache->getX();
    float fy = frameCache->getY();
    float fw = frameCache->getWidth();
    float fh = frameCache->getHeight();
    GraphicUtils::drawSystemWindow(m_494, fx, fy, fw, fh + 5.0f);

    LayoutCache* thumCache = m_208->getObject("item_thum");
    float bx = thumCache->getX();
    float by = thumCache->getY();
    float bw = thumCache->getWidth();
    float bh = thumCache->getHeight();
    GameSprite* bgSprite = GameSprite::init(CommonUtils::getTextureForResource("item_frame_bg.png"));
    bgSprite->setPosition(bx, by);
    bgSprite->setSize(bw, bh);
    GameLayer::shared()->reEntry(m_494, bgSprite);

    float px = bx + thumCache->getWidth() * 0.5f;
    float py = by + thumCache->getHeight() * 0.5f;
    GameSprite* thumSprite = GameUtils::getItemThumbnail(m_4a0->getItemID());
    thumSprite->setPosition(px, py);
    GameLayer::shared()->reEntry(m_494, thumSprite);

    GameSprite* frameSprite = GameSprite::init(CommonUtils::getTextureForResource(m_4a0->getItemFrameName()));
    frameSprite->setPosition(bx, by);
    frameSprite->setSize(bw, bh);
    GameLayer::shared()->reEntry(m_494, frameSprite);

    LayoutCache* nameCache = m_208->getObject("item_name");
    float nx = nameCache->getX();
    float ny = nameCache->getY();
    float nw = nameCache->getWidth();
    float nh = nameCache->getHeight();
    float nfs = nameCache->getFontSize();
    GraphicUtils::drawString(m_494, m_4a0->getItemName(), nx, ny, nw, nh, GameScene::getSystemColor("WHITE_LABEL"), 4, (int)nfs);

    LayoutCache* bar1Cache = m_208->getObject("separate_bar1");
    float s1x = bar1Cache->getX();
    float s1y = bar1Cache->getY();
    float s1w = bar1Cache->getWidth();
    GraphicUtils::fillRect(m_494, s1x, s1y, s1w, 1.0f, GameScene::getSystemColor("GOLD_LABEL"));

    UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");

    LayoutCache* effCache = m_208->getObject("efficacy_desc");
    float ex = effCache->getX();
    float ey = effCache->getY();
    float ew = effCache->getWidth();
    float eh = effCache->getHeight();
    float efs = effCache->getFontSize();
    GraphicUtils::drawString(m_494, m_4a0->getDescription(), ex, ey, ew, eh, GameScene::getSystemColor("WHITE_LABEL"), 4, (int)efs);
    UserFontSetting::shared()->resetFont();

    LayoutCache* bar2Cache = m_208->getObject("separate_bar2");
    float s2x = bar2Cache->getX();
    float s2y = bar2Cache->getY();
    float s2w = bar2Cache->getWidth();
    GraphicUtils::fillRect(m_494, s2x, s2y, s2w, 1.0f, GameScene::getSystemColor("GOLD_LABEL"));

    UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");

    LayoutCache* descCache = m_208->getObject("item_desc");
    float dx = descCache->getX();
    float dy = descCache->getY();
    float dw = descCache->getWidth();
    float dh = descCache->getHeight();
    float dfs = descCache->getFontSize();
    GraphicUtils::drawString(m_494, m_4a0->getMessage(), dx, dy, dw, dh, GameScene::getSystemColor("WHITE_LABEL"), 1, (int)dfs);
    UserFontSetting::shared()->resetFont();

    LayoutCache* backCache = m_208->getObject("back_rect");
    float rx = backCache->getX();
    float ry = backCache->getY();
    float rw = backCache->getWidth();
    float rh = backCache->getHeight();
    GameSprite* back = GraphicUtils::fillRect(m_494, rx, ry, rw, rh, cocos2d::ccc3(255, 255, 255));
    back->setOpacity(0);
    back->setTag(-1998);

}
void RaidItemDetailScene::setLayoutControl(LayoutControl* a0) { m_208->addObject(a0); }
void RaidItemDetailScene::setParam(ItemMst* item, int n) {
    m_4a0 = item;
    int* p = &m_48c;
    for (int i = 0; i < 4; i++)
        p[i] = n + i + 1;
}
void RaidItemDetailScene::onSceneVisible() { GameScene::onSceneVisible(); }
void RaidItemDetailScene::onSceneInvisible() {
    GameScene::onSceneInvisible();
    for (int i = m_48c; i <= m_498; i++)
        GameLayer::shared()->clear(i);
}
void RaidItemDetailScene::initSubHeader() {
    setSubHeader(-1.0f, 0.0f, m_498, getText("ITEM_DETAIL"), -0x7cf);
}
void RaidItemDetailScene::updateEvent() {
    ageinSlideLayerOn();
    ageinOff();
    checkConnectEnd();
    questConnectReadyUpLight();
}
int RaidItemDetailScene::connectEndCheck() { return RaidSceneBase::checkConnectEnd(); }
bool RaidItemDetailScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchBegan(t, e);
    if (isTouchObject(-0x7cf, t) || isTouchObject(-0x7ce, t)) {
        playCancelSe();
        popScene();
    }
    return true;
}
void RaidItemDetailScene::touchMoved(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { BaseScene::touchMoved(a0, a1); }
void RaidItemDetailScene::touchEnded(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchEnded(a0, a1); }
