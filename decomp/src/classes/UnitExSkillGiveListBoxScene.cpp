// UnitExSkillGiveListBoxScene: functions in the order of the library
#include "UnitExSkillGiveListBoxScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "ScrlLayer.hpp"
#include "SpriteButton.hpp"
#include "UnitExSkillGiveListBaseScene.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitStatusInfo.hpp"
#include "UserSortInfo.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitExSkillGiveListBoxScene::UnitExSkillGiveListBoxScene() {
    m_404 = 0x282;
    m_3e8 = 2;
    m_3ec = 4;
    m_3f0 = 5;
}
UnitExSkillGiveListBoxScene::~UnitExSkillGiveListBoxScene() {
}
void UnitExSkillGiveListBoxScene::initConnect() { m_170 &= 4294963199; }
void UnitExSkillGiveListBoxScene::downloadFiles() { m_170 &= 4294959103; }
void UnitExSkillGiveListBoxScene::loadFiles() { m_170 &= 4294950911; }
void UnitExSkillGiveListBoxScene::initialize() {
    UnitExSkillGiveListBaseScene::initialize(0, "UNIT_BOX", true);
}
void UnitExSkillGiveListBoxScene::setLayoutControl(LayoutControl* lc)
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
void UnitExSkillGiveListBoxScene::onSceneVisible() {
    UnitExSkillGiveListBaseScene::onSceneVisible();
    if (checkFilterElgifDetail()) {
        changeStepScene(m_404 - 0x141);
        m_400 = true;
    } else {
        removeMask();
        GameLayer::shared()->getLayer(0x41)->setActive(true);
        setTickerMessage("UNIT_BOX");
        if (!(m_170 & 1)) {
            GameLayer::shared()->clearWork();
        } else {
            onSceneVisibleResetUnit();
            onSceneVisibleResetParam();
            onSceneVisibleResetScroll();
            onSceneVisibleLoadUnit();
            onSceneVisibleEnd();
        }
    }
}
void UnitExSkillGiveListBoxScene::onSceneInvisible() {
    UnitExSkillGiveListBaseScene::onSceneInvisible();
    GameLayer::shared()->clearWork();
}
void UnitExSkillGiveListBoxScene::initSubHeader() { UnitExSkillGiveListBaseScene::initSubHeader(); }
void UnitExSkillGiveListBoxScene::updateEvent() {
    UnitExSkillGiveListBaseScene::updateEvent();
    updateUnitVisible(2);
}
bool UnitExSkillGiveListBoxScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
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
extern bool FUNC_UNIT_VIRTUALLY;
void UnitExSkillGiveListBoxScene::touchLong(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    GameScene::touchLong(touch, event);
    if (m_3c6) {
        return;
    }
    int r = isTouchUnitThumbnail(touch, 2);
    if (r < 0) {
        return;
    }
    unsigned int idx = r;
    GameLayer::shared()->setActive(2, false);
    GameLayer::shared()->setTransParentNodeList(2);
    playOkSe();
    UserUnitInfo* u = m_358->getObjectAtIndex(idx);
    u->updatePlayerUnit();
    GameLayer::shared()->setActive(2, false);
    bool virt = FUNC_UNIT_VIRTUALLY;
    UnitStatusInfo* info = new UnitStatusInfo(u, true, true);
    if (virt) {
        pushUnitDetailScene(info, 6, 4);
    } else {
        pushUnitDetailScene(info, 6);
    }
}
void UnitExSkillGiveListBoxScene::touchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    GameScene::touchEnded(touch, event);
    if (m_3c6) {
        return;
    }
    int r = isTouchUnitThumbnail(touch, m_3e8);
    if (r >= 0) {
        unsigned int idx = r;
        playOkSe();
        UserUnitInfo* u = m_358->getObjectAtIndex(idx);
        u->updatePlayerUnit();
        GameLayer::shared()->setActive(2, false);
        bool virt = FUNC_UNIT_VIRTUALLY;
        UnitStatusInfo* info = new UnitStatusInfo(u, true, true);
        if (virt) {
            pushUnitDetailScene(info, 6, 4);
        } else {
            pushUnitDetailScene(info, 6);
        }
        return;
    }
    bool hit = GameUtils::isTouchRect(touch, m_208->getObject("scroll_area"));
    if (hit) {
        if (isTouchObject(m_3e8, 0x4c4b40, touch)) {
            if (UserSortInfo::shared()->isFilterUse()) {
                pushRemoveFilter(this, m_404);
            }
        }
    }
}
void UnitExSkillGiveListBoxScene::setCountBadge() {  }
int UnitExSkillGiveListBoxScene::getMaxSellUnit() { return 0; }
