// UnitOmniEvoDupSelectionScene: functions in the order of the library
#include "UnitOmniEvoDupSelectionScene.hpp"
#include "BaseScene.hpp"
#include "BitmapLabel.hpp"
#include "CommonUtils.hpp"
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
#include "ScriptEngine.hpp"
#include "ScrlLayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabel.hpp"
#include "StringLabelList.hpp"
#include "UICacheList.hpp"
#include "UnitCacheList.hpp"
#include "UnitDetailUserUnitScene.hpp"
#include "UnitEvoDetailScene.hpp"
#include "UnitEvoPlayScene.hpp"
#include "UnitExtMst.hpp"
#include "UnitExtMstList.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitMixPlayScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitOmniEvoConnectScene.hpp"
#include "UnitOmniEvoPlayScene.hpp"
#include "UnitOmniEvoRecipeMst.hpp"
#include "UnitOmniEvoRecipeMstList.hpp"
#include "UnitOmniEvoScene.hpp"
#include "UnitOmniEvoSelectedMatList.hpp"
#include "UnitStatusInfo.hpp"
#include "UserFontSetting.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserUnitDbbInfoList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoBase.hpp"
#include "UserUnitInfoList.hpp"
#include <string.h>
using namespace cocos2d;

UnitOmniEvoDupSelectionScene::UnitOmniEvoDupSelectionScene()
    : UnitListBaseScene("UnitOmniEvoDupSelectionScene")
{
    m_3e8 = UserState::shared()->getSelectUserUnitID();
    if (!m_3e8.empty()) {
        m_400 = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_3e8);
        if (m_400)
            m_408 = UnitMstList::shared()->getObject(m_400->getUnitID());
    }
    UserState::shared()->getUserUnitList()->removeAllObjects();
    m_424 = false;
    m_428 = 0;
    UnitOmniEvoRecipeMstList* rl = UnitOmniEvoRecipeMstList::shared();
    int cost = m_408->getCost();
    int lv = m_400->getOmniLevel();
    cocos2d::CCMutableArray<UnitOmniEvoRecipeMst*>* arr = rl->getArray(cost, lv + 1, 2);
    for (unsigned int i = 0; i < arr->count(); i++) {
        UnitOmniEvoRecipeMst* r = arr->getObjectAtIndex(i);
        if (r->getMaterialType() == 3) {
            m_428 = r->getCount();
            break;
        }
    }
}
UnitOmniEvoDupSelectionScene::~UnitOmniEvoDupSelectionScene() {
}
void UnitOmniEvoDupSelectionScene::initConnect() { m_170 &= 4294963199; }
void UnitOmniEvoDupSelectionScene::downloadFiles() { m_170 &= 4294959103; }
void UnitOmniEvoDupSelectionScene::loadFiles() { m_170 &= 4294950911; }
void UnitOmniEvoDupSelectionScene::initialize()
{
    if (UnitCacheList::shared()->isThumbnailSpriteEmpty())
        UnitCacheList::shared()->loadThumbnailSprite();
    sortUnitList();
    m_394 = true;
    setTickerMessage(getText("UNIT_OMNI_EVO_DUP_SELECTION_TICKER"));
    loadLayout("layout_unit_omni_evo_dup_selection.csv");
    m_420 = 0;
    setupCountBadge(2, m_428);
    m_3ac = 1;
    setPageNumMax();
    setLineNum();
    setScrlH();
    setPageChangeButton(2, 0x32c9, 0x32c8);
    m_398 = 0;
    m_39c = m_338 > 0 ? 0 : -(m_338 * 2);
    setUnitList(0, m_33c * m_338);
    m_398 = m_338 * m_33c + m_398;
    setUnitList(m_39c, m_338 * 2);
    m_39c = -m_338 + m_39c;
    setCountBadge();
    setInfoFrame();
    updateUnitVisible(2, true);
}
static inline int getIndex(cocos2d::CCMutableArray<UserUnitInfo*>* list, UserUnitInfo* p)
{
    int i = 0;
    for (auto it = list->begin(); it != list->end(); it++) {
        if (*it == p)
            return i;
        i++;
    }
    return 0;
}
void UnitOmniEvoDupSelectionScene::setCountBadge()
{
    clearCountBadge();
    LayoutCache* thumb = m_208->getObject(std::string("unit_thum"));
    for (unsigned int i = 0; i < m_358->count(); i++) {
        UserUnitInfo* u = m_358->getObjectAtIndex(i);
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        std::string maskKey = key + "mask";
        setUnitMaskVisible(maskKey, false);
    }
    int n = getDispUnitCount();
    for (int i = 0; i < n; i++) {
        float x = thumb->getX() + (i % m_338) * (thumb->getWidth() + 11.0f);
        float y = thumb->getY() + (i / m_338) * (thumb->getHeight() + 8.0f);
        float wdt2 = thumb->getWidth();
        float hgt2 = thumb->getHeight();
        int idx = m_3ac * 1000 + i - 1000;
        if (idx >= m_358->count())
            break;
        UserUnitInfo* u = m_358->getObjectAtIndex(idx);
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
        if (list->containsObject(u)) {
            setCountBadge(x, y, wdt2, hgt2, getIndex(UserState::shared()->getUserUnitList(), u) + 1);
            setUnitMaskVisible(key, false);

        } else {
            bool flag = getMaskFlg(u);
            std::string maskKey = key + "mask";
            setUnitMaskVisible(maskKey, flag);
        }
    }
}
void UnitOmniEvoDupSelectionScene::setInfoFrame()
{
    LayoutCache* frame = m_208->getObject(std::string("ope_info_frame"));
    int fx = frame->getX();
    float fyRaw = frame->getY();
    int fy = fyRaw - GameLayer::shared()->getOffsetY();
    GameSprite* plate = GameSprite::init(CommonUtils::getTextureForResource(std::string("unit_common_plate_omniboost.png")));
    plate->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
    plate->setPosition(fx, fy);
    GameLayer::shared()->addChild(4, plate);

    LayoutCache* countLc = m_208->getObject(std::string("unit_count_label"));
    int cx = countLc->getX();
    int cy = countLc->getY() - GameLayer::shared()->getOffsetY();
    float fontSize = countLc->getFontSize();
    m_410 = GraphicUtils::drawStringSingleLineFixLineSpace(4, std::string("0"), cx, cy, cocos2d::ccc3(255, 0, 0), 5, (int)fontSize);
    m_410->setShadowFlg(false);
    setUnitCountLabel();

    LayoutCache* okLc = m_208->getObject(std::string("ok_button"));
    float okX = okLc->getX();
    float okY = okLc->getY();
    float off = GameLayer::shared()->getOffsetY();
    GameSprite* label1 = GameSprite::init(CommonUtils::getTextureForResource(std::string("ok_btn_label1.png")));
    GameSprite* label2 = GameSprite::init(CommonUtils::getTextureForResource(std::string("ok_btn_label2.png")));
    GameSprite* subBtn1 = GameSprite::init(CommonUtils::getTextureForResource(std::string("sub_m_btn1.png")));
    float btnY = okY - off;
    GameSprite* subBtn2 = GameSprite::init(CommonUtils::getTextureForResource(std::string("sub_m_btn2.png")));
    float x = okX + subBtn1->getWidth() * -0.5f;
    m_418 = SpriteButton::initForChangeSprite(4, x, btnY, 2, subBtn1, label1, subBtn2, label2);
    m_418->setIsEnable(false);
}
void UnitOmniEvoDupSelectionScene::setCountBadge(float x, float y, float w, float h, int n)
{
    std::string num = CommonUtils::IntToString(n);
    GameSprite* sprite = getCacheSprite("cnt_base", num);
    if (sprite)
        sprite->setVisible(true);
    void* label = getCacheBitmapLabel("cnt_num", num);
    if (label)
        ((BitmapLabel*)label)->setVisible(true);
    GameUtils::setCntBadge(2, x, y, w, h, sprite, (BitmapLabel*)label);
    BitmapLabel* lb = (BitmapLabel*)label;
    if (n < 10)
        lb->setPositionY(lb->getPositionY() - 2.0f);
    else
        lb->setPositionY(lb->getPositionY() - 1.5f);
    lb->setScale(0.6f);
}
void UnitOmniEvoDupSelectionScene::clearCountBadge() {
  for (int i = 0; i < m_428; i++) {
    std::string id = CommonUtils::IntToString(i + 1);
    GameSprite* s = getCacheSprite("cnt_base", id);
    if (s) s->setVisible(false);
    void* l = getCacheBitmapLabel("cnt_num", id);
    if (l) ((CCNode*)l)->setVisible(false);
  }
}
void UnitOmniEvoDupSelectionScene::setLayoutControl(LayoutControl* lc) {
  std::string id = lc->getCustomID();
  float off = GameLayer::getOffsetY();
  if (off != 0.0f) {
    if (id.compare("unit_thum") == 0) {
      lc->setY(lc->getY() + off * 0.5f);
    }
    if (id.compare("clip_area") == 0) {
      lc->setY(lc->getY() + off * 0.5f);
      lc->setHeight(lc->getHeight() + off * -1.5f);
    } else if (id.compare("scroll_area") == 0) {
      lc->setY(lc->getY() + off * 0.5f);
      lc->setHeight(lc->getHeight() + off * -1.5f);
    } else if (id.compare("scroll_bar") == 0) {
      lc->setY(lc->getY() + off * 0.5f);
      lc->setHeight(lc->getHeight() + off * -1.5f);
    }
  }
  m_208->addObject(lc);
}
void UnitOmniEvoDupSelectionScene::onSceneVisible()
{
    UnitListBaseScene::onSceneVisible(0x84);
    m_230 |= 3;
    ScriptEngine::shared()->setGameScene(this);
    GameUtils::resetAnimeFlashing(getStopAnimeList(), getFlashAnimeList());
    GameLayer::shared()->setActive(2, true);
    slideInHeader();
    slideInFooter();
    setLongTouchEnable(true);
    m_3a4 = -1;
    clearVisibleUIList();
    if (!(m_170 & 1)) {
        GameLayer::shared()->clearWork();
        return;
    }
    onSceneVisibleResetUnit(2);
    onSceneVisibleResetParam(2, 4, 5, m_428);
    onSceneVisibleResetScroll(2);
    onSceneVisibleLoadUnit(2);
    setCountBadge();
    onSceneVisibleEnd();
}
void UnitOmniEvoDupSelectionScene::onSceneInvisible()
{
    UnitListBaseScene::onSceneInvisible();
    cocos2d::CCPoint p = GameLayer::shared()->getLayer(2)->getScrollPosition();
    if (m_424) {
        p = cocos2d::CCPoint(0.0f, 0.0f);
    }
    UserState::shared()->setScrollPositionSave(4, p);
    UserState::shared()->setUnitMixElemPageNum(m_3ac);
    GameLayer::shared()->clearWork();
}
void UnitOmniEvoDupSelectionScene::initSubHeader()
{
    setSubHeader(getText("UNIT_OMNI_EVO_DUP_SELECTION_SUBHEADER"));
    LayoutCache* lc = m_208->getObject(std::string("sort_cap"));
    float x = lc->getX();
    float y = lc->getY();
    float ox = GameLayer::getOffsetY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    int fs = lc->getFontSize();
    float fsf = 0.0f;
    float v = 0.0f;
    {
        std::string sc = getText("SORT_CAP");
        y += ox * 0.5f;
        fsf = (float)fs;
        GraphicUtils::drawString(58, sc.c_str(), x, y, w, h, cocos2d::ccc3(255, 255, 255), 4, (int)fsf, 1, false, true);
        {
            std::string font = UserFontSetting::shared()->getActiveFont();
            StringLabel* sl = StringLabel::init(sc.c_str(), 0.0f, 0.0f, 0.0f, 0.0f, cocos2d::ccc3(0, 0, 0), 1, font.c_str(), (int)fsf);
            v = sl->getContentSize().width;
        }
        x += v;
        x += 5.0f;
    }
    LayoutCache* lc2 = m_208->getObject(std::string("sort_type"));
    if (x == 0.0f) {
        x = lc2->getX();
    }
    y = lc2->getY();
    ox = GameLayer::getOffsetY();
    w = lc2->getWidth();
    h = lc2->getHeight();
    int fs2 = lc2->getFontSize();
    std::string lbl = getSortUnitLabelStr(UserState::shared()->getUnitSortID());
    y += ox * 0.5f;
    fsf = (float)fs2;
    m_350 = GraphicUtils::drawString(58, lbl.c_str(), x, y, w, h, cocos2d::ccc3(0xeb, 0xcb, 0x74), 4, (int)fsf, 1, false);
    changeSortLabel();
    setFilterBtn(4, 0x2ee0);
    setPageNumInfo(5, true);
}
void UnitOmniEvoDupSelectionScene::updateEvent() { UnitListBaseScene::updateEvent(); }
void UnitOmniEvoDupSelectionScene::setUnitCountLabel()
{
    if (m_410) {
        int n = (int)UserState::shared()->getUserUnitList()->count();
        std::string text = cocos2d::CCString::createWithFormat("%d/%d", n, m_428)->getCString();
        cocos2d::ccColor3B col = cocos2d::ccc3(255, 255, 255);
        if (m_428 < 1 || m_428 > n) col = cocos2d::ccc3(255, 0, 0);
        m_410->setBaseColor(col);
        m_410->changeString(text, false);
    }
}
static inline bool hasBoostedUnit(cocos2d::CCMutableArray<UserUnitInfo*>* list)
{
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (u->getOmniLevel() >= 1) return true;
    }
    return false;
}
bool UnitOmniEvoDupSelectionScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchBegan(t, e);
    if (m_3c6) m_3c6 = false;
    if (isTouchObject(-2000, t)) {
        playCancelSe();
        changeSceneWithSceneID(0x1b199);
        return true;
    }
    if (isTouchObject(4, 0x2ee0, t)) {
        pushSortScene(2, 5, 0x84);
    }
    if (isTouchObject(4, 2, t)) {
        playOkSe();
        if (hasBoostedUnit(UserState::shared()->getUserUnitList())) {
            changeConfirmScene(5, getText("UNIT_OMNI_EVO_USE_BOOSTED_TITLE"), getText("UNIT_OMNI_EVO_USE_BOOSTED_MSG"), true);
        } else {
            compileSelectedMaterial();
            UnitOmniEvoConnectScene* scene = new UnitOmniEvoConnectScene(2);
            changeScene(scene);
        }
    } else {
        isTouchCheckPageChange(t, 2);
    }
    return true;
}
bool UnitOmniEvoDupSelectionScene::checkOmniBoostedUnits()
{
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (u->getOmniLevel() >= 1) return true;
    }
    return false;
}
void UnitOmniEvoDupSelectionScene::compileSelectedMaterial()
{
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        UnitOmniEvoSelectedMatList::shared()->addDupUnit(u->getUserUnitID());
    }
}
void UnitOmniEvoDupSelectionScene::executeOmniBoost()
{
    UnitOmniEvoConnectScene* scene = new UnitOmniEvoConnectScene(2);
    this->changeScene(scene);
}
void UnitOmniEvoDupSelectionScene::touchLong(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchLong(t, e);
    if (m_3c6) return;
    int id = isTouchUnitThumbnail(t, 2);
    if (id < 0) return;
    GameLayer::shared()->setActive(2, false);
    GameLayer::shared()->setTransParentNodeList(2);
    playOkSe();
    UserUnitInfo* u = nullptr;
    if ((unsigned int)id < m_358->count()) u = m_358->getObjectAtIndex(id);
    m_178 |= 4;
    UnitDetailUserUnitScene* d = new UnitDetailUserUnitScene();
    UnitStatusInfo* s = new UnitStatusInfo(u, true);
    d->setParams(this, s, 7, 1);
    d->setNeedHeader(true);
    d->setLowerLayerVisible(false);
    d->setSendUnitList(m_358);
    pushScene(d, true);
}
static inline bool hasUnit(cocos2d::CCMutableArray<UserUnitInfo*>* list, UserUnitInfo* p)
{
    if (!p) return false;
    if (list->begin() == list->end()) return false;
    for (auto it = list->begin(); it != list->end(); ++it) {
        if (*it == p) return true;
    }
    return false;
}
void UnitOmniEvoDupSelectionScene::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchEnded(t, e);
    if (m_3c6) return;
    UserUnitInfo* u = nullptr;
    int idx = isTouchUnitThumbnail(t, 2);
    if (idx >= 0) {
        if ((unsigned int)idx < m_358->count()) u = m_358->getObjectAtIndex(idx);
    } else {
        if (GameUtils::isTouchRect(t, m_208->getObject(std::string("scroll_area")))) {
            if (isTouchObject(2, 0x4c4b40, t) && UserSortInfo::shared()->isFilterUse()) {
                pushRemoveFilter(this, 0x84);
            }
        }
        return;
    }
    int use = isUseElemUnit(u);
    if (use != 0) {
        playOkSe();
        createCanNotUseElemMessage(use);
        return;
    }
    if (hasUnit(UserState::shared()->getUserUnitList(), u)) {
        playCancelSe();
        removeElemList(u);
    } else {
        int cnt = (int)UserState::shared()->getUserUnitList()->count();
        if (m_428 > cnt) {
            playOkSe();
            addElemList(u);
        }
    }
    setCountBadge();
}
int UnitOmniEvoDupSelectionScene::isUseElemUnit(UserUnitInfo* u)
{
    int flags;
    bool diff;
    {
        std::string a = u->getUnitID();
        std::string b = m_400->getUnitID();
        diff = a != b;
    }
    if (diff)
        flags = 0x80;
    else
        flags = (u->getOmniLevel() == 3) ? 0x160 : 0;
    int fav = u->getFavorite() == 1;
    int r = flags | fav;
    bool normal = GameUtils::isNormalDeckUnit(u->getUserUnitID());
    int s = normal ? (r | 2) : r;
    bool arena = GameUtils::isArenaDeckUnit(u->getUserUnitID());
    s = arena ? (s | 4) : s;
    bool raid = GameUtils::isRaidDeckUnit(u->getUserUnitID());
    s = raid ? (s ^ 8) : s;
    bool guild = GameUtils::isGuildRaidDeckUnit(u->getUserUnitID());
    s = guild ? (s | 0x1000) : s;
    bool ep3 = GameUtils::isEp3DeckUnit(u->getUserUnitID());
    s = ep3 ? (s ^ 0x20) : s;
    bool multi = GameUtils::isMultiDeckUnit(u->getUserUnitID());
    int m = multi ? (s ^ 0x40) : s;
    bool selected;
    {
        const std::string& id = u->getUserUnitID();
        std::string sel = UserState::shared()->getSelectUserUnitID();
        selected = id == sel;
    }
    int t = selected ? (m ^ 0x10) : m;
    size_t n = UserUnitDbbInfoList::shared()->isUnitBondedToAnotherUnit(u->getUserUnitID()).size();
    return n != 0 ? (t ^ 0x1001) : t;
}
bool UnitOmniEvoDupSelectionScene::containsElemList(UserUnitInfo* info)
{
    return UserState::shared()->getUserUnitList()->containsObject(info);
}
void UnitOmniEvoDupSelectionScene::removeElemList(UserUnitInfo* u)
{
    UserState::shared()->removeUserUnitList(u);
    this->setUnitCountLabel();
    int n = (int)UserState::shared()->getUserUnitList()->count();
    if (m_428 == n) {
        m_418->setIsEnable(true);
    } else {
        m_418->setIsEnable(false);
    }
}
unsigned int UnitOmniEvoDupSelectionScene::getElemeCount()
{
    return UserState::shared()->getUserUnitList()->count();
}
static inline UserUnitInfo* findByWork(cocos2d::CCMutableArray<UserUnitInfo*>* list, int n)
{
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* x = list->getObjectAtIndex(i);
        if (x->getWorkValue() == n) {
            return x;
        }
    }
    return nullptr;
}
void UnitOmniEvoDupSelectionScene::addElemList(UserUnitInfo* u)
{
    UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
    if (mst->getCautionType() == 1) {
        changeNoticeScene(4, getText("UNIT_OMNI_EVO_ONE_TIME_WARNING_MSG"), true, -1);
        return;
    }
    int n = 0;
    if (m_428 >= 1) {
        for (;;) {
            UserUnitInfo* hit = findByWork(UserState::shared()->getUserUnitList(), n);
            if (hit) {
                n++;
                if (n >= m_428) {
                    break;
                }
                continue;
            }
            m_420 = n;
            break;
        }
    }
    removeElemList(m_420);
    u->setWorkValue(m_420);
    UserState::shared()->addUserUnitList(u);
    setUnitCountLabel();
    int cnt = (int)UserState::shared()->getUserUnitList()->count();
    if (m_428 == cnt) {
        m_418->setIsEnable(true);
    } else {
        m_418->setIsEnable(false);
    }
}
void UnitOmniEvoDupSelectionScene::createCanNotUseElemMessage(int f)
{
    std::string msg = getText("UNIT_NOT_PERMIT_MIX_ELEM_MESSAGE");
    if (f & 0x10) {
        msg.append(getText("UNIT_NOT_PERMIT_APPEND_OMNI_BOOST_BASE"));
    } else if (f & 0x80) {
        msg.append(getText("UNIT_NOT_PERMIT_APPEND_NOT_SAME_ID"));
    } else if (f & 0x160) {
        msg.append(getText("UNIT_NOT_PERMIT_APPEND_MAX_OMNI_BOOST"));
    } else {
        if (f & 1) {
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_FAVORITE"));
        }
        if (f & 2) {
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_NORMAL_PARTY"));
        }
        if (f & 4) {
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_ARENA_PARTY"));
        }
        if (f & 8) {
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_RAID_PARTY"));
        }
        if (f & 0x1000) {
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_GUILD_RAID_PARTY"));
        }
        if (f & 0x20) {
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_EP3_PARTY"));
        }
        if (f & 0x40) {
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_MULTI_PARTY"));
        }
        if (f & 0x1001) {
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_DBB_UNIT_BONDED"));
        }
    }
    changeNoticeScene(msg);
}
static inline int indexOfUnit(cocos2d::CCMutableArray<UserUnitInfo*>* list, UserUnitInfo* p)
{
    if (list->begin() == list->end() || !p)
        return 0;
    int i = 0;
    for (auto it = list->begin(); it != list->end(); ++it) {
        if (*it == p)
            return i;
        i++;
    }
    return 0;
}
int UnitOmniEvoDupSelectionScene::getElemIndex(UserUnitInfo* p)
{
    return indexOfUnit(UserState::shared()->getUserUnitList(), p);
}
bool UnitOmniEvoDupSelectionScene::getMaskFlg(UserUnitInfo* u)
{
    UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
    if (!mst) return true;
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        if (list->getObjectAtIndex(i) == u) return false;
    }
    if (strcmp(u->getUserUnitID().c_str(), m_3e8.c_str()) == 0) return true;
    if (strcmp(u->getUnitID().c_str(), m_400->getUnitID().c_str()) != 0) return true;
    int n = UserState::shared()->getUserUnitList()->count(); if (m_428 <= n) return true;
    if (u->getOmniLevel() < 0 || u->getOmniLevel() > 2) return true;
    if (u->getFavorite() == 1) return true;
    if (GameUtils::isNormalDeckUnit(u->getUserUnitID())) return true;
    if (GameUtils::isArenaDeckUnit(u->getUserUnitID())) return true;
    if (GameUtils::isRaidDeckUnit(u->getUserUnitID())) return true;
    if (GameUtils::isGuildRaidDeckUnit(u->getUserUnitID())) return true;
    if (GameUtils::isEp3DeckUnit(u->getUserUnitID())) return true;
    if (GameUtils::isMultiDeckUnit(u->getUserUnitID())) return true;
    if (UserUnitDbbInfoList::shared()->isUnitBondedToAnotherUnit(u->getUserUnitID()).length() > 0) return true; return false;
}
void UnitOmniEvoDupSelectionScene::setUnitList(int a, int b)
{
    int end = a + b;
    if (end < 0) return;
    int cnt = getDispUnitCount();
    LayoutCache* thumb = m_208->getObject("unit_thum");
    void* fav = GameUtils::getFavUnitIconNode(this, 2, 50);
    if (m_378.size() < (size_t)cnt) m_378.resize(cnt);
    if (b >= 1) {
        for (int i = a; i < end; i++) {
            if (i < 0) continue;
            if (i >= cnt) break;
            int sel = m_3ac * 1000 + i;
            unsigned int k = sel - 1000;
            if (k >= m_358->count()) break;
            UserUnitInfo* u = m_358->getObjectAtIndex(k);
            float x = thumb->getX();
            int cols = m_338;
            float w = thumb->getWidth();
            float y = thumb->getY();
            int rows = m_338;
            float h = thumb->getHeight();
            float w2 = thumb->getWidth();
            float h2 = thumb->getHeight();
            std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
            m_360.push_back(key);
            UnitListBaseScene::UnitSpriteBuffer buf = {0, 0, 0};
            float t0 = (w + 11.0f) * (float)(i % cols);
            float t1 = (h + 8.0f) * (float)(i / rows);
            x = x + t0;
            y = y + t1;
            setupUnitThumbnail(u, key, 2, sel, x, y, &buf);
            bool maskFlg = getMaskFlg(u);
            {
                std::string mk = key + "mask";
                setupMask(2, mk, x, y, maskFlg);
            }
            int sortState = UserSortInfo::shared()->getSelectState1();
            bool skipParam = false;
            if (UnitExtMstList::shared()->getObject(u->getUnitID())) {
                UnitExtMst* e = UnitExtMstList::shared()->getObject(u->getUnitID());
                if (e->isExtraSkillFlgGiveUnit()) {
                    skipParam = true;
                    if (getUnitVisibleFlg(2, i)) createExSkillGive(2, u, i);
                }
            }
            if (!skipParam) GameUtils::setParamIcon(this, key, 2, u, sortState, x, y, w2, h2, 0);
            GameUtils::setEquipSphereIcon(this, key, 2, u, x, y, w2, h2, 20, (GameSprite**)&buf.b, (GameSprite**)&buf.c);
            GameUtils::setAddExtraSkillIcon(this, key, 2, u, x, y, x, h2, 20);
            GameUtils::setDbbFusedIcon(this, key, 2, u, x, y, x, h2, 20);
            bool deck = GameUtils::isDeckUnit(u->getUserUnitID());
            if (deck) {
                GameUtils::setPartyIcon(this, key, 2, x, y, GameUtils::isCurrentDeckUnit(u->getUserUnitID()));
            }
            setupNewIcon(u, 2, key, x, y, w2, h2);
            GameUtils::setFavUnitIcon(this, key, u, (cocos2d::CCSpriteBatchNode*)fav, (int)x, (int)y);
            m_210->setIsVisible(key, true);
            m_378[i] = buf;
        }
    }
    setupRemoveFilterButton(2, 5000000, cnt);
    setupScrollBar(2, 4);
    UnitListBaseScene::updateUnitVisible(2);
}
void UnitOmniEvoDupSelectionScene::sortUnitListNotParty()
{
    m_358->removeAllObjects();
    UserUnitInfoList* ul = UserUnitInfoList::shared();
    cocos2d::CCMutableArray<UserUnitInfo*>* sorted = GameUtils::sortUnitList(ul->getNotParty(), 2);
    m_358->addObjectsFromArray(sorted);
    int cnt = m_358->count();
    int i = 0;
    while (i < cnt) {
        UserUnitInfo* u = m_358->getObjectAtIndex(i);
        if (!u) {
            i++;
            continue;
        }
        if (u->getFavorite() == 1) {
            cnt--;
            m_358->removeObjectAtIndex(i);
        } else if (GameUtils::isRaidDeckUnit(u->getUserUnitID())) {
            cnt--;
            m_358->removeObjectAtIndex(i);
        } else if (GameUtils::isGuildRaidDeckUnit(u->getUserUnitID())) {
            cnt--;
            m_358->removeObjectAtIndex(i);
        } else if (GameUtils::isArenaDeckUnit(u->getUserUnitID())) {
            cnt--;
            m_358->removeObjectAtIndex(i);
        } else {
            i++;
        }
    }
    m_378.clear();
}
void UnitOmniEvoDupSelectionScene::messageEvent(std::string const& a0) {  }
void* UnitOmniEvoDupSelectionScene::getElemUnit(int id)
{
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (u->getWorkValue() == id)
            return u;
    }
    return nullptr;
}
void UnitOmniEvoDupSelectionScene::removeElemList(int id)
{
    UserUnitInfo* found = nullptr;
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (u->getWorkValue() == id) {
            found = u;
            break;
        }
    }
    if (found) {
        UserState::shared()->removeUserUnitList(found);
    }
    int n = (int)UserState::shared()->getUserUnitList()->count();
    m_418->setIsEnable(m_428 == n);
}
void UnitOmniEvoDupSelectionScene::confirmAnswerYes(int v)
{
    if (v == 5) {
        compileSelectedMaterial();
        UnitOmniEvoConnectScene* s = new UnitOmniEvoConnectScene(2);
        changeScene(s);
    }
}
void UnitOmniEvoDupSelectionScene::confirmAnswerNo(int a0) {  }
static inline bool hasExtraSkill(UserUnitInfo* u) {
    std::string s1 = u->getAddExtraPassiveSkillID();
    if (s1.length() > 0) {
        std::string s2 = u->getAddExtraPassiveSkillID();
        return s2 != "0";
    }
    return false;
}
void UnitOmniEvoDupSelectionScene::updateUnitVisible(int a, bool b)
{
    int dumpIdx = getUnitDumpIndex(a);
    if (!b && dumpIdx == m_3a4) {
        return;
    }
    int count = getDispUnitCount();
    if (count >= 1) {
        unsigned long k = 0;
        do {
            if (m_378.size() <= k) {
                break;
            }
            bool vis = getUnitVisibleFlg(a, dumpIdx, (int)k);
            UnitSpriteBuffer it = m_378[k];
            if (it.a) {
                it.a->setVisible(vis);
            }
            if (it.b) {
                it.b->setVisible(vis);
            }
            if (it.c) {
                it.c->setVisible(vis);
            }
            int idx = m_3ac * 1000 + (int)k - 1000;
            unsigned int cnt = m_358->count();
            if ((unsigned int)idx >= cnt) {
                idx = cnt - 1;
            }
            if (idx < 0) {
                idx = 0;
            }
            if ((unsigned int)idx < cnt) {
                UserUnitInfo* u = m_358->getObjectAtIndex(idx);
                bool w = hasExtraSkill(u);
                if (w) {
                    if (vis) {
                        createExSkillGive(2, u, (int)k);
                    } else {
                        removeExSkillGive(2, u);
                    }
                }
            }
            k++;
        } while (k != (unsigned int)count);
    }
    m_3a4 = dumpIdx;
}
bool UnitOmniEvoDupSelectionScene::checkFilterElgifDetail()
{
    return (UserSortInfo::shared()->getFilterState2() >> 8) & 1;
}
