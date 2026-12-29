// UnitDetailCommentScene: functions in the order of the library
#include "UnitDetailCommentScene.hpp"
#include "BaseScene.hpp"
#include "CommonUtils.hpp"
#include "DailyTaskBonusMst.hpp"
#include "DailyTaskBonusMstList.hpp"
#include "DailyTaskMst.hpp"
#include "DailyTaskMstList.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCacheList.hpp"
#include "MissionRepeatConfigInfo.hpp"
#include "OpeUserUnitInfoList.hpp"
#include "ParticleAnime.hpp"
#include "ParticleAnimeList.hpp"
#include "ResummonGachaObjectManager.hpp"
#include "ScrlLayer.hpp"
#include "SoundPlayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "SummonsAnimeScene2.hpp"
#include "SummonsTopScene.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "UnitCommentMst.hpp"
#include "UnitCommentMstList.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitStatusInfo.hpp"
#include "UserFontSetting.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitResummonInfoSgList.hpp"
using namespace cocos2d;

UnitDetailCommentScene::UnitDetailCommentScene() : GameScene("UnitDetailCommentScene") {
    m_381 = false;
    m_348 = nullptr;
    m_378 = 0;
    m_370 = false;
    m_358 = nullptr;
    m_374 = 2;
    m_338 = 3;
    m_33c = 4;
    m_368 = nullptr;
    m_37c = 0x29;
    m_380 = false;
    m_388 = true;
    m_382 = false;
    m_38c = -1;
    m_390 = false;
    m_340 = 5;
    m_392 = false;
    m_344 = 6;
    m_360 = nullptr;
    m_350 = nullptr;
    m_389 = false;
    m_394 = 0xe1;
}
void UnitDetailCommentScene::setLayerID() {
    m_338 = m_374 + 1;
    m_33c = m_374 + 2;
    m_340 = m_374 + 3;
    m_344 = m_374 + 4;
}
UnitDetailCommentScene::~UnitDetailCommentScene() {
}
void UnitDetailCommentScene::initConnect() { m_170 &= 4294963199; }
void UnitDetailCommentScene::downloadFiles() { m_170 &= 4294959103; }
void UnitDetailCommentScene::loadFiles() { m_170 &= 4294950911; }
void UnitDetailCommentScene::initialize() {
    m_382 = true;
    m_378 = 4;
    if (MissionRepeatConfigInfo::shared()->getAutoRepeatFlg()) {
        CommonUtils::setSleepEnable(true);
    }
    if (m_382) {
        m_378 = 4;
    } else {
        setUnitInfo();
    }
}
extern bool FUNC_RESUMMON_GACHA;
void UnitDetailCommentScene::setUnitInfo()
{
    if (!m_348)
        return;

    UnitMst* mst = UnitMstList::shared()->getObject(m_348->getUnitID());
    if (!mst)
        return;

    {
        std::string pos = mst->getSummonImgPosDef();
        std::vector<std::string> v = CommonUtils::split(pos, ",");
float ox = 0.0f;
float oy = 0.0f;
float px = CommonUtils::StrToFloat(v[0]) * 0.5f + ox;
float py = CommonUtils::StrToFloat(v[1]) * 0.5f + oy;
float w = CommonUtils::StrToFloat(v[2]) * 0.5f;
float h = CommonUtils::StrToFloat(v[3]) * 0.5f;
        cocos2d::CCTexture2D* tex = CommonUtils::getTextureForLocal(GameUtils::getUnitIllsImageDef(mst->getUnitID(), "full"));
        GameSprite* sp = GameSprite::init(tex);
        sp->setAnchorPoint(cocos2d::CCPoint(0.0f, 0.5f));
        sp->setOpacity(50);
float dx = 160.0f - px;
float dy = 240.0f - py;
float sh = h * 5.0f;
float mx = dx * 5.0f - dx;
float off = 0.0f;
if (dy < 0.0f)
    off = sh * 0.25f;
sp->setSize(w * 5.0f, sh);
sp->setPosition(160.0f - dx - mx, py + h * 0.5f - off);
        GameLayer::shared()->addChild(m_338, sp);
    }

    int rare = mst->getRare();
    if (m_348)
        rare = mst->getRare(m_348->getUserUnitID());

    {
        std::string s = CommonUtils::getLocalPath("GachaEndCircleGet.sam");
        std::string t = CommonUtils::getLocalPath("GachaEndCircleGetAdd.sam");
        if (m_370) {
            switch (rare) {
            case 5:
            case 6:
            case 7:
                s = CommonUtils::getLocalPath("GachaEndCircleSuperGekiRea.sam");
                t = CommonUtils::getLocalPath("GachaEndCircleSuperGekiReaAdd.sam");
                break;
            case 8:
            case 9:
                s = CommonUtils::getLocalPath("GachaEndCircleSuperGekiReaBlack.sam");
                t = CommonUtils::getLocalPath("GachaEndCircleSuperGekiReaBlackAdd.sam");
                break;
            case 3:
                s = CommonUtils::getLocalPath("GachaEndCircleReaGet.sam");
                t = CommonUtils::getLocalPath("GachaEndCircleReaGetAdd.sam");
                break;
            case 4:
                s = CommonUtils::getLocalPath("GachaEndCircleGekiReaGet.sam");
                t = CommonUtils::getLocalPath("GachaEndCircleGekiReaGetAdd.sam");
                break;
            }
        }
        SuperAnimEx* anime = SuperAnimList::shared()->addAnime(m_338, s, 160.0f, 300.0f, t);
        anime->setScale(anime->getScale());

        {
            std::string u = "eff_page_722_3.plist";
            if (m_370) {
                switch (rare) {
                case 5:
                case 6:
                case 7:
                    u = "eff_page_725_3.plist";
                    break;
                case 8:
                case 9:
                    u = "eff_page_725_3.plist";
                    break;
                case 3:
                    u = "eff_page_723_3.plist";
                    break;
                case 4:
                    u = "eff_page_724_3.plist";
                    break;
                }
            }
            ParticleAnime* pa = ParticleAnime::create(CommonUtils::getLocalPath(u));
            pa->setLayerID(m_340);
            pa->setPosition(160.0f, 300.0f);
            ParticleAnimeList::shared()->addAnime(pa);
        }

        if (!m_389) {
            std::string pos = mst->getSummonImgPosDef();
            std::vector<std::string> v = CommonUtils::split(pos, ",");
            float fly = CommonUtils::StrToFloat(v[4]);
            m_350 = getUnitSprite(mst, 10, 255);
            if (fly != 0.0f && m_350)
                GameUtils::setAnimeFlying(m_350, (cocos2d::CCMutableArray<GameSprite*>*)m_218);
        }

        {
            std::string se = "";
            std::string seAdd = "";
            switch (rare) {
            case 1:
                se = "GachaGet.sam";
                seAdd = "GachaGetAdd.sam";
                SoundPlayer::shared()->playLocalSe("bf114_zin_unit_get1.mp3");
                break;
            case 2:
                se = "GachaGet.sam";
                seAdd = "GachaGetAdd.sam";
                SoundPlayer::shared()->playLocalSe("bf114_zin_unit_get1.mp3");
                break;
            case 3:
                se = "GachaReaGet.sam";
                seAdd = "GachaReaGetAdd.sam";
                SoundPlayer::shared()->playLocalSe("bf116_zin_unit_get3.mp3");
                break;
            case 4:
                se = "GachaGekiRea.sam";
                seAdd = "GachaGekiReaAdd.sam";
                SoundPlayer::shared()->playLocalSe("bf116_zin_unit_get3.mp3");
                break;
            default:
                if (rare == 5 || rare == 6) {
                    se = "GachaSuperGekiRea.sam";
                    seAdd = "GachaSuperGekiReaAdd.sam";
                    SoundPlayer::shared()->playLocalSe("bf118_zin_unit_get5.mp3");
                } else if (rare == 7) {
                    if (m_381 || !UnitMstList::shared()->getObjectIDEf(m_348->getUnitID())) {
                        se = "GachaSuperGekiRea.sam";
                        seAdd = "GachaSuperGekiReaAdd.sam";
                    } else {
                        se = "GachaSuperGekiReaBlack.sam";
                        seAdd = "GachaSuperGekiReaBlackAdd.sam";
                    }
                    SoundPlayer::shared()->playLocalSe("bf314_zin_unit_get7.mp3");
                } else if (rare == 8 || rare == 9) {
                    if (m_348->getOmniLevel() > 0) {
                        se = "OmniBoost.sam";
                        seAdd = "OmniBoostAdd.sam";
                    } else {
                        se = "GensouShinka.sam";
                        seAdd = "GensouShinkaAdd.sam";
                    }
                    SoundPlayer::shared()->playLocalSe("bf314_zin_unit_get7.mp3");
                }
                break;
            }
            SuperAnimList::shared()->addAnime(m_33c, CommonUtils::getLocalPath(se), 160.0f, 70.0f, 0, 100,
                                              CommonUtils::getLocalPath(seAdd));
        }

        GameSprite* bg = GraphicUtils::fillRect(m_33c, 0.0f, 350.0f, (float)BaseScene::getScreenWidth(), 90.0f, cocos2d::ccc3(0, 0, 0));
        if (bg)
            bg->setOpacity(40);

        UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");

        UnitCommentMst* cm = (UnitCommentMst*)UnitCommentMstList::shared()->getObjectWithKey(mst->getUnitID());
        {
        std::string cs = "";
        if (m_381)
            cs = "<center>" + cm->getCommentEvo() + "</center>";
        else
            cs = "<center>" + cm->getCommentSummon() + "</center>";

        StringLabelList* sl = GraphicUtils::drawString(m_33c, std::string(cs.c_str()), 10.0f, 345.0f, 300.0f, 90.0f,
                                                       GameScene::getSystemColor("WHITE_LABEL"), 5, 16);
        sl->setZorder(100);
        UserFontSetting::shared()->resetFont();
        }

        if (m_389)
            m_38c = 0;

        if (FUNC_RESUMMON_GACHA && UserUnitResummonInfoSgList::shared()->getCount() > 0) {
            SpriteButton* btn = SpriteButton::initForChangeSprite(m_33c, 0.0f, 0.0f, 2,
                BaseScene::getTextureForResource("sub_m_btn1.png"),
                BaseScene::getTextureForResource("skip_btn_label1.png"),
                BaseScene::getTextureForResource("sub_m_btn2.png"),
                BaseScene::getTextureForResource("skip_btn_label2.png"));
            float bx = 320.0f - btn->getContentSize().width;
            btn->updatePosition(bx, 480.0f - btn->getContentSize().height);
        }
    }
}
void UnitDetailCommentScene::setLayoutControl(LayoutControl* a0) { m_208->addObject(a0); }
void UnitDetailCommentScene::setIsFixGacha(bool a0) { m_390 = a0; }
extern bool FUNC_GACHA_SEQUENCE;
extern bool FUNC_GACHA_FIX;
void UnitDetailCommentScene::setParamSummon(UserUnitInfo* u, bool f, int id) {
    m_348 = u;
    m_370 = f;
    m_374 = id;
    bool seq = FUNC_GACHA_SEQUENCE;
    UserState* us = UserState::shared();
    if (!seq ||
        (us->getGachaDrawCnt() <= 1 && (int)OpeUserUnitInfoList::shared()->m_0.size() <= 1)) {
        if (seq) {
            us = UserState::shared();
        }
        if (us->noOfGachaRequests() >= 2) {
            m_37c = 0x18c7c;
        } else if (!UserState::shared()->getMultiGachaIapId().empty()) {
            m_37c = 0x18c7c;
        } else if (FUNC_GACHA_FIX && UserState::shared()->getGachaType() == 3) {
            m_37c = 0xee;
        } else {
            m_37c = 0xe1;
        }
    } else {
        if (m_370) {
            UserState::shared()->setGachaIndexAdd();
            if (UserState::shared()->getGachaIndex() == (int)OpeUserUnitInfoList::shared()->m_0.size()) {
                m_37c = 0xe1;
            } else {
                m_37c = 0xe4;
            }
        } else {
            m_37c = 0xe5;
        }
    }
    m_382 = true;
    setLayerID();
    m_388 = false;
    m_389 = true;
}
void UnitDetailCommentScene::setParamSummonList(UserUnitInfo* u, int id) {
    m_37c = 0xe5;
    m_348 = u;
    m_370 = false;
    m_388 = false;
    m_380 = true;
    m_382 = true;
    m_374 = id;
    m_338 = id + 1;
    m_33c = id + 2;
    m_340 = id + 3;
    m_344 = id + 4;
}
void UnitDetailCommentScene::setParamMissionResult(UserUnitInfo* u, int id) {
    m_380 = true;
    m_370 = false;
    m_382 = false;
    m_348 = u;
    m_374 = id;
    m_338 = id + 1;
    m_33c = id + 2;
    m_340 = id + 3;
    m_344 = id + 4;
}
void UnitDetailCommentScene::setParamUnitEvoResult(UserUnitInfo* u, int id, bool f) {
    m_382 = true;
    m_380 = false;
    m_370 = false;
    m_348 = u;
    m_374 = id;
    m_37c = 0x13d;
    m_381 = f;
    m_338 = id + 1;
    m_33c = id + 2;
    m_340 = id + 3;
    m_344 = id + 4;
    m_388 = false;
    m_389 = true;
}
void UnitDetailCommentScene::setParamUnitEvoResult(UserUnitInfo* u, int id, bool f, bool g) {
    m_389 = true;
    m_370 = g;
    m_380 = false;
    m_382 = true;
    m_37c = 0x13d;
    m_374 = id;
    m_381 = f;
    m_348 = u;
    setLayerID();
    m_388 = false;
}
void UnitDetailCommentScene::onSceneVisible() {
    GameScene::onSceneVisible();
    if (m_388) {
        slideOutHeader();
        slideOutTicker();
    }
    if (m_378 == 2) {
        if (m_381) {
            slideOutHeader(0.0f);
            m_378 = 6;
        } else {
            float top = GameLayer::getOffsetY();
            float half = GameLayer::getOffsetY();
            GraphicUtils::fillRect(0x42, 0.0f, top, 320.0f, 480.0f - (half + half), cocos2d::_ccColor3B());
            m_378 = 3;
        }
    }
    if (!(m_170 & 1)) {
        if (m_380) {
            for (int i = 2; i < m_374; i++) {
                GameLayer::shared()->getLayer(i)->setVisible(false);
            }
        } else {
            GameLayer::shared()->clearWork();
        }
    }
}
void UnitDetailCommentScene::onSceneInvisible() {
    GameScene::onSceneInvisible();
    if (!m_380 && !m_390) {
        return;
    }
    for (int i = m_338; i <= m_340; i++) {
        GameLayer::shared()->clear(i);
    }
    for (int i = 2; i < m_374; i++) {
        GameLayer::shared()->getLayer(i)->setVisible(true);
    }
}
void UnitDetailCommentScene::initSubHeader() {  }
void UnitDetailCommentScene::updateEvent()
{
    if (m_378 == 1) {
        if (FUNC_RESUMMON_GACHA && ResummonGachaObjectManager::shared()->getGachaUnitsList()->count() != 0) {
            pushUnitDetailScene(new UnitStatusInfo(m_348, false), m_344, false, true, 1);
        } else {
            pushUnitDetailScene(new UnitStatusInfo(m_348, false), m_344, 1);
        }
        m_378 = 2;
    }
    if (m_378 == 6) {
        bool found = false;
        for (int i = 0; i < DailyTaskMstList::shared()->getCount(); i++) {
            if (DailyTaskMstList::shared()->getObject(i)->getTypeKey() == "UU") {
                if (DailyTaskMstList::shared()->getObject(i)->getTimesCompleted() == DailyTaskMstList::shared()->getObject(i)->getTaskCount()) {
                    std::string title1 = getText("DAILYTASK_TASK_COMPLETE");
                    std::string title2 = getText("DAILYTASK_TASK_COMPLETE2");
                    std::string title3 = getText("DAILYTASK_TASK_COMPLETE3");
                    int points = UserTeamInfo::shared()->getBravePointsCurrent();
                    if (DailyTaskMstList::shared()->getTaskCompleteCount() >= 3) {
                        DailyTaskBonusMst* bonus = DailyTaskBonusMstList::shared()->getObject(0);
                        if (bonus) {
                            points -= bonus->getBonusBravePoints();
                        } else {
                            points -= 20;
                        }
                    }
                    std::string body = "<center>" + title1 + "</center><br>";
                    body += "<center>" + DailyTaskMstList::shared()->getObject(i)->getTypeTitle() + "</center><br>";
                    body += "<center>" + DailyTaskMstList::shared()->getObject(i)->getTypeDescription() + "</center><br><br><br><br>";
                    body += "<center>" + title2;
                    body += CommonUtils::IntToString(DailyTaskMstList::shared()->getObject(i)->getTaskBravePoints()) + "BP</center><br>";
                    body += "<center>" + title3;
                    body += CommonUtils::IntToString(points) + "</center><br>";
                    GraphicUtils::fillRect(56, 0.0f, GameLayer::getOffsetY(), 320.0f, 480.0f - GameLayer::getOffsetY() * 2.0f, -1000, ccc3(0, 0, 0));
                    changeNoticeScene(0, body, true, -1);
                    m_378 = 7;
                    found = true;
                }
            }
        }
        if (!found) {
            m_378 = 3;
        }
    }
    if (m_378 == 8) {
        if (DailyTaskMstList::shared()->getTaskCompleteCount() >= 3) {
            std::string title1 = getText("DAILYTASK_TASK_COMPLETE_BONUS");
            std::string title2 = getText("DAILYTASK_TASK_COMPLETE_BONUS2");
            std::string title3 = getText("DAILYTASK_TASK_COMPLETE2");
            std::string title4 = getText("DAILYTASK_TASK_COMPLETE3");
            std::string points = "";
            DailyTaskBonusMst* bonus = DailyTaskBonusMstList::shared()->getObject(0);
            if (bonus) {
                points = CommonUtils::IntToString(bonus->getBonusBravePoints());
            }
            std::string body = "<center>" + title1 + "</center><br>";
            body += "<center>" + title2 + "</center><br>";
            body += "<center>" + title3 + points + "BP</center><br>";
            body += "<center>" + title4;
            body += CommonUtils::IntToString(UserTeamInfo::shared()->getBravePointsCurrent()) + "</center><br>";
            GraphicUtils::fillRect(56, 0.0f, GameLayer::getOffsetY(), 320.0f, 480.0f - GameLayer::getOffsetY() * 2.0f, -1000, ccc3(0, 0, 0));
            changeNoticeScene(1, body, true, -1);
            m_378 = 9;
        } else {
            m_378 = 3;
        }
    }
    if (m_378 == 3) {
        if (m_388) {
            slideInHeader();
            slideInFooter();
        }
        if (m_380) {
            if (MissionRepeatConfigInfo::shared()->getAutoRepeatFlg()) {
                CommonUtils::setSleepEnable(false);
            }
            m_178 |= 4;
            popScene();
        } else if (FUNC_RESUMMON_GACHA && ResummonGachaObjectManager::shared()->getGachaUnitsList()->count() != 0) {
            ResummonGachaObjectManager::shared()->getGachaUnitsList()->removeObjectAtIndex(0);
            ResummonGachaObjectManager::shared()->getGachaEffectsList()->removeObjectAtIndex(0);
            if (ResummonGachaObjectManager::shared()->getGachaUnitsList()->count() == 0) {
                changeSceneWithSceneID(101810);
            } else {
                UserState::shared()->setSelectUserUnitID(ResummonGachaObjectManager::shared()->getGachaUnitsList()->getObjectAtIndex(0)->getCString());
                UserState::shared()->setGachaEffectID(ResummonGachaObjectManager::shared()->getGachaEffectsList()->getObjectAtIndex(0)->getCString());
                changeSceneWithSceneID(228);
            }
            return;
        } else {
            if (m_37c == 225 || m_37c == 228 || m_37c == 229) {
                m_178 |= 4;
                if (m_37c == 228) {
                    slideOutHeader();
                }
            }
            if (m_392) {
                switch (m_37c) {
                case 225: {
                    SummonsTopScene* scene = new SummonsTopScene();
                    scene->setChallengeArenaFlg(m_394);
                    changeScene(scene);
                    break;
                }
                case 228: {
                    SummonsAnimeScene2* scene = new SummonsAnimeScene2();
                    scene->setChallengeArenaFlg(m_394);
                    changeScene(scene);
                    break;
                }
                default:
                    changeSceneWithSceneID(m_37c);
                    break;
                }
            } else {
                changeSceneWithSceneID(m_37c);
            }
        }
    }
    if (m_389 && m_38c != -1) {
        if (!m_348) {
            return;
        }
        UnitMst* mst = UnitMstList::shared()->getObject(m_348->getUnitID());
        if (!mst) {
            return;
        }
        std::string pos = mst->getSummonImgPosDef();
        std::vector<std::string> v = CommonUtils::split(pos, ",");
        switch (m_38c) {
        case 0:
            m_350 = getUnitSprite(mst, 50, 255);
            break;
        case 10:
            m_360 = getUnitSprite(mst, 30, 100);
            break;
        case 5:
            m_358 = getUnitSprite(mst, 40, 100);
            break;
        case 15:
            m_368 = getUnitSprite(mst, 20, 100);
            break;
        }
        if (m_350) {
            animUnit(m_350, v, m_38c, 0, false);
        }
        if (m_358) {
            animUnit(m_358, v, m_38c, 5, true);
        }
        if (m_360) {
            animUnit(m_360, v, m_38c, 10, true);
        }
        if (m_368) {
            animUnit(m_368, v, m_38c, 15, true);
        }
        m_38c++;
        if (m_38c == 40) {
            if (CommonUtils::StrToFloat(v[4]) != 0.0f) {
                GameUtils::setAnimeFlying(m_350, (CCMutableArray<GameSprite*>*)m_218);
            }
            m_38c = -1;
        }
    }
    if (m_382) {
        switch (m_378) {
        case 4: {
            CCNode* rect = (CCNode*)GraphicUtils::fillRect(m_344 + 1, 0.0f, GameLayer::getOffsetY(), BaseScene::getScreenWidth(), BaseScene::getScreenHeight(), ccc3(255, 255, 255));
            rect->runAction(CCSequence::create(CCDelayTime::create(0.0f), CCFadeOut::create(0.8f), NULL));
            setUnitInfo();
            m_384 = 80;
            m_378 = 5;
        }
        case 5:
            if (m_384 > 0) {
                m_384--;
            } else {
                m_382 = false;
                m_378 = 0;
            }
            break;
        }
    }
}
GameSprite* UnitDetailCommentScene::getUnitSprite(UnitMst* unit, int z, int op)
{
    std::string s = unit->getSummonImgPosDef();
    std::vector<std::string> parts = CommonUtils::split(s, ",");
    float x = 0.0f;
    float y = 0.0f;
    x += CommonUtils::StrToFloat(parts[0]) * 0.5f;
    y += CommonUtils::StrToFloat(parts[1]) * 0.5f;
    float C = CommonUtils::StrToFloat(parts[2]) * 0.5f;
    float D = CommonUtils::StrToFloat(parts[3]) * 0.5f;
    cocos2d::CCTexture2D* tex = CommonUtils::getTextureForLocal(GameUtils::getUnitIllsImageDef(unit->getUnitID(), "full"));
    GameSprite* sp = GameSprite::init(tex);
    sp->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
    sp->setPosition(x, y);
    sp->setSize(C, D);
    sp->_setZOrder(z);
    sp->setOpacity(op);
    GameLayer::shared()->addChild(m_33c, sp);
    return sp;
}
void UnitDetailCommentScene::animUnit(GameSprite* spr, std::vector<std::string> v, int a, int b, bool flag)
{
    if (!spr) {
        return;
    }
    float x = 0.0f;
    float y = 0.0f;
    x += CommonUtils::StrToFloat(v[0]) * 0.5f;
    y += CommonUtils::StrToFloat(v[1]) * 0.5f;
    float C = CommonUtils::StrToFloat(v[2]) * 0.5f;
    float E = CommonUtils::StrToFloat(v[3]) * 0.5f;
    int n = a - b;
    float t = ((float)n * 300.0f / -20.0f + 300.0f) / 100.0f + 1.0f;
    float u = 240.0f - y;
    float s12;
    if (u < 0.0f) {
        float q = (y + E) + -240.0f;
        s12 = (t * q - q) * 0.5f;
    } else {
        s12 = t * u - u;
    }
    float w = 160.0f - x;
    if ((unsigned int)n <= 20) {
        float s9 = t * w - w;
        spr->setSize((int)(t * C), (int)(t * E));
        float off = 0.0f;
        spr->setPosition((160.0f - w) - s9, (240.0f - u) - s12 + off);
    } else if (flag) {
        spr->setOpacity(0);
    }
}
bool UnitDetailCommentScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchBegan(t, e);
    if (isTouchObject(2, t)) {
        if (FUNC_RESUMMON_GACHA) {
            if (UserUnitResummonInfoSgList::shared()->getCount() >= 1) {
                changeSceneWithSceneID(0x18db2);
            }
        }
    } else {
        if ((m_378 & ~1) != 2 && !m_382) {
            if (m_37c == 0xe5) m_378 = 3;
            else m_378 = 1;
        }
    }
    return true;
}
bool UnitDetailCommentScene::ignoreDetailsDisplay(bool v) {
    m_391 = v;
    return true;
}
void UnitDetailCommentScene::noticeOK(int v) {
    if (v == 0) {
        m_378 = 8;
    } else if (v == 1) {
        slideInHeader();
        m_378 = 3;
    }
}
void UnitDetailCommentScene::setChallengeArenaFlg(int a0) { m_392 = 1; m_394 = a0; }
