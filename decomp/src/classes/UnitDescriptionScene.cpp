// UnitDescriptionScene: functions in the order of the library
#include "UnitDescriptionScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeCgg.hpp"
#include "EdgeAnimeCgs.hpp"
#include "EdgeAnimeList.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "ParticleAnime.hpp"
#include "ParticleAnimeList.hpp"
#include "ScrlLayer.hpp"
#include "SoundPlayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "TextureLoader.hpp"
#include "TouchObject.hpp"
#include "UICacheList.hpp"
#include "UnitCommentMst.hpp"
#include "UnitCommentMstList.hpp"
#include "UnitDetailImageScene.hpp"
#include "UnitMst.hpp"
#include "UnitSkillLevelMst.hpp"
#include "UnitSkillLevelMstList.hpp"
#include "UnitSkillMst.hpp"
#include "UnitSkillMstList.hpp"
#include "UserDebugInfo.hpp"
#include "UserFontSetting.hpp"
#include "UserState.hpp"
#include "UserUnitDictionary.hpp"
#include "UserUnitDictionaryList.hpp"
using namespace cocos2d;

UnitDescriptionScene::UnitDescriptionScene() : GameScene("UnitDescriptionScene")
{
    m_358 = nullptr;
    m_360 = nullptr;
    m_368 = 0;
    m_36c = 0;
    m_370 = 0;
    m_36c = CommonUtils::getRandom(300, 420);
    m_388 = nullptr;
    m_3c0 = false;
    m_3c1 = false;
    m_3c4 = 0;
    m_3c8 = 0;
    m_350 = nullptr;
    m_358 = nullptr;
    m_3cc = -1;
    m_3d0 = cocos2d::CCPoint(160.0f, 275.0f);
    m_3f0 = cocos2d::CCPoint(220.0f, 260.0f);
    m_410 = cocos2d::CCPoint(85.0f, 260.0f);
    m_430 = cocos2d::CCRect(0.0f, 90.0f, 324.5f, 209.0f);
    m_490 = 0.0f;
    m_494 = 0.0f;
    m_498 = 0.0f;
    m_49c = 0.0f;
    m_3cc = -1;
    m_4a8 = 0.0f;
    m_4ac = 0;
    m_4b0 = 0;
    m_488 = false;
    m_338 = -1;
    m_4b4 = 0;
    m_4b8 = false;
}
void UnitDescriptionScene::setDefaultTimer()
{
    m_368 = 0;
    m_36c = CommonUtils::getRandom(300, 420);
}
UnitDescriptionScene::~UnitDescriptionScene()
{
    EdgeAnimeList::shared()->removeAllAnime();
    ParticleAnimeList::shared()->removeAllAnime();
}
void UnitDescriptionScene::initConnect() { m_170 &= 4294963199; }
void UnitDescriptionScene::downloadFiles()
{
    m_170 = (m_170 & ~0x200) | 0x2000;
    requestUnitFiles(m_340->getUnitID(), true, true, true, true);
}
void UnitDescriptionScene::loadFiles() { m_170 &= 4294950911; }
extern bool FUNC_DICT;
void UnitDescriptionScene::initialize()
{
    GameLayer::shared()->clear(0x18);
    SuperAnimList::shared()->removeAllAnime();
    ParticleAnimeList::shared()->removeAllAnime();
    GameLayer::shared()->clear(0x10);
    GameLayer::shared()->clear(0xd);
    m_4a8 = 0.0f;
    m_338 = 1;
    m_3c8 = 0;
    m_3cc = -1;
    m_4ac = 0;
    m_4b0 = 0;
    m_488 = false;
    m_4b8 = false;
    m_368 = 0;
    m_490 = 0.0f;
    m_494 = 0.0f;
    m_498 = 0.0f;
    m_49c = 0.0f;
    loadLayout("layout_menu_unit_desc.csv");
    TextureLoader::shared()->removeUnusedTextures();
    std::string sam = GameUtils::getUnitAnmSAM(m_340->getUnitID());
    if (CommonUtils::existsLocalFile(sam)) {
        if (m_358) {
            EdgeAnimeList::shared()->removeAnime(m_358);
        }
        m_358 = new EdgeAnime();
        std::string path = CommonUtils::getLocalPath(sam);
        m_358->initSam(15, path, 2);
        m_358->addCgs(1, 0, -1);
        m_358->addCgs(3, 2, 1);
        m_358->setScale(1.8f);
        EdgeAnimeList::shared()->addAnime(m_358);
    }
    setUnitAnime(1);
    if (m_358->m_168) {
        int mv = m_340->getAttackMoveType();
        if (m_3cc == 1) {
            mv = m_340->getSkillMoveType();
        }
        if (mv == 2) {
            m_358->modCgs(2, 1, -1);
        }
    }
    setUnitDesc();
    changeDictMode();
    if (FUNC_DICT) {
        LayoutCache* lc = m_208->getObject("detail_btn");
        float x = lc->getX();
        float y = lc->getY();
        SpriteButton::initForChangeSprite(0x14, x, y, 0x69,
            BaseScene::getTextureForResource("sub_square2_btn1.png"),
            BaseScene::getTextureForResource("sub_square2_btn_whole_display_label1.png"),
            BaseScene::getTextureForResource("sub_square2_btn2.png"),
            BaseScene::getTextureForResource("sub_square2_btn_whole_display_label2.png"));
        LayoutCache* ec = m_208->getObject("effect_btn");
        float ex = ec->getX();
        float ey = ec->getY();
        SpriteButton::initForChangeSprite(0x14, ex, ey, 0x6a,
            BaseScene::getTextureForResource("sub_square2_btn1.png"),
            BaseScene::getTextureForResource("sub_square2_btn_effect_label1.png"),
            BaseScene::getTextureForResource("sub_square2_btn2.png"),
            BaseScene::getTextureForResource("sub_square2_btn_effect_label2.png"));
        m_3c0 = false;
        setAnimeModeBtn(0, false);
        if (UserDebugInfo::shared()->isDebugMode()) {
            setPlayBtn(m_3c0);
        }
        if (UserDebugInfo::shared()->isDebugMode()) {
            setFrameAdvanceBtn(m_3c0);
            drawAnimeFrame(false);
        }
    }
    if (UserDebugInfo::shared()->isDebugMode()) {
        m_3a4 = false;
        m_3a0 = 0;
    }
}
void UnitDescriptionScene::setUnitAnime(int cgs)
{
    if (m_358) {
        EdgeAnimeList::shared()->removeAnime(m_358);
    }
    GameLayer::shared()->clear(15);
    m_358 = GameUtils::getUnitWaitAnime(15, m_340->getUnitID());
    m_358->setActiveCgs(cgs);
    m_358->setScale(UserState::shared()->getUnitScale());
    if (m_3c4 == 0) {
        m_358->setPosition(m_3d0.x, m_3d0.y);
    } else {
        m_358->setPosition(m_3f0.x, m_3f0.y);
    }
    EdgeAnimeList::shared()->addAnime(m_358);
}
int UnitDescriptionScene::getActionMoveType()
{
    int type = m_340->getAttackMoveType();
    if (m_3cc == 1) {
        return m_340->getSkillMoveType();
    }
    return type;
}
void UnitDescriptionScene::setUnitDesc()
{
    GameLayer::shared()->clear(0x14);
    GameLayer::shared()->clear(0x15);
    GameLayer::shared()->clear(0x16);
    {
        LayoutCache* layout = m_208->getObject("explanation_frame2");
        float x = layout->getX();
        float y = layout->getY();
        GameSprite* sprite = getCacheSprite("baseFrame", "");
        if (!sprite) {
            x = x - 1.0f + 1.0f;
            sprite = GameSprite::init(CommonUtils::getTextureForResource("unit_explanation_frame2.png"));
            sprite->setPosition(x, y);
            setCacheSprite("baseFrame", "", sprite);
        }
        GameLayer::shared()->reEntry(0x13, sprite);
    }
    {
        LayoutCache* layout = m_208->getObject("elem_icon");
        float x = layout->getX();
        float y = layout->getY();
        std::string name = "element" + CommonUtils::IntToString(m_340->getElement());
        GameSprite* sprite = getCacheSprite(name, "");
        if (!sprite) {
            y += 1.0f;
            x = x - 5.0f + 1.0f;
            sprite = GameSprite::init(BaseScene::getTextureForResource("attribute_mark_M.png"),
                                      CCRect((m_340->getElement() - 1) * 20, 0, 20, 20));
            sprite->setAnchorPoint(CCPoint(0, 1));
            sprite->setPosition(x, y);
            setCacheSprite(name, "", sprite);
        }
        GameLayer::shared()->reEntry(0x13, sprite);
    }
    {
        LayoutCache* layout = m_208->getObject("unit_name");
        float x = layout->getX();
        float y = layout->getY();
        float w = layout->getWidth();
        float h = layout->getHeight();
        int fontSize = layout->getFontSize();
        std::string name = m_340->getUnitName();
        std::string key = "unit_name";
        StringLabelList* list = getCacheStringLabelList(key, "");
        if (!list) {
            UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
            x = x - 5.0f + 1.0f;
            list = GraphicUtils::drawString(0x13, name.c_str(), x, y, w, h, ccc3(255, 255, 255), 4, fontSize, 1, false, true);
            UserFontSetting::shared()->resetFont();
            setCacheStringLabelList(key, "", list);
        }
        list->changeString(name, false);
        if (UserDebugInfo::shared()->isDebugMode()) {
            TouchObject::setTouchPoint(0x13, layout->getX(), layout->getY(), layout->getWidth(), layout->getHeight(), 0x64);
        }
    }
    {
        LayoutCache* layout = m_208->getObject("hp_val");
        float x = layout->getX();
        float y = layout->getY();
        float w = layout->getWidth();
        float h = layout->getHeight();
        int fontSize = layout->getFontSize();
        std::string value = CommonUtils::IntToString(m_340->getMinHp());
        std::string key = "unit_hp";
        StringLabelList* list = getCacheStringLabelList(key, "");
        if (!list) {
            y -= 0.5f;
            x += 1.0f;
            list = GraphicUtils::drawString(0x13, value.c_str(), x + 13.0f, y, w, h, ccc3(255, 255, 255), 6, fontSize);
            setCacheStringLabelList(key, "", list);
        }
        list->changeString(value, false);
    }
    {
        LayoutCache* layout = m_208->getObject("atk_val");
        float x = layout->getX();
        float y = layout->getY();
        float w = layout->getWidth();
        float h = layout->getHeight();
        int fontSize = layout->getFontSize();
        std::string value = CommonUtils::IntToString(m_340->getMinAtk());
        std::string key = "unit_atk";
        StringLabelList* list = getCacheStringLabelList(key, "");
        if (!list) {
            y -= 0.5f;
            x += 1.0f;
            list = GraphicUtils::drawString(0x13, value.c_str(), x + 13.0f, y, w, h, ccc3(255, 255, 255), 6, fontSize);
            setCacheStringLabelList(key, "", list);
        }
        list->changeString(value, false);
    }
    {
        LayoutCache* layout = m_208->getObject("def_val");
        float x = layout->getX();
        float y = layout->getY();
        float w = layout->getWidth();
        float h = layout->getHeight();
        int fontSize = layout->getFontSize();
        std::string value = CommonUtils::IntToString(m_340->getMinDef());
        std::string key = "unit_def";
        StringLabelList* list = getCacheStringLabelList(key, "");
        if (!list) {
            y -= 0.5f;
            x += 1.0f;
            list = GraphicUtils::drawString(0x13, value.c_str(), x, y, w, h, ccc3(255, 255, 255), 6, fontSize);
            setCacheStringLabelList(key, "", list);
        }
        list->changeString(value, false);
    }
    {
        LayoutCache* layout = m_208->getObject("hel_val");
        float x = layout->getX();
        float y = layout->getY();
        float w = layout->getWidth();
        float h = layout->getHeight();
        int fontSize = layout->getFontSize();
        std::string value = CommonUtils::IntToString(m_340->getMinHel());
        std::string key = "unit_hel";
        StringLabelList* list = getCacheStringLabelList(key, "");
        if (!list) {
            y -= 0.5f;
            x += 1.0f;
            list = GraphicUtils::drawString(0x13, value.c_str(), x, y, w, h, ccc3(255, 255, 255), 6, fontSize);
            setCacheStringLabelList(key, "", list);
        }
        list->changeString(value, false);
    }
    {
        LayoutCache* layout = m_208->getObject("desc_area");
        float x = layout->getX();
        float y = layout->getY();
        float w = layout->getWidth();
        float h = layout->getHeight();
        int fontSize = layout->getFontSize();
        std::string desc = "";
        UnitCommentMst* comment = (UnitCommentMst*)UnitCommentMstList::shared()->getObjectWithKey(m_340->getUnitID());
        if (comment) {
            desc = comment->getDescription();
        }
        UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
        h += 8.0f;
        std::string key = "unit_desc";
        StringLabelList* list = getCacheStringLabelList(key, "");
        if (!list) {
            x += 1.0f;
            float size = fontSize;
            list = GraphicUtils::drawString(0x15, desc.c_str(), x, y, w, h, ccc3(255, 255, 255), 1, size);
            setCacheStringLabelList(key, "", list);
        }
        list->changeString(desc, false);
        UserFontSetting::shared()->resetFont();
        float stringHeight = list->getStringHeight();
        ScrlLayer* layer = GameLayer::shared()->getLayer(0x15);
        if (h <= stringHeight) {
            LayoutCache* bar = m_208->getObject("scroll_bar");
            LayoutCache* area = m_208->getObject("scroll_area");
            LayoutCache* clip = m_208->getObject("clip_area");
            setScrollBar(0x15, 0x16, bar->getX(), bar->getY(), bar->getWidth(), bar->getHeight(), stringHeight - area->getHeight());
            layer->setClip(clip->getX(), clip->getY(), clip->getWidth(), clip->getHeight());
            layer->setScrlArea(area->getX(), area->getY(), area->getWidth(), area->getHeight());
        } else {
            layer->clearClip();
            removeScrollBar(0x15);
        }
    }
    {
        LayoutCache* layout = m_208->getObject("explanation_frame1");
        float x = layout->getX();
        float y = layout->getY();
        std::string name = "explanation_frame";
        GameSprite* sprite = getCacheSprite(name, "");
        if (!sprite) {
            sprite = GameSprite::init(CommonUtils::getTextureForResource("unit_explanation_frame1.png"));
            m_210->setSprite(name, "", sprite);
        }
        x = x - 1.0f + 1.0f;
        sprite->setPosition(x, y);
        GameLayer::shared()->reEntry(0x13, sprite);

        std::string icon = "unit_explanation_icon_other.png";
        if (m_340->getSex() == 1) {
            icon = "unit_explanation_icon_man.png";
        }
        if (m_340->getSex() == 2) {
            icon = "unit_explanation_icon_woman.png";
        }
        GameSprite* iconSprite = getCacheSprite(name, icon);
        if (!iconSprite) {
            iconSprite = GameSprite::init(BaseScene::getTextureForResource(icon.c_str()));
            setCacheSprite(name, icon, iconSprite);
        }
        iconSprite->setPosition(x + 172.0f, y + 25.0f);
        GameLayer::shared()->reEntry(0x13, 0x64, iconSprite);
    }
}
static inline void setLayer(int id, bool on)
{
    GameLayer::shared()->getLayer(id)->setActive(on);
    GameLayer::shared()->getLayer(id)->setVisible(on);
}
void UnitDescriptionScene::changeDictMode()
{
    m_368 = 0;
    switch (m_3c4) {
    case 0:
        if (!isSlideOutSubHeaderFlg()) {
            slideInSubHeader(-1.0f);
        }
        m_230 |= 2;
        if (!m_358) {
            setUnitAnime(1);
        }
        if (m_358->m_168) {
            m_358->modCgs(3, 2, 3);
            m_358->modCgs(4, 2, 4);
        }
        m_358->setActiveCgs(1);
        m_358->setPosition(m_3d0.x, m_3d0.y);
        setLayer(0x14, true);
        setLayer(0x15, true);
        setLayer(0x16, true);
        setLayer(0x17, true);
        setLayer(0x18, false);
        setLayer(0x19, false);
        GameLayer::shared()->clear(0xe);
        EdgeAnimeList::shared()->removeAnime(m_360);
        break;
    case 1:
        if (m_358->m_168) {
            m_358->modCgs(3, 2, 1);
            m_358->modCgs(4, 2, 1);
        }
        slideOutSubHeader();
        m_230 &= ~2;
        setBbDesc();
        m_358->setActiveCgs(1);
        m_358->setPosition(m_3f0.x, m_3f0.y);
        setEnemyAnime();
        setLayer(0x18, true);
        setLayer(0x19, true);
        setLayer(0x14, false);
        setLayer(0x15, false);
        setLayer(0x16, false);
        setLayer(0x17, false);
        break;
    }
}
void UnitDescriptionScene::setAnimeModeBtn(int mode, bool flag)
{
    LayoutCache* lc = m_208->getObject(std::string("motion_change_btn"));
    if (!UserDebugInfo::shared()->isDebugMode())
        lc = m_208->getObject(std::string("frame_advance_btn"));
    float x = lc->getX();
    float y = lc->getY();
    std::string key = "default";
    SpriteButton* btnDefault = getCacheSpriteButton(key, std::string());
    if (!btnDefault) {
        btnDefault = SpriteButton::initForChangeSprite(0x17, x, y, 0x6b,
            BaseScene::getTextureForResource(std::string("motion_default_btn_1.png")),
            BaseScene::getTextureForResource(std::string("motion_default_btn_2.png")));
        btnDefault->setZorder(10);
        setCacheSpriteButton(key, std::string(), btnDefault);
    }
    btnDefault->setTag(0x6b);
    key = "idle";
    SpriteButton* btnIdle = getCacheSpriteButton(key, std::string());
    if (!btnIdle) {
        btnIdle = SpriteButton::initForChangeSprite(0x17, x, y, 0x6c,
            BaseScene::getTextureForResource(std::string("motion_waiting_btn_1.png")),
            BaseScene::getTextureForResource(std::string("motion_waiting_btn_2.png")));
        btnIdle->setZorder(10);
        setCacheSpriteButton(key, std::string(), btnIdle);
    }
    btnIdle->setTag(0x6c);
    key = "attack";
    SpriteButton* btnAttack = getCacheSpriteButton(key, std::string());
    if (!btnAttack) {
        btnAttack = SpriteButton::initForChangeSprite(0x17, x, y, 0x6d,
            BaseScene::getTextureForResource(std::string("motion_attack_btn_1.png")),
            BaseScene::getTextureForResource(std::string("motion_attack_btn_2.png")));
        btnAttack->setZorder(10);
        setCacheSpriteButton(key, std::string(), btnAttack);
    }
    btnAttack->setTag(0x6d);
    switch (mode) {
    case 0: {
        btnDefault->setIsVisible(false);
        btnDefault->setTouchEnable(false);
        btnDefault->reorderChild(btnDefault, 10);
        btnIdle->setIsVisible(false);
        btnIdle->setTouchEnable(false);
        btnIdle->reorderChild(btnDefault, 10);
        btnAttack->setIsVisible(true);
        btnAttack->setTouchEnable(true);
        btnAttack->reorderChild(btnDefault, 11);
        btnDefault->setIsEnable(false);
        btnIdle->setIsEnable(false);
        btnAttack->setIsEnable(true);
        btnDefault->setTag(-1);
        btnIdle->setTag(-1);
    break;
    }
    case 1: {
        btnDefault->setIsVisible(true);
        btnDefault->setTouchEnable(true);
        btnDefault->reorderChild(btnDefault, 11);
        btnIdle->setIsVisible(false);
        btnIdle->setTouchEnable(false);
        btnIdle->reorderChild(btnDefault, 10);
        btnAttack->setIsVisible(false);
        btnAttack->setTouchEnable(false);
        btnAttack->reorderChild(btnDefault, 10);
        btnDefault->setIsEnable(true);
        btnIdle->setIsEnable(false);
        btnAttack->setIsEnable(false);
        btnIdle->setTag(-1);
        btnAttack->setTag(-1);
    break;
    }
    case 2: {
        btnDefault->setIsVisible(false);
        btnDefault->setTouchEnable(false);
        btnDefault->reorderChild(btnDefault, 10);
        btnIdle->setIsVisible(true);
        btnIdle->setTouchEnable(true);
        btnIdle->reorderChild(btnDefault, 11);
        btnAttack->setIsVisible(false);
        btnAttack->setTouchEnable(false);
        btnAttack->reorderChild(btnDefault, 10);
        btnDefault->setIsEnable(false);
        btnIdle->setIsEnable(true);
        btnAttack->setIsEnable(false);
        btnDefault->setTag(-1);
        btnAttack->setTag(-1);
    break;
    }
    }
    if (flag) {
        btnDefault->setIsEnable(false);
        btnIdle->setIsEnable(false);
        btnAttack->setIsEnable(false);
        btnDefault->setTag(-1);
        btnIdle->setTag(-1);
        btnAttack->setTag(-1);
    }
    if (UserDebugInfo::shared()->isDebugMode()) {
        LayoutCache* base = m_208->getObject(std::string("motion_base"));
        float bx = base->getX();
        float by = base->getY();
        GameSprite* anime = getCacheSprite(std::string("animeBtnBase"), std::string());
        if (!anime) {
            anime = GameSprite::init(CommonUtils::getTextureForResource(std::string("motion_btn_base.png")));
            GameLayer::shared()->addChild(0x17, 5, anime);
            anime->setPosition(bx, by);
            setCacheSprite(std::string("animeBtnBase"), std::string(), anime);
        }
    }
}
void UnitDescriptionScene::setPlayBtn(bool b)
{
    LayoutCache* lc = m_208->getObject("stop_btn");
    float x = lc->getX();
    float y = lc->getY();
    std::string key = "stop";
    std::string text = "停止";
    SpriteButton* stopBtn = getCacheSpriteButton(key, "");
    if (!stopBtn) {
        stopBtn = SpriteButton::initForChangeSprite(0x17, x, y, 0x6f,
            getTextureForResource("motion_halt_btn_1.png"),
            getTextureForResource("motion_halt_btn_2.png"));
        stopBtn->setZorder(10);
        setCacheSpriteButton(key, "", stopBtn);
    }
    stopBtn->setTag(0x6f);
    key = "play";
    text = "再生";
    SpriteButton* playBtn = getCacheSpriteButton(key, "");
    if (!playBtn) {
        playBtn = SpriteButton::initForChangeSprite(0x17, x, y, 0x70,
            getTextureForResource("motion_start_btn_1.png"),
            getTextureForResource("motion_start_btn_2.png"));
        playBtn->setZorder(10);
        setCacheSpriteButton(key, "", playBtn);
    }
    playBtn->setTag(0x70);
    if (b) {
        stopBtn->setIsVisible(false);
        stopBtn->setIsEnable(false);
        stopBtn->setTouchEnable(false);
        stopBtn->setTag(-1);
        playBtn->setIsVisible(true);
        playBtn->setIsEnable(true);
        playBtn->setTouchEnable(true);
    } else {
        stopBtn->setIsVisible(true);
        stopBtn->setIsEnable(true);
        stopBtn->setTouchEnable(true);
        playBtn->setIsVisible(false);
        playBtn->setIsEnable(false);
        playBtn->setTouchEnable(false);
        playBtn->setTag(-1);
    }
}
void UnitDescriptionScene::setFrameAdvanceBtn(bool flag)
{
    LayoutCache* lc = m_208->getObject("frame_advance_btn");
    float x = lc->getX();
    float y = lc->getY();
    std::string key = "advanceFrame";
    SpriteButton* btn = getCacheSpriteButton(key, std::string());
    if (!btn) {
        {
            std::string tex1Name = "motion_single_frame_btn_1.png";
            cocos2d::CCTexture2D* tex1 = getTextureForResource(tex1Name);
            std::string tex2Name = "motion_single_frame_btn_2.png";
            cocos2d::CCTexture2D* tex2 = getTextureForResource(tex2Name);
            btn = SpriteButton::initForChangeSprite(23, x, y, 113, tex1, tex2);
        }
        btn->setZorder(10);
        setCacheSpriteButton(key, std::string(), btn);
    }
    if (flag) {
        btn->setTag(0x71);
        btn->setIsVisible(true);
        btn->setIsEnable(true);
        btn->setTouchEnable(true);
    } else {
        btn->setIsVisible(false);
        btn->setIsEnable(false);
        btn->setTouchEnable(false);
        btn->setTag(-1);
    }
}
void UnitDescriptionScene::drawAnimeFrame(bool visible)
{
    if (m_358) {
        LayoutCache* lc = m_208->getObject("frame_num");
        float x = lc->getX();
        float y = lc->getY();
        float h = lc->getHeight();
        int fs = lc->getFontSize();
        std::string key = "animeFrame";
        std::string label = "";
        if (m_358->m_168) {
            label = CommonUtils::IntToString(m_358->getCurFrame() - m_358->getFirstFrameNumOfCurLabel());
            label += " / ";
            label += CommonUtils::IntToString(m_358->getLastFrameNumOfCurLabel() - m_358->getFirstFrameNumOfCurLabel());
        } else {
            label = CommonUtils::IntToString(m_358->getAnimeIndex());
            label += " / ";
            label += CommonUtils::IntToString(m_358->getActiveCgs()->getFrameCount());
        }
        StringLabelList* lbl = getCacheStringLabelList(key, std::string());
        if (!lbl) {
            float size = fs * 1.2;
            lbl = GraphicUtils::drawString(20, label, x, y + h * 0.5f, cocos2d::ccc3(255, 255, 255), 4, size);
            setCacheStringLabelList(key, std::string(), lbl);
        }
        lbl->setIsVisible(visible);
    }
}
void UnitDescriptionScene::setLayoutControl(LayoutControl* lc)
{
    std::string id = lc->getCustomID();
    float off = GameLayer::getOffsetY();
    if (off != 0.0f) {
        std::string k = lc->getCustomID();
        if (k.compare("explanation_frame2") == 0) lc->setY(lc->getY() - off);
        if (k.compare("explanation_frame1") == 0) lc->setY(lc->getY() - off);
        if (k.compare("elem_icon") == 0) lc->setY(lc->getY() - off);
        if (k.compare("unit_name") == 0) lc->setY(lc->getY() - off);
        if (k.compare("hp_cap") == 0) lc->setY(lc->getY() - off);
        if (k.compare("hp_val") == 0) lc->setY(lc->getY() - off);
        if (k.compare("atk_val") == 0) lc->setY(lc->getY() - off);
        if (k.compare("def_val") == 0) lc->setY(lc->getY() - off);
        if (k.compare("hel_val") == 0) lc->setY(lc->getY() - off);
        if (k.compare("atk_cap") == 0) lc->setY(lc->getY() - off);
        if (k.compare("def_cap") == 0) lc->setY(lc->getY() - off);
        if (k.compare("hel_cap") == 0) lc->setY(lc->getY() - off);
        if (k.compare("desc_area") == 0) lc->setY(lc->getY() - off);
        if (k.compare("clip_area") == 0) lc->setY(lc->getY() - off);
        if (k.compare("scroll_area") == 0) lc->setY(lc->getY() - off);
        if (k.compare("scroll_bar") == 0) lc->setY(lc->getY() - off);
        if (k.compare("detail_btn") == 0) lc->setY(lc->getY() + off * 0.5f);
        if (k.compare("effect_btn") == 0) lc->setY(lc->getY() + off * 0.5f);
    }
    m_208->addObject(lc);
    float x = lc->getX();
    float y = lc->getY();
    if (id == "coliseum_base") {
        std::string key("base");
        GameSprite* spr = getCacheSprite(key, std::string());
        if (!spr) {
            std::string tex("coliseum_base.jpg");
            spr = GameSprite::init(CommonUtils::getTextureForResource(tex));
            spr->setPosition(x, y);
            GameLayer::shared()->addChild(12, spr);
            setCacheSprite(key, std::string(), spr);
        }
    }
}
void UnitDescriptionScene::setParams(cocos2d::CCMutableArray<UnitMst*>* list, UnitMst* unit)
{
    m_3a8 = list;
    m_340 = unit;
}
void UnitDescriptionScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    slideInHeader(0.0f);
    if (m_170 & 1)
        changeDictMode();
    setHeaderMenu(false);
    if (!(m_170 & 1)) {
        GameLayer::shared()->setVisible(0x41, false);
        GameLayer::shared()->getLayer(2)->setVisible(false);
        GameLayer::shared()->getLayer(3)->setVisible(false);
        GameLayer::shared()->getLayer(4)->setVisible(false);
        GameLayer::shared()->getLayer(5)->setVisible(false);
        GameLayer::shared()->getLayer(6)->setVisible(false);
        GameLayer::shared()->getLayer(7)->setVisible(false);
        GameLayer::shared()->getLayer(8)->setVisible(false);
        GameLayer::shared()->getLayer(9)->setVisible(false);
        GameLayer::shared()->getLayer(10)->setVisible(false);
        GameLayer::shared()->getLayer(11)->setVisible(false);
    }
}
void UnitDescriptionScene::onSceneInvisible()
{
    GameScene::onSceneInvisible();
    GameLayer::shared()->clear(0xc);
    GameLayer::shared()->clear(0xd);
    GameLayer::shared()->clear(0xe);
    GameLayer::shared()->clear(0xf);
    GameLayer::shared()->clear(0x10);
    GameLayer::shared()->clear(0x11);
    GameLayer::shared()->clear(0x12);
    GameLayer::shared()->clear(0x13);
    GameLayer::shared()->clear(0x14);
    GameLayer::shared()->clear(0x15);
    GameLayer::shared()->clear(0x16);
    GameLayer::shared()->clear(0x17);
    GameLayer::shared()->clear(0x18);
    GameLayer::shared()->clear(0x19);
    GameLayer::shared()->setVisible(0x41, true);
    GameLayer::shared()->getLayer(2)->setVisible(true);
    GameLayer::shared()->getLayer(3)->setVisible(true);
    GameLayer::shared()->getLayer(4)->setVisible(true);
    GameLayer::shared()->getLayer(5)->setVisible(true);
    GameLayer::shared()->getLayer(6)->setVisible(true);
    GameLayer::shared()->getLayer(7)->setVisible(true);
    GameLayer::shared()->getLayer(8)->setVisible(true);
    GameLayer::shared()->getLayer(9)->setVisible(true);
    GameLayer::shared()->getLayer(0xa)->setVisible(true);
    GameLayer::shared()->getLayer(0xb)->setVisible(true);
}
void UnitDescriptionScene::initSubHeader()
{
    setSubHeader(getText("UNIT_DESCRIPTION"));
}
void UnitDescriptionScene::updateEvent()
{
    bool active = m_358->m_168 != nullptr;
    if (!active)
        active = m_358->getActiveCgs() != nullptr;
    if (!active)
        setUnitAnime(1);

    if (m_3c4 != 0) {
        if (m_3cc == -1)
            updatePlayEffectBtn(true);
        if (m_4b8) {
            m_358->pauseAnime();
            return;
        }
        if (m_488) {
            m_49c += m_4a4 * 4.9f;
            float ny = m_49c;
            float nx = m_498;
            nx += m_358->getAnimeX();
            float yy = m_358->getAnimeY();
            m_358->setPosition(nx, ny + yy);
            m_48c = m_48c - 1;
            if (m_48c <= 0) {
                m_358->setPosition(m_490, m_494);
                m_488 = false;
            }
        }
        if (m_338 == 1)
            m_358->setPosition(m_3f0.x, m_3f0.y);
        if (m_338 == 3)
            loopMove();
        if (m_338 == 4)
            loopAction();
        if (m_338 == 5 && !m_488)
            m_338 = 6;
        if (m_338 == 6) {
            m_338 = 7;
            m_358->setActiveCgs(1);
            m_3cc = -1;
        }
        return;
    }

    if (m_3c0) {
        EdgeAnimeList::shared()->pauseAnime();
        if (m_3c1) {
            m_3c1 = false;
            m_358->setAnimeCounter(999999);
            m_358->action();
        }
    }
    switch (m_3c8) {
    case 0:
        if (!m_3c0) {
            m_368 = m_368 + 1;
            if (m_368 >= m_36c) {
                m_358->setActiveCgs(3);
                m_368 = 0;
                m_36c = CommonUtils::getRandom(300, 420);
            }
        }
        break;
    case 2:
        if (m_358->getActiveCgsID() != 3)
            m_358->setActiveCgs(3);
        break;
    case 1:
        if (m_358->getActiveCgsID() != 1)
            m_358->setActiveCgs(1);
        break;
    }
    if (m_3c0) {
        if (UserDebugInfo::shared()->isDebugMode())
            updateAnimeFrame();
    }
    if (m_4b4 > 0) {
        m_4b4--;
        if (m_4b4 == 0) {
            setAnimeModeBtn(m_3c8, m_3c0);
            if (UserDebugInfo::shared()->isDebugMode())
                setPlayBtn(m_3c0);
        }
    }
}
void UnitDescriptionScene::changeAnime(int a0) { m_358->setActiveCgs(a0); }
void UnitDescriptionScene::updateAnimeFrame()
{
    if (m_358) {
        std::string key = "animeFrame";
        std::string text = "";
        if (m_358->m_168) {
            int cur = m_358->getCurFrame();
            int first = m_358->getFirstFrameNumOfCurLabel();
            text = CommonUtils::IntToString(cur - first);
            text += " / ";
            text += CommonUtils::IntToString(m_358->getLastFrameNumOfCurLabel() - m_358->getFirstFrameNumOfCurLabel());
        } else {
            text = CommonUtils::IntToString(m_358->getAnimeIndex() + 1);
            text += " / ";
            text += CommonUtils::IntToString(m_358->getActiveCgs()->getFrameCount());
        }
        StringLabelList* list = getCacheStringLabelList(key, std::string());
        if (list)
            list->changeString(text, false);
    }
}
void UnitDescriptionScene::updatePlayEffectBtn(bool b)
{
    {
        std::string key = "backBtnKey";
        GameSprite* s = getCacheSprite(key, std::string());
        if (!s) return;
        if (b) {
            s->setTag(0x72);
            s->setVisible(true);
        } else {
            s->setTag(-1);
            s->setVisible(false);
        }
    }
    {
        std::string key = "attackBtnKey";
        GameSprite* s = getCacheSprite(key, std::string());
        if (!s) return;
        s->setTag(b ? 0x73 : -1);
    }
    {
        std::string key = "attackBtnMaskKey";
        GameSprite* s = getCacheSprite(key, std::string());
        if (!s) return;
        if (b) s->setVisible(false); else s->setVisible(true);
    }
    std::string skillId = m_340->getSkillID();
    std::string extraId = m_340->getExtraSkillID();
    std::string ultId = m_340->getUltimateSkillID();
    UnitSkillMst* skill = nullptr;
    if (!skillId.empty()) skill = UnitSkillMstList::shared()->getObject(m_340->getSkillID());
    UnitSkillMst* extra = nullptr;
    if (!extraId.empty()) extra = UnitSkillMstList::shared()->getObject(m_340->getExtraSkillID());
    UnitSkillMst* ult = nullptr;
    if (!ultId.empty()) ult = UnitSkillMstList::shared()->getObject(m_340->getUltimateSkillID());
    if (skill) {
        {
            std::string key = "bbBtnKey";
            GameSprite* s = getCacheSprite(key, std::string());
            if (!s) return;
            s->setTag(b ? 0x74 : -1);
        }
        {
            std::string key = "bbBtnMaskKey";
            GameSprite* s = getCacheSprite(key, std::string());
            if (!s) return;
            if (b) s->setVisible(false); else s->setVisible(true);
        }
    }
    if (extra) {
        {
            std::string key = "sbbBtnKey";
            GameSprite* s = getCacheSprite(key, std::string());
            if (!s) return;
            s->setTag(b ? 0x75 : -1);
        }
        {
            std::string key = "sbbBtnMaskKey";
            GameSprite* s = getCacheSprite(key, std::string());
            if (!s) return;
            if (b) s->setVisible(false); else s->setVisible(true);
        }
    }
    if (ult) {
        {
            std::string key = "ubbBtnKey";
            GameSprite* s = getCacheSprite(key, std::string());
            if (!s) return;
            s->setTag(b ? 0x76 : -1);
        }
        {
            std::string key = "ubbBtnMaskKey";
            GameSprite* s = getCacheSprite(key, std::string());
            if (!s) return;
            if (b) s->setVisible(false); else s->setVisible(true);
        }
    }
}
void UnitDescriptionScene::movePosition(float x, float y)
{
    float px = m_358->getAnimeX() + x;
    float py = m_358->getAnimeY() + y;
    m_358->setPosition(px, py);
}
void UnitDescriptionScene::loopMove()
{
    if (m_3cc == 2) {
        m_488 = false;
        m_4ac = 0;
    } else {
        int t = m_340->getAttackMoveType();
        if (m_3cc == 1) t = m_340->getSkillMoveType();
        if (t == 2 && m_358->getIsVisible()) {
            if (!m_358->isEnd()) return;
            m_4ac = (int)getAttackMoveSpeed();
            m_358->setIsVisible(false);
            m_358->setPosition(m_490, m_494);
        }
    }
    if (m_488) return;
    int v = m_4ac - 1;
    if (v >= 0) {
        m_4ac = v;
    } else {
        m_358->setIsVisible(true);
        if (m_338 != 4) {
            m_338 = 4;
            initAction();
            if (m_338 == 5) initBack();
            if (m_338 == 1) m_358->setActiveCgs(1);
            if (m_338 == 7) {
                m_358->setActiveCgs(1);
                m_3cc = -1;
            }
        }
    }
}
void UnitDescriptionScene::loopAction()
{
    int* p;
    do {
        if (m_358->getActiveCgsID() == 3 || m_358->getActiveCgsID() == 4) {
            p = &m_4b0;
            if (*p < 501) break;
        } else {
            p = &m_4b0;
        }
        changeState(5);
        *p = 0;
    } while (0);
    (*p)++;
}
void UnitDescriptionScene::loopBack()
{
    if (!m_488) {
        if (m_338 != 6) m_338 = 6;
    }
}
void UnitDescriptionScene::changeState(int s)
{
    if (m_338 == s) return;
    m_338 = s;
    if (s == 3) initMove();
    if (m_338 == 4) initAction();
    if (m_338 == 5) initBack();
    if (m_338 == 1) m_358->setActiveCgs(1);
    if (m_338 == 7) {
        m_358->setActiveCgs(1);
        m_3cc = -1;
    }
}
void UnitDescriptionScene::setEnemyAnime()
{
    GameLayer::shared()->clear(0xe);
    EdgeAnimeList::shared()->removeAnime(m_360);
    m_360 = (EdgeAnime*)getScarecrowAnime(0xe);
    m_360->setActiveCgs(1);
    EdgeAnime* a = m_360;
    a->setScale(UserState::shared()->getUnitScale());
    float px = m_410.x;
    float py = m_410.y;
    m_360->setPosition(px, py);
    m_360->setIsFlipX(true);
    EdgeAnimeList::shared()->addAnime(m_360);
}
long long UnitDescriptionScene::getScarecrowAnime(int id)
{
    cocos2d::CCTexture2D* tex = CommonUtils::getTextureForResource("unit_anime_00000.png");
    EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath("unit_cgg_00000.csv"));
    EdgeAnime* anime = new EdgeAnime();
    anime->init(id, tex, cgg, true);
    EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath("unit_idle_cgs_00000.csv"));
    anime->addCgs(1, cgs, 0);
    anime->setActiveCgs(1);
    anime->setScale(UserState::shared()->getUnitScale());
    return (long long)anime;
}
bool UnitDescriptionScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    GameScene::touchBegan(t, e);
    if (!m_4b8) {
        bool hit = GameUtils::isTouchRect(t, m_208->getObject("change_unit_area"));
        if (hit) {
            m_370 = GameUtils::getTouchPoint(t).x;
            m_398 = 0;
        }
        if (isTouchObject(0x69, t)) {
            playOkSe();
            m_178 |= 4;
            UnitDetailImageScene* s = new UnitDetailImageScene();
            s->setParam(m_340, true, 25);
            pushScene(s, false);
        } else if (isTouchObject(0x6a, t)) {
            playOkSe();
            m_3c4 = 1;
            changeDictMode();
        } else {
            bool done = false;
            if (m_4b4 <= 0) {
                if (isTouchObject(0x6d, t)) {
                    playOkSe();
                    m_3c8 = 2;
                    m_358->setActiveCgs(3);
                    m_4b4 = 11;
                    done = true;
                } else if (isTouchObject(0x6b, t)) {
                    playOkSe();
                    m_3c8 = 0;
                    m_358->setActiveCgs(1);
                    m_4b4 = 11;
                    done = true;
                } else if (isTouchObject(0x6c, t)) {
                    playOkSe();
                    m_3c8 = 1;
                    m_358->setActiveCgs(1);
                    m_4b4 = 11;
                    done = true;
                }
            }
            if (!done) {
                if (isTouchObject(0x6f, t)) {
                    playOkSe();
                    EdgeAnimeList::shared()->pauseAnime();
                    m_3c0 = true;
                    setAnimeModeBtn(m_3c8, true);
                    if (UserDebugInfo::shared()->isDebugMode()) {
                        setFrameAdvanceBtn(m_3c0);
                        drawAnimeFrame(m_3c0);
                    }
                    m_4b4 = 11;
                } else if (isTouchObject(0x70, t)) {
                    playOkSe();
                    EdgeAnimeList::shared()->resumeAnime();
                    m_3c0 = false;
                    setAnimeModeBtn(m_3c8, false);
                    if (UserDebugInfo::shared()->isDebugMode()) {
                        setFrameAdvanceBtn(m_3c0);
                        drawAnimeFrame(m_3c0);
                    }
                    m_4b4 = 11;
                } else if (isTouchObject(0x71, t)) {
                    playOkSe();
                    m_3c1 = true;
                } else if (isTouchObject(0x73, t)) {
                    playOkSe();
                    SuperAnimList::shared()->removeAllAnime();
                    ParticleAnimeList::shared()->removeAllAnime();
                    updatePlayEffectBtn(false);
                    m_350 = nullptr;
                    m_3cc = 0;
                    changeState(3);
                } else if (isTouchObject(0x74, t)) {
                    playOkSe();
                    SuperAnimList::shared()->removeAllAnime();
                    ParticleAnimeList::shared()->removeAllAnime();
                    updatePlayEffectBtn(false);
                    UnitSkillMst* sk = UnitSkillMstList::shared()->getObject(m_340->getSkillID());
                    m_350 = sk;
                    setSkillCutIn();
                    m_3cc = 1;
                    changeState(3);
                } else if (isTouchObject(0x75, t)) {
                    playOkSe();
                    SuperAnimList::shared()->removeAllAnime();
                    ParticleAnimeList::shared()->removeAllAnime();
                    updatePlayEffectBtn(false);
                    UnitSkillMst* sk = UnitSkillMstList::shared()->getObject(m_340->getExtraSkillID());
                    m_350 = sk;
                    setSkillCutIn();
                    m_3cc = 1;
                    changeState(3);
                } else if (isTouchObject(0x76, t)) {
                    playOkSe();
                    SuperAnimList::shared()->removeAllAnime();
                    ParticleAnimeList::shared()->removeAllAnime();
                    updatePlayEffectBtn(false);
                    UnitSkillMst* sk = UnitSkillMstList::shared()->getObject(m_340->getUltimateSkillID());
                    m_350 = sk;
                    setSkillCutIn();
                    m_3cc = 1;
                    changeState(3);
                } else if (isTouchObject(-0x7d0, t)) {
                    playCancelSe();
                    UserUnitDictionaryList::shared()->unitImgTypeSave();
                    m_178 |= 4;
                    popScene();
                } else if (isTouchObject(0x72, t)) {
                    playCancelSe();
                    SuperAnimList::shared()->removeAllAnime();
                    ParticleAnimeList::shared()->removeAllAnime();
                    m_3c4 = 0;
                    changeDictMode();
                }
            }
        }
    }
    return true;
}
void UnitDescriptionScene::setActionType(int a0) { m_3cc = a0; }
void UnitDescriptionScene::setSkillCutIn()
{
    EdgeAnimeList::shared()->pauseAnime();
    GameLayer::shared()->pauseNodeActions();
    ParticleAnimeList::shared()->pause();
    SuperAnimList::shared()->pause();
    m_4b8 = true;
    std::string unitId = m_340->getUnitID();
    GameScene::setMask("", 0x11, 0.0f, GameLayer::getOffsetY(), BaseScene::getScreenWidth(), BaseScene::getScreenHeight(), cocos2d::_ccColor3B(), 0);
    slideOutSubHeader();
    {
        cocos2d::CCRect rect = m_430;
        std::string plist = "eff_page_504.plist";
        m_3b8 = ParticleAnime::create(CommonUtils::getLocalPath(plist));
        m_3b8->setLayerID(0x11);
        m_3b8->setZorder(0);
        m_3b8->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        m_3b8->setPosition(0.0f, rect.size.height * 0.5f + 75.0f);
        ParticleAnimeList::shared()->addAnime(m_3b8);
    }

    UserUnitDictionary* dict = UserUnitDictionaryList::shared()->getObjectWithUnitID(m_340->getUnitID());
    int imgType = 0;
    if (dict) imgType = dict->getUnitImgType();
    {
        std::string cutin = GameUtils::getUnitCutinImage(unitId, imgType);
        std::string buf(m_340->getSkillCutinImgPos(imgType).c_str());
        const char* sep = ",";
        float fa = CommonUtils::StrToFloat(strtok(&buf[0], sep)) * 0.5f;
        float fb = 0.0f;
        fb += CommonUtils::StrToFloat(strtok(NULL, sep)) * 0.5f;
        float fc = CommonUtils::StrToFloat(strtok(NULL, sep)) * 0.5f;
        float fd = CommonUtils::StrToFloat(strtok(NULL, sep)) * 0.5f;
        GameSprite* sprite = GameSprite::init(BaseScene::getTextureForLocal(cutin));
        sprite->setSize(fc, fd);
        sprite->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
        GameLayer::shared()->addChild(0x11, 1, sprite);
        float sw = BaseScene::getScreenWidth();
        float nw = -sprite->getWidth();
        fb += 75.0f;
        sprite->setPosition(sw, fb);
        cocos2d::CCMoveTo* mv = cocos2d::CCMoveTo::create(0.2f, cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(fa, fb)));
        cocos2d::CCEaseIn* e1 = cocos2d::CCEaseIn::create(mv, 1.5f);
        cocos2d::CCMoveBy* mb = cocos2d::CCMoveBy::create(1.0f, cocos2d::CCPoint(-32.0f, 0.0f));
        cocos2d::CCMoveTo* mv2 = cocos2d::CCMoveTo::create(0.2f, cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(nw, fb)));
        cocos2d::CCEaseIn* e2 = cocos2d::CCEaseIn::create(mv2, 1.5f);
        cocos2d::CCCallFunc* cf = cocos2d::CCCallFunc::create(this, (cocos2d::SEL_CallFunc)(&UnitDescriptionScene::skillCutinExit));
        sprite->runAction(cocos2d::CCSequence::create(e1, mb, e2, cf, NULL));
    }
    {
        std::string key = "BraveBurst";
        if (m_340->getExtraSkillID() == m_350->getSkillID()) key = "Super" + key;
        if (m_340->getUltimateSkillID() == m_350->getSkillID()) key = "Ultimate" + key;
        SuperAnimEx* sa = SuperAnimList::shared()->addAnime(0x12, CommonUtils::getLocalPath(key + "Cutin.sam"), 128.0f, 253.0f, CommonUtils::getLocalPath(key + "CutinAdd.sam"));
        sa->setAutoRemoveFlg(true);
    }
    {
        std::string name = m_350->getSkillName();
        float tw = GameUtils::getStringWidth(name, 0x12);
        m_3b0 = GraphicUtils::drawString(0x12, name, -(tw + 64.0f), 243.0f, cocos2d::ccc3(255, 255, 255), 1, 0x12);
        m_3b0->setZorder(10);
        cocos2d::CCMoveTo* mv3 = cocos2d::CCMoveTo::create(0.2f, cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(8.0f, 243.0f)));
        cocos2d::CCDelayTime* dt = cocos2d::CCDelayTime::create(1.0f);
        cocos2d::CCFadeOut* fo = cocos2d::CCFadeOut::create(0.1f);
        cocos2d::CCFiniteTimeAction* seq2 = cocos2d::CCSequence::create(mv3, dt, fo, NULL);
        m_3b0->runStringAction(seq2);
    }
    SoundPlayer::shared()->playLocalSe("bf233_se_skill_action.mp3");
}
void UnitDescriptionScene::touchMoved(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) {  }
void UnitDescriptionScene::touchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* ev)
{
    GameScene::touchEnded(touch, ev);
    auto loc = touch->getLocationInView();
    m_370 = 0;
    m_3a4 = false;
    m_3a0 = 0;
}
bool UnitDescriptionScene::touchBackPressed()
{
    std::string key = "backBtnKey";
    GameSprite* s = getCacheSprite(key, "");
    if (!s || s->isVisible()) {
        if (m_3c4 == 0) {
            playCancelSe();
            UserUnitDictionaryList::shared()->unitImgTypeSave();
            m_178 |= 4;
            popScene();
        } else if (m_3c4 == 1) {
            playCancelSe();
            m_3c4 = 0;
            changeDictMode();
        }
    }
    return true;
}
BaseScene* UnitDescriptionScene::pause()
{
    EdgeAnimeList::shared()->pauseAnime();
    GameLayer::shared()->pauseNodeActions();
    ParticleAnimeList::shared()->pause();
    return SuperAnimList::shared()->pause();
}
void UnitDescriptionScene::skillCutinExit()
{
    EdgeAnimeList::shared()->resumeAnime();
    GameLayer::shared()->resumeNodeActions();
    ParticleAnimeList::shared()->resume();
    SuperAnimList::shared()->resume();
    m_4b8 = false;
    m_3b0->removeLayer();
    GameLayer::shared()->removeChild(m_3b0);
    ParticleAnimeList::shared()->removeAnime(m_3b8);
    GameLayer::shared()->clear(0x11);
}
void UnitDescriptionScene::resume() {
  EdgeAnimeList::shared()->resumeAnime();
  GameLayer::shared()->resumeNodeActions();
  ParticleAnimeList::shared()->resume();
  SuperAnimList::shared()->resume();
}
void UnitDescriptionScene::setBbDesc()
{
    if (m_340 == NULL) return;
    GameLayer::shared()->clear(0x18);
    {
        LayoutCache* btn = m_208->getObject("back_btn");
        std::string key = "backBtnKey";
        GameSprite* sprite = getCacheSprite(key, "");
        if (!sprite) {
            sprite = GameSprite::init(CommonUtils::getTextureForResource("back_btn1.png"));
            sprite->setPosition(btn->getX(), btn->getY() + GameLayer::getOffsetY());
            sprite->setTag(0x72);
            setCacheSprite(key, "", sprite);
        }
        GameLayer::shared()->addChild(0x18, 0xa, sprite);
    }
    std::string batchKey = "bb_frame_batch";
    CCSpriteBatchNode* batch = getCacheBatchNode(batchKey, "");
    if (!batch) {
        batch = CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource("list_frame4.png"), 0x1d);
        setCacheBatchNode(batchKey, "", batch);
    }
    GameLayer::shared()->reEntry(0x18, 0xa, batch);
    {
        LayoutCache* frame = m_208->getObject("attack_frame");
        float x = frame->getX();
        float y = frame->getY() - GameLayer::getOffsetY();
        {
            std::string key = "attack_frame";
            std::string name = "attack_desc_frame";
            GameSprite* sprite = getCacheSprite(key, name);
            if (!sprite) {
                sprite = GameSprite::init(batch->getTexture());
                batch->addChild(sprite);
                sprite->setPosition(x, y);
                setCacheSprite(key, name, sprite);
            }
        }
        {
            std::string key = "attack_label";
            std::string text = getText("ATTACK_NORMAL");
            StringLabelList* label = getCacheStringLabelList(key, "");
            if (!label) {
                UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
                label = GraphicUtils::drawString(0x18, text.c_str(), x + 20.0f, y + 5.0f, ccc3(255, 255, 255), 1, 0xe);
                label->setAnchorPoint(CCPoint(0, 1));
                UserFontSetting::shared()->resetFont();
                setCacheStringLabelList(key, "", label);
            }
            label->setZorder(10);
            label->changeString(text, false);
        }
        LayoutCache* btn = m_208->getObject("attack_btn");
        {
            std::string key = "attackBtnKey";
            GameSprite* sprite = getCacheSprite(key, "");
            if (!sprite) {
                sprite = GameSprite::init(CommonUtils::getTextureForResource("effect_preview_btn_1.png"));
                sprite->setPosition(btn->getX(), btn->getY() - GameLayer::getOffsetY());
                sprite->setTag(0x73);
                setCacheSprite(key, "", sprite);
            }
            GameLayer::shared()->addChild(0x18, 0xa, sprite);
        }
        {
            std::string key = "attackBtnMaskKey";
            GameSprite* sprite = getCacheSprite(key, "");
            if (!sprite) {
                sprite = GameSprite::init(CommonUtils::getTextureForResource("effect_preview_btn_gray.png"));
                sprite->setPosition(btn->getX(), btn->getY() - GameLayer::getOffsetY());
                sprite->setOpacity(0x70);
                sprite->setVisible(false);
                setCacheSprite(key, "", sprite);
            }
            GameLayer::shared()->addChild(0x18, 0xb, sprite);
        }
    }
    std::string skillId = m_340->getSkillID();
    std::string extraId = m_340->getExtraSkillID();
    std::string ultId = m_340->getUltimateSkillID();
    UnitSkillMst* bb = NULL;
    if (skillId.length() > 0) bb = UnitSkillMstList::shared()->getObject(m_340->getSkillID());
    UnitSkillMst* sbb = NULL;
    if (extraId.length() > 0) sbb = UnitSkillMstList::shared()->getObject(m_340->getExtraSkillID());
    UnitSkillMst* ubb = NULL;
    if (ultId.length() > 0) ubb = UnitSkillMstList::shared()->getObject(m_340->getUltimateSkillID());
    {
        LayoutCache* frame = m_208->getObject("bb_frame");
        float x = frame->getX();
        float y = frame->getY() - GameLayer::getOffsetY();
        {
            std::string key = "bb_frame";
            std::string name = "bb_desc_frame";
            GameSprite* sprite = getCacheSprite(key, name);
            if (!sprite) {
                sprite = GameSprite::init(batch->getTexture());
                batch->addChild(sprite);
                sprite->setPosition(x, y);
                setCacheSprite(key, name, sprite);
            }
            sprite->setVisible(bb != NULL);
        }
        {
            std::string key = "bb_label";
            std::string text = "";
            if (bb) text = bb->getSkillName();
            StringLabelList* label = getCacheStringLabelList(key, "");
            if (!label) {
                UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
                label = GraphicUtils::drawString(0x18, text.c_str(), x + 20.0f, y + 5.0f, ccc3(255, 255, 255), 1, 0xe);
                label->setAnchorPoint(CCPoint(0, 1));
                UserFontSetting::shared()->resetFont();
                setCacheStringLabelList(key, "", label);
            }
            label->setZorder(10);
            label->changeString(text, false);
            label->setIsVisible(bb != NULL);
        }
        {
            std::string key = "bb_icon";
            std::string name = "nameBbIcon";
            GameSprite* sprite = getCacheSprite(key, name);
            if (!sprite) {
                CCTexture2D* tex = CommonUtils::getTextureForResource("battle_ui.png");
                sprite = GameSprite::init(tex, CCRect(149.0f, 447.0f, 57.0f, 7.0f));
                sprite->setPosition(x + 10.0f, y - 2.0f);
                sprite->setAnchorPoint(CCPoint(0, 1));
                setCacheSprite(key, name, sprite);
            }
            GameLayer::shared()->reEntry(0x18, 0xa, sprite);
            sprite->setVisible(bb != NULL);
        }
        if (bb) {
        LayoutCache* btn = m_208->getObject("bb_btn");
        {
            std::string key = "bbBtnKey";
            GameSprite* sprite = getCacheSprite(key, "");
            if (!sprite) {
                sprite = GameSprite::init(CommonUtils::getTextureForResource("effect_preview_btn_3.png"));
                sprite->setPosition(btn->getX(), btn->getY() - GameLayer::getOffsetY());
                sprite->setTag(0x74);
                setCacheSprite(key, "", sprite);
            }
            GameLayer::shared()->addChild(0x18, 0xa, sprite);
        }
        {
            std::string key = "bbBtnMaskKey";
            GameSprite* sprite = getCacheSprite(key, "");
            if (!sprite) {
                sprite = GameSprite::init(CommonUtils::getTextureForResource("effect_preview_btn_gray.png"));
                sprite->setPosition(btn->getX(), btn->getY() - GameLayer::getOffsetY());
                sprite->setOpacity(0x70);
                sprite->setVisible(false);
                setCacheSprite(key, "", sprite);
            }
            GameLayer::shared()->addChild(0x18, 0xb, sprite);
        }
        }
    }
    {
        LayoutCache* frame = m_208->getObject("sbb_frame");
        float x = frame->getX();
        float y = frame->getY() - GameLayer::getOffsetY();
        {
            std::string key = "sbb_frame";
            std::string name = "sbb_desc_frame";
            GameSprite* sprite = getCacheSprite(key, name);
            if (!sprite) {
                sprite = GameSprite::init(batch->getTexture());
                batch->addChild(sprite);
                sprite->setPosition(x, y);
                setCacheSprite(key, name, sprite);
            }
            sprite->setVisible(sbb != NULL);
        }
        {
            std::string key = "sbb_label";
            std::string text = "";
            if (sbb) text = sbb->getSkillName();
            StringLabelList* label = getCacheStringLabelList(key, "");
            if (!label) {
                UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
                label = GraphicUtils::drawString(0x18, text.c_str(), x + 20.0f, y + 5.0f, ccc3(255, 255, 255), 1, 0xe);
                label->setAnchorPoint(CCPoint(0, 1));
                UserFontSetting::shared()->resetFont();
                setCacheStringLabelList(key, "", label);
            }
            label->setZorder(10);
            label->changeString(text, false);
            label->setIsVisible(sbb != NULL);
        }
        {
            std::string key = "sbb_icon";
            std::string name = "nameSbbIcon";
            GameSprite* sprite = getCacheSprite(key, name);
            if (!sprite) {
                CCTexture2D* tex = CommonUtils::getTextureForResource("battle_ui.png");
                sprite = GameSprite::init(tex, CCRect(149.0f, 455.0f, 85.0f, 7.0f));
                sprite->setPosition(x + 10.0f, y - 2.0f);
                sprite->setAnchorPoint(CCPoint(0, 1));
                setCacheSprite(key, name, sprite);
            }
            GameLayer::shared()->reEntry(0x18, 0xa, sprite);
            sprite->setVisible(sbb != NULL);
        }
        if (sbb) {
        LayoutCache* btn = m_208->getObject("sbb_btn");
        {
            std::string key = "sbbBtnKey";
            GameSprite* sprite = getCacheSprite(key, "");
            if (!sprite) {
                sprite = GameSprite::init(CommonUtils::getTextureForResource("effect_preview_btn_5.png"));
                sprite->setPosition(btn->getX(), btn->getY() - GameLayer::getOffsetY());
                sprite->setTag(0x75);
                setCacheSprite(key, "", sprite);
            }
            GameLayer::shared()->addChild(0x18, 0xa, sprite);
        }
        {
            std::string key = "sbbBtnMaskKey";
            GameSprite* sprite = getCacheSprite(key, "");
            if (!sprite) {
                sprite = GameSprite::init(CommonUtils::getTextureForResource("effect_preview_btn_gray.png"));
                sprite->setPosition(btn->getX(), btn->getY() - GameLayer::getOffsetY());
                sprite->setOpacity(0x70);
                sprite->setVisible(false);
                setCacheSprite(key, "", sprite);
            }
            GameLayer::shared()->addChild(0x18, 0xb, sprite);
        }
        }
    }
    {
        LayoutCache* frame = m_208->getObject("ubb_frame");
        float x = frame->getX();
        float y = frame->getY() - GameLayer::getOffsetY();
        {
            std::string key = "ubb_frame";
            std::string name = "ubb_desc_frame";
            GameSprite* sprite = getCacheSprite(key, name);
            if (!sprite) {
                sprite = GameSprite::init(batch->getTexture());
                batch->addChild(sprite);
                sprite->setPosition(x, y);
                setCacheSprite(key, name, sprite);
            }
            sprite->setVisible(ubb != NULL);
        }
        {
            std::string key = "ubb_label";
            std::string text = "";
            if (ubb) text = ubb->getSkillName();
            StringLabelList* label = getCacheStringLabelList(key, "");
            if (!label) {
                UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
                label = GraphicUtils::drawString(0x18, text.c_str(), x + 20.0f, y + 5.0f, ccc3(255, 255, 255), 1, 0xe);
                label->setAnchorPoint(CCPoint(0, 1));
                UserFontSetting::shared()->resetFont();
                setCacheStringLabelList(key, "", label);
            }
            label->setZorder(10);
            label->changeString(text, false);
            label->setIsVisible(ubb != NULL);
        }
        {
            std::string key = "ubb_icon";
            std::string name = "nameUbbIcon";
            GameSprite* sprite = getCacheSprite(key, name);
            if (!sprite) {
                CCTexture2D* tex = CommonUtils::getTextureForResource("battle_ui.png");
                sprite = GameSprite::init(tex, CCRect(149.0f, 472.0f, 93.0f, 8.0f));
                sprite->setPosition(x + 10.0f, y - 2.0f);
                sprite->setAnchorPoint(CCPoint(0, 1));
                setCacheSprite(key, name, sprite);
            }
            GameLayer::shared()->reEntry(0x18, 0xa, sprite);
            sprite->setVisible(ubb != NULL);
        }
        if (ubb) {
        LayoutCache* btn = m_208->getObject("ubb_btn");
        {
            std::string key = "ubbBtnKey";
            GameSprite* sprite = getCacheSprite(key, "");
            if (!sprite) {
                sprite = GameSprite::init(CommonUtils::getTextureForResource("effect_preview_btn_7.png"));
                sprite->setPosition(btn->getX(), btn->getY() - GameLayer::getOffsetY());
                sprite->setTag(0x76);
                setCacheSprite(key, "", sprite);
            }
            GameLayer::shared()->addChild(0x18, 0xa, sprite);
        }
        {
            std::string key = "ubbBtnMaskKey";
            GameSprite* sprite = getCacheSprite(key, "");
            if (!sprite) {
                sprite = GameSprite::init(CommonUtils::getTextureForResource("effect_preview_btn_gray.png"));
                sprite->setPosition(btn->getX(), btn->getY() - GameLayer::getOffsetY());
                sprite->setOpacity(0x70);
                sprite->setVisible(false);
                setCacheSprite(key, "", sprite);
            }
            GameLayer::shared()->addChild(0x18, 0xb, sprite);
        }
        }
    }
}
void UnitDescriptionScene::playEffect(UnitSkillMst* skill, std::string key)
{
    cocos2d::CCPoint origin(m_410.x, m_410.y);
    cocos2d::CCSize box(m_360->getSize(1).width, m_360->getSize(1).height);
    std::string k = key;
    std::string target = "2";
    cocos2d::CCRect rectB;
    std::vector<std::string> list = CommonUtils::parseList(k, "@");
    for (size_t i = 0; list.size() > i; i++)
    {
        std::vector<std::string> effects = CommonUtils::parseList(list[i], ",");
        for (size_t j = 0; effects.size() > j; j++)
        {
            std::vector<std::string> v = CommonUtils::parseList(effects[j], ":");
            int n = CommonUtils::StrToInt(v[0]);
            std::string name = v[1];
            int kind = 16;
            int time = 2000;
            bool skip = false;
            if (v.size() >= 3)
            {
                int t = CommonUtils::StrToInt(v[2]);
                if (t == 2)
                {
                    time = 50;
                    kind = 13;
                }
                if (t == -1 || t == -2)
                    skip = true;
            }
            if (skip) continue;
            if (skill)
            {
                std::string tp = skill->getTargetType();
                std::vector<std::string> tpl = CommonUtils::parseList(tp, "@");
                target = tpl[i];
            }
            cocos2d::CCRect rectA;
            int side;
            if (CommonUtils::StrToInt(target) == 2)
            {
                rectA = cocos2d::CCRect(m_360->getAnimeX() - m_360->getSize(1).width * 0.5f,
                                        m_360->getAnimeY() - m_360->getSize(1).height,
                                        m_360->getSize(1).width,
                                        m_360->getSize(1).height);
                rectB = cocos2d::CCRect(m_430.origin.x, m_430.origin.y, m_430.size.width * 0.5f, m_430.size.height);
                side = 0;
            }
            else
            {
                rectA = cocos2d::CCRect(m_358->getAnimeX() - m_358->getSize(1).width * 0.5f,
                                        m_358->getAnimeY() - m_358->getSize(1).height,
                                        m_358->getSize(1).width,
                                        m_358->getSize(1).height);
                rectB = cocos2d::CCRect(m_430.origin.x + m_430.size.width * 0.5f, m_430.origin.y, m_430.size.width * 0.5f, m_430.size.height);
                side = 1;
            }
            if (skill)
            {
                std::string proc = skill->getProcessID();
                std::vector<std::string> procs = CommonUtils::parseList(proc, "@");
                if (CommonUtils::StrToInt(procs[i]) == 13)
                {
                    UnitSkillLevelMst* lv = UnitSkillLevelMstList::shared()->getObject(skill->getSkillID(), 1);
                    if (lv)
                    {
                        std::vector<std::string> params = CommonUtils::parseList(lv->getProcessParam(), "@");
                        std::vector<std::string> cp = getCommandParams(params[i]);
                        int num = CommonUtils::StrToInt(cp[5]);
                        int val = CommonUtils::StrToInt(cp[6]);
                        int step = CommonUtils::StrToInt(cp[7]);
                        for (int c = 0; c < num; c++)
                        {
                            GameUtils::playEffectWithGroupID(kind, name, rectA, rectB, val, time, side);
                            val += step;
                        }
                    }
                }
                else
                {
                    GameUtils::playEffectWithGroupID(kind, name, rectA, rectB, n, time, side);
                }
            }
            else
            {
                GameUtils::playEffectWithGroupID(kind, name, rectA, rectB, n, time, side);
            }
        }
    }
    m_368 = 0;
}
std::vector<std::string> UnitDescriptionScene::getCommandParams(std::string s) {
    std::vector<std::string> ret;
    std::string sep = ",";
    if (s.find(sep) == std::string::npos) sep = "&";
    ret = CommonUtils::parseList(s, sep);
    ret.push_back("0");
    ret.push_back("0");
    ret.push_back("0");
    return ret;
}
int UnitDescriptionScene::getSkillMoveType() {
  int r = m_340->getAttackMoveType();
  if (m_3cc == 1) r = m_340->getSkillMoveType();
  if (m_350 != 0 && !m_350->getMoveFLg()) r = 3;
  return r;
}
cocos2d::CCPoint UnitDescriptionScene::getUnitMovePosition() {
  cocos2d::CCPoint pos;
  int t = m_340->getAttackMoveType();
  if (m_3cc == 1) {
    t = m_340->getSkillMoveType();
    if (m_3cc == 1) {
      t = m_340->getAttackMoveType();
      if (m_3cc == 1) t = m_340->getSkillMoveType();
      if (m_350 != 0 && !m_350->getMoveFLg()) t = 3;
    }
  }
  int type = 2;
  int area = 1;
  if (m_350 != 0) {
    type = CommonUtils::StrToInt(m_350->getTargetType());
    area = CommonUtils::StrToInt(m_350->getTargetArea());
  }
  if (t == 3) return cocos2d::CCPoint(m_358->getAnimeX(), m_358->getAnimeY());
  if (area == 2) {
    cocos2d::CCRect rect = m_430;
    pos = cocos2d::CCPoint(rect.origin.x + rect.size.width * 0.5f, rect.origin.y + rect.size.height * 0.5f + 48.0f);
  } else {
    cocos2d::CCSize sz;
    switch (type) {
    case 3: sz = m_358->getSize(1); break;
    case 2: sz = m_360->getSize(1); break;
    case 1: sz = m_358->getSize(1); break;
    }
    pos = getTargetedMovePosition();
    if (type == 2) pos.x += m_360->getSize(1).width - 8.0f;
    else pos.x -= m_358->getSize(1).width - 8.0f;
    cocos2d::CCPoint off = m_340->getMoveOffsetPoint();
    pos.x += off.x;
    pos.y += off.y;
  }
  return pos;
}
cocos2d::CCPoint UnitDescriptionScene::getTargetedMovePosition() {
  cocos2d::CCSize sz = m_360->getSize(1);
  float x = m_360->getAnimeX() + sz.width * 0.5f;
  return cocos2d::CCPoint(x, m_360->getAnimeY());
}
void UnitDescriptionScene::initMove() {
  m_4a4 = getAttackMoveDt();
  cocos2d::CCPoint pos = getUnitMovePosition();
  int dist = CommonUtils::getDistance(m_358->getAnimeX(), m_358->getAnimeY(), pos.x, pos.y);
  int t = m_340->getAttackMoveType();
  if (m_3cc == 1) t = m_340->getSkillMoveType();
  if (dist >= 1) {
    if (t == 2) {
      m_488 = false;
      m_490 = pos.x;
      m_494 = pos.y;
    } else {
      m_4a8 = getAttackMoveSpeed() * dist;
      float x = pos.x;
      float y = pos.y;
      m_488 = true;
      float n = m_4a8 * 60.0f;
      m_48c = n;
      m_494 = y;
      m_490 = x;
      m_498 = (m_490 - m_358->getAnimeX()) / n;
      m_49c = (m_494 - m_358->getAnimeY() - 0.5 * n * n * 4.9f * m_4a4) / n;
    }
    m_358->setActiveCgs(2);
  } else if (dist == 0) {
    m_488 = false;
    m_4ac = getAttackMoveSpeed();
  }
}
float UnitDescriptionScene::getAttackMoveDt() {
  int t = m_340->getAttackMoveType();
  if (m_3cc == 1) t = m_340->getSkillMoveType();
  if (m_3cc == 1) t = getSkillMoveType();
  float v = 0.01f;
  if (t == 1) v = 0.001f;
  if (t == 2 || t == 3) v = 0.0f;
  return v / (float)m_358->getAnimeSlow();
}
float UnitDescriptionScene::getAttackMoveSpeed() {
  int spd = m_340->getMoveSpeed();
  int t = m_340->getAttackMoveType();
  if (m_3cc == 1) t = m_340->getSkillMoveType();
  float v = 0.0f;
  switch (t) {
  case 1:
    v = 0.002f;
    if (spd == 1) v = 0.005f;
    if (spd == 2) v = 0.0041f;
    if (spd == 3) v = 0.0033f;
    if (spd == 4) v = 0.0024f;
    if (spd == 5) v = 0.0015f;
    break;
  case 2:
    if (spd == 1) v = 8.0f;
    if (spd == 2) v = 6.0f;
    if (spd == 3) v = 4.0f;
    if (spd == 4) v = 2.0f;
    if (spd == 5) v = 0.0f;
    break;
  case 3:
    if (spd == 1) v = 8.0f;
    if (spd == 2) v = 6.0f;
    if (spd == 3) v = 4.0f;
    if (spd == 4) v = 2.0f;
    if (spd == 5) v = 0.0f;
    break;
  }
  return v * (float)m_358->getAnimeSlow();
}
void UnitDescriptionScene::setDestPositon(float x, float y)
{
    m_490 = x;
    m_494 = y;
    m_488 = true;
    float d = m_4a8 * 60.0f;
    m_48c = (int)d;
    float ax = m_358->getAnimeX();
    float yy = m_494;
    m_498 = (x - ax) / d;
    float ay = m_358->getAnimeY();
    double dd = (double)d;
    m_49c = (float)(((double)(yy - ay) - 0.5 * dd * dd * (double)4.9f * (double)m_4a4) / dd);
}
void UnitDescriptionScene::initAction()
{
    if (m_3cc == 0) {
        m_358->setActiveCgs(3);
        playEffect(nullptr, m_340->getEffectFrame());
    } else if (m_3cc == 1) {
        bool atk = m_350->getAtkMotionFLg();
        m_358->setActiveCgs(atk ? 4 : 1);
        playEffect(m_350, m_350->getEffectFrame());
    }
    m_4b0 = 0;
}
void UnitDescriptionScene::initBack()
{
    m_4a4 = getBackMoveDt();
    int ix = (int)m_358->getAnimeX();
    float ay = m_358->getAnimeY();
    int dist = CommonUtils::getDistance(ix, (int)ay, (int)m_3f0.x, (int)m_3f0.y);
    if (dist >= 1) {
        float spd = getBackMoveSpeed() * (float)dist;
        m_4a8 = spd;
        setDestPositon(m_3f0.x, m_3f0.y);
        m_358->setActiveCgs(1);
    } else {
        m_488 = false;
    }
}
float UnitDescriptionScene::getBackMoveDt()
{
    m_340->getBackMoveType();
    return 0.08f;
}
float UnitDescriptionScene::getBackMoveSpeed()
{
    m_340->getBackMoveType();
    return 0.002f;
}
void UnitDescriptionScene::initWait() { m_358->setActiveCgs(1); }
int UnitDescriptionScene::getActionType() { return m_3cc; }
