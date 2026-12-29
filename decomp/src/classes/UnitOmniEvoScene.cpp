// UnitOmniEvoScene: functions in the order of the library
#include "UnitOmniEvoScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeList.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "HelpSubScene.hpp"
#include "ItemMst.hpp"
#include "ItemMstList.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "PresentCommon.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "UnitEvoCatalystCommentMst.hpp"
#include "UnitEvoCatalystCommentMstList.hpp"
#include "UnitEvoDetailScene.hpp"
#include "UnitEvoPlayScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitOmniEvoConnectScene.hpp"
#include "UnitOmniEvoCostMst.hpp"
#include "UnitOmniEvoCostMstList.hpp"
#include "UnitOmniEvoDupSelectionScene.hpp"
#include "UnitOmniEvoMst.hpp"
#include "UnitOmniEvoMstList.hpp"
#include "UnitOmniEvoPlayScene.hpp"
#include "UnitOmniEvoRecipeMst.hpp"
#include "UnitOmniEvoRecipeMstList.hpp"
#include "UnitOmniEvoSelectedMatList.hpp"
#include "UserFontSetting.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
#include "UserWarehouseInfo.hpp"
#include "UserWarehouseInfoList.hpp"
#include <string.h>
using namespace cocos2d;

UnitOmniEvoScene::UnitOmniEvoScene()
    : GameScene("UnitOmniEvoScene")
{
    m_369 = false;
    m_3b8 = false;
    m_350 = nullptr;
    m_358 = nullptr;
    m_338 = UserState::shared()->getSelectUserUnitID();
    if (m_338.length() > 0) {
        m_350 = UserUnitInfoList::shared()->getObjectWithUserUnitID(m_338);
        if (m_350) {
            m_358 = UnitMstList::shared()->getObject(m_350->getUnitID());
        }
    }
    m_360 = 1;
    m_364 = 0;
    m_388 = nullptr;
    m_390 = nullptr;
    UnitOmniEvoSelectedMatList::shared()->removeAllData();
}
UnitOmniEvoScene::~UnitOmniEvoScene() {
}
void UnitOmniEvoScene::initConnect() { m_170 &= 4294963199; }
void UnitOmniEvoScene::downloadFiles()
{
    m_170 |= 0x2000;
    {
        UnitOmniEvoRecipeMstList* lst = UnitOmniEvoRecipeMstList::shared();
        int cost = m_358->getCost();
        int lv = m_350->getOmniLevel() + 1;
        cocos2d::CCMutableArray<UnitOmniEvoRecipeMst*>* arr = lst->getArray(cost, lv, 1);
        int cnt = arr->count();
        for (int i = 0; i < cnt; i++) {
                UnitOmniEvoRecipeMst* r = arr->getObjectAtIndex(i);
                switch (r->getMaterialType()) {
                case 1: {
                    std::string id = r->getMaterialID();
                    requestUnitFiles(id, true, true, true);
                    break;
                }
                case 2: {
                    std::string id = r->getMaterialID();
                    requestItemFiles(id);
                    break;
                }
                case 3: {
                    std::string id = m_358->getUnitID();
                    requestUnitFiles(id, true, true, true);
                    break;
                }
                case 4: {
                    std::string id = r->getElementalShardID(m_358->getElement());
                    requestItemFiles(id);
                    break;
                }
                }
        }
    }
    {
        UnitOmniEvoRecipeMstList* lst = UnitOmniEvoRecipeMstList::shared();
        int cost = m_358->getCost();
        int lv = m_350->getOmniLevel() + 1;
        cocos2d::CCMutableArray<UnitOmniEvoRecipeMst*>* arr = lst->getArray(cost, lv, 2);
        int cnt = arr->count();
        for (int i = 0; i < cnt; i++) {
                UnitOmniEvoRecipeMst* r = arr->getObjectAtIndex(i);
                switch (r->getMaterialType()) {
                case 1: {
                    std::string id = r->getMaterialID();
                    requestUnitFiles(id, true, true, true);
                    break;
                }
                case 2: {
                    std::string id = r->getMaterialID();
                    requestItemFiles(id);
                    break;
                }
                case 3: {
                    std::string id = m_358->getUnitID();
                    requestUnitFiles(id, true, true, true);
                    break;
                }
                case 4: {
                    std::string id = r->getElementalShardID(m_358->getElement());
                    requestItemFiles(id);
                    break;
                }
                }
        }
    }
}
void UnitOmniEvoScene::loadFiles() { m_170 &= 4294950911; }
void UnitOmniEvoScene::initialize()
{
    m_170 |= 0x8000;
    setBaseLayer();
    slideInFooter(0.0f);
    slideInHeader(0.0f);
    setTickerVisible(true);
    setTickerMessage(getText("UNIT_OMNI_EVO_TICKER"));
    loadLayout("layout_unit_omni_evo.csv");
    setLayout();
}
void UnitOmniEvoScene::setLayout()
{
    checkIfEvolveOK();
    LayoutCache* help = m_208->getObject("help_button");
    float x = help->getX();
    float y = help->getY();
    float ofs = GameLayer::getOffsetY();
    GameSprite* sp1 = GameSprite::init(CommonUtils::getTextureForResource("challeng_help_btn_label1.png"));
    x += 0.0f;
    y += ofs * 0.5f;
    GameSprite* sp2 = GameSprite::init(CommonUtils::getTextureForResource("challeng_help_btn_label2.png"));
    GameSprite* sp3 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn1.png"));
    GameSprite* sp4 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn2.png"));
    SpriteButton::initForChangeSprite(6, x, y, 4, sp3, sp1, sp4, sp2);
    setupUnitSpriteArea();
    setupUnitStatsArea();
    setupMatButtonArea();
    setupMatArea();
    setupBottomArea();
    m_3b8 = true;
}
void UnitOmniEvoScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    GameLayer::shared()->clearWork();
    setHeader(0);
    m_230 |= 3;
    m_178 |= 8;
}
void UnitOmniEvoScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void UnitOmniEvoScene::setLayoutControl(LayoutControl* a0) { m_208->addObject(a0); }
void UnitOmniEvoScene::initSubHeader()
{
    setSubHeader(getText("UNIT_OMNI_EVO_SUBHEADER"), 1);
}
void UnitOmniEvoScene::updateEvent()
{
    if (m_3b8) {
        switchRecipeList(m_360);
        m_3b8 = false;
    }
}
void UnitOmniEvoScene::switchRecipeList(int n)
{
    m_360 = n;
    GameLayer::shared()->setVisible(7, n == 1);
    GameLayer::shared()->setActive(7, n == 1);
    GameLayer::shared()->setVisible(8, n == 2);
    GameLayer::shared()->setActive(8, n == 2);
    checkIfEvolveOK();
    updateBottomArea();
}
bool UnitOmniEvoScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchBegan(t, e);
    return true;
}
void UnitOmniEvoScene::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchEnded(t, e);
    if (isTouchObject(1, t)) {
        touchBackPressed();
    } else if (isTouchObject(0x4e20, t)) {
        playOkSe();
        GameLayer::shared()->clear(9);
        removeMask(std::string("notice_mask"));
        m_369 = false;
    } else if (!m_369) {
        if (isTouchObject(4, t)) {
            playOkSe();
            HelpSubScene* s = new HelpSubScene();
            s->setBackScene(0x1b199);
            s->setParam(0x15f90);
            changeScene(s);
        } else if (isTouchObject(3, t)) {
            playOkSe();
            m_360 = 2;
            m_3b8 = true;
        } else if (isTouchObject(2, t)) {
            playOkSe();
            m_360 = 1;
            m_3b8 = true;
        } else {
            UnitOmniEvoRecipeMst* r = getTouchedMat(t);
            if (r != nullptr) {
                playOkSe();
                createInfoPopup(r);
            } else if (isTouchObject(0x270f, t)) {
                playOkSe();
                compileSelectedMaterial();
                if (m_360 == 1) {
                    changeScene(new UnitOmniEvoConnectScene(1));
                } else if (m_360 == 2) {
                    changeScene(new UnitOmniEvoDupSelectionScene());
                }
            }
        }
    }
}
UnitOmniEvoRecipeMst* UnitOmniEvoScene::getTouchedMat(cocos2d::CCTouch* t)
{
    if (m_350 == nullptr || m_358 == nullptr)
        return nullptr;
    UnitOmniEvoMst* mst = UnitOmniEvoMstList::shared()->getObject(m_358->getCost(), m_350->getOmniLevel() + 1);
    if (mst == nullptr)
        return nullptr;
    cocos2d::CCMutableArray<UnitOmniEvoRecipeMst*>* recipes = mst->getMaterialRecipe(m_360);
    for (unsigned int i = 0; i < recipes->count(); i++) {
        if (m_360 == 1) {
            if (isTouchObject(i + 1000, t))
                return recipes->getObjectAtIndex(i);
        } else if (m_360 == 2) {
            if (isTouchObject(i + 2000, t))
                return recipes->getObjectAtIndex(i);
        }
    }
    return nullptr;
}
void UnitOmniEvoScene::createInfoPopup(UnitOmniEvoRecipeMst* recipe)
{
    int t = recipe->getMaterialType();
    std::string mat = "";
    if (t == 1 || t == 2) {
        mat = recipe->getMaterialID();
    } else if (t == 3) {
        mat = m_358->getUnitID();
    } else if (t == 4) {
        mat = recipe->getElementalShardID(m_358->getElement());
    }
    UnitEvoCatalystCommentMst* cmt = (UnitEvoCatalystCommentMst*)UnitEvoCatalystCommentMstList::shared()->getObjectWithKey(mat);
    if (cmt) {
        GameLayer::shared()->setPosition(9, 0.0f, 0.0f);
        GameScene::setMask(std::string("notice_mask"), 9, 0.0f, 0.0f, (float)BaseScene::getScreenWidth(), (float)BaseScene::getScreenHeight(), cocos2d::ccc3(0, 0, 0), -2);
        int kind = t | 2;
        GameSprite* thumb = nullptr;
        std::string name;
        if (kind == 3) {
            UnitMst* um = UnitMstList::shared()->getObject(mat);
            name = um->getUnitName();
            std::string thumbName = GameUtils::getUnitListThumDef(um->getUnitID());
            thumb = GameSprite::init(CommonUtils::getTextureForLocal(thumbName));
        } else if (t == 4 || t == 2) {
            ItemMst* im = ItemMstList::shared()->getObject(mat);
            name = im->getItemName();
            thumb = GameUtils::getItemThumbnail(mat);
            thumb->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
        }
        int w = thumb->getWidth();
        float py = (257.0f - (float)w) - 18.0f;
        UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
        StringLabelList* l1 = (StringLabelList*)GraphicUtils::drawString(9, name, 0.0f, 0.0f, py - 18.0f, -1.0f, GameScene::getSystemColor("GOLD_LABEL"), 1, 12, 4);
        l1->setZorder(10);
        UserFontSetting::shared()->resetFont();
        UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
        StringLabelList* l2;
        {
            std::string cmtText = cmt->getComment();
            l2 = (StringLabelList*)GraphicUtils::drawString(9, cmtText.c_str(), 0.0f, 0.0f, py - 18.0f, -1.0f, GameScene::getSystemColor("WHITE_LABEL"), 1, 12, 4);
            l2->setZorder(10);
            UserFontSetting::shared()->resetFont();
        }
        int h1 = l1->getStringHeight();
        int h2 = l2->getStringHeight();
        float s8 = (float)(h1 + h2 + 96);
        float s9 = (480.0f - s8) * 0.5f;
        float s10 = s9 + 18.0f;
        int b2 = l2->getStringHeight();
        int b1 = l1->getStringHeight();
        float s12 = (float)(b1 + b2) * 0.5f;
        float sy = s12 + (s10 - (float)thumb->getHeight() * 0.5f);
        if (sy < s10) sy = s10;
        GraphicUtils::drawSystemWindow(9, 22.0f, s9, 275.0f, s8);
        if (kind == 3) {
            thumb->setPosition(40.0f, sy);
            GameLayer::shared()->addChild(9, thumb);
        } else if (t == 4 || t == 2) {
            GameSprite* bg = GameSprite::init(CommonUtils::getTextureForResource("item_frame_bg.png"));
            bg->setPosition(40.0f, sy);
            bg->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            GameLayer::shared()->addChild(9, bg);
            thumb->setPosition(40.0f, sy);
            GameLayer::shared()->addChild(9, thumb);
            ItemMst* fi = ItemMstList::shared()->getObject(mat);
            if (fi) {
                GameSprite* fs = GameSprite::init(CommonUtils::getTextureForResource(fi->getItemFrameName()));
                fs->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
                fs->setPosition(40.0f, sy);
                GameLayer::shared()->addChild(9, fs);
            }
        }
        l1->setPosition((float)thumb->getWidth() + 40.0f + 18.0f, s10);
        l1->draw();
        l2->setPosition((float)thumb->getWidth() + 40.0f + 18.0f, s10 + (float)l1->getStringHeight());
        l2->draw();
        float yb = s9 + s8;
        yb = yb - 18.0f;
        yb = yb - 42.0f;
        SpriteButton::initForChangeSprite(9, 109.0f, yb, 20000, BaseScene::getTextureForResource("sub_m_btn1.png"), BaseScene::getTextureForResource("ok_btn_label1.png"), BaseScene::getTextureForResource("sub_m_btn2.png"), BaseScene::getTextureForResource("ok_btn_label2.png"));
        m_369 = true;
    }
}
void UnitOmniEvoScene::compileSelectedMaterial()
{
    UnitOmniEvoSelectedMatList::shared()->removeAllData();
    UnitOmniEvoSelectedMatList::shared()->setSelectedBaseUserUnitID(UserState::shared()->getSelectUserUnitID());

    cocos2d::CCMutableArray<UnitOmniEvoRecipeMst*>* recipes =
        UnitOmniEvoRecipeMstList::shared()->getArray(m_358->getCost(), m_350->getOmniLevel() + 1, m_360);
    cocos2d::CCMutableArray<UserUnitInfo*>* units = UserUnitInfoList::shared()->get();
    cocos2d::CCMutableArray<UserWarehouseInfo*>* items = UserWarehouseInfoList::shared()->get();

    for (unsigned int i = 0; i < recipes->count(); i++) {
        UnitOmniEvoRecipeMst* mst = recipes->getObjectAtIndex(i);
        if (mst->getMaterialType() == 1) {
            int matched = 0;
            for (unsigned int j = 0; j < units->count(); j++) {
                UserUnitInfo* u = units->getObjectAtIndex(j);
                if (strcmp(u->getUnitID().c_str(), mst->getMaterialID().c_str()) == 0) {
                    UnitOmniEvoSelectedMatList::shared()->addUnit(u->getUserUnitID());
                    matched++;
                }
                if (matched == mst->getCount())
                    break;
            }
        } else if (mst->getMaterialType() == 2) {
            std::string m = mst->getMaterialID();
            int need = mst->getCount();
            for (int k = items->count() - 1; k >= 0; k--) {
                UserWarehouseInfo* w = items->getObjectAtIndex(k);
                if (strcmp(m.c_str(), w->getItemID().c_str()) == 0) {
                    int rem = need - w->getItemNum();
                    UnitOmniEvoSelectedMatList* sel = UnitOmniEvoSelectedMatList::shared();
                    int idx = w->getItemIndex();
                    if (rem <= 0) {
                        sel->addItem(CommonUtils::IntToString(idx), need);
                        break;
                    } else {
                        sel->addItem(CommonUtils::IntToString(idx), w->getItemNum());
                        need = rem;
                    }
                }
            }
        } else if (mst->getMaterialType() == 4) {
            std::string m = mst->getElementalShardID(m_358->getElement());
            int need = mst->getCount();
            for (int k = items->count() - 1; k >= 0; k--) {
                UserWarehouseInfo* w = items->getObjectAtIndex(k);
                if (strcmp(m.c_str(), w->getItemID().c_str()) == 0) {
                    int rem = need - w->getItemNum();
                    UnitOmniEvoSelectedMatList* sel = UnitOmniEvoSelectedMatList::shared();
                    int idx = w->getItemIndex();
                    if (rem <= 0) {
                        sel->addEleShard(CommonUtils::IntToString(idx), need);
                        break;
                    } else {
                        sel->addEleShard(CommonUtils::IntToString(idx), w->getItemNum());
                        need = rem;
                    }
                }
            }
        } else {
            mst->getMaterialType();
        }
    }
}
bool UnitOmniEvoScene::touchBackPressed()
{
    playCancelSe();
    changeSceneWithSceneID(0x13d, true);
    return true;
}
bool UnitOmniEvoScene::checkIfEvolveOK()
{
    m_364 = 0;
    if (!checkIfSufficientMats(m_360)) {
        m_364 = 5;
        return false;
    }
    UnitOmniEvoCostMst* cost = UnitOmniEvoCostMstList::shared()->getObject(m_358->getCost(), m_350->getOmniLevel() + 1, m_360);
    if (cost == nullptr)
        return false;
    if (UserTeamInfo::shared()->getZel() < cost->getRequiredZel() && UserTeamInfo::shared()->getKarma() < cost->getRequiredKarma()) {
        m_364 = 4;
        return false;
    }
    if (UserTeamInfo::shared()->getZel() < cost->getRequiredZel()) {
        m_364 = 3;
        return false;
    }
    if (UserTeamInfo::shared()->getKarma() < cost->getRequiredKarma()) {
        m_364 = 2;
        return false;
    }
    bool ok = m_350->getUnitLv() == m_358->getMaxLv();
    m_364 = ok ? 1 : 6;
    return ok;
}
void UnitOmniEvoScene::setupUnitSpriteArea()
{
    LayoutCache* lc = m_208->getObject("unit_sprite_base");
    float x = lc->getX();
    float y = lc->getY();
    GameSprite* sprite = GameSprite::init(CommonUtils::getTextureForResource(CommonUtils::getResourcePath("unit_table.png")));
    sprite->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
    sprite->setPosition(x, y);
    GameLayer::shared()->addChild(5, sprite);
    SuperAnimEx* anim = SuperAnimList::shared()->addAnime(5, CommonUtils::getLocalPath("ConvCircleAdd.sam"), x, y - 9.0f);
    anim->setScale(0.75f);
    if (m_350) {
        std::string anm = GameUtils::getUnitAnmSAM(m_350->getUnitID());
        EdgeAnime* edge;
        if (CommonUtils::existsLocalFile(anm)) {
            edge = new EdgeAnime();
            edge->initSam(5, CommonUtils::getLocalPath(anm), 2);
            edge->setActiveCgs(1);
            edge->setScale(1.8f);
        } else {
            edge = GameUtils::getUnitWaitAnime(5, m_350->getUnitID());
        }
        edge->setPosition(lc->getX(), lc->getY() - 5.0f);
        edge->setZorder((int)edge->getAnimeY());
        EdgeAnimeList::shared()->addAnime(edge);
    }
}
namespace cocos2d { namespace extension {
class CCScale9Sprite : public cocos2d::CCNode {
public:
    static CCScale9Sprite* createWithSpriteFrame(cocos2d::CCSpriteFrame*, cocos2d::CCRect);
};
}}
void UnitOmniEvoScene::setupUnitStatsArea()
{
    if (!m_350 || !m_358) return;
    float y;
    {
        LayoutCache* lc = m_208->getObject("unit_status_frame");
        float x = lc->getX();
        float sh = (float)CommonUtils::getScreenHeight();
        y = sh - lc->getY();
        float w = lc->getWidth();
        float h = lc->getHeight();
        cocos2d::CCSpriteFrame* frame = cocos2d::CCSpriteFrame::createWithTexture(CommonUtils::getTextureForResource("status_frame_s_square.png"), cocos2d::CCRectZero);
        cocos2d::CCRect r(5.0f, 5.0f, 5.25f, 5.25f);
        cocos2d::extension::CCScale9Sprite* box = cocos2d::extension::CCScale9Sprite::createWithSpriteFrame(frame, r);
        box->setAnchorPoint(cocos2d::CCPoint(0.0f, 0.5f));
        box->setContentSize(cocos2d::CCSize(w, h));
        box->setPosition(cocos2d::CCPoint(x, y));
        GameLayer::shared()->addChild(6, box);
        for (int k = 0; k < 5; k++) {
            y -= 17.0f;
            cocos2d::extension::CCScale9Sprite* b2 = cocos2d::extension::CCScale9Sprite::createWithSpriteFrame(frame, r);
            b2->setAnchorPoint(cocos2d::CCPoint(0.0f, 0.5f));
            b2->setContentSize(cocos2d::CCSize(w, h));
            b2->setPosition(cocos2d::CCPoint(x, y));
            GameLayer::shared()->addChild(6, b2);
        }
    }
    {
        LayoutCache* lc = m_208->getObject("unit_status_header");
        float hx = lc->getX();
        float hy = lc->getY();
        GameSprite* s = GameSprite::init(CommonUtils::getTextureForResource("status_char_omniboost.png"));
        s->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        s->setPosition(hx, hy);
        GameLayer::shared()->addChild(6, s);
    }
    UnitOmniEvoMstList* list = UnitOmniEvoMstList::shared();
    int cost = m_358->getCost();
    int lv = m_350->getOmniLevel();
    UnitOmniEvoMst* cur = list->getObject(cost, lv);
    list = UnitOmniEvoMstList::shared();
    cost = m_358->getCost();
    lv = m_350->getOmniLevel();
    UnitOmniEvoMst* nxt = list->getObject(cost, lv + 1);
    if (!nxt) return;
    LayoutCache* lab = m_208->getObject("unit_status_label");
    float lx = lab->getX();
    y = lab->getY();
    float fs = lab->getFontSize();
    int ul = m_350->getUnitLv();
    int ml = m_358->getMaxLv();
    {
        float px = lx + 0.0f;
        std::string t = cocos2d::CCString::createWithFormat("%d/%d", ul, ml)->getCString();
        GraphicUtils::drawStringSingleLineFixLineSpace(6, t, px, y + 0.0f, cocos2d::ccc3(255, 255, 255), 4, fs)->setShadowFlg(false);
    }
    y += 17.0f;
    int curHp = m_358->getExtHp() + (cur ? cur->getMaxImpHPIncrement() : 0);
    int nxtHp = m_358->getExtHp() + nxt->getMaxImpHPIncrement();
    {
        GraphicUtils::drawStringSingleLineFixLineSpace(6, CommonUtils::IntToString(curHp), 75.0f, y, cocos2d::ccc3(255, 255, 255), 6, fs)->setShadowFlg(false);
        GameSprite* s = GameSprite::init(CommonUtils::getTextureForResource("arrow_right.png"));
        s->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        s->setPosition(83.0f, y);
        GameLayer::shared()->addChild(6, s);
        GraphicUtils::drawStringSingleLineFixLineSpace(6, CommonUtils::IntToString(nxtHp), 116.0f, y, cocos2d::ccc3(0, 150, 220), 6, fs)->setShadowFlg(false);
    }
    y += 17.0f;
    int curAtk = m_358->getExtAtk() + (cur ? cur->getMaxImpATKIncrement() : 0);
    int nxtAtk = m_358->getExtAtk() + nxt->getMaxImpATKIncrement();
    {
        GraphicUtils::drawStringSingleLineFixLineSpace(6, CommonUtils::IntToString(curAtk), 75.0f, y, cocos2d::ccc3(255, 255, 255), 6, fs)->setShadowFlg(false);
        GameSprite* s = GameSprite::init(CommonUtils::getTextureForResource("arrow_right.png"));
        s->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        s->setPosition(83.0f, y);
        GameLayer::shared()->addChild(6, s);
        GraphicUtils::drawStringSingleLineFixLineSpace(6, CommonUtils::IntToString(nxtAtk), 116.0f, y, cocos2d::ccc3(0, 150, 220), 6, fs)->setShadowFlg(false);
    }
    y += 17.0f;
    int curDef = m_358->getExtDef() + (cur ? cur->getMaxImpDEFIncrement() : 0);
    int nxtDef = m_358->getExtDef() + nxt->getMaxImpDEFIncrement();
    {
        GraphicUtils::drawStringSingleLineFixLineSpace(6, CommonUtils::IntToString(curDef), 75.0f, y, cocos2d::ccc3(255, 255, 255), 6, fs)->setShadowFlg(false);
        GameSprite* s = GameSprite::init(CommonUtils::getTextureForResource("arrow_right.png"));
        s->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        s->setPosition(83.0f, y);
        GameLayer::shared()->addChild(6, s);
        GraphicUtils::drawStringSingleLineFixLineSpace(6, CommonUtils::IntToString(nxtDef), 116.0f, y, cocos2d::ccc3(0, 150, 220), 6, fs)->setShadowFlg(false);
    }
    y += 17.0f;
    int curHel = m_358->getExtHel() + (cur ? cur->getMaxImpRECIncrement() : 0);
    int nxtHel = m_358->getExtHel() + nxt->getMaxImpRECIncrement();
    {
        GraphicUtils::drawStringSingleLineFixLineSpace(6, CommonUtils::IntToString(curHel), 75.0f, y, cocos2d::ccc3(255, 255, 255), 6, fs)->setShadowFlg(false);
        GameSprite* s = GameSprite::init(CommonUtils::getTextureForResource("arrow_right.png"));
        s->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        s->setPosition(83.0f, y);
        GameLayer::shared()->addChild(6, s);
        GraphicUtils::drawStringSingleLineFixLineSpace(6, CommonUtils::IntToString(nxtHel), 116.0f, y, cocos2d::ccc3(0, 150, 220), 6, fs)->setShadowFlg(false);
    }
    y += 17.0f;
    int bp = m_350->getFeMaxUsableBP();
    int bn = bp + nxt->getMaxSPIncrement();
    {
        GraphicUtils::drawStringSingleLineFixLineSpace(6, CommonUtils::IntToString(bp), 75.0f, y, cocos2d::ccc3(255, 255, 255), 6, fs)->setShadowFlg(false);
        GameSprite* s = GameSprite::init(CommonUtils::getTextureForResource("arrow_right.png"));
        s->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        s->setPosition(83.0f, y);
        GameLayer::shared()->addChild(6, s);
        GraphicUtils::drawStringSingleLineFixLineSpace(6, CommonUtils::IntToString(bn), 116.0f, y, cocos2d::ccc3(0, 150, 220), 6, fs)->setShadowFlg(false);
    }
}
void UnitOmniEvoScene::setupMatButtonArea()
{
    if (m_350 && m_358 && m_358->getCautionType() != 1) {
        LayoutCache* lc = m_208->getObject("dup_button");
        float x = lc->getX();
        float y = lc->getY();
        GameSprite* d1 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn_change_duplicate_label1.png"));
        GameSprite* d2 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn_change_duplicate_label2.png"));
        GameSprite* b1 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn1.png"));
        GameSprite* b2 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn2.png"));
        m_390 = SpriteButton::initForChangeSprite(7, x + (float)b1->getWidth() * -0.5f, y, 3, b1, d1, b2, d2);

        LayoutCache* ls = m_208->getObject("std_button");
        float sx = ls->getX();
        float sy = ls->getY();
        GameSprite* s1 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn_change_standard_label1.png"));
        GameSprite* s2 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn_change_standard_label2.png"));
        GameSprite* c1 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn1.png"));
        GameSprite* c2 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn2.png"));
        m_388 = SpriteButton::initForChangeSprite(8, sx + (float)c1->getWidth() * -0.5f, sy, 2, c1, s1, c2, s2);
    }
}
void UnitOmniEvoScene::setupMatArea()
{
    if (m_350 && m_358) {
        LayoutCache* lc = m_208->getObject("mat_frame");
        float x = lc->getX();
        float y = lc->getY();
        GameSprite* g1 = GameSprite::init(CommonUtils::getTextureForResource("gift_frame.png"));
        g1->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        g1->setPosition(x, y);
        GameLayer::shared()->addChild(6, g1);

        LayoutCache* lr = m_208->getObject("recipe_sprite");
        float rx = lr->getX();
        float ry = lr->getY();
        GameSprite* g2 = GameSprite::init(CommonUtils::getTextureForResource("boost_method_standard.png"));
        g2->setAnchorPoint(cocos2d::CCPoint(0.0f, 0.5f));
        g2->setPosition(rx, ry);
        GameLayer::shared()->addChild(7, g2);

        if (checkIfSufficientMats(1)) {
            LayoutCache* le = m_208->getObject("evolve_ok");
            float ex = le->getX();
            float ey = le->getY();
            GameSprite* g3 = GameSprite::init(CommonUtils::getTextureForResource("boost_possible.png"));
            g3->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            g3->setPosition(ex, ey);
            GameLayer::shared()->addChild(7, g3);
        }
        setupMatArray(1);

        if (m_358->getCautionType() != 1) {
            LayoutCache* lr2 = m_208->getObject("recipe_sprite");
            float bx = lr2->getX();
            float by = lr2->getY();
            GameSprite* g4 = GameSprite::init(CommonUtils::getTextureForResource("boost_method_duplicate.png"));
            g4->setAnchorPoint(cocos2d::CCPoint(0.0f, 0.5f));
            g4->setPosition(bx, by);
            GameLayer::shared()->addChild(8, g4);

            LayoutCache* le2 = m_208->getObject("evolve_ok");
            float ex2 = le2->getX();
            float ey2 = le2->getY();
            m_3a0 = GameSprite::init(CommonUtils::getTextureForResource("boost_possible.png"));
            m_3a0->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            m_3a0->setPosition(ex2, ey2);
            GameLayer::shared()->addChild(8, m_3a0);
            if (!checkIfSufficientMats(2)) {
                m_3a0->setVisible(false);
            }
            setupMatArray(2);
        }
    }
}
void UnitOmniEvoScene::setupBottomArea()
{
    LayoutCache* bottom = m_208->getObject("bottom_bg");
    float bx = bottom->getX();
    float by = bottom->getY();
    float py = by - GameLayer::shared()->getOffsetY();
    GameSprite* plate = GameSprite::init(CommonUtils::getTextureForResource("unit_common_plate_phantom.png"));
    plate->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
    plate->setPosition(bx, py);
    GameLayer::shared()->addChild(6, plate);

    LayoutCache* zh = m_208->getObject("zel_header");
    float zx = zh->getX();
    float zy = zh->getY();
    float zoff = GameLayer::shared()->getOffsetY();
    int zfs = zh->getFontSize();
    float zpy = zy - zoff;
    float zff = zfs;
    GraphicUtils::drawStringSingleLineFixLineSpace(6, getText("UNIT_OMNI_EVO_ZEL").c_str(), zx, zpy, GameScene::getSystemColor("INFO_LABEL"), 5, (int)zff)->setShadowFlg(false);

    LayoutCache* zl = m_208->getObject("zel_label");
    float lx = zl->getX();
    float ly = zl->getY();
    float lpy = ly - GameLayer::shared()->getOffsetY();
    int lfs = zl->getFontSize();
    m_370 = GraphicUtils::drawStringSingleLineFixLineSpace(6, std::string("0"), lx, lpy, cocos2d::ccWHITE, 6, (int)(float)lfs);
    m_370->setShadowFlg(false);

    LayoutCache* kh = m_208->getObject("karma_header");
    float kx = kh->getX();
    float ky = kh->getY();
    float koff = GameLayer::shared()->getOffsetY();
    int kfs = kh->getFontSize();
    float kpy = ky - koff;
    float kff = kfs;
    GraphicUtils::drawStringSingleLineFixLineSpace(6, getText("UNIT_OMNI_EVO_KARMA").c_str(), kx, kpy, GameScene::getSystemColor("INFO_LABEL"), 5, (int)kff);

    LayoutCache* kl = m_208->getObject("karma_label");
    float klx = kl->getX();
    float kly = kl->getY();
    float klpy = kly - GameLayer::shared()->getOffsetY();
    int klfs = kl->getFontSize();
    m_378 = GraphicUtils::drawStringSingleLineFixLineSpace(6, std::string("0"), klx, klpy, cocos2d::ccWHITE, 6, (int)(float)klfs);
    m_378->setShadowFlg(false);

    LayoutCache* eb = m_208->getObject("evo_button");
    float ex = eb->getX();
    float ey = eb->getY();
    float eoff = GameLayer::shared()->getOffsetY();
    GameSprite* boost1 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn_boost_label1.png"));
    GameSprite* boost2 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn_boost_label2.png"));
    GameSprite* btn1 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn1.png"));
    float epy = ey - eoff;
    GameSprite* btn2 = GameSprite::init(CommonUtils::getTextureForResource("sub_m_btn2.png"));
    float bx2 = ex + (float)btn1->getWidth() * -0.5f;
    m_398 = SpriteButton::initForChangeSprite(6, bx2, epy, 0x270f, btn1, boost1, btn2, boost2);
    if (!checkIfEvolveOK())
        m_398->setIsEnable(false);

    LayoutCache* es = m_208->getObject("evo_state_label");
    float sx = es->getX();
    float sy = es->getY();
    float spy = sy - GameLayer::shared()->getOffsetY();
    int sfs = es->getFontSize();
    m_380 = GraphicUtils::drawStringSingleLineFixLineSpace(6, std::string(), sx, spy, cocos2d::ccWHITE, 5, (int)(float)sfs);
    m_380->setShadowFlg(false);

    updateBottomArea();
}
bool UnitOmniEvoScene::checkIfSufficientMats(int level)
{
    if (m_350 == nullptr) return false;
    if (m_358 == nullptr) return false;
    UnitOmniEvoRecipeMstList* list = UnitOmniEvoRecipeMstList::shared();
    int cost = m_358->getCost();
    int nextLevel = m_350->getOmniLevel() + 1;
    cocos2d::CCMutableArray<UnitOmniEvoRecipeMst*>* recipes =
        (cocos2d::CCMutableArray<UnitOmniEvoRecipeMst*>*)list->getArray(cost, nextLevel, level);
    if (m_350 == nullptr) return false;
    bool ok = true;
    for (unsigned int i = 0; i < recipes->count(); i++) {
        UnitOmniEvoRecipeMst* r = recipes->getObjectAtIndex(i);
        int need = r->getCount();
        int have = 0;
        if (r->getMaterialType() == 1) {
            have = getUnitTotalCount(r->getMaterialID());
        } else if (r->getMaterialType() == 3) {
            have = getDupUnitTotalCount();
        } else if (r->getMaterialType() == 2) {
            have = getItemTotalCount(r->getMaterialID());
        } else if (r->getMaterialType() == 4) {
            have = getItemTotalCount(r->getElementalShardID(m_358->getElement()));
        }
        if (have < need) {
            ok = false;
            break;
        }
    }
    return ok;
}
void UnitOmniEvoScene::setupMatArray(int n)
{
    UnitOmniEvoRecipeMstList* list = UnitOmniEvoRecipeMstList::shared();
    int cost = m_358->getCost();
    int lv = m_350->getOmniLevel();
    cocos2d::CCMutableArray<UnitOmniEvoRecipeMst*>* recipes = list->getArray(cost, lv + 1, n);
    LayoutCache* lc = m_208->getObject("mat_thumbnail");
    float lx = lc->getX();
    float ly = lc->getY();
    int fs = (int)(float)lc->getFontSize();
    int zorder = n == 2 ? 8 : 7;
    int col = 0;
    int row = 0;
    for (unsigned int i = 0; i < recipes->count(); i++) {
        UnitOmniEvoRecipeMst* r = recipes->getObjectAtIndex(i);
        std::string mat;
        int need = r->getCount();
        int have = 0;
        int kind = 0;
        if (r->getMaterialType() == 1) {
            mat = r->getMaterialID();
            have = getUnitTotalCount(mat);
            kind = 6;
        } else if (r->getMaterialType() == 2) {
            mat = r->getMaterialID();
            have = getItemTotalCount(mat);
            kind = 5;
        } else if (r->getMaterialType() == 3) {
            mat = m_358->getUnitID();
            have = getDupUnitTotalCount();
            kind = 6;
        } else if (r->getMaterialType() == 4) {
            mat = r->getElementalShardID(m_358->getElement());
            have = getItemTotalCount(mat);
            kind = 5;
        } else {
            continue;
        }
        GameSprite* th = (GameSprite*)PresentCommon::createThumbnail(kind, mat.c_str());
        if (th) {
            th->setScale(0.8f);
            th->setPosition(lx + col * 55.0f, ly + row * 42.0f);
            th->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            if (n == 1) {
                th->setTag(i + 1000);
            } else if (n == 2) {
                th->setTag(i + 2000);
            }
            GameLayer::shared()->addChild(zorder, -2, th);
            if (have < need) {
                cocos2d::_ccColor3B gray = cocos2d::ccc3(120, 120, 120);
                th->setColor(gray);
            }
        }
        if (r->getMaterialType() == 2 || r->getMaterialType() == 4) {
            GameSprite* back = (GameSprite*)PresentCommon::createThumbnailBack(5, mat.c_str());
            if (back) {
                back->setScale(0.8f);
                back->setPosition(lx + col * 55.0f, ly + row * 42.0f);
                back->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
                GameLayer::shared()->addChild(zorder, -3, back);
            }
            GameSprite* frame = (GameSprite*)PresentCommon::createThumbnailFrame(5, mat.c_str());
            if (frame) {
                frame->setScale(0.8f);
                frame->setPosition(lx + col * 55.0f, ly + row * 42.0f);
                frame->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
                GameLayer::shared()->addChild(zorder, -1, frame);
            }
            if (have < need) {
                if (back) back->setColor(cocos2d::ccc3(120, 120, 120));
                if (frame) frame->setColor(cocos2d::ccc3(120, 120, 120));
            }
        }
        std::string txt = cocos2d::CCString::createWithFormat("%d/%d", have, need)->getCString();
        GraphicUtils::drawStringSingleLineFixLineSpace(zorder, txt, lx + col * 55.0f, ly + 17.0f + row * 42.0f, have < need ? cocos2d::ccc3(255, 0, 0) : cocos2d::ccWHITE, 5, fs);
        if (col > 3) {
            row++;
            col = 0;
        } else {
            col++;
        }
    }
}
int UnitOmniEvoScene::getUnitTotalCount(std::string id)
{
    int count = 0;
    cocos2d::CCMutableArray<UserUnitInfo*>* list = (cocos2d::CCMutableArray<UserUnitInfo*>*)UserUnitInfoList::shared()->get();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserUnitInfo* u = list->getObjectAtIndex(i);
        if (strcmp(u->getUnitID().c_str(), id.c_str()) == 0) {
            count++;
        }
    }
    return count;
}
int UnitOmniEvoScene::getItemTotalCount(std::string id)
{
    int total = 0;
    cocos2d::CCMutableArray<UserWarehouseInfo*>* list = (cocos2d::CCMutableArray<UserWarehouseInfo*>*)UserWarehouseInfoList::shared()->get();
    for (unsigned int i = 0; i < list->count(); i++) {
        UserWarehouseInfo* w = list->getObjectAtIndex(i);
        if (strcmp(id.c_str(), w->getItemID().c_str()) == 0) {
            total += w->getItemNum();
        }
    }
    return total;
}
int UnitOmniEvoScene::getDupUnitTotalCount()
{
    int dup = 0;
    cocos2d::CCMutableArray<UserUnitInfo*>* arr = (cocos2d::CCMutableArray<UserUnitInfo*>*)UserUnitInfoList::shared()->get();
    if (arr->count() != 0) {
        for (unsigned int i = 0; i < arr->count(); i++) {
            UserUnitInfo* info = arr->getObjectAtIndex(i);
            if (strcmp(info->getUserUnitID().c_str(), m_350->getUserUnitID().c_str()) == 0)
                continue;
            int r;
            {
                std::string s1 = info->getUnitID();
                const char* p1 = s1.c_str();
                std::string s2 = m_350->getUnitID();
                r = strcmp(p1, s2.c_str());
            }
            if (r != 0)
                continue;
            if (info->getOmniLevel() > 2)
                continue;
            if (info->getFavorite() == 1)
                continue;
            if (GameUtils::isNormalDeckUnit(info->getUserUnitID()))
                continue;
            if (GameUtils::isArenaDeckUnit(info->getUserUnitID()))
                continue;
            if (GameUtils::isRaidDeckUnit(info->getUserUnitID()))
                continue;
            if (GameUtils::isGuildRaidDeckUnit(info->getUserUnitID()))
                continue;
            if (GameUtils::isEp3DeckUnit(info->getUserUnitID()))
                continue;
            bool multi = GameUtils::isMultiDeckUnit(info->getUserUnitID());
            dup += !multi;
        }
    }
    return dup;
}
void UnitOmniEvoScene::updateBottomArea()
{
    if (m_350 == nullptr) return;
    if (m_358 == nullptr) return;
    UnitOmniEvoCostMstList* list = UnitOmniEvoCostMstList::shared();
    int mstCost = m_358->getCost();
    int lv = m_350->getOmniLevel();
    UnitOmniEvoCostMst* c = list->getObject(mstCost, lv + 1, m_360);
    if (c == nullptr) return;

    int zel = UserTeamInfo::shared()->getZel();
    int needZel = c->getRequiredZel();
    m_370->changeString(CommonUtils::IntToString(needZel), false);
    m_370->setBaseColor(zel < needZel ? cocos2d::ccc3(255, 50, 50) : cocos2d::ccc3(255, 255, 255));

    int karma = UserTeamInfo::shared()->getKarma();
    int needKarma = c->getRequiredKarma();
    m_378->changeString(CommonUtils::IntToString(needKarma), false);
    m_378->setBaseColor(karma < needKarma ? cocos2d::ccc3(255, 0, 0) : cocos2d::ccc3(255, 255, 255));

    switch (m_364) {
    case 0:
        if (m_398) m_398->setIsVisible(false);
        if (m_380) m_380->changeString(std::string(), false);
        break;
    case 1:
        if (m_398) {
            m_398->setIsVisible(true);
            m_398->setIsEnable(true);
        }
        if (m_380) {
            m_380->setBaseColor(cocos2d::ccc3(255, 255, 255));
            m_380->changeString(GameScene::getText("UNIT_OMNI_EVOLVE_OK"), false);
        }
        break;
    case 5:
        if (m_398) {
            m_398->setIsVisible(true);
            m_398->setIsEnable(false);
        }
        if (m_380) {
            m_380->setBaseColor(cocos2d::ccc3(255, 0, 0));
            m_380->changeString(GameScene::getText("UNIT_OMNI_EVOLVE_INSUFF_MATS"), false);
        }
        break;
    case 4:
        if (m_398) {
            m_398->setIsVisible(true);
            m_398->setIsEnable(false);
        }
        if (m_380) {
            m_380->setBaseColor(cocos2d::ccc3(255, 0, 0));
            m_380->changeString(GameScene::getText("UNIT_OMNI_EVOLVE_INSUFF_ZEL_KARMA"), false);
        }
        break;
    case 3:
        if (m_398) {
            m_398->setIsVisible(true);
            m_398->setIsEnable(false);
        }
        if (m_380) {
            m_380->setBaseColor(cocos2d::ccc3(255, 0, 0));
            m_380->changeString(GameScene::getText("UNIT_OMNI_EVOLVE_INSUFF_ZEL"), false);
        }
        break;
    case 2:
        if (m_398) {
            m_398->setIsVisible(true);
            m_398->setIsEnable(false);
        }
        if (m_380) {
            m_380->setBaseColor(cocos2d::ccc3(255, 0, 0));
            m_380->changeString(GameScene::getText("UNIT_OMNI_EVOLVE_INSUFF_KARMA"), false);
        }
        break;
    case 6:
        if (m_398) {
            m_398->setIsVisible(true);
            m_398->setIsEnable(false);
        }
        if (m_380) {
            m_380->setBaseColor(cocos2d::ccc3(255, 0, 0));
            m_380->changeString(GameScene::getText("UNIT_OMNI_EVOLVE_INSUFF_LV"), false);
        }
        break;
    }
}
