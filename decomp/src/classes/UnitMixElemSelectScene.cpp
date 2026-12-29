// UnitMixElemSelectScene: functions in the order of the library
#include "UnitMixElemSelectScene.hpp"
#include "BaseScene.hpp"
#include "BitmapLabel.hpp"
#include "CommonUtils.hpp"
#include "DbbMstList.hpp"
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
#include "UnitExSkillGiveListMixElemScene.hpp"
#include "UnitExtMst.hpp"
#include "UnitExtMstList.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitOmniEvoMst.hpp"
#include "UnitOmniEvoMstList.hpp"
#include "UnitSkillLevelMstList.hpp"
#include "UnitStatusInfo.hpp"
#include "UserFontSetting.hpp"
#include "UserInfo.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitDbbInfoList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoBase.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

UnitMixElemSelectScene::UnitMixElemSelectScene()
    : UnitListBaseScene("UnitMixElemSelectScene")
{
    m_3e8 = false;
    m_420 = false;
    m_3f8 = nullptr;
    m_400 = nullptr;
    m_424 = 0;
    m_428 = 0;
    m_42c = false;
    m_430 = 5;
    m_434 = 0;
    m_438 = 0;
}
UnitMixElemSelectScene::~UnitMixElemSelectScene()
{
}
void UnitMixElemSelectScene::initConnect() { m_170 &= 4294963199; }
void UnitMixElemSelectScene::downloadFiles() { m_170 &= 4294959103; }
void UnitMixElemSelectScene::loadFiles() { m_170 &= 4294950911; }
void UnitMixElemSelectScene::initialize()
{
    if (UserInfo::shared()->isTutoPlaying()) {
        m_3e8 = true;
    }
    if (UnitCacheList::shared()->isThumbnailSpriteEmpty()) {
        UnitCacheList::shared()->loadThumbnailSprite();
    }
    if (m_3e8) {
        sortUnitListNotParty();
    } else {
        sortUnitList();
    }
    m_394 = true;
    m_408 = UserUnitInfoList::shared()->getObjectWithUserUnitID(UserState::shared()->getSelectUserUnitID());
    checkMixAllSelectFlg();
    setTickerMessage("UNIT_MIX_ELEM_SELECT");
    loadLayout("layout_unit_mix_elem_select.csv");
    m_3ec = 0;
    m_3f0 = UserState::shared()->getMenuMode();
    setupCountBadge(2, m_430);
    float s8 = UserState::shared()->getScrollPositionSave(4).y;
    m_3ac = UserState::shared()->getUnitMixElemPageNum();
    setPageNumMax();
    setLineNum();
    setScrlH();
    setPageChangeButton(2, 13001, 13000);
    int a = static_cast<int>((s8 - 45.0f) / 58.0f) * 5;
    if (a < 0) {
        a = 0;
    }
    m_398 = a;
    int b = a - m_338 * 2;
    if (b < 0) {
        b = 0;
    }
    m_39c = b;
    setUnitList(a, m_33c * m_338);
    m_398 = m_338 * m_33c + m_398;
    setUnitList(m_39c, m_338 * 2);
    m_39c -= m_338;
    GameLayer::shared()->getLayer(2)->setScrollPosition(UserState::shared()->getScrollPositionSave(4));
    setCountBadge();
    updateUnitVisible(2, true);
}
void UnitMixElemSelectScene::sortUnitListNotParty()
{
    m_358->removeAllObjects();
    UserUnitInfoList* ul = UserUnitInfoList::shared();
    cocos2d::CCMutableArray<UserUnitInfo*>* sorted = GameUtils::sortUnitList(ul->getNotParty(), 2);
    m_358->addObjectsFromArray(sorted);
    int cnt = m_358->count();
    int i = 0;
    while (i < cnt) {
        UserUnitInfo* u = m_358->getObjectAtIndex(i);
        if (!u) { i++; continue; }
        if (u->getFavorite() == 1) { cnt--; m_358->removeObjectAtIndex(i); continue; }
        if (GameUtils::isRaidDeckUnit(u->getUserUnitID())) { cnt--; m_358->removeObjectAtIndex(i); continue; }
        if (GameUtils::isGuildRaidDeckUnit(u->getUserUnitID())) { cnt--; m_358->removeObjectAtIndex(i); continue; }
        if (GameUtils::isArenaDeckUnit(u->getUserUnitID())) { cnt--; m_358->removeObjectAtIndex(i); continue; }
        i++;
    }
    m_378.clear();
}
void UnitMixElemSelectScene::checkMixAllSelectFlg()
{
    if (m_408) {
        m_42c = false;
        UnitMst* mst = UnitMstList::shared()->getObject(m_408->getUnitID());
        if (mst->getRare() >= 8) {
            if (m_408->getExtraSkillLv() == 10 && m_408->getUnitLv() == mst->getMaxLv()) {
                m_42c = true;
                m_430 = 99;
            }
        }
    }
}
static inline int unitIndex(cocos2d::CCMutableArray<UserUnitInfo*>* ul, UserUnitInfo* u)
{
    int k = 0;
    for (auto it = ul->begin(); it != ul->end(); ++it) {
        if (*it == u) return k;
        k++;
    }
    return 0;
}
void UnitMixElemSelectScene::setCountBadge()
{
    clearCountBadge();
    m_424 = UserState::shared()->getUserUnitListBbPoint(m_408);
    m_428 = UserState::shared()->getUserUnitListEfPoint(m_408);
    m_438 = UserState::shared()->getUserUnitListMaxBPPoints(m_408);
    LayoutCache* thum = m_208->getObject("unit_thum");
    for (unsigned int i = 0; i < m_358->count(); i++) {
        UserUnitInfo* u = m_358->getObjectAtIndex(i);
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        std::string mk = key + "mask";
        setUnitMaskVisible(mk, false);
    }
    int n = getDispUnitCount();
    for (int i = 0; i < n; i++) {
        float x = thum->getX() + (i % m_338) * (thum->getWidth() + 11.0f);
        float y = thum->getY() + (i / m_338) * (thum->getHeight() + 8.0f);
        float w2 = thum->getWidth();
        float h2 = thum->getHeight();
        unsigned int idx = m_3ac * 1000 + i - 1000;
        if (idx >= m_358->count()) return;
        UserUnitInfo* u = m_358->getObjectAtIndex(idx);
        std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
        cocos2d::CCMutableArray<UserUnitInfo*>* ul = UserState::shared()->getUserUnitList();
        if (ul->containsObject(u)) {
            int id = unitIndex(UserState::shared()->getUserUnitList(), u);
            setCountBadge(x, y, w2, h2, id + 1);
            setUnitMaskVisible(key, false);
        } else {
            int mask = getMaskFlg(u);
            std::string mk = key + "mask";
            setUnitMaskVisible(mk, mask & 1);
        }
    }
}
void UnitMixElemSelectScene::setCountBadge(float a, float b, float c, float d, int idx) {
  if (m_3f0 == 1) return;
  std::string n = CommonUtils::IntToString(idx);
  GameSprite* s = getCacheSprite("cnt_base", n);
  if (s) s->setVisible(true);
  BitmapLabel* l = getCacheBitmapLabel("cnt_num", n);
  if (l) l->setVisible(true);
  GameUtils::setCntBadge(2, a, b, c, d, s, l);
  if (idx < 10) l->setPositionY(l->getPositionY() + -2.0f);
  else l->setPositionY(l->getPositionY() + -1.5f);
  l->setScale(0.6f);
}
void UnitMixElemSelectScene::clearCountBadge() {
  for (int i = 0; i < m_430; i++) {
    std::string id = CommonUtils::IntToString(i + 1);
    GameSprite* s = getCacheSprite("cnt_base", id);
    if (s) s->setVisible(false);
    void* l = getCacheBitmapLabel("cnt_num", id);
    if (l) ((CCNode*)l)->setVisible(false);
  }
}
void UnitMixElemSelectScene::setLayoutControl(LayoutControl* lc) {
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
void UnitMixElemSelectScene::onSceneVisible() {
  UnitListBaseScene::onSceneVisible(0x84);
  if (!(UserSortInfo::shared()->getFilterState2() & 0x100)) {
    UnitExSkillGiveListMixElemScene* s = new UnitExSkillGiveListMixElemScene();
    changeStepScene(s);
    m_420 = true;
  } else {
    m_230 |= 3;
    ScriptEngine::shared()->setGameScene(this);
    GameUtils::resetAnimeFlashing(getStopAnimeList(), getFlashAnimeList());
    GameLayer::shared()->setActive(2, true);
    slideInHeader();
    slideInFooter();
    setLongTouchEnable(true);
    m_3a4 = -1;
    clearVisibleUIList();
    setTickerMessage("UNIT_MIX_ELEM_SELECT");
    if (!(m_170 & 1)) {
      GameLayer::shared()->clearWork();
    } else {
      onSceneVisibleResetUnit(2);
      onSceneVisibleResetParam(2, 4, 5, m_430);
      onSceneVisibleResetScroll(2);
      onSceneVisibleLoadUnit(2);
      setInfoFrame();
      setCountBadge();
      onSceneVisibleEnd();
    }
  }
}
bool UnitMixElemSelectScene::checkFilterElgifDetail() {
  return (UserSortInfo::shared()->getFilterState2() >> 8) & 1;
}
void UnitMixElemSelectScene::setInfoFrame()
{
    LayoutCache* cache = m_208->getObject("ope_info_frame");
    int x = cache->getX();
    int y = cache->getY();
    int offsetY = GameLayer::getOffsetY();
    y = (float)y - (float)offsetY;

    GameSprite* plate = GameSprite::init(CommonUtils::getTextureForResource("unit_common_plate.png"));
    plate->setPosition(x, y);
    GameLayer::shared()->addChild(4, plate);

    {
        std::string text = getText("UNIT_MIX_ZEL");
        GraphicUtils::drawString(4, text.c_str(), x + 235.0f, y + 13.5f, getSystemColor("INFO_LABEL"), 5, 10);
    }

    {
        cocos2d::ccColor3B color = getSystemColor("WHITE_LABEL");
        std::string str = "";
        if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_408, UserState::shared()->getUserUnitList())) {
            str += "<color=" + getSystemColorStr("RED_LABEL") + ">";
        }
        str += CommonUtils::IntToString(GameUtils::getMixGold(m_408, UserState::shared()->getUserUnitList()));
        if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_408, UserState::shared()->getUserUnitList())) {
            str += "</color>";
        }
        StringLabelList* label = GraphicUtils::drawString(4, str.c_str(), x + 311.5f, y + 13.0f, color, 6, 9);
        setCacheStringLabelList("mix_info", "mix_price", label);
    }

    {
        cocos2d::ccColor3B color = getSystemColor("INFO_LABEL");
        std::string text = getText("GET_EXP");
        StringLabelList* label = GraphicUtils::drawString(4, text.c_str(), x + 220.0f, y + 31.5f, color, 4, 9);
        setCacheStringLabelList("mix_info", "mix_expcap", label);
        if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_408, UserState::shared()->getUserUnitList())) {
            label->setOpacity(0);
        }
    }

    {
        cocos2d::ccColor3B color = getSystemColor("WHITE_LABEL");
        std::string str = CommonUtils::IntToString(GameUtils::getMixExp(m_408, UserState::shared()->getUserUnitList()));
        StringLabelList* label = GraphicUtils::drawString(4, str.c_str(), x + 311.0f, y + 31.5f, color, 6, 9);
        setCacheStringLabelList("mix_info", "mix_exp", label);
        if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_408, UserState::shared()->getUserUnitList())) {
            label->setOpacity(0);
        }
    }

    {
        cocos2d::ccColor3B color = getSystemColor("RED_LABEL");
        std::string text = getText("UNIT_MIX_ZEL_NG");
        StringLabelList* label = GraphicUtils::drawString(4, text.c_str(), x + 265.5f, y + 31.5f, color, 5, 9);
        setCacheStringLabelList("mix_info", "mix_zelng", label);
        if (UserTeamInfo::shared()->getZel() >= GameUtils::getMixGold(m_408, UserState::shared()->getUserUnitList())) {
            label->setOpacity(0);
        }
    }

    SpriteButton::initForChangeSprite(4, x + 109.0f, y + 2.5f, 5000009,
        getTextureForResource("sub_m_btn1.png"), getTextureForResource("ok_btn_label1.png"),
        getTextureForResource("sub_m_btn2.png"), getTextureForResource("ok_btn_label2.png"));

    if (m_3f8 == NULL) {
        m_3f8 = SpriteButton::initForChangeSprite(4, x + 6.5f, y + 6.5f, 5000010,
            getTextureForResource("sub_s_r_btn1.png"), getTextureForResource("selection_clear_btn_label1.png"),
            getTextureForResource("sub_s_r_btn2.png"), getTextureForResource("selection_clear_btn_label2.png"));
        m_3f8->setZorder(10);
        setCacheSpriteButton("clear_key", "clear_name", m_3f8);
    }

    if (m_400 == NULL && m_42c) {
        m_400 = SpriteButton::initForChangeSprite(4, x + 6.5f, y + 6.5f, 5000011,
            getTextureForResource("sub_s_r_btn1.png"), getTextureForResource("sub_s_r_btn_select_label1.png"),
            getTextureForResource("sub_s_r_btn2.png"), getTextureForResource("sub_s_r_btn_select_label2.png"));
        m_400->setZorder(10);
        setCacheSpriteButton("all_select_key", "all_select_name", m_400);
    }

    updateClearBtn();
}
void UnitMixElemSelectScene::onSceneInvisible()
{
    UnitListBaseScene::onSceneInvisible();
    cocos2d::CCPoint p = GameLayer::shared()->getLayer(2)->getScrollPosition();
    if (m_420) {
        p = cocos2d::CCPoint(0.0f, 0.0f);
    }
    UserState::shared()->setScrollPositionSave(4, p);
    UserState::shared()->setUnitMixElemPageNum(m_3ac);
    GameLayer::shared()->clearWork();
}
void UnitMixElemSelectScene::initSubHeader()
{
    setSubHeader(getText("ELEM_SELECT"));
    LayoutCache* c = m_208->getObject(std::string("sort_cap"));
    float x = c->getX();
    float y = c->getY();
    float off = GameLayer::getOffsetY();
    float w = c->getWidth();
    float h = c->getHeight();
    int fs = c->getFontSize();
    {
        std::string label = getText("SORT_CAP");
        y += off * 0.5f;
        float fsf = (float)fs;
        GraphicUtils::drawString(58, label.c_str(), x, y, w, h, cocos2d::ccc3(0xff, 0xff, 0xff), 4, (int)fsf, 1, false, true);
        std::string font = UserFontSetting::shared()->getActiveFont();
        StringLabel* sl = StringLabel::init(label.c_str(), 0.0f, 0.0f, 0.0f, 0.0f, cocos2d::ccc3(0, 0, 0), 1, font.c_str(), (int)fsf);
        x += sl->getContentSize().width;
        x += 5.0f;
    }
    LayoutCache* c2 = m_208->getObject(std::string("sort_type"));
    if (x == 0.0f) {
        x = c2->getX();
    }
    y = c2->getY();
    off = GameLayer::getOffsetY();
    w = c2->getWidth();
    h = c2->getHeight();
    int fs2 = c2->getFontSize();
    std::string text = getSortUnitLabelStr(UserState::shared()->getUnitSortID());
    y += off * 0.5f;
    float fs2f = (float)fs2;
    m_350 = GraphicUtils::drawString(58, text.c_str(), x, y, w, h, cocos2d::ccc3(0xeb, 0xcb, 0x74), 4, (int)fs2f, 1, false);
    changeSortLabel();
    setFilterBtn(4, 12000);
    setPageNumInfo(5, true);
    setInfoFrame();
}
void UnitMixElemSelectScene::updateEvent()
{
    if (m_3e8) {
        ScriptEngine::shared()->process();
    }
    UnitListBaseScene::updateEvent();
    if (m_434 >= 1) {
        m_434--;
        if (m_434 == 0) {
            updateClearBtn();
        }
    }
}
void UnitMixElemSelectScene::updateClearBtn()
{
    if (m_3f8 && m_400) {
        if (UserState::shared()->getUserUnitList()->count()) {
            m_3f8->setIsVisible(true);
            m_3f8->setTouchEnable(true);
            m_400->setIsVisible(false);
            m_400->setTouchEnable(false);
        } else {
            m_3f8->setIsVisible(false);
            m_3f8->setTouchEnable(false);
            m_400->setIsVisible(true);
            m_400->setTouchEnable(true);
        }
    }
}
void UnitMixElemSelectScene::setMixInfo()
{
    {
        std::string text = "";
        int zel = UserTeamInfo::shared()->getZel();
        if (zel < GameUtils::getMixGold(m_408, UserState::shared()->getUserUnitList())) {
            text += "<color=" + GameScene::getSystemColorStr("RED_LABEL") + ">";
        }
        text += CommonUtils::IntToString(GameUtils::getMixGold(m_408, UserState::shared()->getUserUnitList()));
        if (UserTeamInfo::shared()->getZel() < GameUtils::getMixGold(m_408, UserState::shared()->getUserUnitList())) {
            text += "</color>";
        }
        StringLabelList* lbl = GameScene::getCacheStringLabelList("mix_info", "mix_price");
        lbl->changeString(text, false);
        lbl->draw();
    }
    std::string exp = CommonUtils::IntToString(GameUtils::getMixExp(m_408, UserState::shared()->getUserUnitList()));
    StringLabelList* lexp = GameScene::getCacheStringLabelList("mix_info", "mix_exp");
    StringLabelList* lcap = GameScene::getCacheStringLabelList("mix_info", "mix_expcap");
    StringLabelList* lzel = GameScene::getCacheStringLabelList("mix_info", "mix_zelng");
    lexp->changeString(exp, false);
    int zel = UserTeamInfo::shared()->getZel();
    int gold = GameUtils::getMixGold(m_408, UserState::shared()->getUserUnitList());
    int dim = zel < gold ? 0 : 255;
    int lit = zel < gold ? 255 : 0;
    lcap->setOpacity(dim);
    lzel->setOpacity(lit);
    lexp->setOpacity(dim);
    lexp->draw();
}
int UnitMixElemSelectScene::getMixPrice()
{
    return GameUtils::getMixGold(m_408, UserState::shared()->getUserUnitList());
}
int UnitMixElemSelectScene::getMixExp()
{
    return GameUtils::getMixExp(m_408, UserState::shared()->getUserUnitList());
}
bool UnitMixElemSelectScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchBegan(touch, event);
    if (m_3c6)
        m_3c6 = false;
    do {
    if (m_3e8) {
        ScriptEngine::shared()->touchBegan(touch, event);
        break;
    }
    if (isTouchObject(-2000, touch)) {
        playCancelSe();
        changeSceneWithSceneID(0x83);
    }
    if (isTouchObject(4, 0x2ee0, touch)) {
        pushSortScene(2, 5, 0x84);
    }
    if (isTouchObject(4, 0x4c4b49, touch)) {
        playOkSe();
        changeSceneWithSceneID(0x83);
        break;
    }
    if (m_434 <= 0) {
        if (isTouchObject(4, 0x4c4b4a, touch)) {
            playCancelSe();
            UserState::shared()->removeAllUserUnitList();
            setMixInfo();
            setCountBadge();
            m_434 = 0xf;
            break;
        }
        if (isTouchObject(4, 0x4c4b4b, touch)) {
            playOkSe();
            clearCountBadge();
            for (unsigned int i = 0; i < m_358->count(); i++) {
                UserUnitInfo* u = m_358->getObjectAtIndex(i);
                std::string key = GameUtils::getCacheKeyUserUnit(u->getUserUnitID());
                std::string mk = key + "mask";
                setUnitMaskVisible(mk, false);
            }
            LayoutCache* lc = m_208->getObject("unit_thum");
            m_3ec = 0;
            for (unsigned int i = 0; i < m_358->count(); i++) {
                UserUnitInfo* u = m_358->getObjectAtIndex(i);
                if (!isUseElemUnit(u) && (int)UserState::shared()->getUserUnitList()->count() < m_430 && checkElemUnit(u, false)) {
                    u->setWorkValue(m_3ec);
                    m_3ec++;
                    UserState::shared()->addUserUnitList(u);
                    m_424 = UserState::shared()->getUserUnitListBbPoint(m_408);
                    m_428 = UserState::shared()->getUserUnitListEfPoint(m_408);
                    m_438 = UserState::shared()->getUserUnitListMaxBPPoints(m_408);
                    int n = (m_3ac - 1) * 1000u + i;
                    if (n <= 999) {
                        float bx = lc->getX();
                        float col = (float)((int)i % m_338);
                        bx += (lc->getWidth() + 11.0f) * col;
                        float by = lc->getY();
                        float row = (float)((int)i / m_338);
                        by += (lc->getHeight() + 8.0f) * row;
                        float cw = lc->getWidth();
                        float ch = lc->getHeight();
                        setCountBadge(bx, by, cw, ch, m_3ec);
                    }
                    continue;
                }
                int end = m_3ac * 1000u;
                if (((long)i >= end) | ((long)i < end - 1000))
                    continue;
                UserUnitInfo* v = m_358->getObjectAtIndex(i);
                std::string key = GameUtils::getCacheKeyUserUnit(v->getUserUnitID());
                std::string mk = key + "mask";
                setUnitMaskVisible(mk, true);
            }
            setMixInfo();
            m_434 = 0xf;
            cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
            for (unsigned int i = 0; i < list->count(); i++) {
                UserUnitInfo* u = list->getObjectAtIndex(i);
                UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
                if (mst->getCautionType() == 1) {
                    changeConfirmScene(0x4c4b4d, getText("NAVI_UNIT_MIX_ELEM_CHECK_TITLE"), getText("NAVI_UNIT_MIX_ELEM_CONFIRM"), true);
                    break;
                }
            }
            break;
        }
    }
        isTouchCheckPageChange(touch, 2);
    } while (0);
    return true;
}
int UnitMixElemSelectScene::isUseElemUnit(UserUnitInfo* u)
{
    int r = (u->getFavorite() == 1);
    if (GameUtils::isNormalDeckUnit(u->getUserUnitID())) r |= 2;
    if (GameUtils::isArenaDeckUnit(u->getUserUnitID())) r |= 4;
    if (GameUtils::isRaidDeckUnit(u->getUserUnitID())) r |= 8;
    if (GameUtils::isGuildRaidDeckUnit(u->getUserUnitID())) r |= 0x1000;
    if (GameUtils::isEp3DeckUnit(u->getUserUnitID())) r ^= 0x20;
    int m = r;
    if (GameUtils::isMultiDeckUnit(u->getUserUnitID())) m ^= 0x40;
    const std::string& id = u->getUserUnitID();
    bool same = (id == UserState::shared()->getSelectUserUnitID());
    r = m;
    if (same) r ^= 0x10;
    UserUnitDbbInfoList* list = UserUnitDbbInfoList::shared();
    size_t n = list->isUnitBondedToAnotherUnit(u->getUserUnitID()).length();
    if (n != 0) r ^= 0x1000;
    return r;
}
unsigned int UnitMixElemSelectScene::getElemeCount()
{
    return UserState::shared()->getUserUnitList()->count();
}
extern bool FUNC_UNIT_VIRTUALLY;
extern bool FUNC_LIMIT_OVER;
static inline bool isSpecialUnitId(const std::string& id)
{
    bool r = false;
    if (id == "730302" || id == "730312" || id == "730322" || id == "730332" || id == "730342" || id == "730352" || id == "730362") r = true;
    return r;
}
static inline int pairI(const std::string& a, const std::string& b)
{
    if (isSpecialUnitId(a) || isSpecialUnitId(b)) return 1;
    return 0;
}
bool UnitMixElemSelectScene::checkElemUnit(UserUnitInfo* mixUnit, bool)
{
        if (!mixStatusUpCheck(mixUnit)) return false;
        if (FUNC_LIMIT_OVER && !mixLimitoverUnitCheck(mixUnit)) return false;
        if (!mixDoubleSphereCheck(mixUnit)) {
            if (!FUNC_UNIT_VIRTUALLY) return false;
            if (!GameUtils::feUnitCheck(m_408, true)) return false;
            if (!GameUtils::mixFeBpCheck(m_408, m_428, false, m_438)) return false;
        }
        if (!mixExtraSkillGiveCheck(mixUnit)) return false;
        if (!mixExtraSkillAbsCheck(mixUnit)) return false;

        bool hasExtra = m_408->isHaveExtraSkill();
        int maxLv = UnitSkillLevelMstList::shared()->getMaxLevel(m_408->getSkillID());
        int lv = m_408->getSkillLv();
        if (hasExtra) {
            maxLv = UnitSkillLevelMstList::shared()->getMaxLevel(m_408->getExtraSkillID());
            lv = m_408->getExtraSkillLv();
        }
        int need = m_424 + lv;
        int w24 = need + (lv < 10 && need > 9 && !hasExtra);
        if (mixUnit && GameUtils::isBbUp(m_408, mixUnit) == 2) w24++;

        if (w24 > maxLv) {
            if (hasExtra) {
                if (mixUnit && GameUtils::isBbUp(m_408, mixUnit) == 2) {
                    if (!FUNC_UNIT_VIRTUALLY) return false;
                    if (!GameUtils::feUnitCheck(m_408, false)) return false;
                    if (!GameUtils::mixFeBpCheck(m_408, m_428, false, m_438)) return false;
                }
            } else {
                UnitMst* m = UnitMstList::shared()->getObject(m_408->getUnitID());
                if (m) {
                    bool noExtra = m->getExtraSkillID() == "" || m->getExtraSkillID() == "0";
                    if (noExtra) {
                        if (mixUnit && GameUtils::isBbUp(m_408, mixUnit) == 2) return false;
                    } else if (mixUnit && w24 - 10 > maxLv && GameUtils::isBbUp(m_408, mixUnit) == 2) {
                        return false;
                    }
                }
            }
        }

        if (mixUnit->getUnitID() == "750003") {
            if (!FUNC_UNIT_VIRTUALLY) return false;
            if (!GameUtils::feUnitCheck(m_408, false)) return false;
            if (!GameUtils::mixFeBpCheck(m_408, m_428, false, m_438)) return false;
        }
        if (mixUnit->getUnitID() == "750005") {
            if (!FUNC_UNIT_VIRTUALLY) return false;
            if (!GameUtils::feUnitCheck(m_408, false)) return false;
            if (m_408->getOmniLevel() < 3) return false;
            int maxBp = m_408->getFeMaxUsableBP();
            return m_438 + maxBp < 130;
        }

        if (GameUtils::isBbUp(m_408, mixUnit) == 10002) {
            if (!GameUtils::feUnitCheck(m_408, false)) return false;
            if (DbbMstList::shared()->getDbbMstListByUnitId(m_408->getUnitID()).size() == 0) return false;
            if (mixUnit->getElement() != m_408->getElement()) return false;
            if (UserUnitDbbInfoList::shared()->objectForKey(m_408->getUserUnitID())) return false;
            cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
            for (unsigned int i = 0; i < list->count(); i++) {
                if (list->getObjectAtIndex(i)->getUnitID() == mixUnit->getUnitID()) return false;
            }
            return true;
        }
        if (GameUtils::isBbUp(m_408, mixUnit) == 10003) return false;

        std::string bonded = UserUnitDbbInfoList::shared()->isUnitBondedToAnotherUnit(mixUnit->getUserUnitID());
        if (!bonded.empty()) return false;
        cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    int sp = 0;
    if (list->count() != 0) {
        
        std::string a = list->getObjectAtIndex(0)->getUnitID();
        std::string b = mixUnit->getUnitID();
        if (pairI(a, b)) sp = 1;
    }
    if (sp == 0) return true;
    return false;
}
void UnitMixElemSelectScene::touchLong(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchLong(touch, event);
    if (m_3e8 || m_3c6) {
        return;
    }
    int idx = isTouchUnitThumbnail(touch, 2);
    if (idx >= 0) {
        GameLayer::shared()->setActive(2, false);
        GameLayer::shared()->setTransParentNodeList(2);
        playOkSe();
        UserUnitInfo* info = nullptr;
        if (idx < m_358->count()) {
            info = m_358->getObjectAtIndex(idx);
        }
        m_178 |= 4;
        UnitDetailUserUnitScene* d = new UnitDetailUserUnitScene();
        UnitStatusInfo* s = new UnitStatusInfo(info, true);
        d->setParams(this, s, 7, 1);
        d->setNeedHeader(true);
        d->setLowerLayerVisible(false);
        d->setSendUnitList(m_358);
        pushScene(d, true);
    }
}
void UnitMixElemSelectScene::touchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    GameScene::touchEnded(touch, event);
    if (m_3e8) {
        ScriptEngine::shared()->touchEnded(touch, event);
    } else if (!m_3c6) {
        bool done = false;
        int idx = isTouchUnitThumbnail(touch, 2);
        if (idx >= 0) {
            UserUnitInfo* info = nullptr;
            if (idx < m_358->count()) {
                info = m_358->getObjectAtIndex(idx);
            }
            int mode = m_3f0;
            int use = isUseElemUnit(info);
            if (mode == 1) {
                if (use != 0) {
                    playOkSe();
                    createCanNotUseElemMessage(use);
                    done = true;
                } else if (checkElemUnit(info, false)) {
                    auto* list = UserState::shared()->getUserUnitList();
                    bool contains = info && list->containsObject(info);
                    if (!contains) {
                        playOkSe();
                        addElemList(info);
                        changeSceneWithSceneID(0x83);
                        updateClearBtn();
                        done = true;
                    }
                }
            } else if (use != 0) {
                playOkSe();
                createCanNotUseElemMessage(use);
                done = true;
            } else {
                    auto* list = UserState::shared()->getUserUnitList();
                    bool contains = info && list->containsObject(info);
                bool changed = false;
                if (contains) {
                    playCancelSe();
                    UserState::shared()->removeUserUnitList(info);
                    setMixInfo();
                    changed = true;
                } else {
                    int cnt = UserState::shared()->getUserUnitList()->count();
                    if (m_430 > cnt && checkElemUnit(info, false)) {
                        playOkSe();
                        addElemList(info);
                        changed = true;
                    }
                }
                if (changed) {
                    updateClearBtn();
                }
                setCountBadge();
                done = true;
            }
        }
        if (!done) {
            bool touched = GameUtils::isTouchRect(touch, m_208->getObject("scroll_area"));
            if (touched && isTouchObject(2, 5000000, touch) && UserSortInfo::shared()->isFilterUse()) {
                pushRemoveFilter(this, 0x84);
            }
        }
    }
}
void UnitMixElemSelectScene::createCanNotUseElemMessage(int flags)
{
    std::string msg = getText("UNIT_NOT_PERMIT_MIX_ELEM_MESSAGE");
    if (flags & 0x10) {
        msg.append(getText("UNIT_NOT_PERMIT_APPEND_MIX_BASE"));
    } else {
        if (flags & 0x1)
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_FAVORITE"));
        if (flags & 0x2)
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_NORMAL_PARTY"));
        if (flags & 0x4)
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_ARENA_PARTY"));
        if (flags & 0x8)
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_RAID_PARTY"));
        if (flags & 0x1000)
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_GUILD_RAID_PARTY"));
        if (flags & 0x20)
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_EP3_PARTY"));
        if (flags & 0x40)
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_MULTI_PARTY"));
        if (flags & 0x1000)
            msg.append(getText("UNIT_NOT_PERMIT_APPEND_DBB_UNIT_BONDED"));
    }
    changeNoticeScene(msg);
}
bool UnitMixElemSelectScene::checkElemUnit(UserUnitInfo* a0) { return checkElemUnit(a0, false); }
bool UnitMixElemSelectScene::containsElemList(UserUnitInfo* info)
{
    return UserState::shared()->getUserUnitList()->containsObject(info);
}
static UserUnitInfo* findByWorkValue(int v)
{
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* p = list->getObjectAtIndex(i);
        if (p->getWorkValue() == v)
            return p;
    }
    return nullptr;
}
void UnitMixElemSelectScene::addElemList(UserUnitInfo* u)
{
    UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
    if (mst->getCautionType() == 1) {
        m_418 = u;
        const std::string& title = getText("NAVI_UNIT_MIX_ELEM_CHECK_TITLE");
        changeConfirmScene(0x4c4b4c, title, getText("NAVI_UNIT_MIX_ELEM_CHECK"), true);
        return;
    }
    if (m_3f0 == 2 && m_430 >= 1) {
        int wv = 0;
        for (;;) {
            if (!findByWorkValue(wv)) {
                m_3ec = wv;
                break;
            }
            wv++;
            if (wv >= m_430)
                break;
        }
    }
    removeElemList(m_3ec);
    u->setWorkValue(m_3ec);
    UserState::shared()->addUserUnitList(u);
    setMixInfo();
}
void UnitMixElemSelectScene::removeElemList(UserUnitInfo* u)
{
    UserState::shared()->removeUserUnitList(u);
    setMixInfo();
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
int UnitMixElemSelectScene::getElemIndex(UserUnitInfo* p)
{
    return indexOfUnit(UserState::shared()->getUserUnitList(), p);
}
int UnitMixElemSelectScene::getMaskFlg(UserUnitInfo* u)
{
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    if (u) {
        for (auto it = list->begin(); it != list->end(); ++it) {
            if (*it == u)
                return 0;
        }
    }
    int cnt = UserState::shared()->getUserUnitList()->count();
    if (m_430 <= cnt)
        return 1;
    if (isUseElemUnit(u))
        return 1;
    return !checkElemUnit(u, false);
}
void UnitMixElemSelectScene::setUnitList(int a, int b)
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
            int maskFlg = getMaskFlg(u);
            {
                std::string mk = key + "mask";
                setupMask(2, mk, x, y, maskFlg & 1);
            }
            int sortState = UserSortInfo::shared()->getSelectState1();
            int bb = GameUtils::isBbUp(m_408, u);
            if (FUNC_UNIT_VIRTUALLY) bb = GameUtils::bbUpTypeFeChange(bb, m_408, u);
            bool skipParam = false;
            if (UnitExtMstList::shared()->getObject(u->getUnitID())) {
                UnitExtMst* e = UnitExtMstList::shared()->getObject(u->getUnitID());
                if (e->isExtraSkillFlgGiveUnit()) {
                    skipParam = true;
                    if (getUnitVisibleFlg(2, i)) createExSkillGive(2, u, i);
                }
            }
            if (!skipParam) GameUtils::setParamIcon(this, key, 2, u, sortState, x, y, w2, h2, bb);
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
void UnitMixElemSelectScene::messageEvent(std::string const& a0) {  }
bool UnitMixElemSelectScene::mixStatusUpCheck(UserUnitInfo* u)
{
    UnitExtMst* ext = UnitExtMstList::shared()->getObject(u->getUnitID());
    if (ext == NULL || !ext->isParamUpUnit())
        return true;
    UnitMst* m = UnitMstList::shared()->getObject(m_408->getUnitID());
    int mHp = m->getExtHp();
    int mAtk = m->getExtAtk();
    int mDef = m->getExtDef();
    int mHel = m->getExtHel();
    if (m->getRare() == 8 && m_408->getOmniLevel() >= 1) {
        UnitOmniEvoMst* evo = UnitOmniEvoMstList::shared()->getObject(m->getCost(), m_408->getOmniLevel());
        if (evo) {
            mHp += evo->getMaxImpHPIncrement();
            mAtk += evo->getMaxImpATKIncrement();
            mDef += evo->getMaxImpDEFIncrement();
            mHel += evo->getMaxImpRECIncrement();
        }
    }
    int uHp = m_408->getExtHp();
    int uAtk = m_408->getExtAtk();
    int uDef = m_408->getExtDef();
    int uHeal = m_408->getExtHeal();
    int sHp = ext->getExtHp();
    int sAtk = ext->getExtAtk();
    int sDef = ext->getExtDef();
    int sHeal = ext->getExtHeal();
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* uu = list->getObjectAtIndex(i);
        UnitExtMst* e = UnitExtMstList::shared()->getObject(uu->getUnitID());
        if (e && e->isParamUpUnit()) {
            sHp += e->getExtHp();
            sAtk += e->getExtAtk();
            sDef += e->getExtDef();
            sHeal += e->getExtHeal();
        }
    }
    if (sHp + uHp > mHp || sAtk + uAtk > mAtk || sDef + uDef > mDef || sHeal + uHeal > mHel)
        return mixStatusLimitOverCheck(sHp, sAtk, sDef, sHeal);
    return true;
}
bool UnitMixElemSelectScene::mixLimitoverUnitCheck(UserUnitInfo* u)
{
    cocos2d::CCMutableArray<UnitExtMst*>* extList = UnitExtMstList::shared()->getList();
    cocos2d::CCMutableArray<UserUnitInfo*>* users = UserState::shared()->getUserUnitList();
    int cnt = 0;
    for (unsigned int i = 0; i < extList->count(); i++) {
        UnitExtMst* ext = extList->getObjectAtIndex(i);
        for (unsigned int j = 0; j < users->count(); j++) {
            UserUnitInfo* uu = users->getObjectAtIndex(j);
            if (uu->getUnitID() == ext->getUnitID() && ext->isLimitOverUnit()) {
                if (cnt < 1)
                    cnt++;
            }
        }
    }
    if (UnitExtMstList::shared()->getObject(u->getUnitID()) == NULL)
        return true;
    UnitExtMst* e2 = UnitExtMstList::shared()->getObject(u->getUnitID());
    bool ret = true;
    if (u->getUnitID() == e2->getUnitID() && e2->isLimitOverUnit()) {
        if (m_408->getLimitOverHp() || m_408->getLimitOverAtk() || m_408->getLimitOverDef() || m_408->getLimitOverHeal())
            cnt++;
        if (cnt >= 1)
            ret = false;
    }
    return ret;
}
bool UnitMixElemSelectScene::mixDoubleSphereCheck(UserUnitInfo* u)
{
    UnitExtMst* ext = UnitExtMstList::shared()->getObject(u->getUnitID());
    if (ext == NULL || !ext->getDoubleSphereTrigger())
        return true;
    cocos2d::CCMutableArray<UnitExtMst*>* extList = UnitExtMstList::shared()->getList();
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    int cnt = 0;
    for (unsigned int i = 0; i < extList->count(); i++) {
        UnitExtMst* e = extList->getObjectAtIndex(i);
        for (unsigned int j = 0; j < list->count(); j++) {
            UserUnitInfo* uu = list->getObjectAtIndex(j);
            if (uu->getUnitID() == e->getUnitID() && e->getDoubleSphereTrigger()) {
                if (cnt < 1)
                    cnt++;
            }
        }
    }
    if (UnitExtMstList::shared()->getObject(u->getUnitID()) == NULL)
        return true;
    ext = UnitExtMstList::shared()->getObject(u->getUnitID());
    if (u->getUnitID() == ext->getUnitID() && ext->getDoubleSphereTrigger())
        {
        if (m_408->getEquipItemFrameID2() != "-1")
            cnt++;
        return cnt < 1;
    }
    return true;
}
bool UnitMixElemSelectScene::mixExtraSkillGiveCheck(UserUnitInfo* u)
{
    UnitExtMst* ext = UnitExtMstList::shared()->getObject(u->getUnitID());
    if (ext == NULL || !ext->isExtraSkillFlgGiveUnit())
        return true;
    cocos2d::CCMutableArray<UnitExtMst*>* extList = UnitExtMstList::shared()->getList();
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    int cnt = 0;
    for (unsigned int i = 0; i < extList->count(); i++) {
        UnitExtMst* e = extList->getObjectAtIndex(i);
        for (unsigned int j = 0; j < list->count(); j++) {
            UserUnitInfo* uu = list->getObjectAtIndex(j);
            if (uu->getUnitID() == e->getUnitID() && e->isExtraSkillFlgUnit()) {
                if (cnt < 1)
                    cnt++;
            }
        }
    }
    if (UnitExtMstList::shared()->getObject(u->getUnitID()) == NULL)
        return true;
    ext = UnitExtMstList::shared()->getObject(u->getUnitID());
    if (u->getUnitID() == ext->getUnitID() && ext->isExtraSkillFlgGiveUnit())
        return cnt < 1;
    return true;
}
bool UnitMixElemSelectScene::mixExtraSkillAbsCheck(UserUnitInfo* info)
{
    UnitExtMst* ext = UnitExtMstList::shared()->getObject(info->getUnitID());
    if (ext == nullptr) return true;
    if (!ext->isExtraSkillFlgAbsUnit()) return true;

    int cnt = 0;
    cocos2d::CCMutableArray<UnitExtMst*>* extList = UnitExtMstList::shared()->getList();
    cocos2d::CCMutableArray<UserUnitInfo*>* userList = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < extList->count(); i++) {
        UnitExtMst* e = extList->getObjectAtIndex(i);
        for (unsigned int j = 0; j < userList->count(); j++) {
            UserUnitInfo* u = userList->getObjectAtIndex(j);
            if (u->getUnitID() == e->getUnitID() && e->isExtraSkillFlgUnit()) {
                if (cnt < 1)
                    cnt++;
            }
        }
    }

    if (UnitExtMstList::shared()->getObject(info->getUnitID()) == nullptr) return true;
    UnitExtMst* e2 = UnitExtMstList::shared()->getObject(info->getUnitID());
    bool ret = true;
    if (info->getUnitID() == e2->getUnitID() && e2->isExtraSkillFlgAbsUnit()) {
        bool ok = m_408->getExtraPassiveSkillID2() != "0" && m_408->getExtraPassiveSkillID2() != ""; if (!(cnt < 1 && ok)) ret = false;
    }
    return ret;
}
bool UnitMixElemSelectScene::mixStatusLimitOverCheck(int a, int b, int c, int d)
{
    int limHp = m_408->getLimitOverHp();
    int limAtk = m_408->getLimitOverAtk();
    int limDef = m_408->getLimitOverDef();
    int heal = m_408->getLimitOverHeal();
    if (limHp == 0 && limAtk == 0 && limDef == 0 && heal == 0) {
        return false;
    }
    int extHp = m_408->getExtHp();
    int extAtk = m_408->getExtAtk();
    int extDef = m_408->getExtDef();
    int extHeal = m_408->getExtHeal();
    UnitMst* m = UnitMstList::shared()->getObject(m_408->getUnitID());
    if (m == nullptr) {
        return true;
    }
    std::vector<std::string> v = CommonUtils::parseList(m->getParamMax(), ":");
    int v0 = CommonUtils::StrToInt(v[0]);
    int v1 = CommonUtils::StrToInt(v[1]);
    int v2 = CommonUtils::StrToInt(v[2]);
    int v3 = CommonUtils::StrToInt(v[3]);
    if (m->getRare() == 8 && m_408->getOmniLevel() >= 1) {
        UnitOmniEvoMstList* list = UnitOmniEvoMstList::shared();
        int cost = m->getCost();
        int lvl = m_408->getOmniLevel();
        UnitOmniEvoMst* om = list->getObject(cost, lvl);
        if (om) {
            v0 += om->getMaxImpHPIncrement();
            v1 += om->getMaxImpATKIncrement();
            v2 += om->getMaxImpDEFIncrement();
            v3 += om->getMaxImpRECIncrement();
        }
    }
    bool ret = false;
    do {
        if (extHp + a > v0 + limHp) {
            break;
        }
        if (extAtk + b > v1 + limAtk) {
            break;
        }
        if (extDef + c > v2 + limDef) {
            break;
        }
        ret = extHeal + d <= v3 + heal;
    } while (0);
    return ret;
}
void* UnitMixElemSelectScene::getElemUnit(int id)
{
    cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (u->getWorkValue() == id)
            return u;
    }
    return nullptr;
}
void UnitMixElemSelectScene::removeElemList(int id)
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
    if (found)
        UserState::shared()->removeUserUnitList(found);
}
void UnitMixElemSelectScene::confirmAnswerYes(int tag) {
    if (tag == 5000012) {
        if (m_3f0 == 2 && m_430 >= 1) {
            int wv = 0;
            while (true) {
                UserUnitInfo* p = nullptr;
                bool hit = false;
                cocos2d::CCMutableArray<UserUnitInfo*>* list = UserState::shared()->getUserUnitList();
                for (unsigned int i = 0; i < list->count(); i++) {
                    p = list->getObjectAtIndex(i);
                    if (p->getWorkValue() == wv) {
                        hit = true;
                        break;
                    }
                }
                if (!hit) {
                    m_3ec = wv;
                    break;
                }
                if (p == nullptr) {
                    m_3ec = wv;
                    break;
                }
                wv++;
                if (wv >= m_430) {
                    break;
                }
            }
        }
        removeElemList(m_3ec);
        m_418->setWorkValue(m_3ec);
        UserState::shared()->addUserUnitList(m_418);
        setMixInfo();
        setCountBadge();
    }
}
void UnitMixElemSelectScene::confirmAnswerNo(int tag) {
    if (tag == 5000013) {
        UserState::shared()->removeAllUserUnitList();
        setMixInfo();
        setCountBadge();
    }
}
static inline bool hasExtraSkill(UserUnitInfo* u) {
    std::string s1 = u->getAddExtraPassiveSkillID();
    if (s1.length() > 0) {
        std::string s2 = u->getAddExtraPassiveSkillID();
        return s2 != "0";
    }
    return false;
}
void UnitMixElemSelectScene::updateUnitVisible(int a, bool b)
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
void UnitMixElemSelectScene::scriptEvent(std::string const& a, std::string const& b) {
    if (a == "change_unit_mix_main_scene2") {
        changeSceneWithSceneID(0x83);
    }
    if (a == "add_unit_mix_elem") {
        UserUnitInfo* u = nullptr;
        if (m_358->count() > 0) {
            u = m_358->getObjectAtIndex(0);
        }
        addElemList(u);
    }
}
bool UnitMixElemSelectScene::isFinishedScriptEvent(const std::string& a, const std::string& b) {
    bool r = false;
    if (a.size() != 17) {
        if (a == "change_unit_mix_elem_scene") {
            r = !isSlideOutLayer();
        }
    } else if (a == "add_unit_mix_elem") {
        r = !isSlideOutLayer();
    }
    return r;
}
void UnitMixElemSelectScene::onBackPressedTutorial() {
    if (m_3e8) {
        ScriptEngine::shared()->onBackButtonPressedTutorial();
    }
}
