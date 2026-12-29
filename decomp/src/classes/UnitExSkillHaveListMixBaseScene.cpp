// UnitExSkillHaveListMixBaseScene: functions in the order of the library
#include "UnitExSkillHaveListMixBaseScene.hpp"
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
#include "UnitDetailUserUnitScene.hpp"
#include "UnitExSkillHaveListBaseScene.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitSkillLevelMstList.hpp"
#include "UnitSkillMstList.hpp"
#include "UnitStatusInfo.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitExSkillHaveListMixBaseScene::UnitExSkillHaveListMixBaseScene() {
    m_404 = 0x82;
    m_3e8 = 2;
    m_3ec = 4;
    m_3f0 = 5;
}
UnitExSkillHaveListMixBaseScene::~UnitExSkillHaveListMixBaseScene() {
}
void UnitExSkillHaveListMixBaseScene::initConnect() { m_170 &= 4294963199; }
void UnitExSkillHaveListMixBaseScene::downloadFiles() { m_170 &= 4294959103; }
void UnitExSkillHaveListMixBaseScene::loadFiles() { m_170 &= 4294950911; }
void UnitExSkillHaveListMixBaseScene::initialize() {
    UnitExSkillHaveListBaseScene::initialize(0, "UNIT_MIX_BASE_SELECT");
    ScrlLayer* layer = GameLayer::shared()->getLayer(2);
    layer->setScrollPosition(UserState::shared()->getScrollPositionSave(3));
    UserState* us = UserState::shared();
    us->setScrollPositionSave(4, cocos2d::CCPoint(0, 0));
    UserState::shared()->setUnitMixElemPageNum(1);
}
void UnitExSkillHaveListMixBaseScene::setLayoutControl(LayoutControl* lc)
{
    m_208->addObject(lc);
    float x = lc->getX();
    float y = lc->getY();
    float oy = GameLayer::getOffsetY();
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
void UnitExSkillHaveListMixBaseScene::onSceneVisible() {
    UnitExSkillHaveListBaseScene::onSceneVisible();
    if (checkFilterExSkillDetail()) {
        changeStepScene(m_404);
        m_400 = true;
    } else {
        setTickerMessage("UNIT_MIX_BASE_SELECT");
        if (m_170 & 1) {
            onSceneVisibleResetUnit();
            onSceneVisibleResetParam();
            onSceneVisibleResetScroll();
            onSceneVisibleLoadUnit();
            onSceneVisibleEnd();
        } else {
            GameLayer::shared()->clearWork();
        }
    }
}
void UnitExSkillHaveListMixBaseScene::onSceneInvisible() {
    UnitExSkillHaveListBaseScene::onSceneInvisible();
    if (!m_400) {
        cocos2d::CCPoint p = GameLayer::shared()->getLayer(2)->getScrollPosition();
        UserState::shared()->setScrollPositionSave(3, p);
        UserState::shared()->setUnitMixBasePageNum(m_3ac);
    } else {
        UserState* us = UserState::shared();
        us->setScrollPositionSave(3, cocos2d::CCPoint(0, 0));
        UserState::shared()->setUnitMixBasePageNum(1);
    }
    GameLayer::shared()->clearWork();
}
void UnitExSkillHaveListMixBaseScene::initSubHeader() { UnitExSkillHaveListBaseScene::initSubHeader(); }
void UnitExSkillHaveListMixBaseScene::updateEvent() { UnitExSkillHaveListBaseScene::updateEvent(); }
bool UnitExSkillHaveListMixBaseScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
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
void UnitExSkillHaveListMixBaseScene::touchLong(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchLong(t, e);
    if (m_3c6) return;
    int idx = isTouchUnitThumbnail(t, 2);
    if (idx < 0) return;
    GameLayer::shared()->setActive(2, false);
    GameLayer::shared()->setTransParentNodeList(2);
    playOkSe();
    unsigned int i = idx;
    UserUnitInfo* u = nullptr;
    if (i < m_358->count()) u = m_358->getObjectAtIndex(i);
    UnitDetailUserUnitScene* detail = new UnitDetailUserUnitScene();
    UnitStatusInfo* info = new UnitStatusInfo(u, true, true);
    detail->setParams(this, info, 6, 1);
    detail->setNeedHeader(true);
    detail->setLowerLayerVisible(false);
    detail->setSendUnitList(m_358);
    m_178 |= 4;
    pushScene(detail, true);
}
void UnitExSkillHaveListMixBaseScene::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchEnded(t, e);
    if (m_3c6) return;
    int idx = isTouchUnitThumbnail(t, 2);
    if (idx >= 0) {
        unsigned int i = idx;
        UserUnitInfo* u = nullptr;
        if (i < m_358->count()) u = m_358->getObjectAtIndex(i);
        if (selectCheck(u)) {
            playOkSe();
            UserState::shared()->setSelectUserUnitID(u->getUserUnitID());
            UserState::shared()->removeUserUnitList(u->getUserUnitID());
            changeSceneWithSceneID(0x83);
            return;
        }
    }
    bool hit = GameUtils::isTouchRect(t, m_208->getObject("scroll_area"));
    if (!hit) return;
    if (!isTouchObject(m_3e8, 5000000, t)) return;
    if (!UserSortInfo::shared()->isFilterUse()) return;
    pushRemoveFilter(this, m_404);
}
extern bool FUNC_ADD_EXTRA_SKILL;
bool UnitExSkillHaveListMixBaseScene::selectCheck(UserUnitInfo* info)
{
    UnitMst* mst = UnitMstList::shared()->getObject(info->getUnitID());
    int kind = mst->getKind();
    bool ok = kind == 0;
    if (FUNC_ADD_EXTRA_SKILL)
        return ok;
    UnitSkillMst* skill = UnitSkillMstList::shared()->getObject(info->getSkillID());
    int skillMaxLv = UnitSkillLevelMstList::shared()->getMaxLevel(info->getSkillID());
    bool hasExtra = info->getExtraSkillID() != "" && info->getExtraSkillID() != "0";
    if (hasExtra) {
        int extraMaxLv = UnitSkillLevelMstList::shared()->getMaxLevel(info->getExtraSkillID());
        if (info->getUnitLv() != mst->getMaxLv())
            return ok;
        if (info->getExtraSkillLv() != extraMaxLv)
            return ok;
        if (info->getEquipItemFrameID2() != "-1") {
                ok = kind == 0;
                if (mixStatusUpCheck(info))
                    ok = false;
            }
        return ok;
    } else {
        if (info->getUnitLv() != mst->getMaxLv())
            return ok;
        int sl = info->getSkillLv();
        if (skill != nullptr && sl != skillMaxLv)
            return ok;
        if (info->getEquipItemFrameID2() != "-1") {
                ok = kind == 0;
                if (mixStatusUpCheck(info))
                    ok = false;
            }
        return ok;
    }
}
void UnitExSkillHaveListMixBaseScene::setCountBadge() {  }
extern bool FUNC_LIMIT_OVER;
bool UnitExSkillHaveListMixBaseScene::mixStatusUpCheck(UserUnitInfo* info)
{
    int eHp = info->getExtHp();
    int eAtk = info->getExtAtk();
    int eDef = info->getExtDef();
    int eHeal = info->getExtHeal();
    UnitMst* mst = UnitMstList::shared()->getObject(info->getUnitID());
    if (mst == nullptr)
        return true;
    std::vector<std::string> p = CommonUtils::parseList(mst->getParamMax(), ":");
    int mHp = CommonUtils::StrToInt(p[0]);
    int mAtk = CommonUtils::StrToInt(p[1]);
    int mDef = CommonUtils::StrToInt(p[2]);
    int mHeal = CommonUtils::StrToInt(p[3]);
    bool ok = false;
    if (eHp >= mHp && eAtk >= mAtk && eDef >= mDef && eHeal >= mHeal) {
        if (FUNC_LIMIT_OVER)
            ok = !mixStatusLimitOverCheck(info);
        else
            ok = true;
    }
    return ok;
}
bool UnitExSkillHaveListMixBaseScene::mixStatusLimitOverCheck(UserUnitInfo* info)
{
    int lHp = info->getLimitOverHp();
    int lAtk = info->getLimitOverAtk();
    int lDef = info->getLimitOverDef();
    int lHeal = info->getLimitOverHeal();
    if (lHp == 0 && lAtk == 0 && lDef == 0 && lHeal == 0)
        return 1;
    int eHp = info->getExtHp();
    int eAtk = info->getExtAtk();
    int eDef = info->getExtDef();
    int eHeal = info->getExtHeal();
    UnitMst* mst = UnitMstList::shared()->getObject(info->getUnitID());
    if (mst == nullptr)
        return 1;
    std::vector<std::string> p = CommonUtils::parseList(mst->getParamMax(), ":");
    int mHp = CommonUtils::StrToInt(p[0]);
    int mAtk = CommonUtils::StrToInt(p[1]);
    int mDef = CommonUtils::StrToInt(p[2]);
    int mHeal = CommonUtils::StrToInt(p[3]);
    return (eHp < mHp + lHp) | (eAtk < mAtk + lAtk) | (eDef < mDef + lDef) | (eHeal < mHeal + lHeal);
}
bool UnitExSkillHaveListMixBaseScene::mixRareCheck(UserUnitInfo* info)
{
    UnitMst* mst = UnitMstList::shared()->getObject(info->getUnitID());
    return mst->getRare() > 5;
}
