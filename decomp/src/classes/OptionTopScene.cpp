// OptionTopScene: functions in the order of the library
#include "OptionTopScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "DLCManager.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GraphicUtils.hpp"
#include "GumiLiveManager.hpp"
#include "InitialDownloadScene.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "SaveData.hpp"
#include "ScrlLayer.hpp"
#include "Slider.hpp"
#include "SoundPlayer.hpp"
#include "SpriteButton.hpp"
#include "SpriteSwitchButton.hpp"
#include "StringLabelList.hpp"
#include "UserConfigInfo.hpp"
#include "UserFontSetting.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "Utils.hpp"
#include <string.h>
using namespace cocos2d;

OptionTopScene::OptionTopScene() : GameScene("OptionTopScene")
{
    m_368 = 2;
    m_36c = false;
    m_36d = false;
    m_36e = false;
    m_36f = false;
    m_460 = false;
    m_370 = -1.0f;
    m_374 = 83.0f;
    m_378 = false;
    m_388 = nullptr;
    m_43c = 0;
    m_440 = false;
    m_470 = false;
    m_474 = 0.0f;
    for (int i = 0; i < 4; i++) m_3d0[i] = nullptr;
    m_3f0 = nullptr;
    m_410 = nullptr;
    m_418 = nullptr;
    for (int i = 0; i < 0x1a; i++) m_420[i] = false;
    setLayerID();
    m_380 = nullptr;
    m_390 = nullptr;
    m_398 = nullptr;
    m_448 = nullptr;
    m_450 = nullptr;
    m_478 = 0;
    m_47c = 0;
    m_480 = getText("APP_WILL_CLOSE");
    m_360 = nullptr;
    m_498 = nullptr;
    m_4a0 = nullptr;
    m_4a8 = nullptr;
    m_4b0 = nullptr;
    m_4b8 = nullptr;
    m_4c8 = nullptr;
    m_4d0 = nullptr;
    m_4d8[0] = m_4d8[1] = m_4d8[2] = m_4d8[3] = m_4d8[4] = nullptr;
    m_500 = nullptr;
    m_508 = nullptr;
}
void OptionTopScene::setLayerID()
{
    m_338 = m_368 + 1;
    m_33c = m_368 + 2;
    m_340 = m_368 + 3;
}
OptionTopScene::~OptionTopScene()
{
    if (m_398) m_398->release();
    if (m_390) m_390->release();
    if (m_380) m_380->release();
    if (m_448) m_448->release();
    if (m_450)
    {
        m_450->release();
        m_450 = nullptr;
    }
    if (m_498) m_498->release();
    if (m_4a0) m_4a0->release();
    if (m_4a8) m_4a8->release();
    if (m_4b0) m_4b0->release();
    if (m_4b8) m_4b8->release();
    if (m_418) m_418->release();
    if (m_360) m_360->release();
    if (m_4d0) m_4d0->release();
    if (m_500) m_500->release();
}
void OptionTopScene::initConnect() { m_170 &= 4294963199; }
void OptionTopScene::downloadFiles() { m_170 &= 4294959103; }
void OptionTopScene::loadFiles() { m_170 &= 4294950911; }
void OptionTopScene::initialize()
{
    m_230 = m_230 | 3;
    if (m_470)
    {
        setHeader();
        setFooter();
        slideInHeader(-1.0f);
        slideInFooter(-1.0f);
    }
    loadLayout("layout_menu_option.csv");
    LayoutCache* area = m_208->getObject("option_area");
    if (area)
    {
        float y = area->getY();
        m_43c = (int)(y + area->getHeight());
    }
    loadLayout("layout_menu_option_add.csv");
    GameLayer::shared()->clearWork();
    setOptionInfo();
    ScrlLayer* layer = GameLayer::shared()->getLayer(m_33c);
    layer->setScrollPosition(UserState::shared()->getMenuOptionLayerPos());
}
void OptionTopScene::setLayoutControl(LayoutControl* lc)
{
    lc->setY((int)(lc->getY() + m_43c));
    std::string id = lc->getCustomID();
    float offY = GameLayer::getOffsetY();
    if (offY != 0.0f)
    {
        lc->setY(lc->getY() + offY * 0.5f);
        if (id.compare("clip_area") == 0)
            lc->setHeight(lc->getHeight() + offY * -1.5f);
        else if (id.compare("scroll_area") == 0)
            lc->setHeight(lc->getHeight() + offY * -1.5f);
        else if (id.compare("scroll_bar") == 0)
            lc->setHeight(lc->getHeight() + offY * -1.5f);
    }
    m_208->addObject(lc);
}
void OptionTopScene::setParam(int v)
{
    m_368 = v;
    m_338 = v + 1;
    m_33c = v + 2;
    m_340 = v + 3;
    m_370 = -1.0f;
    m_374 = 83.0f;
    m_378 = false;
}
void OptionTopScene::setParam(int v, float a, float b, bool c)
{
    setParam(v);
    m_370 = a;
    m_374 = b;
    m_378 = c;
}
extern const char* GUMI_LIVE_LOGIN_SUCCESSFUL;
void OptionTopScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    setTickerMessage("MENU_OPTION");
    removeMask();
    if (!(m_170 & 1))
    {
        if (!m_378 && m_368 >= 3)
        {
            int i = 2;
            do
            {
                GameLayer::shared()->setVisible(i, false);
                i++;
            } while (i < m_368);
        }
        cocos2d::CCNotificationCenter::sharedNotificationCenter()->addObserver(this, (cocos2d::SEL_CallFuncO)(&OptionTopScene::onGumiLiveLoginSuccess), GUMI_LIVE_LOGIN_SUCCESSFUL, NULL);
        if (m_470)
        {
            slideInFooter();
            if (!(m_170 & 1)) setBaseLayer();
        }
    }
}
void OptionTopScene::onGumiLiveLoginSuccess(cocos2d::CCObject* obj)
{
    OptionTopScene* next = new OptionTopScene();
    next->setParam(m_33c + 1);
    changeScene(next);
}
void OptionTopScene::onSceneInvisible()
{
    cocos2d::CCNotificationCenter::sharedNotificationCenter()->removeObserver(this, GUMI_LIVE_LOGIN_SUCCESSFUL);
    GameScene::onSceneInvisible();
    if (m_440) {
        cocos2d::CCPoint pos = GameLayer::shared()->getLayer(m_33c)->getScrollPosition();
        UserState::shared()->setMenuOptionLayerPos(pos);
    } else {
        UserState::shared()->setMenuOptionLayerPos(cocos2d::CCPoint(0, 0));
    }
    if (m_368 >= 3) {
        for (int i = 2; i < m_368; i++) {
            GameLayer::shared()->setVisible(i, true);
        }
    }
    SaveData::shared()->saveUserConfigInfo();
    GameLayer::shared()->clear(m_338);
    GameLayer::shared()->clear(m_33c);
    GameLayer::shared()->clear(m_340);
}
void OptionTopScene::setScrollToFacebook() { m_470 = 1; }
void OptionTopScene::initSubHeader()
{
    setSubHeader(m_370, m_374, 0x3a, getText("MENU_OPTION"), -0x7cf);
}
void OptionTopScene::updateEvent()
{
    switch (m_478) {
    case 0:
        if (m_470) {
            m_470 = false;
            GameLayer* layer = GameLayer::shared();
            float y = m_474;
            int id = m_33c;
            layer->scrollTo(id, cocos2d::CCPoint(0, y), m_474 / 10.0f);
        }
        break;
    case 1:
        if (m_47c == 15) {
            Utils::showLoadingScreen(nullptr, true, nullptr, false);
        }
        if (m_47c == 10) {
            Utils::resetAllMsts();
            CommonUtils::deleteCache();
        }
        if (m_47c == 5) {
            Utils::removeLoadingScreen(true, nullptr);
        }
        if (m_47c == 0) {
            changeNoticeScene(0x7572, m_480, true, -1);
        }
        m_47c = m_47c - 1;
        break;
    case 2:
        changeNoticeScene(0x7572, m_480, true, -1);
    case 3:
        slideOutFooter();
        slideOutHeader();
        slideOutTicker();
        changeScene(new InitialDownloadScene());
        m_478 = 0;
        break;
    default:
        break;
    }
}
void OptionTopScene::setCapText(std::string a, std::string b)
{
    LayoutCache* lc = m_208->getObject(a);
    std::string t = getText(b);
    GraphicUtils::drawString(m_33c, t.c_str(), lc->getX(), lc->getY(), lc->getWidth(), lc->getHeight(),
                             getSystemColor("INFO_LABEL"), 4, lc->getFontSize());
}
void* OptionTopScene::setSwitchBtn(int a, int b, int c, std::string s1, std::string s2)
{
    return setSwitchBtn(a, b, c, s1, s2, 0.0f);
}
void OptionTopScene::systemWindow(std::string s, int off) {
    LayoutCache* lc = m_208->getObject(s);
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    GraphicUtils::drawSystemWindow(m_33c, x, y - off, w, h);
}
void OptionTopScene::drawStr(std::string key, std::string text, int dy, bool useFont, cocos2d::_ccColor3B color) {
    LayoutCache* lc = m_208->getObject(key);
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    float fsf = lc->getFontSize();
    bool reset = false;
    if (useFont) {
        UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
        reset = true;
    }
    GraphicUtils::drawString(m_33c, text.c_str(), x, y - dy, w, h, color, 4, (int)fsf);
    if (reset) {
        UserFontSetting::shared()->resetFont();
    }
}
long long OptionTopScene::setSwitchBtn(int a1, int a2, int a3, std::string s1, std::string s2, std::string s3, std::string s4, int a8)
{
    LayoutCache* c1 = m_208->getObject(s1);
    float x1 = c1->getX();
    float y1 = c1->getY();
    LayoutCache* c2 = m_208->getObject(s2);
    float x2 = c2->getX();
    float y2 = c2->getY();
    SpriteSwitchButton* btn = new SpriteSwitchButton();
    std::string b1 = "sub_m_option_btn1.png";
    std::string b2 = "sub_m_option_btn2.png";
    std::string t1 = s3 + "2.png";
    std::string t2 = s3 + "1.png";
    std::string t3 = s4 + "2.png";
    std::string t4 = s4 + "1.png";
    btn->init(m_33c, a1 == 0, x1, y1 - a8, a2, b1, t1, b2, t2, x2, y2 - a8, a3, b1, t3, b2, t4);
    return (long long)btn;
}
std::string OptionTopScene::getPartyBtnName(int i) {
    return "option_party" + CommonUtils::IntToString(i) + "_btn_label";
}
void OptionTopScene::setExReinforcementButton(std::string layoutName, int tag1, int tag2, int party) {
    LayoutCache* layout = m_208->getObject(layoutName);
    float x = layout->getX();
    float y = layout->getY();
    std::string label = "option_designation_btn_label1.png";
    if (party >= 0) {
        label = getPartyBtnName(party + 1) + "2.png";
    }
    GameSprite* sOn = GameSprite::init(CommonUtils::getTextureForResource("sub_m_option_btn1.png"));
    GameSprite* sOff = GameSprite::init(CommonUtils::getTextureForResource("sub_m_option_btn2.png"));
    GameSprite* lOn = GameSprite::init(CommonUtils::getTextureForResource(label.c_str()));
    GameSprite* lOff = GameSprite::init(CommonUtils::getTextureForResource("option_designation_btn_label1.png"));
    sOn->setPosition(x, y);
    sOff->setPosition(x, y);
    lOn->setPosition(x, y);
    lOff->setPosition(x, y);
    sOn->setTag(tag1);
    sOff->setTag(tag2);
    GameLayer::shared()->addChild(m_33c, 1, sOn);
    GameLayer::shared()->addChild(m_33c, 1, sOff);
    GameLayer::shared()->addChild(m_33c, 1, lOn);
    GameLayer::shared()->addChild(m_33c, 1, lOff);
    GameSprite* sMask = GraphicUtils::fillRect(m_33c, x, y, sOn->getWidth(), sOn->getHeight(), 0x70, 2, cocos2d::ccc3(0, 0, 0));
    std::string key = "reinforcement_ex_" + CommonUtils::IntToString(tag1);
    std::string buttonOn = "buttonOn";
    std::string buttonOff = "buttonOff";
    std::string labelOn = "labelOn";
    std::string labelOff = "labelOff";
    std::string mask = "mask";
    setCacheSprite(key, buttonOn, sOn);
    setCacheSprite(key, buttonOff, sOff);
    setCacheSprite(key, labelOn, lOn);
    setCacheSprite(key, labelOff, lOff);
    setCacheSprite(key, mask, sMask);
}
void OptionTopScene::updateExReinforcementButton() {
    std::string buttonOn = "buttonOn";
    std::string buttonOff = "buttonOff";
    std::string labelOn = "labelOn";
    std::string labelOff = "labelOff";
    std::string mask = "mask";
    {
        std::string key = "reinforcement_ex_" + CommonUtils::IntToString(30040);
        bool vis = false;
        bool lock = false;
        if (UserTeamInfo::shared()->getReinforcementDeckNum() >= 0) {
            vis = UserTeamInfo::shared()->getReinforcementDeckEx1Num() >= 0;
        } else {
            lock = true;
        }
        GameSprite* sOn = getCacheSprite(key, buttonOn);
        GameSprite* sOff = getCacheSprite(key, buttonOff);
        GameSprite* lOn = getCacheSprite(key, labelOn);
        GameSprite* lOff = getCacheSprite(key, labelOff);
        GameSprite* sMask = getCacheSprite(key, mask);
        if (!(sOn && sOff && lOn && lOff && sMask)) return;
        sOn->setVisible(vis);
        lOn->setVisible(vis);
        sOff->setVisible(!vis);
        lOff->setVisible(!vis);
        sMask->setVisible(lock);
    }
    {
        std::string key = "reinforcement_ex_" + CommonUtils::IntToString(30042);
        bool vis = false;
        bool lock = false;
        if (UserTeamInfo::shared()->getReinforcementDeckEx1Num() >= 0) {
            vis = UserTeamInfo::shared()->getReinforcementDeckEx2Num() >= 0;
        } else {
            lock = true;
        }
        GameSprite* sOn = getCacheSprite(key, buttonOn);
        GameSprite* sOff = getCacheSprite(key, buttonOff);
        GameSprite* lOn = getCacheSprite(key, labelOn);
        GameSprite* lOff = getCacheSprite(key, labelOff);
        GameSprite* sMask = getCacheSprite(key, mask);
        if (sOn && sOff && lOn && lOff && sMask) {
            sOn->setVisible(vis);
            lOn->setVisible(vis);
            sOff->setVisible(!vis);
            lOff->setVisible(!vis);
            sMask->setVisible(lock);
        }
    }
}
float OptionTopScene::setupFacebookLoginFrame(float a, float b) {
    if (!GumiLiveManager::sharedInstance()->hasAttemptedFacebookLogIn()) {
        LayoutCache* c = m_208->getObject(std::string("bindfb_frame_area"));
        float x = c->getX();
        float fy = c->getY() - a + b;
        float w = c->getWidth();
        float h = c->getHeight();
        LayoutCache* sc = m_208->getObject(std::string("scroll_area"));
        m_474 = fy - sc->getY();
        GraphicUtils::drawSystemWindow(m_33c, x, fy, w, h);

        {
        {
        LayoutCache* c = m_208->getObject(std::string("bindfb_title"));
        float X = c->getX();
        float Y = c->getY();
        float W = c->getWidth();
        float H = c->getHeight();
        int fontSize = c->getFontSize();
        std::string t = getText("MENU_OPTION_BINDFB_TITLE");
        {
        float ty = Y - a + b;
        float ts = (float)fontSize;
        GraphicUtils::drawEnclosedString(m_33c, t.c_str(), X, ty + 10.0f, W, H, GameScene::getSystemColor(std::string("WHITE_LABEL")), 4, (int)ts, 0, false);
        }

        }
        }
        {
        LayoutCache* c = m_208->getObject(std::string("bindfb_text"));
        float X = c->getX();
        float Y = c->getY();
        float W = c->getWidth();
        float H = c->getHeight();
        int fontSize = c->getFontSize();
        std::string t = getText("MENU_OPTION_BINDFB_TEXT");
        UserFontSetting::shared()->setActiveFont(std::string("Arial Bold.ttf"));
        {
        float ty = Y - a + b;
        float ts = (float)fontSize;
        GraphicUtils::drawString(m_33c, t.c_str(), X, ty, W, H, GameScene::getSystemColor(std::string("WHITE_LABEL")), 4, (int)ts);
        }
        UserFontSetting::shared()->resetFont();

        }
        {
        LayoutCache* c = m_208->getObject(std::string("bindfb_btn"));
        float X = c->getX();
        float Y = c->getY();
        float y = Y - a + b;
        SpriteButton::initForChangeSprite(m_33c, X, y, 0x7560,
            BaseScene::getTextureForResource(std::string("sg_sub_l_btn1.png")),
            BaseScene::getTextureForResource(std::string("facebook_btn_label1.png")),
            BaseScene::getTextureForResource(std::string("sg_sub_l_btn2.png")),
            BaseScene::getTextureForResource(std::string("facebook_btn_label2.png")));
        }
    } else {
        LayoutCache* c = m_208->getObject(std::string("logout_fb_frame_area"));
        float x = c->getX();
        float fy = c->getY() - a + b;
        float w = c->getWidth();
        float h = c->getHeight();
        GraphicUtils::drawSystemWindow(m_33c, x, fy, w, h);

        {
        {
        LayoutCache* c = m_208->getObject(std::string("logout_fb_title"));
        float X = c->getX();
        float Y = c->getY();
        float W = c->getWidth();
        float H = c->getHeight();
        int fontSize = c->getFontSize();
        std::string t = getText("MENU_OPTION_LOGOUT_FB_TITLE");
        {
        float ty = Y - a + b;
        float ts = (float)fontSize;
        GraphicUtils::drawString(m_33c, t.c_str(), X, ty, W, H, GameScene::getSystemColor(std::string("WHITE_LABEL")), 4, (int)ts);
        }

        }
        }
        {
        LayoutCache* c = m_208->getObject(std::string("logout_fb_text"));
        float X = c->getX();
        float Y = c->getY();
        float W = c->getWidth();
        float H = c->getHeight();
        int fontSize = c->getFontSize();
        std::string t = getText("MENU_OPTION_LOGOUT_FB_TEXT");
        UserFontSetting::shared()->setActiveFont(std::string("Arial Bold.ttf"));
        {
        float ty = Y - a + b;
        float ts = (float)fontSize;
        GraphicUtils::drawString(m_33c, t.c_str(), X, ty, W, H, GameScene::getSystemColor(std::string("WHITE_LABEL")), 4, (int)ts);
        }
        UserFontSetting::shared()->resetFont();

        }
        {
        LayoutCache* c = m_208->getObject(std::string("logout_fb_btn"));
        float X = c->getX();
        float Y = c->getY();
        float y = Y - a + b;
        SpriteButton::initForChangeSprite(m_33c, X, y, 0x7562,
            BaseScene::getTextureForResource(std::string("sg_sub_l_btn1.png")),
            BaseScene::getTextureForResource(std::string("facebook_logout_btn_label1.png")),
            BaseScene::getTextureForResource(std::string("sg_sub_l_btn2.png")),
            BaseScene::getTextureForResource(std::string("facebook_logout_btn_label2.png")));
        }
    }
    return a;
}
float OptionTopScene::setupSignInWithAppleFrame(float a, float b) {
    float h = m_208->getObject(std::string("bindapple_frame_area"))->getHeight();
    return a + h;
}
bool OptionTopScene::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* ev) {
    if (m_478 == 0) {
        GameScene::touchBegan(touch, ev);
        GameLayer::shared()->getLayer(m_33c)->setActive(true);
        m_460 = false;
        m_36c = false;
        m_36d = false;
        m_36e = false;
        m_36f = false;
        if (isTouchObject(-0x7cf, touch)) {
            playCancelSe();
            changeStepScene(0x320);
        } else {
            bool hit = true;
            if (isTouchObject(0x4e20, touch)) {
                m_36c = true;
            } else if (isTouchObject(0x2710, touch)) {
                m_36d = true;
            } else if (isTouchObject(0x7544, touch)) {
                m_36e = true;
            } else if (isTouchObject(0x7545, touch)) {
                m_36f = true;
            } else if (isTouchObject(0x7573, touch)) {
                m_460 = true;
            } else {
                hit = false;
            }
            if (hit) {
                GameLayer::shared()->getLayer(m_33c)->setActive(false);
            } else {
                if (isTouchObject(0x7561, touch)) {
                    changeSceneWithSceneID(0x15f95);
                }
                if (isTouchObject(0x756a, touch)) {
                    std::string s;
                    if (DLCManager::shared()->getIsSelectiveDLC()) {
                        s = getText("MENU_OPTION_DOWNLOADDDLC_CONFIRM");
                    } else {
                        s = getText("MENU_OPTION_RELOADDLC_CONFIRM");
                    }
                    changeConfirmScene(0x756b, s);
                } else if (isTouchObject(0x756c, touch)) {
                    std::string s = getText("MENU_OPTION_RELOADMST_CONFIRM");
                    changeConfirmScene(0x756d, s);
                }
            }
        }
    }
    return true;
}
extern int BATTLE_ITEM_LIMIT;
void OptionTopScene::touchMoved(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    if (m_478 != 0)
        return;
    GameScene::touchMoved(t, e);
    if (m_36c) {
        m_348->touchMoved(t, e);
        float v = m_348->getNowValue();
        UserConfigInfo::shared()->setBgmVol((int)v);
        SoundPlayer::shared()->setBgmVolume(UserConfigInfo::shared()->getBgmVolPer());
    }
    if (m_36d) {
        m_350->touchMoved(t, e);
        float v = m_350->getNowValue();
        UserConfigInfo::shared()->setSeVol((int)v);
        SoundPlayer::shared()->setSeVolume(UserConfigInfo::shared()->getSeVolPer());
    }
    if (m_36e) {
        m_358->touchMoved(t, e);
        UserConfigInfo::shared()->setDropItemDisp((int)m_358->getNowValue());
    }
    if (m_36f) {
        m_360->touchMoved(t, e);
        UserConfigInfo::shared()->setDrawSparkDisp((int)m_360->getNowValue());
    }
    if (m_460) {
        m_458->touchMoved(t, e);
        float v = m_458->getNowValue();
        UserConfigInfo::shared()->setItemCnt((int)v);
        int cnt = (int)v;
        m_468->changeString(CommonUtils::IntToString(BATTLE_ITEM_LIMIT * cnt / 100).c_str(), false);
    }
}
void OptionTopScene::setPtName(std::string name, int a, int b)
{
    LayoutCache* lc = m_208->getObject(name);
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    float fs = lc->getFontSize();
    std::string label = getText("TEXT_PARTY") + CommonUtils::IntToString(a + 1);
    GraphicUtils::drawString(m_33c, label.c_str(), x, y - (float)b, w, h, cocos2d::ccc3(255, 165, 0), 2, (int)fs);
}
