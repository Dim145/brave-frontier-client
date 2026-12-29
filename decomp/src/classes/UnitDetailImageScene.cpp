// UnitDetailImageScene: functions in the order of the library
#include "UnitDetailImageScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "InterfaceLayer.hpp"
#include "LayoutCacheList.hpp"
#include "ParticleAnime.hpp"
#include "ParticleAnimeList.hpp"
#include "ScrlLayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "SuperAnim.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "UnitCommentMst.hpp"
#include "UnitCommentMstList.hpp"
#include "UnitMst.hpp"
#include "UserFontSetting.hpp"
#include "UserUnitDictionary.hpp"
#include "UserUnitDictionaryList.hpp"
#include <math.h>
#include <time.h>
using namespace cocos2d;

UnitDetailImageScene::UnitDetailImageScene() : GameScene("UnitDetailImageScene")
{
    m_350 = nullptr;
    m_378 = false;
    m_37c = 2;
    m_380 = 2;
    m_388 = false;
    m_384 = 0;
    m_389 = true;
    m_390 = true;
    m_391 = false;
    m_392 = false;
    m_393 = false;
    m_394 = false;
    m_395 = true;
    m_396 = true;
    m_398 = -1;
    setLayerID();
    m_358 = nullptr;
    m_360 = nullptr;
    m_368 = nullptr;
    m_370 = nullptr;
    m_39c = 0;
    m_3a0 = 1.0f;
    m_3a8 = ccp(0.0f, 0.0f);
    m_3c8 = ccp(0.0f, 0.0f);
    m_3e8 = 0;
    m_3ec = 0;
    m_3f0 = 0;
    m_3f8 = 0.0f;
    m_3fc = 0.0f;
    m_400 = 0;
    m_408 = 0;
}
void UnitDetailImageScene::setLayerID()
{
    int v = m_37c;
    m_338 = v + 1;
    m_33c = v + 2;
    m_340 = v + 3;
    m_344 = v + 4;
    m_348 = v + 5;
}
UnitDetailImageScene::~UnitDetailImageScene()
{
}
void UnitDetailImageScene::initConnect() { m_170 &= 4294963199; }
void UnitDetailImageScene::downloadFiles() { m_170 &= 4294959103; }
void UnitDetailImageScene::loadFiles() { m_170 &= 4294950911; }
void UnitDetailImageScene::initialize()
{
    SpriteButton::initForChangeSprite(m_348, -1.0f, GameLayer::getOffsetY() + 0.0f, -2000,
        BaseScene::getTextureForResource("back_btn1.png"), BaseScene::getTextureForResource("back_btn2.png"));
    if (m_404) {
        cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource("sub_square2_btn1.png");
        cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource("disp_switch_btn_label1.png");
        cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource("sub_square2_btn2.png");
        cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource("disp_switch_btn_label2.png");
        SpriteButton::initForChangeSprite(m_348, 264.0f, 0.0f, -4994, t1, t2, t3, t4);
    }
    m_384 = 3;
    if (m_389)
        m_384 = 3;
    else
        setUnitInfo();
}
void UnitDetailImageScene::setUnitInfo()
{
    int a338 = m_338;
    float oy = GameLayer::getOffsetY();
    float fw = (float)BaseScene::getScreenWidth();
    float fh = (float)BaseScene::getScreenHeight();
    GraphicUtils::fillRect(a338, 0.0f, oy, fw, fh, cocos2d::ccc3(0, 0, 0));

    int rare = 1;
    if (m_350)
        rare = m_350->getRare();

    std::string s = CommonUtils::getLocalPath("GachaEndCircleGet.sam");
    std::string t = CommonUtils::getLocalPath("GachaEndCircleGetAdd.sam");
    if (m_378) {
        switch (rare) {
        case 3:
            s = CommonUtils::getLocalPath("GachaEndCircleReaGet.sam");
            t = CommonUtils::getLocalPath("GachaEndCircleReaGetAdd.sam");
            break;
        case 4:
            s = CommonUtils::getLocalPath("GachaEndCircleGekiReaGet.sam");
            t = CommonUtils::getLocalPath("GachaEndCircleGekiReaGetAdd.sam");
            break;
        case 5:
        case 6:
        case 7:
            s = CommonUtils::getLocalPath("GachaEndCircleSuperGekiRea.sam");
            t = CommonUtils::getLocalPath("GachaEndCircleSuperGekiReaAdd.sam");
            break;
        case 8:
            s = CommonUtils::getLocalPath("GachaEndCircleSuperGekiReaBlack.sam");
            t = CommonUtils::getLocalPath("GachaEndCircleSuperGekiReaBlackAdd.sam");
            break;
        }
    }
    SuperAnimList::shared()->addAnime(m_33c, s, 160.0f, 320.0f, t);

    {
        std::string u = "eff_page_722_3.plist";
        if (m_378) {
            switch (rare) {
            case 3:
                u = "eff_page_723_3.plist";
                break;
            case 4:
                u = "eff_page_724_3.plist";
                break;
            case 5:
            case 6:
            case 7:
                u = "eff_page_725_3.plist";
                break;
            case 8:
                u = "eff_page_725_3.plist";
                break;
            }
        }
        ParticleAnime* pa = ParticleAnime::create(CommonUtils::getLocalPath(u));
        pa->setLayerID(m_344);
        pa->setPosition(160.0f, 320.0f);
        ParticleAnimeList::shared()->addAnime(pa);
    }

    if (!m_396) {
        std::string pos = m_350->getSummonImgPos(m_408);
        std::vector<std::string> v = CommonUtils::split(pos, ",");
        CommonUtils::StrToFloat(v[4]);
        m_358 = (GameSprite*)getUnitSprite(m_350, m_408, 10, 255);
    }

    int a348 = m_348;
    float sw2 = (float)BaseScene::getScreenWidth();
    GameSprite* bg = GraphicUtils::fillRect(a348, 0.0f, 360.0f, sw2, 63.0f, cocos2d::ccc3(0, 0, 0));
    if (bg)
        bg->setOpacity(40);

    UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");

    {
        UnitCommentMst* cm = (UnitCommentMst*)UnitCommentMstList::shared()->getObjectWithKey(m_350->getUnitID());
        std::string cs = "";
        cs = cm->getCommentSummon();

        int a348b = m_348;
        StringLabelList* sl = GraphicUtils::drawString(a348b, std::string(cs.c_str()), 10.0f, 365.0f, 300.0f, 80.0f,
                                                       GameScene::getSystemColor("WHITE_LABEL"), 2, 16);
        sl->setZorder(100);
        this->setCacheStringLabelList("comment", std::string(), sl);

        UserFontSetting::shared()->resetFont();
    }

    SpriteButton::initForChangeSprite(m_348, 95.5f, 424.0f, 100,
                                      BaseScene::getTextureForResource("size_reset_btn1.png"),
                                      BaseScene::getTextureForResource("size_reset_btn2.png"));

    SuperAnimList::shared()->addAnime(m_348, CommonUtils::getLocalPath("FingerPinchIconL.sam"), 280.0f, 462.0f);

    if (m_396)
        m_398 = 0;
}
void UnitDetailImageScene::setLayoutControl(LayoutControl* a0) { m_208->addObject(a0); }
void UnitDetailImageScene::setParam(UnitMst* mst, bool flag, int n)
{
    m_350 = mst;
    m_378 = flag;
    m_37c = n;
    m_389 = true;
    m_338 = n + 1;
    m_33c = n + 2;
    m_340 = n + 3;
    m_344 = n + 4;
    m_348 = n + 5;
    resetParams();
    m_390 = false;
    m_396 = false;
    m_404 = UserUnitDictionaryList::shared()->isUnitImgType(m_350->getUnitID());
    UserUnitDictionary* d = (UserUnitDictionary*)UserUnitDictionaryList::shared()->getObjectWithUnitID(m_350->getUnitID());
    if (d)
        m_408 = d->getUnitImgType();
}
void UnitDetailImageScene::resetParams()
{
    GameLayer::shared()->getLayer(m_33c)->setScale(1.0f);
    GameLayer::shared()->getLayer(m_340)->setScale(1.0f);
    GameLayer::shared()->getLayer(m_344)->setScale(1.0f);
    GameLayer::shared()->getLayer(m_33c)->setPosition(cocos2d::CCPoint(0.0f, 0.0f));
    GameLayer::shared()->getLayer(m_340)->setPosition(cocos2d::CCPoint(0.0f, 0.0f));
    GameLayer::shared()->getLayer(m_344)->setPosition(cocos2d::CCPoint(0.0f, 0.0f));
    GameLayer::shared()->getLayer(m_33c)->setVisible(true);
    GameLayer::shared()->getLayer(m_344)->setVisible(true);
    m_39c = 0.0f;
    m_3a0 = 1.0f;
    m_3a8 = cocos2d::CCPoint(0.0f, 0.0f);
    m_3c8 = cocos2d::CCPoint(0.0f, 0.0f);
}
void UnitDetailImageScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    slideOutHeader(0.0f);
    if (m_170 & 1)
        return;
    {
        if (m_37c >= 3) {
            for (int i = 2; i < m_37c; i++) {
                if (GameLayer::shared()->getLayer(i)->isVisible())
                    break;
                m_380++;
            }
        }
        for (int i = m_380; i < m_37c; i++)
            GameLayer::shared()->getLayer(i)->setVisible(false);
        GameLayer::shared()->getLayer(m_348)->setVisible(m_394);
        InterfaceLayer::shared()->setMultiTouchEnable(true);
    }
}
void UnitDetailImageScene::onSceneInvisible()
{
    GameScene::onSceneInvisible();
    InterfaceLayer::shared()->setMultiTouchEnable(false);
    resetParams();
    for (int i = m_338; i <= m_348; i++) {
        GameLayer::shared()->clear(i);
    }
    for (int i = m_380; i < m_37c; i++) {
        GameLayer::shared()->getLayer(i)->setVisible(true);
    }
}
void UnitDetailImageScene::initSubHeader()
{
    GameLayer::shared()->clear(0x3a);
}
void UnitDetailImageScene::updateEvent()
{
    if (m_396 && m_398 != -1) {
        int id = m_408;
        std::string s = m_350->getSummonImgPos(id);
        std::vector<std::string> parts = CommonUtils::split(s, ",");
        switch (m_398) {
        case 0:
            m_358 = getUnitSprite(m_350, id, 0x32, 0xff);
            break;
        case 5:
            m_360 = getUnitSprite(m_350, id, 0x28, 0x64);
            break;
        case 10:
            m_368 = getUnitSprite(m_350, id, 0x1e, 0x64);
            break;
        case 15:
            m_370 = getUnitSprite(m_350, id, 0x14, 0x64);
            break;
        default:
            break;
        }
        if (m_358) {
            animUnit(m_358, parts, m_398, 0, false);
        }
        if (m_360) {
            animUnit(m_360, parts, m_398, 5, true);
        }
        if (m_368) {
            animUnit(m_368, parts, m_398, 0xa, true);
        }
        if (m_370) {
            animUnit(m_370, parts, m_398, 0xf, true);
        }
        m_398 = m_398 + 1;
        if (m_398 == 0x28) {
            if (CommonUtils::StrToFloat(parts[4]) != 0.0f) {
                GameUtils::setAnimeFlying(m_358, (cocos2d::CCMutableArray<GameSprite*>*)m_218);
            }
            m_398 = -1;
        }
    }
    if (m_389) {
        if (m_384 == 3) {
            int w20 = m_348 + 1;
            float offY = GameLayer::getOffsetY();
            float sw = (float)BaseScene::getScreenWidth();
            float sh = (float)BaseScene::getScreenHeight();
            cocos2d::_ccColor3B c3 = {255, 255, 255};
            GameSprite* sp = GraphicUtils::fillRect(w20, 0.0f, offY, sw, sh, c3);
            cocos2d::CCFiniteTimeAction* d = cocos2d::CCDelayTime::create(0.0f);
            sp->runAction(cocos2d::CCSequence::create(d, cocos2d::CCFadeOut::create(0.8f), NULL));
            setUnitInfo();
            m_38c = 0x50;
            m_384 = 4;
        }
        if (m_384 == 4) {
            if (m_38c > 0) {
                m_38c = m_38c - 1;
            } else {
                m_389 = false;
                m_384 = 0;
            }
        }
    }
}
GameSprite* UnitDetailImageScene::getUnitSprite(UnitMst* unit, int id, int z, int op)
{
    std::string s = unit->getSummonImgPos(id);
    std::vector<std::string> parts = CommonUtils::split(s, ",");
    float A = CommonUtils::StrToFloat(parts[0]) * 0.5f;
    float B = CommonUtils::StrToFloat(parts[1]) * 0.5f;
    float y = 0.0f;
    y += B;
    float C = CommonUtils::StrToFloat(parts[2]) * 0.5f;
    float D = CommonUtils::StrToFloat(parts[3]) * 0.5f;
    cocos2d::CCTexture2D* tex = CommonUtils::getTextureForLocal(GameUtils::getUnitIllsImage(unit->getUnitID(), "full", id));
    GameSprite* sp = GameSprite::init(tex);
    sp->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
    sp->setPosition(A, y + 20.0f);
    sp->setSize(C, D);
    sp->_setZOrder(z);
    sp->setOpacity(op);
    GameLayer::shared()->addChild(m_340, sp);
    m_3f8 = A + C * 0.5f;
    m_3fc = y + D * 0.5f;
    return sp;
}
void UnitDetailImageScene::animUnit(GameSprite* spr, std::vector<std::string> v, int a, int b, bool flag)
{
    if (!spr) {
        return;
    }
    float A = CommonUtils::StrToFloat(v[0]) * 0.5f;
    float B = CommonUtils::StrToFloat(v[1]) * 0.5f;
    float C = CommonUtils::StrToFloat(v[2]) * 0.5f;
    float E = CommonUtils::StrToFloat(v[3]) * 0.5f;
    int n = a - b;
    float t = ((float)n * 300.0f / -20.0f + 300.0f) / 100.0f + 1.0f;
    float u = 240.0f - B;
    float s12;
    if (u < 0.0f) {
        float x = (B + E) + -240.0f;
        s12 = (t * x - x) * 0.5f;
    } else {
        s12 = t * u - u;
    }
    float w = 160.0f - A;
    if ((unsigned int)n <= 20) {
        float s9 = t * w - w;
        spr->setSize((int)(t * C), (int)(t * E));
        spr->setPosition((160.0f - w) - s9, (240.0f - u) - s12);
    } else if (flag) {
        spr->setOpacity(0);
    }
}
void UnitDetailImageScene::touchesBegan(cocos2d::CCSet* touches, cocos2d::CCEvent* ev)
{
    int n = touches->count();
    m_3e8 += n;
    if (n == 1 && m_3e8 == 1) {
        cocos2d::CCTouch* t = (cocos2d::CCTouch*)touches->anyObject();
        GameScene::touchBegan(t, ev);
        m_3a8 = t->getLocationInView();
        if (isTouchObject(-2000, t)) {
            playCancelSe();
            m_178 |= 4;
            popScene();
            return;
        }
        m_3f0 = clock();
        m_3ec++;
    } else if (n == 2 && m_3e8 == 2) {
        auto it = touches->begin();
        cocos2d::CCPoint p1 = ((cocos2d::CCTouch*)*it)->getLocationInView();
        ++it;
        cocos2d::CCPoint p2 = ((cocos2d::CCTouch*)*it)->getLocationInView();
        float dx = p1.x - p2.x;
        float dy = p1.y - p2.y;
        m_391 = true;
        m_39c = sqrtf(dx * dx + dy * dy);
        m_3ec = 0;
    } else {
        if (n == 1 && m_3e8 == 2) {
            m_39c = 0;
            m_391 = true;
        }
        m_3ec = 0;
    }
    m_392 = false;
}
void UnitDetailImageScene::touchesMoved(cocos2d::CCSet* touches, cocos2d::CCEvent* ev)
{
    int n = touches->count();
    cocos2d::CCTouch* t = (cocos2d::CCTouch*)touches->anyObject();
    GameScene::touchMoved(t, ev);
    int mode = m_3e8;
    if (!m_391) {
        if (n == 1 && mode == 1) {
            m_3c8.x += t->getLocationInView().x - m_3a8.x;
            m_3c8.y -= t->getLocationInView().y - m_3a8.y;
            m_3a8 = t->getLocationInView();
        }
    } else if (n == 2 && mode == 2) {
        auto it = touches->begin();
        cocos2d::CCPoint p1 = ((cocos2d::CCTouch*)*it)->getLocationInView();
        ++it;
        cocos2d::CCPoint p2 = ((cocos2d::CCTouch*)*it)->getLocationInView();
        setPinch(p1, p2);
    }
    auto L = GameLayer::shared()->getLayer(m_340);
    float w = m_358->getWidth() * L->getScaleX();
    float h = m_358->getHeight() * L->getScaleY();
    float left = m_3f8 - w * 0.5f;
    float bottom = m_3fc - h * 0.5f;
    float right = m_3f8 + w * 0.5f;
    float top = m_3fc + h * 0.5f;
    float dx = (m_3f8 - 160.0f) * (L->getScaleX() - 1.0f);
    float dy = (m_3fc - 248.0f) * (L->getScaleY() - 1.0f);
    float gx = w < 160.0f ? 160.0f - w : 0.0f;
    float gy = h < 240.0f ? 240.0f - h : 0.0f;
    float cx = L->getScaleX() * 0.0f + 160.0f;
    float cy = L->getScaleY() * 16.0f + 240.0f;
    if (right + m_3c8.x + dx + gx < cx) {
        m_3c8.x = cx - right - dx - gx;
    } else if (cx < left + m_3c8.x + dx - gx) {
        m_3c8.x = cx - left - dx + gx;
    }
    if (top - m_3c8.y + dy + gy < cy) {
        m_3c8.y = -(cy - top - dy - gy);
    } else if (cy < bottom - m_3c8.y + dy - gy) {
        m_3c8.y = -(cy - bottom - dy + gy);
    }
    GameLayer::shared()->getLayer(m_33c)->setPosition(m_3c8);
    GameLayer::shared()->getLayer(m_340)->setPosition(m_3c8);
    GameLayer::shared()->getLayer(m_344)->setPosition(m_3c8);
    m_3ec = 0;
    m_392 = true;
}
void UnitDetailImageScene::setPinch(const cocos2d::CCPoint& a, const cocos2d::CCPoint& b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float d = sqrtf(dx * dx + dy * dy);
    if (m_39c > 0.0f) {
        float ratio = d / m_39c;
        float v = GameLayer::shared()->getLayer(m_340)->getScale() * ratio;
        float s;
        if (v > 3.0f) {
            s = 3.0f;
        } else {
            s = v;
            if (v < 0.5f) {
                s = 0.5f;
            }
        }
        GameLayer::shared()->getLayer(m_340)->setScale(s);
        if (s == 1.0f) {
            GameLayer::shared()->getLayer(m_33c)->setVisible(true);
            GameLayer::shared()->getLayer(m_344)->setVisible(true);
        } else {
            GameLayer::shared()->getLayer(m_33c)->setVisible(false);
            GameLayer::shared()->getLayer(m_344)->setVisible(false);
        }
    }
    m_39c = d;
}
void UnitDetailImageScene::touchesEnded(cocos2d::CCSet* set, cocos2d::CCEvent* ev)
{
    int n = set->count();
    int left = m_3e8 - n;
    if (left < 0)
        left = 0;
    m_3e8 = left;
    cocos2d::CCTouch* t = (cocos2d::CCTouch*)set->anyObject();
    if (m_3e8 == 0)
        GameScene::touchEnded(t, ev);
    if (m_391) { if (m_3e8 == 0) { m_391 = 0; m_392 = 0; } return; }
    if (n != 1) { if (m_3e8 == 0) { m_391 = 0; m_392 = 0; } return; }
    if (!m_392) {
                if (isTouchObject(-0x1382, t)) {
                    playOkSe();
                    unitImgTypeChange();
                    return;
                }
                if (isTouchObject(0x64, t)) {
                    playOkSe();
                    resetParams();
                } else if (m_394 != 0) {
                    if (!commnetTypeChange()) {
                        m_394 = !m_394;
                        GameLayer::shared()->getLayer(m_348)->setVisible(m_394);
                    }
                } else {
                    m_400 = 0;
                    commnetTypeChange();
                    m_394 = !m_394;
                    GameLayer::shared()->getLayer(m_348)->setVisible(m_394);
                }
                m_3ec = 0;
    }
    if (m_3e8 == 0) {
        m_391 = 0;
        m_392 = 0;
    }
}
void UnitDetailImageScene::unitImgTypeChange()
{
    if (m_350) {
        UserUnitDictionary* d = UserUnitDictionaryList::shared()->getObjectWithUnitID(m_350->getUnitID());
        if (d) {
            unsigned int imgType = d->getUnitImgType();
            m_408 = imgType < 2 ? 2 : 1;
            UserUnitDictionaryList::shared()->unitImgTypeSet(m_350->getUnitID(), m_408);
            unitImgUp();
        }
    }
}
bool UnitDetailImageScene::commnetTypeChange()
{
    UnitCommentMst* mst = (UnitCommentMst*)UnitCommentMstList::shared()->getObjectWithKey(m_350->getUnitID());
    std::string desc = "";
    bool ret = false;
    if (mst) {
        StringLabelList* list = getCacheStringLabelList("comment", std::string());
        if (list) {
            if (m_400 == 0) {
                m_400 = 1;
                desc = mst->getCommentSummon();
                if (!desc.empty()) {
                    list->changeString(desc, false);
                    ret = true;
                }
            }
            if (!ret && m_400 == 1) {
                m_400 = 2;
                desc = mst->getCommentMix();
                if (!desc.empty()) {
                    list->changeString(desc, false);
                    ret = true;
                }
            }
            if (!ret && m_400 == 2) {
                m_400 = 3;
                desc = mst->getCommentEvo();
                if (!desc.empty()) {
                    list->changeString(desc, false);
                    ret = true;
                }
            }
        }
    }
    return ret;
}
void UnitDetailImageScene::touchesCancelled(cocos2d::CCSet* set, cocos2d::CCEvent* ev)
{
    touchesEnded(set, ev);
}
bool UnitDetailImageScene::touchBackPressed()
{
    playCancelSe();
    m_178 |= 4;
    popScene();
    return true;
}
long long UnitDetailImageScene::millisecondNow()
{
    struct { long tv_sec; int tv_usec; } tv;
    cocos2d::CCTime::gettimeofdayCocos2d((cocos2d::cc_timeval*)&tv, NULL);
    return tv.tv_sec * 1000 + tv.tv_usec / 1000;
}
void UnitDetailImageScene::unitImgUp()
{
    if (m_358) {
        GameLayer::shared()->removeChild(m_358);
        m_358 = nullptr;
    }
    std::string pos = m_350->getSummonImgPos(m_408);
    std::vector<std::string> v = CommonUtils::split(pos, ",");
    CommonUtils::StrToFloat(v[4]);
    m_358 = getUnitSprite(m_350, m_408, 10, 0xff);
}
