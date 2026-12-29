// UnitExSkillHaveListBoxScene: functions in the order of the library
#include "UnitExSkillHaveListBoxScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "SpriteButton.hpp"
#include "UnitDetailUserUnitScene.hpp"
#include "UnitExSkillHaveListBaseScene.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitStatusInfo.hpp"
#include "UserSortInfo.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitExSkillHaveListBoxScene::UnitExSkillHaveListBoxScene() {
    m_404 = 0x282;
    m_3e8 = 2;
    m_3ec = 4;
    m_3f0 = 5;
}
UnitExSkillHaveListBoxScene::~UnitExSkillHaveListBoxScene() {
}
void UnitExSkillHaveListBoxScene::initConnect() { m_170 &= 4294963199; }
void UnitExSkillHaveListBoxScene::downloadFiles() { m_170 &= 4294959103; }
void UnitExSkillHaveListBoxScene::loadFiles() { m_170 &= 4294950911; }
void UnitExSkillHaveListBoxScene::initialize() {
    UnitExSkillHaveListBaseScene::initialize(0, std::string("UNIT_BOX"));
}
void UnitExSkillHaveListBoxScene::setLayoutControl(LayoutControl* lc)
{
    m_208->addObject(lc);
    float x = lc->getX();
    float y = lc->getY();
    float oy = GameLayer::shared()->getOffsetY();
    float hy = oy * 0.5f;
    float w = lc->getWidth();
    float h = lc->getHeight();
    y += hy;
    std::string id = lc->getCustomID();
    if (id.compare("sort_btn") == 0) {
        if (UserSortInfo::shared()->isFilterUse()) {
            std::string b1 = "sub_square2_r_btn1.png";
            cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
            std::string l1 = "sub_square2_r_btn_filter_label1.png";
            cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
            std::string b2 = "sub_square2_r_btn2.png";
            cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
            std::string l2 = "sub_square2_r_btn_filter_label2.png";
            SpriteButton::initForChangeSprite(4, x, y, 12000, t1, t2, t3, BaseScene::getTextureForResource(l2));
        } else {
            std::string b1 = "sub_square2_btn1.png";
            cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
            std::string l1 = "sub_square2_btn_sort_label1.png";
            cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
            std::string b2 = "sub_square2_btn2.png";
            cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
            std::string l2 = "sub_square2_btn_sort_label2.png";
            SpriteButton::initForChangeSprite(4, x, y, 12000, t1, t2, t3, BaseScene::getTextureForResource(l2));
        }
    }
    bool flag = m_3c4;
    bool plate = (id.compare("plate_possession") == 0);
    if (flag) {
        if (plate) {
            GameUtils::drawPageLimitNumber(4, UserUnitInfoList::shared()->getCount(), UserTeamInfo::shared()->getSumUnitCnt(), (int)(x + 4.0f), (int)y, (int)w, (int)h);
        }
        if (id.compare("unit_num") == 0) {
            setPageNumInfo(5, false);
        }
    } else {
        if (plate) {
            GameSprite* s = GameSprite::init(CommonUtils::getTextureForResource(std::string("plate_unit.png")));
            s->setPosition(x, y);
            GameLayer::shared()->addChild(4, s);
        }
        if (id.compare("unit_num") == 0) {
            GameUtils::drawPageLimitNumber(4, UserUnitInfoList::shared()->getCount(), UserTeamInfo::shared()->getSumUnitCnt(), (int)x, (int)y, (int)w, (int)h);
        }
    }
}
void UnitExSkillHaveListBoxScene::onSceneVisible() {
    UnitExSkillHaveListBaseScene::onSceneVisible();
    if (checkFilterExSkillDetail()) {
        changeStepScene(m_404 - 0x141);
        m_400 = true;
        return;
    }
    setTickerMessage(std::string("UNIT_BOX"));
    if (m_170 & 1) {
        onSceneVisibleResetUnit();
        onSceneVisibleResetParam();
        onSceneVisibleResetScroll();
        onSceneVisibleLoadUnit();
        onSceneVisibleEnd();
        return;
    }
    GameLayer::shared()->clearWork();
}
void UnitExSkillHaveListBoxScene::onSceneInvisible() {
    UnitExSkillHaveListBaseScene::onSceneInvisible();
    GameLayer::shared()->clearWork();
}
void UnitExSkillHaveListBoxScene::initSubHeader() { UnitExSkillHaveListBaseScene::initSubHeader(); }
void UnitExSkillHaveListBoxScene::updateEvent() { UnitExSkillHaveListBaseScene::updateEvent(); }
bool UnitExSkillHaveListBoxScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    GameScene::touchBegan(touch, event);
    if (m_3c6) {
        m_3c6 = false;
    }
    if (isTouchObject(-0x7d0, touch)) {
        playCancelSe();
        changeStepScene(0x136);
    }
    if (isTouchObject(m_3ec, 0x2ee0, touch)) {
        pushSortScene(m_3e8, m_3f0, m_404);
    }
    isTouchCheckPageChange(touch, 2);
    return true;
}
void UnitExSkillHaveListBoxScene::touchLong(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchLong(t, e);
    if (m_3c6) return;
    int idx = isTouchUnitThumbnail(t, 2);
    if (idx < 0) return;
    GameLayer::shared()->setTransParentNodeList(2);
    playOkSe();
    pushUnitDetailScene(idx);
}
extern bool FUNC_UNIT_VIRTUALLY;
void UnitExSkillHaveListBoxScene::pushUnitDetailScene(int idx) {
    UserUnitInfo* u = m_358->getObjectAtIndex(idx);
    u->updatePlayerUnit();
    GameLayer::shared()->setActive(2, false);
    bool virt = FUNC_UNIT_VIRTUALLY;
    UnitDetailUserUnitScene* s = new UnitDetailUserUnitScene();
    UnitStatusInfo* info = new UnitStatusInfo(u, true, true);
    if (virt) {
        s->setParams(this, info, 6, 4);
    } else {
        s->setParams(this, info, 7, 0);
    }
    s->setNeedHeader(true);
    s->setLowerLayerVisible(false);
    s->setSendUnitList(m_358);
    m_178 |= 4;
    pushScene(s, true);
}
void UnitExSkillHaveListBoxScene::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchEnded(t, e);
    if (m_3c6) return;
    int idx = isTouchUnitThumbnail(t, m_3e8);
    if (idx >= 0) {
        playOkSe();
        pushUnitDetailScene(idx);
        return;
    }
    bool hit = GameUtils::isTouchRect(t, m_208->getObject("scroll_area"));
    if (hit) {
        if (isTouchObject(m_3e8, 0x4c4b40, t)) {
            if (UserSortInfo::shared()->isFilterUse()) {
                pushRemoveFilter(this, m_404);
            }
        }
    }
}
void UnitExSkillHaveListBoxScene::setCountBadge() {  }
