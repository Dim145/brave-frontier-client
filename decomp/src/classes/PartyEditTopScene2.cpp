// PartyEditTopScene2: functions in the order of the library
#include "PartyEditTopScene2.hpp"
#include "AreaMst.hpp"
#include "AreaMstList.hpp"
#include "BasePartyInfoList.hpp"
#include "BaseScene.hpp"
#include "BitmapLabelEx.hpp"
#include "CampaignDeckEditRequest.hpp"
#include "CampaignInfo.hpp"
#include "CampaignMissionMst.hpp"
#include "CampaignPartyDeckList.hpp"
#include "CampaignPartyScene.hpp"
#include "ColosseumClassInfo.hpp"
#include "ColosseumClassInfoList.hpp"
#include "ColosseumClassMstList.hpp"
#include "ColosseumCommonInfo.hpp"
#include "ColosseumFormationMst.hpp"
#include "ColosseumFormationMstList.hpp"
#include "ColosseumFormationSelectScene.hpp"
#include "ColosseumGivingSelectScene.hpp"
#include "ColosseumPartySetScene.hpp"
#include "ColosseumSupportMst.hpp"
#include "ColosseumSupportMstList.hpp"
#include "CommonUtils.hpp"
#include "ConnectRequestList.hpp"
#include "DeckEditRequest.hpp"
#include "DefineMst.hpp"
#include "DungeonMst.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeCache.hpp"
#include "EdgeAnimeList.hpp"
#include "FileLoader.hpp"
#include "FriendInfo.hpp"
#include "FrontierGateUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "GuestUnitMst.hpp"
#include "GuestUnitMstList.hpp"
#include "GuildDeckEditRequest.hpp"
#include "GuildPartyDeckList.hpp"
#include "GuildRaidInfo.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "MissionCheckScene.hpp"
#include "NewTrialFriendSelectScene.hpp"
#include "NewTrialMissionCheckScene.hpp"
#include "PartyEditListScene2.hpp"
#include "PartyEditScrlPage.hpp"
#include "RaidFriendRemoveRequest.hpp"
#include "RaidInfo.hpp"
#include "RaidRoomInfo.hpp"
#include "RaidUpDateCashRequest.hpp"
#include "RaidWorldMst.hpp"
#include "SandbagCheckScene.hpp"
#include "SaveData.hpp"
#include "ScriptEngine.hpp"
#include "ScrlLayer.hpp"
#include "ScrlObjectList.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "SummonerImageMstList.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "TouchObject.hpp"
#include "TrialDeckEditRequest.hpp"
#include "TutorialInfoPopup.hpp"
#include "UnitDetailUserUnitScene.hpp"
#include "UnitExSkillGiveListMixElemScene.hpp"
#include "UnitExSkillGiveListSellScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitSellTopScene2.hpp"
#include "UnitStatusInfo.hpp"
#include "UserColosseumPartyDeckList.hpp"
#include "UserConfigInfo.hpp"
#include "UserFontSetting.hpp"
#include "UserInfo.hpp"
#include "UserPartyDeck.hpp"
#include "UserPartyDeckList.hpp"
#include "UserPartyInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserTrialInfo.hpp"
#include "UserTrialPartyDeckList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoBase.hpp"
#include "UserUnitInfoList.hpp"
#include "Utils.hpp"
#include <math.h>
#include <utility>
using namespace cocos2d;

PartyEditTopScene2::PartyEditTopScene2() : GameScene("PartyEditTopScene2")
{
    m_3d8 = 2;
    m_380 = new cocos2d::CCMutableArray<EdgeAnime*>();
    m_388 = new cocos2d::CCMutableArray<UserPartyDeck*>();
    UserConfigInfo::shared()->getPartyEditDispMode();
    m_580 = false;
    m_581 = false;
    m_582 = false;
    m_340 = nullptr;
    m_3f0 = false;
    m_3fd = false;
    m_588 = false;
    m_3c0 = false;
    m_3c1 = false;
    m_3c8 = false;
    m_4f8 = false;
    m_4fc = 0;
    m_3b4 = false;
    m_3b5 = false;
    m_3b6 = false;
    m_3b7 = false;
    m_3b8 = false;
    m_378 = true;
    m_390 = nullptr;
    m_398 = nullptr;
    m_3a0 = nullptr;
    m_3a8 = nullptr;
    m_500 = 41;
    m_504 = 41;
    m_508 = false;
    m_509 = false;
    m_558 = true;
    m_55a = false;
    m_560 = "0";
    m_4e8 = 0;
    m_4ec = 0;
    m_3dc = 0;
    m_3f8 = 0;
    m_450 = 0;
    m_458 = nullptr;
    m_480.x = 0.0f; m_480.y = 0.0f;
    m_4a0.x = 0.0f; m_4a0.y = 0.0f;
    m_4c0.x = 0.0f; m_4c0.y = 0.0f;
    m_460.assign(std::string(), 0, 0);
    m_448 = nullptr;
    m_4e0 = nullptr;
    m_50a = false;
    m_3fc = true;
    m_50c = 41;
    m_400 = new cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>();
    m_408 = new cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>();
    m_410 = new cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>();
    m_418 = new cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>();
    m_420 = new cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>();
    m_428 = new cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>();
    m_430 = new cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>();
    m_438 = new cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>();
    m_338 = 0;
    m_511 = false;
    m_512 = false;
    m_4f0 = 0;
    m_514 = -1;
    m_540 = false;
    m_559 = false;
    int n;
    if (m_4f8) {
        n = UserColosseumPartyDeckList::shared()->getCount();
    } else if (m_3b8) {
        n = UserTrialPartyDeckList::shared()->getCount();
    } else if (m_3c0) {
        n = 1;
    } else if (m_3c8) {
        n = CampaignPartyDeckList::shared()->getCount();
    } else {
        n = UserPartyDeckList::shared()->getCount();
    }
    for (int i = 0; i < n; i++) {
        m_518.push_back(0);
    }
    m_583 = false;
    m_584 = 41;
    m_590 = false;
}
void PartyEditTopScene2::moveDataInit() {
    if (m_458) {
        EdgeAnimeList::shared()->removeAnime(m_458);
        m_458 = nullptr;
    }
    m_480.x = 0.0f;
    m_480.y = 0.0f;
    m_4a0.x = 0.0f;
    m_4a0.y = 0.0f;
    m_4c0.x = 0.0f;
    m_4c0.y = 0.0f;
    m_460 = "";
}
PartyEditTopScene2::~PartyEditTopScene2() {
    removeMask(0x42);
    if (m_340) m_340->release();
    for (unsigned int i = 0; i < m_380->count(); i++) {
        EdgeAnime* e = m_380->getObjectAtIndex(i);
        EdgeAnimeList::shared()->removeAnime(e);
    }
    m_380->release();
    m_388->release();
    m_400->removeAllObjects();
    if (m_400->retainCount()) m_400->release();
    m_400 = nullptr;
    m_408->removeAllObjects();
    if (m_408->retainCount()) m_408->release();
    m_408 = nullptr;
    m_410->removeAllObjects();
    if (m_410->retainCount()) m_410->release();
    m_410 = nullptr;
    m_418->removeAllObjects();
    if (m_418->retainCount()) m_418->release();
    m_418 = nullptr;
    m_420->removeAllObjects();
    if (m_420->retainCount()) m_420->release();
    m_420 = nullptr;
    m_428->removeAllObjects();
    if (m_428->retainCount()) m_428->release();
    m_428 = nullptr;
    m_430->removeAllObjects();
    if (m_430->retainCount()) m_430->release();
    m_430 = nullptr;
    m_438->removeAllObjects();
    if (m_438->retainCount()) m_438->release();
    m_438 = nullptr;
    if (m_3fc) EdgeAnimeCache::shared()->removeAllObjects();
}
void PartyEditTopScene2::removeUnitAnime() {
    for (unsigned int i = 0; i < m_380->count(); i++) {
        EdgeAnime* e = m_380->getObjectAtIndex(i);
        EdgeAnimeList::shared()->removeAnime(e);
    }
}
void PartyEditTopScene2::initConnect() { m_170 &= 4294963199; }
void PartyEditTopScene2::downloadFiles() {
    m_170 |= 0x2000;
    requestPartyUnitFiles(true);
}
void PartyEditTopScene2::loadFiles() { m_170 &= 4294950911; }
void PartyEditTopScene2::setParams(DungeonMst* d, MissionMst* m, ReinforcementInfo* r, int n) {
    m_390 = d;
    m_398 = m;
    m_3a0 = r;
    m_3a8 = nullptr;
    m_3b0 = n;
    m_3b4 = false;
    m_3c1 = false;
}
void PartyEditTopScene2::setParams(bool) {
    memset(&m_390, 0, 32);
    m_3b4 = true;
    m_3c1 = false;
}
void PartyEditTopScene2::setParamsMulti(int n) {
    memset(&m_390, 0, 32);
    m_3b4 = false;
    m_3b5 = false;
    m_3b6 = false;
    m_3c1 = true;
    m_514 = n;
}
void PartyEditTopScene2::setParamsChallenge() {
    m_3b6 = false;
    m_3b4 = false;
    m_3b5 = true;
    memset(&m_390, 0, 32);
    m_3c1 = false;
}
void PartyEditTopScene2::setParamsChallengeCheck(DungeonMst* d, MissionMst* m, ReinforcementInfo* r, int n) {
    m_390 = d;
    m_398 = m;
    m_3a0 = r;
    m_3a8 = nullptr;
    m_3b0 = n;
    m_3b6 = false;
    m_3b4 = false;
    m_3b5 = true;
    m_509 = true;
    m_3c1 = false;
}
void PartyEditTopScene2::setParamsSPChallenge() {
    memset(&m_390, 0, 32);
    m_3b4 = false;
    m_3b5 = false;
    m_3b6 = true;
    m_3c1 = false;
}
void PartyEditTopScene2::setParamsFrontierGate() {
    m_3b4 = false;
    m_3b5 = false;
    m_3b6 = false;
    m_3b7 = true;
    memset(&m_390, 0, 32);
    m_3c1 = false;
    UserUnitInfoList::sharedOriginal()->updateSummonerMst();
}
void PartyEditTopScene2::setParamsFGPlus() {
    memset(&m_390, 0, 32);
    m_3c1 = false;
    m_3b4 = false;
    m_3b5 = false;
    m_3b6 = false;
    m_3b7 = false;
    m_590 = true;
}
void PartyEditTopScene2::setParamsColosseum(int a, int b, int c, bool f) {
    m_3b4 = false;
    m_3b5 = false;
    m_3b6 = false;
    m_3c1 = false;
    m_4fc = c;
    m_500 = a;
    memset(&m_390, 0, 32);
    m_4f8 = true;
    m_504 = b;
    if (f) m_508 = true;
}
void PartyEditTopScene2::setParamsRaid(int n) {
    m_3b4 = false;
    m_3b5 = false;
    m_3b6 = false;
    m_3c1 = false;
    memset(&m_390, 0, 32);
    m_50a = true;
    m_50c = n;
}
void PartyEditTopScene2::setParamsVortexArena() {
    memset(&m_390, 0, 24);
    m_588 = true;
}
void PartyEditTopScene2::setParamTrial(int a, int b) {
    m_3c1 = false;
    m_4f4 = b;
    m_3bc = a;
    m_3b8 = true;
    m_3a8 = nullptr;
}
void PartyEditTopScene2::setParamNewTrial(int, int b) {
    m_4f4 = b;
    m_3bc = 0;
    m_3c0 = true;
    m_3c1 = false;
    m_3a8 = nullptr;
}
void PartyEditTopScene2::setParamCampaign(int a, int b, CampaignMissionMst* c) {
    m_3c1 = false;
    m_4f4 = b;
    m_3cc = a;
    m_3d0 = c;
    m_3c8 = true;
    m_3a8 = nullptr;
}
void PartyEditTopScene2::setParamsBack(int n) {
    memset(&m_390, 0, 32);
    m_514 = n;
}
void PartyEditTopScene2::setParamsGuildRaid(int a, int b) {
    memset(&m_390, 0, 32);
    m_3b4 = false;
    m_3b5 = false;
    m_3b6 = false;
    m_50a = false;
    m_584 = a;
    m_583 = true;
    m_58c = b;
    m_4f4 = a;
}
void PartyEditTopScene2::setParamsSandbag(FriendInfo* f, std::string s, int n) {
    m_55a = true;
    m_3a8 = f;
    m_560 = s;
    m_514 = n;
}
void PartyEditTopScene2::initialize()
{
    Utils::tryFixingUserParty();
    m_4f0 = saveActiveDeckNum();
    m_530 = UserTeamInfo::shared()->getArenaDeckNum();
    m_534 = UserTeamInfo::shared()->getReinforcementDeckNum();
    m_538 = UserTeamInfo::shared()->getReinforcementDeckEx1Num();
    m_53c = UserTeamInfo::shared()->getReinforcementDeckEx2Num();
    if (m_4f8) {
        std::string sel = ColosseumCommonInfo::shared()->getSelectClassID();
        m_548 = ColosseumClassMstList::shared()->getObjectID(sel);
        m_550 = (ColosseumClassInfo*)ColosseumClassInfoList::shared()->getObjectID(sel);
    }
    if (UserInfo::shared()->isTutoPlaying())
        m_3f0 = true;
    if (m_3c1) {
        GameLayer::shared()->clear(0x41);
        setFooter(0);
        GameLayer::shared()->getLayer(0x41)->setActive(false);
        float sw = (float)BaseScene::getScreenWidth();
        float sh = (float)BaseScene::getScreenHeight();
        GameScene::setMask(0x41, 0.0f, 423.0f, sw, sh);
    }
    if (!m_50a && !m_3c1) {
        if (!m_3c8 && !m_4f8 && !m_3c0)
            setBaseLayer();
        setHeader();
        setFooter();
    }
    setTickerMessage("PARTY_EDIT_TOP");
    loadLayout("layout_party_edit_top2.csv");
    if (m_4f8)
        loadLayout("layout_party_edit_top2_colosseum.csv");
    if (!m_4f8 && !m_3b8 && !m_3c8 && !m_3c0 && !m_583) {
        if (DefineMst::shared()->getMaxPartyDeckCnt() >= 1) {
            int i = 0;
            UserPartyDeck* prev = nullptr;
            for (;;) {
                UserPartyDeck* d = (UserPartyDeck*)UserPartyDeckList::shared()->getObject(i);
                if (prev && !d) {
                    UserPartyDeck* nd = new UserPartyDeck();
                    nd->setDeckNum(i);
                    nd->copy(prev);
                    UserPartyDeckList::shared()->addObject(nd);
                    d = nd;
                }
                prev = d;
                i++;
                if (i >= DefineMst::shared()->getMaxPartyDeckCnt())
                    break;
            }
        }
    }
    LayoutCache* slide = m_208->getObject("slide_area");
    m_340 = new ScrlObjectList();
    m_340->setPageScrlFlg(true);
    m_340->setListDispWidth(slide->getWidth());
    m_340->setListDispHeight(slide->getHeight());
    m_340->setListPosition(0.0f, 0.0f);
    m_340->setObjWidth(slide->getWidth());
    m_340->setObjHeight(slide->getHeight());
    int n = 0;
    if (m_4f8)
        n = 2;
    else if (m_3b8)
        n = 3;
    else if (m_3c0)
        n = 1;
    else if (m_3c8)
        n = m_3d0->getPtNum();
    else if (m_583)
        n = 3;
    else
        n = DefineMst::shared()->getMaxPartyDeckCnt();
    bool run = n >= 1;
    if (run) {
        for (int j = 0; j != n; j++) {
            PartyEditScrlPage* pg = new PartyEditScrlPage();
            pg->setDeckNum(j);
            pg->setLayerID(j + 3);
            pg->setSkillLayer(n + 3 + j);
            m_340->addObject(pg);
        }
    }
    if (m_4f8)
        n = m_4fc;
    else if (m_3c1)
        n = m_57c;
    else if (m_3b8 || m_3c0)
        n = m_3bc;
    else if (m_3c8)
        n = m_3cc;
    else if (m_583)
        n = m_58c;
    else
        n = saveActiveDeckNum();
    ScrlObjectList* sl = m_340;
    sl->setScrl(slide->getWidth() * (float)n, 0.0f);
    m_340->addLayer(2);
    setLayerSlideEnable();
    setPartyDeck(n);
    if (!m_4f8) {
        if (m_3b8 || m_3c0)
            setPartyCost();
        if (m_3c8)
            setPartyCostCampaign();
    }
    resetSlideText();
    positionMark();
    positionMarkPos();
    if (m_3b4 || m_588)
        addImg("plate_arena", 0x17, 5, 0x80, 1.0f, 0xfa0);
    if (!m_3c0)
        m_3f8 = 2;
    bool go = true;
    if (m_4f8) {
        setColosseumBtn();
        if (m_508 && !colosseumSettingCheck())
            go = false;
    }
    if (go) {
        if (m_3c0 && UserTrialInfo::shared()->getDeckInitFlg()) {
            UserTrialInfo::shared()->setDeckInitFlg(false);
            std::string msg = getText("ARENA_COLOSSEUM_NOT_PT_SETTING_MSG2");
            changeNoticeScene(1000, msg, false, -1);
        } else {
            createPopupLsf();
        }
    }
}
int PartyEditTopScene2::saveActiveDeckNum()
{
    int n;
    if (m_50a) {
        n = RaidInfo::shared()->getActiveDeckNum();
    } else if (m_583) {
        n = GuildRaidInfo::shared()->getActiveDeckNum();
    } else {
        if (m_514 == 0x369) {
            return UserTeamInfo::shared()->getReinforcementDeckNum();
        }
        if (m_514 == 0x36a) {
            return UserTeamInfo::shared()->getReinforcementDeckEx1Num();
        }
        if (m_514 == 0x36b) {
            return UserTeamInfo::shared()->getReinforcementDeckEx2Num();
        }
        if (m_3b4 || m_588) {
            n = UserTeamInfo::shared()->getArenaDeckNum();
        } else if (m_3c1) {
            n = UserTeamInfo::shared()->getMultiDeckNum();
        } else {
            return UserTeamInfo::shared()->getActiveDeckNum();
        }
    }
    return (n == -1) ? 0 : n;
}
void PartyEditTopScene2::setLayerSlideEnable() {
    int idx = (int)(m_340->getScrlX() / 320.0f);
    int cnt = m_340->getCount();
    int n = idx % cnt;
    if (n < 0)
        n += m_340->getCount();
    for (int i = 0; i < m_340->getCount(); i++) {
        PartyEditScrlPage* page = (PartyEditScrlPage*)m_340->getObject(i);
        ScrlLayer* layer = GameLayer::shared()->getLayer(page->getLayerID());
        int deck = page->getDeckNum();
        layer->setSlideEnable(n == deck);
        if (page->getSkillLayer() != -1)
            GameLayer::shared()->getLayer(page->getSkillLayer())->setSlideEnable(n == deck);
    }
}
static inline std::string unitLayoutName(int i)
{
    std::string s = "party_unit";
    s += CommonUtils::IntToString(i);
    return s;
}
static inline cocos2d::CCPoint textureHalfSize(std::string name)
{
    cocos2d::CCPoint p;
    name += ".png";
    p.x = BaseScene::getTextureForResource(name)->getPixelsWide() / 2;
    p.y = BaseScene::getTextureForResource(name)->getPixelsHigh() / 2;
    return p;
}
void PartyEditTopScene2::setPartyDeck(int num)
{
    for (unsigned int i = 0; i < m_388->count(); i++) {
        UserPartyDeck* d = m_388->getObjectAtIndex(i);
        if (d->getDeckNum() == num)
            return;
    }

    UserPartyDeck* deck;
    int cnt;
    float offY = 0;
    float adj = 0;
    if (m_4f8) {
        deck = (UserPartyDeck*)UserColosseumPartyDeckList::shared()->getObject(num);
        offY = 57.0f;
        cnt = 2;
    } else {
        if (m_3b8)
            deck = (UserPartyDeck*)UserTrialPartyDeckList::shared()->getObject(num);
        else if (m_3c0)
            deck = (UserPartyDeck*)UserTrialPartyDeckList::shared()->getObject(99);
        else if (m_3c8)
            deck = (UserPartyDeck*)CampaignPartyDeckList::shared()->getObject(num);
        else if (m_583)
            deck = (UserPartyDeck*)GuildPartyDeckList::shared()->getObject(num);
        else
            deck = (UserPartyDeck*)UserPartyDeckList::shared()->getObject(num);

        if (m_3b8)
            cnt = 3;
        else if (m_3c0)
            cnt = 1;
        else if (m_3c8)
            cnt = m_3d0->getPtNum();
        else if (m_583)
            cnt = 3;
        else
            cnt = DefineMst::shared()->getMaxPartyDeckCnt();
    }

    int tag = num + 3;
    std::string key = getDeckCacheKey(num);

    {
        LayoutCache* lc = m_208->getObject("leader_skill_label");
        int x = lc->getX();
        float ly = lc->getY() + 2.0f;
        int y = offY + ly - GameLayer::getOffsetY() + adj;
        GameSprite* spr = GameSprite::init(BaseScene::getTextureForResource("leader_burst_label.png"));
        spr->setTextureRect(cocos2d::CCRect(0, 0, 320.0f, 49.0f));
        spr->setPosition((float)x, (float)y);
        spr->setSize(320.0f, 49.0f);
        spr->setTag(num + 2500);
        GameLayer::shared()->addChild(tag, 10, spr);
    }

    if (deck) {
        LayoutCache* lc = m_208->getObject("leader_skill_name");
        int x = lc->getX();
        int y = offY + lc->getY() - GameLayer::getOffsetY() + adj;
        int w = lc->getWidth();
        int h = lc->getHeight();
        StringLabelList* label = GraphicUtils::drawString(tag, "", x, y, w, h, GameScene::getSystemColor("INFO_LABEL"), 4, 12);
        label->setZorder(10);
        setCacheStringLabelList(key, "leader_skill_name", label);
        setLeaderSkillName(deck);
    }

    if (!m_4f8 && !m_3b8 && !m_3c0 && !m_3c8 && !m_50a && !m_3b4 && !m_3c1 && !m_583 && !m_588) {
        LayoutCache* lc = m_208->getObject("cost_num");
        int y = lc->getY();
        if (m_534 >= 0 && m_534 == num)
            addImg("plate_helper1", tag, 5, y, 1.0f, 4000);
        if (m_538 >= 0 && m_538 == num)
            addImg("plate_helper2", tag, 5, y, 1.0f, 4000);
        if (m_53c >= 0 && m_53c == num)
            addImg("plate_helper3", tag, 5, y, 1.0f, 4000);
    }

    if (deck) {
        LayoutCache* lc = m_208->getObject("leader_skill_desc");
        int labelTag = cnt + tag;
        int x = lc->getX();
        int y = offY + lc->getY() - GameLayer::getOffsetY() + adj;
        int w = lc->getWidth();
        int h = lc->getHeight();
        UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
        for (int i = 0; i < 3; i++) {
            StringLabelList* label = (StringLabelList*)GraphicUtils::drawString(labelTag, "", x, y, w, h, cocos2d::ccc3(255, 255, 255), 4, 12, 1, false);
            label->setZorder(10);
            setCacheStringLabelList(key, "leader_skill_desc" + CommonUtils::IntToString(i), label);
        }
        setLeaderSkillDesc(deck);
        UserFontSetting::shared()->resetFont();
    }

    std::vector<std::string> icons;
    if (m_4f8 && m_550) {
        std::string id = "";
        switch (num) {
        case 0:
            id = m_550->getAtkFormationID();
            break;
        case 1:
            id = m_550->getDefFormationID();
            break;
        }
        ColosseumFormationMst* mst = (ColosseumFormationMst*)ColosseumFormationMstList::shared()->getObjectID(id);
        if (mst) {
            std::string iconList = mst->getIconList();
            if (iconList != "")
                icons = CommonUtils::split(iconList, ",");
        }
    }

    cocos2d::CCSpriteBatchNode* batch = cocos2d::CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("unit_table.png"), 29);
    GameLayer::shared()->addChild(tag, 100, batch);

    for (int i = 0; i < 5; i++) {
        LayoutCache* lc = m_208->getObject(unitLayoutName(i));
        float x = lc->getX();
        float y = lc->getY();
        float w = lc->getWidth();
        float h = lc->getHeight();
        cocos2d::CCPoint half = textureHalfSize("unit_table");
        float ax = half.x * 0.5f;
        float ay = half.y * 0.5f;
        float cx = x + w * 0.5f;
        float cy = y + h * 0.5f;
        int px = cx - ax;
        int py = cy - ay;
        GameSprite* spr = new GameSprite();
        spr->initWithTexture(batch->getTexture(), cocos2d::CCRect(0.0f, 0.0f, half.x, half.y));
        spr->setPosition((float)px, (float)py);
        spr->_setZOrder(100);
        spr->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
        batch->addChild(spr);
        TouchObject::setTouchPoint(tag, x, y - h * 0.5f, w, h + h * 0.5f, num * 100 + 10 + i);
        if (m_4f8 && i < icons.size())
            formationIcon(tag, cx, cy - 13.0f, 0, icons[i]);
    }

    setUnitAnime(tag, deck);
    partyName(tag, num);
    setUnitStatus(tag, deck, num);
    if (!m_3b8 && !m_3c0 && !m_3c8)
        setPartyCost(tag, deck, num);
    if (m_4f8)
        colosseumSettingDraw(tag, num);
    if (deck)
        m_388->addObject(deck);
}
static inline cocos2d::CCPoint getImgHalfSize(std::string name)
{
    cocos2d::CCPoint pt;
    name += ".png";
    pt.x = BaseScene::getTextureForResource(name)->getPixelsWide() / 2;
    pt.y = BaseScene::getTextureForResource(name)->getPixelsHigh() / 2;
    return pt;
}
void PartyEditTopScene2::setPartyCost()
{
    LayoutCache* lc = m_208->getObject("cost_num");
    float ly = lc->getY();
    int fs = lc->getFontSize();
    int cost = UserTrialPartyDeckList::shared()->getCost();
    if (m_3c0)
        cost = UserTrialPartyDeckList::shared()->getCostForNewTrial();
    int maxCost = UserTrialInfo::shared()->getUsefulDeckCost();
    cocos2d::CCPoint size = getImgHalfSize("plate_total_cost");
    std::string msg = "";
    std::string costStr = CommonUtils::IntToString(cost);
    if (maxCost < cost)
        costStr = "<color=255:0:0>" + costStr + "</color>";
    if (cost <= 9)
        msg += " ";
    if (cost <= 99)
        msg += " ";
    msg += costStr;
    msg += "/";
    msg += CommonUtils::IntToString(maxCost);
    if (maxCost <= 9)
        msg += " ";
    if (maxCost <= 99)
        msg += " ";
    float fx = size.x * -0.5f + 160.0f;
    std::string key = "totalCostFrame";
    void* base = GameScene::getCacheBase(key, "");
    int x = (int)fx;
    if (!base) {
        GameSprite* spr = (GameSprite*)addImg("plate_total_cost", 0x17, x, (int)ly, 1.0f, 0x7d1);
        setCacheSprite(key, "", spr);
    }
    std::string key2 = "totalCostMsg";
    StringLabelList* lst = GameScene::getCacheStringLabelList(key2, "");
    if (!lst) {
        
        lst = GraphicUtils::drawStringSingleLineFixLineSpace(0x17, msg.c_str(), x + size.x - 6.0f, ly + 4.0f, cocos2d::ccc3(255, 255, 255), 3, (int)((float)fs - 6.0f));
        lst->setZorder(2001);
        setCacheStringLabelList(key2, "", lst);
    }
}
void PartyEditTopScene2::setPartyCostCampaign()
{
    LayoutCache* lc = m_208->getObject("cost_num");
    float y = lc->getY();
    int cost = CampaignPartyDeckList::shared()->getCost();
    int maxCost = CampaignInfo::shared()->getMaxCost();
    cocos2d::CCPoint half = getImgHalfSize("plate_total_cost");
    std::string text = "";
    std::string costText = CommonUtils::IntToString(cost);
    int fontSize = lc->getFontSize();
    float off = 0.0f;
    if (cost > 999 || maxCost > 999) {
        fontSize = (int)((float)fontSize - 3.0f);
        off = 2.0f;
    }
    if (maxCost < cost) {
        costText = "<color=255:0:0>" + costText + "</color>";
    }
    if (cost < 10) text.append(" ");
    if (cost < 100) text.append(" ");
    text.append(costText);
    text.append("/");
    text.append(CommonUtils::IntToString(maxCost));
    if (maxCost < 10) text.append(" ");
    if (maxCost < 100) text.append(" ");
    float fy = half.x * -0.5f + 160.0f;
    std::string key = "totalCostFrame";
    void* base = GameScene::getCacheBase(key, std::string());
    int ty = (int)fy;
    if (!base) {
        void* spr = addImg("plate_total_cost", 23, ty, (int)y, 1.0f, 2001);
        GameScene::setCacheSprite(key, std::string(), (GameSprite*)spr);
    }
    std::string key2 = "totalCostMsg";
    StringLabelList* lbl = GameScene::getCacheStringLabelList(key2, std::string());
    if (!lbl) {
        lbl = GraphicUtils::drawStringSingleLineFixLineSpace(23, text.c_str(), (float)ty + half.x - 6.0f, y + off + 4.0f, cocos2d::ccc3(255, 255, 255), 3, (int)((float)fontSize - 3.0f));
        lbl->setZorder(2001);
        GameScene::setCacheStringLabelList(key2, std::string(), lbl);
    }
}
void PartyEditTopScene2::resetSlideText()
{
    int count;
    if (m_4f8) {
        count = UserColosseumPartyDeckList::shared()->getCount();
    } else if (m_3b8) {
        count = UserTrialPartyDeckList::shared()->getCount();
    } else if (m_3c0) {
        count = 1;
    } else if (m_3c8) {
        count = CampaignPartyDeckList::shared()->getCount();
    } else if (m_583) {
        count = 3;
    } else {
        count = UserPartyDeckList::shared()->getCount();
    }
    int scrollIdx = (int)(m_340->getScrlX() / 320.0f);
    int n = m_340->getCount();
    scrollIdx = scrollIdx % n;
    if (scrollIdx < 0) {
        scrollIdx += m_340->getCount();
    }
    for (int i = 0; i < count; i++) {
        BasePartyInfoList* deck;
        if (m_4f8) {
            deck = UserColosseumPartyDeckList::shared()->getObject(i);
        } else if (m_3b8) {
            deck = UserTrialPartyDeckList::shared()->getObject(i);
        } else if (m_3c0) {
            deck = UserTrialPartyDeckList::shared()->getObject(99);
        } else if (m_3c8) {
            deck = CampaignPartyDeckList::shared()->getObject(i);
        } else if (m_583) {
            deck = (BasePartyInfoList*)GuildPartyDeckList::shared()->getObject(i);
        } else {
            deck = UserPartyDeckList::shared()->getObject(i);
        }
        if (!deck) {
            continue;
        }
        std::string key = getDeckCacheKey(((UserPartyDeck*)deck)->getDeckNum());
        if (!deck->getLeaderUserUnitInfo()) {
            continue;
        }
        int deckNum = ((UserPartyDeck*)deck)->getDeckNum();
        int slot = m_3c0 ? 0 : deckNum;
        if (m_518[slot] == 1) {
            StringLabelList* lbl = GameScene::getCacheStringLabelList(key, "leader_skill_desc" + CommonUtils::IntToString(0));
            if (lbl) {
                setSlideText(lbl, scrollIdx == slot);
            }
        } else {
            std::vector<StringLabelList*> list;
            for (int k = 0; k < m_518[slot]; k++) { list.push_back(GameScene::getCacheStringLabelList(key, "leader_skill_desc" + CommonUtils::IntToString(k))); }
            setSlideTextForMulti(&list, scrollIdx == slot);
        }
    }
}
void PartyEditTopScene2::positionMark() {
    {
        std::string name = "home_position_mark.png";
        m_440 = cocos2d::CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource(name), 29);
    }
    GameLayer::shared()->addChild(23, 100, m_440);
    int maxCnt = DefineMst::shared()->getMaxPartyDeckCnt();
    int lim = m_3b8 ? 3 : maxCnt;
    if (m_3c0)
        lim = 1;
    if (m_3c8)
        lim = m_3d0->getPtNum();
    int lim2 = lim;
    if (m_4f8)
        lim2 = 2;
    if (m_583)
        lim2 = 3;
    GameSprite* spr = new GameSprite();
    for (int i = 0; i < lim2;) {
        {
            cocos2d::CCPoint p = getMarkPoint(i, lim2);
            cocos2d::CCTexture2D* tex = m_440->getTexture();
            {
                cocos2d::CCRect r(20, 0, 20, 20);
                spr->initWithTexture(tex, r);
            }
            spr->setAnchorPoint(cocos2d::CCPoint(0, 1));
            spr->setPosition(p.x, p.y);
            m_440->addChild(spr);
        }
        i++;
        spr = new GameSprite();
    }
    m_448 = spr;
    cocos2d::CCTexture2D* tex2 = m_440->getTexture();
    {
        cocos2d::CCRect r2(0, 0, 20, 20);
        spr->initWithTexture(tex2, r2);
    }
    m_448->setAnchorPoint(cocos2d::CCPoint(0, 1));
    m_440->addChild(m_448);
}
void PartyEditTopScene2::positionMarkPos() {
    if (m_448 == nullptr)
        return;
    int deck = saveActiveDeckNum();
    if (m_3b8)
        deck = m_3bc;
    if (m_3c0)
        deck = m_3bc;
    if (m_3c8)
        deck = m_3cc;
    if (m_4f8)
        deck = m_4fc;
    if (m_3c1)
        deck = UserTeamInfo::shared()->getMultiDeckNum();
    if (m_583)
        deck = m_58c;
    int maxCnt = DefineMst::shared()->getMaxPartyDeckCnt();
    int lim = m_3b8 ? 3 : maxCnt;
    if (m_3c0)
        lim = 1;
    if (m_3c8)
        lim = m_3d0->getPtNum();
    int lim2 = lim;
    if (m_4f8)
        lim2 = 2;
    if (m_583)
        lim2 = 3;
    cocos2d::CCPoint p = getMarkPoint(deck, lim2);
    m_448->setPosition(p.x, p.y);
}
void* PartyEditTopScene2::addImg(std::string name, int layerId, int x, int y, float scale, int zOrder) {
    cocos2d::CCPoint pt;
    name += ".png";
    GameSprite* spr = GameSprite::init(BaseScene::getTextureForResource(name));
    if (spr) {
        spr->setPosition(x, y);
        spr->setScale(scale);
        if (zOrder == -1)
            GameLayer::shared()->addChild(layerId, spr);
        else
            GameLayer::shared()->addChild(layerId, zOrder, spr);
    }
    return spr;
}
void PartyEditTopScene2::setColosseumBtn()
{
    if (m_4f8) {
        LayoutCache* c1 = m_208->getObject("colosseumBtn1");
        LayoutCache* c2 = m_208->getObject("colosseumBtn2");
        cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource("sub_m_btn1.png");
        cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource("sub_m_btn2.png");
        cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource("sub_m_btn1.png");
        cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource("sub_m_btn2.png");
        cocos2d::CCTexture2D* f1 = BaseScene::getTextureForResource("colosseum_btn_formation1.png");
        cocos2d::CCTexture2D* f2 = BaseScene::getTextureForResource("colosseum_btn_formation2.png");
        cocos2d::CCTexture2D* s1 = BaseScene::getTextureForResource("colosseum_btn_support1.png");
        cocos2d::CCTexture2D* s2 = BaseScene::getTextureForResource("colosseum_btn_support2.png");
        float x1 = c1->getX() + 30.0f;
        float y1 = c1->getY();
        float ly1 = y1 - GameLayer::shared()->getOffsetY();
        SpriteButton::initForChangeSprite(0x17, x1, ly1, 6, t1, f1, t2, f2);
        float x2 = c2->getX() + 15.0f;
        float y2 = c2->getY();
        float ly2 = y2 - GameLayer::shared()->getOffsetY();
        SpriteButton::initForChangeSprite(0x17, x2, ly2, 7, t3, s1, t4, s2);
    }
}
bool PartyEditTopScene2::colosseumSettingCheck()
{
    if (m_4f8 && m_550) {
    int page = (int)(m_340->getScrlX() / 320.0f);
    int idx = page % m_340->getCount();
    if (idx < 0)
        idx += m_340->getCount();
    std::string formation = "";
    std::string support = "";
    bool def = false;
    if (idx == 1) {
        formation = m_550->getDefFormationID();
        support = m_550->getDefSupportID();
        def = true;
    } else if (idx == 0) {
        formation = m_550->getAtkFormationID();
        support = m_550->getAtkSupportID();
    }
    auto fo = ColosseumFormationMstList::shared()->getObjectID(formation);
    auto so = ColosseumSupportMstList::shared()->getObjectID(support);
    if (!(fo && so)) {
        std::string msg;
        if (idx == 0)
            msg = getText("ARENA_COLOSSEUM_NOT_PT_SETTING_MSG1");
        if (def)
            msg = getText("ARENA_COLOSSEUM_NOT_PT_SETTING_MSG2");
        changeNoticeScene(fo ? 12 : 11, msg, false, -1);
        return false;
    }
    }
    return true;
}
void PartyEditTopScene2::createPopupLsf()
{
    delCacheKey("sphereIcon");
    GameSprite* sphere = GameSprite::init(CommonUtils::getTextureForResource("list_frame1.png"));
    sphere->setPosition(0.0f, 250.0f);
    sphere->_setZOrder(100);
    sphere->setTag(15);
    GameLayer::shared()->addChild(44, 0, sphere);
    setCacheSprite("touchInfo", "Frame4", sphere);
    GameSprite* frame = GraphicUtils::fillRect(44, 24.0f, 284.0f, 272.0f, 0.5f, getSystemColor("GOLD_LABEL"));
    frame->_setZOrder(120);
    setCacheSprite("touchInfo", "frameRect4", frame);
    cocos2d::CCTexture2D* bui = CommonUtils::getTextureForResource("battle_ui.png");
    GameSprite* leader = 0;
    if (bui) {
        leader = GameSprite::init(CommonUtils::getTextureForResource("leader_skill_icon.png"));
        leader->_setZOrder(200);
        leader->setPosition(20.0f, 256.0f);
        leader->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
        GameLayer::shared()->addChild(44, leader);
        setCacheSprite("touchInfo", "frameLabel4", leader);
    }
    StringLabelList* a = GraphicUtils::drawString(44, "", 26.0f, 266.0f, cocos2d::ccc3(255, 255, 255), 1, 14);
    a->_setZOrder(150);
    setCacheStringLabelList("touchInfo", "leader_skill_name_frame", a);
    StringLabelList* b = GraphicUtils::drawString(44, "", 26.0f, 287.0f, 274.0f, 23.0f, cocos2d::ccc3(255, 255, 255), 4, 10);
    b->_setZOrder(150);
    setCacheStringLabelList("touchInfo", "leader_skill_desc_frame", b);
    sphere->setOpacity(0);
    if (leader)
        leader->setOpacity(0);
    if (frame)
        frame->setOpacity(0);
    if (a)
        a->setOpacity(0);
    if (b)
        b->setOpacity(0);
}
void PartyEditTopScene2::setLayoutControl(LayoutControl* lc)
{
    std::string id = lc->getCustomID();
    float oy = GameLayer::getOffsetY();
    if (oy != 0.0f) {
        if (id.compare("slide_area") == 0) {
            lc->setY(lc->getY() + oy * 0.5f);
            lc->setHeight(lc->getHeight() + oy * -1.5f);
        } else if (id.compare("party_unit2") == 0) {
            lc->setY(lc->getY() + oy * -0.5f);
        } else if (id.compare("party_unit1") == 0 || id.compare("party_unit4") == 0) {
            lc->setY(lc->getY() - oy);
        } else if (id.compare("cost_num") == 0) {
            lc->setY(lc->getY() + oy * 0.5f);
        } else if (id.compare("page_mark") == 0) {
            lc->setY(lc->getY() - oy);
        }
    }
    m_208->addObject(lc);
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    if (id == "leader_change_btn") {
        cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource("sub_square2_btn1.png");
        cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource("leader_change_btn_label1.png");
        x -= 2.0f;
        cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource("sub_square2_btn1.png");
        cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource("leader_change_btn_label2.png");
        y = m_3c1 ? 58.0f : y;
        float off = GameLayer::getOffsetY();
        m_368 = SpriteButton::initForChangeSprite(23, x, y + off * 0.5f, 150, t1, t2, t3, t4);
    }
    if (id == "draw_change_btn") {
        cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource("sub_square2_btn1.png");
        cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource("layout_change_btn_label1.png");
        x -= 1.0f;
        cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource("sub_square2_btn1.png");
        cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource("layout_change_btn_label2.png");
        y = m_3c1 ? 58.0f : y;
        float off = GameLayer::getOffsetY();
        m_370 = SpriteButton::initForChangeSprite(23, x, y + off * 0.5f, 200, t1, t2, t3, t4);
    }
    if (id == "arrow_left") {
        int ax = (int)(x + w * 0.5f);
        int ay = (int)(y + h * 0.5f);
        m_3e0 = (SuperAnimEx*)GameUtils::getArrowLeft(23, ax, ay);
        TouchObject::setTouchPoint(23, x, y, w, h, 2);
    }
    if (id == "arrow_right") {
        int ax = (int)(x + w * 0.5f);
        int ay = (int)(y + h * 0.5f);
        m_3e8 = (SuperAnimEx*)GameUtils::getArrowRight(23, ax, ay);
        TouchObject::setTouchPoint(23, x, y, w, h, 3);
    }
}
void PartyEditTopScene2::updateSlideOut()
{
    if (m_340 && m_340->getCount() >= 1) {
        int i = 0;
        do {
            PartyEditScrlPage* page = (PartyEditScrlPage*)m_340->getObject(i);
            if (!page)
                continue;
            if (page->getSkillLayer() == -1)
                continue;
            ScrlLayer* layer = GameLayer::shared()->getLayer(page->getSkillLayer());
            layer->setClip(layer->getPositionX() + 10.0f, 0.0f, 300.0f, 480.0f);
        } while (++i < m_340->getCount());
    }
}
void PartyEditTopScene2::noticeOK(int id)
{
    GameScene::noticeOK(id);
    if (m_4f8) {
        if (id == 0xbb8) {
            m_540 = true;
        } else if (id == 0xb) {
            int mode = (m_4fc == 1) ? 2 : 1;
            ColosseumFormationSelectScene* s = new ColosseumFormationSelectScene();
            s->setParam(mode, m_500, m_504, m_4fc);
            changeScene(s);
            m_559 = true;
        } else if (id == 0xc) {
            int mode = (m_4fc == 1) ? 2 : 1;
            ColosseumGivingSelectScene* s = new ColosseumGivingSelectScene();
            s->setParam(mode, m_500, m_504, m_4fc);
            changeScene(s);
            m_559 = true;
        }
    } else if (id == 0xbb8) {
        m_540 = true;
    }
}
void PartyEditTopScene2::colosseumFormationMove()
{
    int mode = (m_4fc == 1) ? 2 : 1;
    ColosseumFormationSelectScene* s = new ColosseumFormationSelectScene();
    s->setParam(mode, m_500, m_504, m_4fc);
    changeScene(s);
}
void PartyEditTopScene2::colosseumGivingMove()
{
    int mode = (m_4fc == 1) ? 2 : 1;
    ColosseumGivingSelectScene* s = new ColosseumGivingSelectScene();
    s->setParam(mode, m_500, m_504, m_4fc);
    changeScene(s);
}
void PartyEditTopScene2::confirmAnswerYes(int id)
{
    if (id == 13 && m_4f8) {
        ColosseumPartySetScene* s = new ColosseumPartySetScene();
        s->setParam2(m_500, m_504);
        changeStepScene(s);
    }
}
void PartyEditTopScene2::ColosseumPartySetSceneMove()
{
    ColosseumPartySetScene* s = new ColosseumPartySetScene();
    s->setParam2(m_500, m_504);
    changeStepScene(s);
}
bool PartyEditTopScene2::isLoadFinished(int id)
{
    for (unsigned int i = 0; i < m_388->count(); i++) {
        UserPartyDeck* d = m_388->getObjectAtIndex(i);
        if (d->getDeckNum() == id) {
            return true;
        }
    }
    return false;
}
std::string PartyEditTopScene2::getDeckCacheKey(int n)
{
    std::string key = "party_deck";
    key += CommonUtils::IntToString(n);
    if (m_3c0)
        key = "party_deck0";
    return key;
}
void PartyEditTopScene2::setLeaderSkillName(UserPartyDeck* deck)
{
    int n = deck->getDeckNum();
    std::string key = getDeckCacheKey(n);
    UserUnitInfoBase* leader = deck->getLeaderUserUnitInfo();
    if (leader) {
        StringLabelList* list = getCacheStringLabelList(key, "leader_skill_name");
        list->changeString(GameUtils::getUnitLeaderSkillName(leader->getUnitID()), false);
    }
}
void PartyEditTopScene2::setLeaderSkillDesc(UserPartyDeck* deck)
{
    int deckNum = deck->getDeckNum();
    std::string key = getDeckCacheKey(deckNum);
    UserUnitInfoBase* leader = deck->getLeaderUserUnitInfo();
    if (leader) {
        std::string desc = GameUtils::getUnitLeaderSkillDesc(leader->getUnitID());
        std::vector<std::string> parts;
        int len = desc.length();
        while (len > 0xfc) {
            std::string head = desc.substr(0, 0xfc);
            std::string rest = desc.substr(0xfc);
            parts.push_back(head);
            desc = rest;
            len = desc.length();
        }
        parts.push_back(desc);
        int idx = deck->getDeckNum();
        if (m_3c0)
            idx = 0;
        if (parts.size() == 1) {
            StringLabelList* lbl = getCacheStringLabelList(key, "leader_skill_desc" + CommonUtils::IntToString(0));
            if (lbl->isRunningAction())
                lbl->stopAllActions();
            lbl->changeString(desc.c_str(), false);
            m_518[idx] = 1;
            for (int i = 1; i < 3; i++) { StringLabelList* lbl = getCacheStringLabelList(key, "leader_skill_desc" + CommonUtils::IntToString(i)); lbl->changeString("", false); }
        } else {
            int n = 0; for (int i = 0; i < parts.size(); i++) { StringLabelList* lbl = getCacheStringLabelList(key, "leader_skill_desc" + CommonUtils::IntToString(i)); if (lbl->isRunningAction()) lbl->stopAllActions(); lbl->changeString(parts[i].c_str(), false); n++; } m_518[idx] = n; for (int j = n; j < 3; j++) { StringLabelList* lbl = getCacheStringLabelList(key, "leader_skill_desc" + CommonUtils::IntToString(j)); lbl->changeString("", false); }
        }

    }
}
std::string PartyEditTopScene2::getUnitLayoutKey(int i)
{
    std::string r = "party_unit";
    r += CommonUtils::IntToString(i);
    return r;
}
cocos2d::CCPoint PartyEditTopScene2::imgSize(std::string name, bool local)
{
    cocos2d::CCPoint r;
    name += ".png";
    if (local) {
        r.x = (float)((unsigned int)BaseScene::getTextureForLocal(name)->getPixelsWide() >> 1);
        r.y = (float)((unsigned int)BaseScene::getTextureForLocal(name)->getPixelsHigh() >> 1);
    } else {
        r.x = (float)((unsigned int)BaseScene::getTextureForResource(name)->getPixelsWide() >> 1);
        r.y = (float)((unsigned int)BaseScene::getTextureForResource(name)->getPixelsHigh() >> 1);
    }
    return r;
}
int PartyEditTopScene2::getCircleTouchTag(int a, int b)
{
    return a * 100 + b + 10;
}
void PartyEditTopScene2::formationIcon(int tag, int x, int y, int unused, std::string name)
{
    if (m_4f8 && name != "") {
        {
            GameSprite* spr = GameSprite::init(CommonUtils::getTextureForLocal(name));
            if (spr) {
                spr->setPosition((float)x, (float)y);
                spr->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.0f));
                GameLayer::shared()->addChild(tag, 0xbb8, spr);
                spr->stopAllActions();
                spr->setVisible(true);
                spr->setOpacity(0xff);
                spr->runAction((cocos2d::CCAction*)GameUtils::createFlashingAnime(false));
            }
        }
    }
}
void PartyEditTopScene2::setMultiIcon(int a0, int a1, int a2, int a3) {  }
static inline std::string partyUnitName(int n)
{
    std::string name = "party_unit";
    name.append(CommonUtils::IntToString(n));
    return name;
}
void PartyEditTopScene2::setUnitAnime(int idx, UserPartyDeck* deck)
{
    if (!deck) return;
    for (int i = 0xfa; i != 0xff; i++) {
        int n = i - 0xfa;
        LayoutCache* lc = m_208->getObject(partyUnitName(n));
        UserPartyInfo* info = deck->getObjectWithOrder(n);
        if (!info) continue;
        if (!info->isGuest()) {
            int dk = deck->getDeckNum();
            if (m_3c0) dk = 0;
            UserUnitInfo* uu = UserUnitInfoList::shared()->getObjectWithUserUnitID(info->getUserUnitID());
            EdgeAnime* a;
            if (uu->isMySummoner()) {
                std::string key = getUnitAnimeCacheKey(deck->getDeckNum(), n, "summoner_unit");
                a = EdgeAnimeCache::shared()->get(key);
                if (!a) {
                    a = GameUtils::getSummonerAnime(idx, SummonerImageMstList::shared()->getObjectMySelf());
                    a->setActiveCgs(1);
                    a->setScale(UserState::shared()->getUnitScale());
                    EdgeAnimeCache::shared()->add(key, a);
                }
            } else {
                std::string key = getUnitAnimeCacheKey(dk, n, uu->getUnitID());
                a = EdgeAnimeCache::shared()->get(key);
                if (!a) {
                    a = GameUtils::getUnitWaitAnime(idx, uu->getUnitID());
                    EdgeAnimeCache::shared()->add(key, a);
                }
            }
            float x = lc->getX();
            x += lc->getWidth() * 0.5f;
            float y = lc->getY();
            y += lc->getHeight() * 0.5f;
            a->setPosition(x, y - 5.0f);
            int z = (i == 0xfe || i == 0xfb) ? 0x1fe : 0x1f4;
            if (i == 0xfc) z = 0x1f9;
            a->setZorder(z);
            EdgeAnimeList::shared()->addAnime(a);
            cocos2d::CCSize sz = a->getSize();
            float tx = a->getAnimeX() - sz.width * 0.5f;
            float ty = a->getAnimeY() - sz.height;
            TouchObject::setTouchPoint(idx, tx, ty, sz.width, sz.height, dk * 100 + i);
        } else {
            GuestUnitMst* g = GuestUnitMstList::shared()->getObjectID(info->getGuestID());
            if (!g) continue;
            if (g->getGuestID() == "0") continue;
            if (g->getGuestID() == "-1") continue;
            int dn = deck->getDeckNum();
            std::string key = getUnitAnimeCacheKey(dn, n, g->getUnitID());
            EdgeAnime* a = EdgeAnimeCache::shared()->get(key);
            if (!a) {
                std::string sam = GameUtils::getUnitAnmSAM(g->getUnitID());
                if (CommonUtils::existsLocalFile(sam)) {
                    a = new EdgeAnime();
                    a->initSam(idx, CommonUtils::getLocalPath(sam), 2);
                    a->setActiveCgs(1);
                    a->setScale(1.8f);
                } else {
                    a = GameUtils::getUnitWaitAnime(idx, g->getUnitID());
                }
                EdgeAnimeCache::shared()->add(key, a);
            }
            float x = lc->getX();
            x += lc->getWidth() * 0.5f;
            float y = lc->getY();
            y += lc->getHeight() * 0.5f;
            a->setPosition(x, y - 5.0f);
            int z = (i == 0xfe || i == 0xfb) ? 0x1fe : 0x1f4;
            if (i == 0xfc) z = 0x1f9;
            a->setZorder(z);
            EdgeAnimeList::shared()->addAnime(a);
            if (info->getGuestID() == "0") a->setOpacity(0);
            cocos2d::CCSize sz = a->getSize();
            float tx = a->getAnimeX() + sz.width * -0.5f;
            float ty = a->getAnimeY() - sz.height;
            TouchObject::setTouchPoint(idx, tx, ty, sz.width, sz.height, deck->getDeckNum() * 100 + i);
        }
    }
}
void PartyEditTopScene2::partyName(int tag, int type)
{
    LayoutCache* lc = m_208->getObject(std::string("party_name"));
    LayoutCache* lf = m_208->getObject(std::string("party_name_frame"));
    float lx = lc->getX();
    float lw = lc->getWidth();float px = lx + lw - 8.0f;
    float ly = 0.0f; ly += lc->getY() - GameLayer::getOffsetY();
    float fx = lf->getX(); float sx = fx - 1.0f; 
    float fy = 0.0f; fy += lf->getY() - GameLayer::getOffsetY(); 
    int fs = lc->getFontSize();

    if (m_4f8) {
        float dy = 57.0f;
        ly += dy; float sy = fy + dy;
        std::string img = "";
        if (type == 0)
            img = "deck_name_label_attack_first.png";
        else if (type == 1)
            img = "deck_name_label_attack_second.png";
        if (!img.empty()) {
            
            GameSprite* spr = GameSprite::init(CommonUtils::getTextureForResource(img));
            spr->setPosition(-1.0f, sy);
            GameLayer::shared()->addChild(tag, 10, spr);
        }
        
        px = 12.0f;
    } else {
        
        
for (int k = 0; k < 1; k++) { GameSprite* spr = GameSprite::init(CommonUtils::getTextureForResource(std::string("deck_name_label.png"))); spr->setPosition(sx, fy); GameLayer::shared()->addChild(tag, 10, spr); }
    }
    std::string label = GameScene::getText("TEXT_PARTY") + " " + CommonUtils::IntToString(type + 1);
    int rank = 3;
    if (m_4f8) {
        if (type == 0)
            label = GameScene::getText("ARENA_COLOSSEUM_PARTY_F");
        else if (type == 1)
            label = GameScene::getText("ARENA_COLOSSEUM_PARTY_B");
        rank = 1;
    }
    int h = (int)(fs - 1.0f);
    StringLabelList* l = GraphicUtils::drawStringSingleLineFixLineSpace(tag, label, px, ly, GameScene::getSystemColor(std::string("WHITE_LABEL")), rank, h);
    l->setZorder(10);
}
using namespace cocos2d;
template<> void cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>::addObject(cocos2d::CCSpriteBatchNode*);
static inline std::string unitLayoutName_fe05(int i)
{
    std::string name = "party_unit";
    name += CommonUtils::IntToString(i);
    return name;
}
static inline int getStrWidth(std::string s)
{
    return (int)s.length() * 5;
}
static inline bool isReservedGuest(UserPartyInfo* info)
{
    return info->getGuestID() == "0";
}
static inline bool isNotEditGuest(UserPartyInfo* info)
{
    return info->getGuestID() == "-1";
}
static inline GameSprite* createStatusChar(CCSpriteBatchNode* batch, CCRect rect)
{
    GameSprite* sprite = new GameSprite();
    sprite->initWithTexture(batch->getTexture(), rect);
    sprite->setAnchorPoint(ccp(0.0f, 1.0f));
    batch->addChild(sprite);
    return sprite;
}
void PartyEditTopScene2::setUnitStatus(int layer, UserPartyDeck* deck, int posX)
{
    CCSpriteBatchNode* charBatch = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("status_char_short.png"), 29);
    CCSpriteBatchNode* charBatch2 = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("status_char_short.png"), 29);
    GameLayer::shared()->addChild(layer, 2001, charBatch);
    GameLayer::shared()->addChild(layer, 2001, charBatch2);
    CCSpriteBatchNode* attrBatch = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("attribute_mark.png"), 29);
    CCSpriteBatchNode* attrBatch2 = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("attribute_mark.png"), 29);
    GameLayer::shared()->addChild(layer, 3000, attrBatch);
    GameLayer::shared()->addChild(layer, 3000, attrBatch2);
    CCSpriteBatchNode* frameBL = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("status_frame_b_l.png"), 29);
    CCSpriteBatchNode* frameBC = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("status_frame_b_c.png"), 29);
    CCSpriteBatchNode* frameBR = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("status_frame_b_r.png"), 29);
    CCSpriteBatchNode* frameML = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("status_frame_m_l.png"), 29);
    CCSpriteBatchNode* frameMC = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("status_frame_m_c.png"), 29);
    CCSpriteBatchNode* frameMR = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("status_frame_m_r.png"), 29);
    GameLayer::shared()->addChild(layer, 2000, frameBL);
    GameLayer::shared()->addChild(layer, 2000, frameBC);
    GameLayer::shared()->addChild(layer, 2000, frameBR);
    GameLayer::shared()->addChild(layer, 2000, frameML);
    GameLayer::shared()->addChild(layer, 2000, frameMC);
    GameLayer::shared()->addChild(layer, 2000, frameMR);
    CCSpriteBatchNode* numBatch = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("num32_n_font.png"), 29);
    CCSpriteBatchNode* numBatch2 = CCSpriteBatchNode::createWithTexture(BaseScene::getTextureForResource("num32_n_font.png"), 29);
    GameLayer::shared()->addChild(layer, 2001, numBatch);
    GameLayer::shared()->addChild(layer, 2001, numBatch2);

    float offsetX = posX;
    if (deck != NULL) {
        for (int i = 0; i < 5; i++) {
            LayoutCache* layout = m_208->getObject(unitLayoutName_fe05(i));
            float x = layout->getX();
            float y = layout->getY();
            float w = layout->getWidth();
            float h = layout->getHeight();
            UserPartyInfo* info = deck->getObjectWithOrder(i);
            if (info == NULL) continue;
            UserUnitInfo* unit = UserUnitInfoList::shared()->getObjectWithUserUnitID(info->getUserUnitID());
            if (unit != NULL) {
                if (!unit->isMySummoner()) unit->updateUnitStatusInfo();
            } else if (!info->isGuest()) {
                continue;
            }
            if (info->isGuest()) {
                if (isReservedGuest(info)) {
                    if (info->isGuest() && isReservedGuest(info)) setReservedIcon(deck, i);
                    continue;
                }
                if (isNotEditGuest(info)) {
                    if (info->isGuest() && isNotEditGuest(info)) setNotEditIcon(deck, i);
                    continue;
                }
                unit = new UserUnitInfo(info->getGuestID());
            }
            UnitMst* mst = UnitMstList::shared()->getObject(unit->getUnitID());
            if (mst == NULL) continue;
            if (info->isLeader()) setLeaderIcon(deck, i);
            if (info->isGuest() && info->getGuestID() != "0") setGuestKeyIcon(deck, i);

            long long hp = (long long)unit->getTotalHp();
            long long atk = (long long)unit->getTotalAtk();
            long long def = (long long)unit->getTotalDef();
            long long heal = unit->getTotalHeal();
            std::string lvStr = CommonUtils::IntToString(unit->getUnitLv());
            std::string hpStr = CommonUtils::LongLongToString(hp);
            std::string atkStr = CommonUtils::LongLongToString(atk);
            std::string defStr = CommonUtils::LongLongToString(def);
            std::string costStr;
            if (info->isGuest()) costStr = CommonUtils::IntToString(0);
            else costStr = CommonUtils::IntToString(mst->getCost());
            std::string healStr = CommonUtils::LongLongToString(heal);
            mst->getRare(unit->getUserUnitID());
            mst->getRare(unit->getUserUnitID());
            mst->getRare();

            int lvW = getStrWidth(lvStr);
            int atkW = getStrWidth(atkStr);
            int leftW = lvW > atkW ? lvW : atkW;
            int hpW = getStrWidth(hpStr);
            int defW = getStrWidth(defStr);
            int midW = hpW > defW ? hpW : defW;
            int hpNumX = leftW + 43;
            int rightX = hpNumX + midW + 3 + 2.0f;
            int costX = rightX + 31;
            int healX = rightX + 17 + 2.0f;
            int costW = getStrWidth(costStr);
            int healW = getStrWidth(healStr);
            int frameW = (costW + 14 > healW ? costW + costX : healW + healX) + 6 + 3.0f;
            float fx = x + 2.0f - offsetX;
            int ix = fx + w * 0.5f - frameW / 2;
            float fy = y + h * 0.5f;
            int iy = fy;
            int hpX = leftW + 26;

            if (isReservedGuest(info) || isNotEditGuest(info)) return;

            GameUtils::setStatusFrame(layer, ix, iy, frameW, 3, 2000, frameBL, frameBC, frameBR);

            GameSprite* lvIcon = createStatusChar(charBatch, CCRect(0.0f, 0.0f, 14.0f, 15.0f));
            GameSprite* hpIcon = createStatusChar(charBatch, CCRect(0.0f, 15.0f, 14.0f, 15.0f));
            GameSprite* atkIcon = createStatusChar(charBatch, CCRect(0.0f, 30.0f, 14.0f, 15.0f));
            GameSprite* defIcon = createStatusChar(charBatch, CCRect(0.0f, 45.0f, 14.0f, 15.0f));
            GameSprite* costIcon = createStatusChar(charBatch, CCRect(0.0f, 75.0f, 28.0f, 15.0f));
            GameSprite* healIcon = createStatusChar(charBatch, CCRect(0.0f, 60.0f, 14.0f, 15.0f));
            lvIcon->setPosition(ix + 6, iy + 2.0f);
            hpIcon->setPosition(hpX + ix, iy + 2.0f);
            costIcon->setPosition(ix + rightX, iy + 2.0f);
            atkIcon->setPosition(ix + 6, iy + 15);
            defIcon->setPosition(hpX + ix, iy + 15);
            healIcon->setPosition(ix + rightX, iy + 15);

            BitmapLabelEx* lvLabel = BitmapLabelEx::create(lvStr.c_str(), numBatch, 0.7f, "num32_n_font.fnt");
            BitmapLabelEx* hpLabel = BitmapLabelEx::create(hpStr.c_str(), numBatch, 0.7f, "num32_n_font.fnt");
            BitmapLabelEx* costLabel = BitmapLabelEx::create(costStr.c_str(), numBatch, 0.7f, "num32_n_font.fnt");
            BitmapLabelEx* atkLabel = BitmapLabelEx::create(atkStr.c_str(), numBatch, 0.7f, "num32_n_font.fnt");
            BitmapLabelEx* defLabel = BitmapLabelEx::create(defStr.c_str(), numBatch, 0.7f, "num32_n_font.fnt");
            BitmapLabelEx* healLabel = BitmapLabelEx::create(healStr.c_str(), numBatch, 0.7f, "num32_n_font.fnt");
            lvLabel->setAnchorPoint(ccp(0.0f, 1.0f));
            hpLabel->setAnchorPoint(ccp(0.0f, 1.0f));
            costLabel->setAnchorPoint(ccp(0.0f, 1.0f));
            atkLabel->setAnchorPoint(ccp(0.0f, 1.0f));
            defLabel->setAnchorPoint(ccp(0.0f, 1.0f));
            healLabel->setAnchorPoint(ccp(0.0f, 1.0f));
            lvLabel->setUIPosition(ix + 23, iy + 5.0f);
            hpLabel->setUIPosition(hpNumX + ix, iy + 5.0f);
            costLabel->setUIPosition(costX + ix, iy + 5.0f);
            atkLabel->setUIPosition(ix + 23, iy + 15 + 3.0f);
            defLabel->setUIPosition(hpNumX + ix, iy + 15 + 3.0f);
            healLabel->setUIPosition(ix + healX, iy + 15 + 3.0f);

            GameSprite* element = (GameSprite*)GameUtils::getElementIcon(attrBatch, unit->getElement(), 22.0f, 20.0f);
            element->setAnchorPoint(ccp(0.5f, 0.5f));
            element->setPosition(ix, iy);
            element->setScale(1.3f);
            attrBatch->addChild(element);

            int deckNum = deck->getDeckNum();
            if (m_3c0) deckNum = 0;
            setUnitStatusEasy(layer, deckNum, i, fx + 3.0f, fy + 6.0f, unit);
        }
    }

    charBatch->setPositionX(offsetX);
    attrBatch->setPositionX(offsetX);
    frameBL->setPositionX(offsetX);
    frameBC->setPositionX(offsetX);
    frameBR->setPositionX(offsetX);
    numBatch->setPositionX(offsetX);
    charBatch2->setPositionX(offsetX);
    attrBatch2->setPositionX(offsetX);
    frameML->setPositionX(offsetX);
    frameMC->setPositionX(offsetX);
    frameMR->setPositionX(offsetX);
    numBatch2->setPositionX(offsetX);
    m_400->addObject(charBatch);
    m_410->addObject(attrBatch);
    m_420->addObject(frameBL);
    m_420->addObject(frameBC);
    m_420->addObject(frameBR);
    m_430->addObject(numBatch);
    m_408->addObject(charBatch2);
    m_418->addObject(attrBatch2);
    m_428->addObject(frameML);
    m_428->addObject(frameMC);
    m_428->addObject(frameMR);
    m_438->addObject(numBatch2);
    statusDrawChange(m_378, false);
}
void PartyEditTopScene2::setPartyCost(int tag, UserPartyDeck* deck, int idx)
{
    LayoutCache* lc = m_208->getObject(std::string("cost_num"));
    float ly = lc->getY();
    float cy = m_3c1 ? ly - 20.0f : ly;
    int fs = lc->getFontSize();
    int cost = 0;
    if (deck)
        cost = deck->getCost();
    int maxCost = UserTeamInfo::shared()->getDeckCost();
    if (m_583)
        maxCost = GuildPartyDeckList::shared()->getMaxGuildPartyCost();
    cocos2d::CCPoint half = getImgHalfSize("plate_total_cost");
    if (m_3b7 || m_590) {
        int e = FrontierGateUtils::getEntryCostDown();
        if (e != -1)
            maxCost = e;
    }
    std::string costStr = "";
    std::string num = CommonUtils::IntToString(cost);
    if (maxCost < cost)
        num = "<color=255:0:0>" + num + "</color>";
    if (cost <= 9)
        costStr += " ";
    if (cost <= 99)
        costStr += " ";
    costStr += num;
    costStr += "/";
    costStr += CommonUtils::IntToString(maxCost);
    if (maxCost <= 9)
        costStr += " ";
    if (maxCost <= 99)
        costStr += " ";
    float bx = half.x * -0.5f;
    float fxp = bx + 160.0f;
    std::string key = "totalCostFrame_" + CommonUtils::IntToString(idx);
    void* base = GameScene::getCacheBase(key, std::string());
    int ix = (int)fxp;
    if (!base) {
        base = addImg("plate_total_cost", tag, ix, (int)cy, 1.0f, 0x7d1);
        GameScene::setCacheSprite(key, std::string(), (GameSprite*)base);
    }
    std::string msgKey = "totalCostMsg_" + CommonUtils::IntToString(idx);
    StringLabelList* l = GameScene::getCacheStringLabelList(msgKey, std::string());
    if (!l) {
        l = GraphicUtils::drawStringSingleLineFixLineSpace(tag, costStr.c_str(), (float)ix + half.x - 6.0f, cy + 4.0f, cocos2d::ccc3(255, 255, 255), 3, (int)((float)fs - 3.0f));
        l->setZorder(0x7d1);
        GameScene::setCacheStringLabelList(msgKey, std::string(), l);
    }
}
void PartyEditTopScene2::colosseumSettingDraw(int arg1, int arg2)
{
    if (!m_550)
        return;
    LayoutCache* lc1 = m_208->getObject(std::string("colosseumBtn1"));
    LayoutCache* lc2 = m_208->getObject(std::string("colosseumBtn2"));
    std::string formation = "";
    std::string support = "";
    if (arg2) {
        formation = m_550->getDefFormationID();
        support = m_550->getDefSupportID();
    } else {
        formation = m_550->getAtkFormationID();
        support = m_550->getAtkSupportID();
    }
    ColosseumFormationMst* fm = (ColosseumFormationMst*)ColosseumFormationMstList::shared()->getObjectID(formation);
    ColosseumSupportMst* sm = (ColosseumSupportMst*)ColosseumSupportMstList::shared()->getObjectID(support);
    float x1 = lc1->getX() ;
    float x2 = lc2->getX()+ 15.0f + 51.0f;
    float y1 = lc1->getY() + 3.0f - GameLayer::shared()->getOffsetY();
    float y2 = lc2->getY() + 3.0f - GameLayer::shared()->getOffsetY();
    if (fm) {
        int py = (int)(y1 + -16.0f);
        int px = (int)(x1 + 30.0f + 51.0f);
        GraphicUtils::drawString(arg1, fm->getFormationName(), (float)px, (float)py, GameScene::getSystemColor(std::string("WHITE_LABEL")), 2, 10);
    }
    if (sm) {
        int px = (int)(x2);
        int py = (int)(y2 + -16.0f);
        GraphicUtils::drawString(arg1, sm->getName(), (float)px, (float)py, GameScene::getSystemColor(std::string("WHITE_LABEL")), 2, 10);
    }
}
bool PartyEditTopScene2::updatePopUpLsf()
{
    if (!m_580)
        return false;
    int idx = (int)(m_340->getScrlX() / 320.0f) % m_340->getCount();
    if (idx < 0)
        idx += m_340->getCount();
    BasePartyInfoList* list = nullptr;
    if (m_4f8)
        list = UserColosseumPartyDeckList::shared()->getObject(idx);
    else if (m_3c1)
        list = UserPartyDeckList::shared()->getObject(idx);
    else if (m_3b8)
        list = UserTrialPartyDeckList::shared()->getObject(idx);
    else if (m_3c0)
        list = UserTrialPartyDeckList::shared()->getObject(99);
    else if (m_3c8)
        list = CampaignPartyDeckList::shared()->getObject(idx);
    else
        list = UserPartyDeckList::shared()->getObject(idx);
    if (list == nullptr || list->getLeaderUserUnitInfo() == nullptr) {
        hidePopupLsf();
        return false;
    }
    std::string name = GameUtils::getUnitLeaderSkillName(list->getLeaderUserUnitInfo()->getUnitID());
    std::string desc = GameUtils::getUnitLeaderSkillDesc(list->getLeaderUserUnitInfo()->getUnitID());
    if (desc.length() == 0) {
        hidePopupLsf();
        return false;
    }
    int fs;
    if (desc.length() > 308)
        fs = 7;
    else if (desc.length() > 161)
        fs = 8;
    else
        fs = 10;
    StringLabelList* nameLbl = getCacheStringLabelList(std::string("touchInfo"), std::string("leader_skill_name_frame"));
    StringLabelList* descLbl = getCacheStringLabelList(std::string("touchInfo"), std::string("leader_skill_desc_frame"));
    descLbl->setBaseFontSize(fs);
    nameLbl->changeString(name, false);
    descLbl->changeString(desc, false);
    return true;
}
int PartyEditTopScene2::getActiveDeckNum()
{
    int idx = (int)(m_340->getScrlX() / 320.0f);
    int n = m_340->getCount();
    int r = idx % n;
    if (r < 0)
        r += m_340->getCount();
    return r;
}
void PartyEditTopScene2::hidePopupLsf()
{
    if (m_580) {
        m_580 = false;
        removeMask(43);
        removeMask(66);
        GameSprite* a = getCacheSprite("touchInfo", "Frame4");
        GameSprite* b = getCacheSprite("touchInfo", "frameRect4");
        GameSprite* c = getCacheSprite("touchInfo", "frameLabel4");
        StringLabelList* d = getCacheStringLabelList("touchInfo", "leader_skill_name_frame");
        StringLabelList* e = getCacheStringLabelList("touchInfo", "leader_skill_desc_frame");
        if (a) {
            a->setOpacity(0);
        }
        if (b) {
            b->setOpacity(0);
        }
        if (c) {
            c->setOpacity(0);
        }
        if (d) {
            d->setOpacity(0);
        }
        if (e) {
            e->setOpacity(0);
        }
        if (m_368) {
            m_368->setTouchEnable(true);
        }
        if (m_370) {
            m_370->setTouchEnable(true);
        }
    }
}
void PartyEditTopScene2::showPopupLsf()
{
    if (!m_580) {
        m_580 = true;
        bool lsf = m_3c1;
        float w = (float)BaseScene::getScreenWidth();
        GameScene::setMask(0x2b, 0.0f, lsf ? 50.0f : 80.0f, w, lsf ? 650.0f : 620.0f)->setTag(16);

        float y = !m_4f8 ? 19.0f : 20.0f;
        float x = !m_4f8 ? 404.0f : 460.0f;
        float w2 = (float)BaseScene::getScreenWidth();
        GameScene::setMask(0x42, 0.0f, x, w2, y);

        if (this->updatePopUpLsf()) {
            GameSprite* s1 = this->getCacheSprite("touchInfo", "Frame4");
            GameSprite* s2 = this->getCacheSprite("touchInfo", "frameLabel4");
            GameSprite* s3 = this->getCacheSprite("touchInfo", "frameRect4");
            StringLabelList* l1 = this->getCacheStringLabelList("touchInfo", "leaderName");
            StringLabelList* l2 = this->getCacheStringLabelList("touchInfo", "leaderDesc");
            if (s1) s1->setOpacity(255);
            if (s2) s2->setOpacity(255);
            if (s3) s3->setOpacity(255);
            if (l1) l1->setOpacity(255);
            if (l2) l2->setOpacity(255);
            if (m_368) m_368->setTouchEnable(false);
            if (m_370) m_370->setTouchEnable(false);
        }
    }
}
void PartyEditTopScene2::setSlideText(StringLabelList* label, bool flag)
{
    if (label) {
        LayoutCache* lc = m_208->getObject("leader_skill_desc");
        float sw = (float)label->getStringWidth();
        float by = label->getBaseY();
        if (label->isRunningAction()) {
            label->stopAllActions();
        }
        label->setBaseX(lc->getX());
        label->updatePosition();
        if (lc->getWidth() < sw && flag) {
            cocos2d::CCDelayTime* delay = cocos2d::CCDelayTime::create(0.5f);
            cocos2d::CCDirector* dir = cocos2d::CCDirector::sharedDirector();
            cocos2d::CCPoint g1 = dir->convertToGL(cocos2d::CCPoint(-(sw + 4.0f), by));
            cocos2d::CCMoveTo* m1 = cocos2d::CCMoveTo::create((float)((double)sw * 0.05), g1);
            dir = cocos2d::CCDirector::sharedDirector();
            cocos2d::CCPoint g2 = dir->convertToGL(cocos2d::CCPoint(lc->getX() + sw, by));
            dir = cocos2d::CCDirector::sharedDirector();
            cocos2d::CCPoint g3 = dir->convertToGL(cocos2d::CCPoint(lc->getX(), by));
            cocos2d::CCMoveTo* m2 = cocos2d::CCMoveTo::create(0.001f, g2);
            float slide = getSlideTime(g2, g3) * 0.125f;
            cocos2d::CCMoveTo* m3 = cocos2d::CCMoveTo::create(slide, g3);
            cocos2d::CCEaseOut* ease = cocos2d::CCEaseOut::create(m3, 3.5f);
            cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(delay, m1, m2, ease, nullptr);
            cocos2d::CCRepeatForever* rep = cocos2d::CCRepeatForever::create((cocos2d::CCActionInterval*)seq);
            label->runStringAction(rep);
        }
        label->setIsVisible(true);
    }
}
void PartyEditTopScene2::setSlideTextForMulti(std::vector<StringLabelList*>* list, bool flg)
{
    LayoutCache* lc = m_208->getObject("leader_skill_desc");
    for (int i = 0; i < list->size(); i++) {
        StringLabelList* label = (*list)[i];
        if (!label) {
            return;
        }
        if (i != 0) {
            if (label->isRunningAction()) {
                label->stopAllActions();
            }
            label->setBaseX(CommonUtils::getScreenWidth());
            label->updatePosition();
            float by = label->getBaseY();
            if (!flg) {
                continue;
            }
            {
                cocos2d::CCPoint start = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(label->getBaseX(), by));
                cocos2d::CCMoveTo* m1 = cocos2d::CCMoveTo::create(0.0f, start);
                float wait = 0.0f;
                for (int k = 0; k < i; k++) {
                    if (k == 0) {
                        float over = (float)list->at(0)->getStringWidth() - (float)CommonUtils::getScreenWidth();
                        float t = fabsf((lc->getX() + over) / 20.5f);
                        wait = wait + 0.5f + t;
                    } else {
                        float t = fabsf((float)list->at(k)->getStringWidth() / 20.5f);
                        wait = wait + t;
                    }
                }
                cocos2d::CCDelayTime* d1 = cocos2d::CCDelayTime::create(wait);
                float w = label->getStringWidth();
                cocos2d::CCPoint end = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(-(w + 4.0f), by));
                end.x = -w;
                cocos2d::CCMoveTo* m2 = cocos2d::CCMoveTo::create(fabsf((end.x - start.x) / 20.5f), end);
                float total = 0.0f;
                for (int k = i + 1; k < list->size(); k++) {
                    total += (float)(*list)[k]->getStringWidth();
                }
                cocos2d::CCDelayTime* d2 = cocos2d::CCDelayTime::create(fabsf(total / 20.5f) + 0.15f);
                cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(m1, d1, m2, d2, nullptr);
                label->runStringAction(cocos2d::CCRepeatForever::create((cocos2d::CCActionInterval*)seq));
            }
        } else {
            if (label->isRunningAction()) {
                label->stopAllActions();
            }
            label->setBaseX(lc->getX());
            label->updatePosition();
            if (!flg) {
                continue;
            }
            {
                float by = label->getBaseY();
                cocos2d::CCPoint start = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(label->getBaseX(), by));
                start.x = CommonUtils::getScreenWidth();
                cocos2d::CCPoint home = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(lc->getX(), by));
                cocos2d::CCDelayTime* d1 = cocos2d::CCDelayTime::create(0.5f);
                float w = label->getStringWidth();
                cocos2d::CCPoint end = cocos2d::CCDirector::sharedDirector()->convertToGL(cocos2d::CCPoint(-(w + 4.0f), by));
                end.x = -w;
                cocos2d::CCMoveTo* m2 = cocos2d::CCMoveTo::create(fabsf((end.x - home.x) / 20.5f), end);
                float total = 0.0f;
                for (int k = 1; k < list->size(); k++) {
                    total += (float)(*list)[k]->getStringWidth();
                }
                cocos2d::CCDelayTime* d2 = cocos2d::CCDelayTime::create(fabsf(total / 20.5f));
                cocos2d::CCMoveTo* m1 = cocos2d::CCMoveTo::create(0.0f, start);
                cocos2d::CCEaseOut* ease = cocos2d::CCEaseOut::create(cocos2d::CCMoveTo::create(0.15f, home), 3.5f);
                cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(d1, m2, d2, m1, ease, nullptr);
                label->runStringAction(cocos2d::CCRepeatForever::create((cocos2d::CCActionInterval*)seq));
            }
        }
        label->setIsVisible(true);
    }
}
std::string PartyEditTopScene2::getUnitAnimeCacheKey(int a, int b, std::string c)
{
    std::string key = "unit_anime";
    key.append("_");
    key.append(CommonUtils::IntToString(a));
    key.append("_");
    key.append(CommonUtils::IntToString(b));
    key.append("_");
    key.append(c);
    return key;
}
int PartyEditTopScene2::getUnitTouchTag(int a, int b)
{
    return a * 100 + b + 250;
}
static inline std::string makeUnitKey(int order)
{
    std::string s = "party_unit";
    s += CommonUtils::IntToString(order);
    return s;
}
void PartyEditTopScene2::setReservedIcon(UserPartyDeck* deck, int order)
{
    std::string iconName = "reserved_icon";
    std::string key = getDeckCacheKey(deck->getDeckNum());
    key += CommonUtils::IntToString(deck->getObjectWithOrder(order)->getDispOrder());
    int layerID = getDeckLayerID(deck);
    LayoutCacheList* list = m_208;
    LayoutCache* lc = list->getObject(makeUnitKey(order));
    GameSprite* sprite = getCacheSprite(key, iconName);
    if (!sprite) {
        sprite = GameSprite::init(CommonUtils::getTextureForResource("grand_unit_table_reserved.png"));
        setCacheSprite(key, iconName, sprite);
    }
    GameLayer::shared()->addChild(layerID, 4000, sprite);
    float px = lc->getX() + 21.0f;
    sprite->setPosition(px, lc->getY());
}
void PartyEditTopScene2::setNotEditIcon(UserPartyDeck* deck, int order)
{
    std::string iconName = "reserved_icon";
    std::string key = getDeckCacheKey(deck->getDeckNum());
    key += CommonUtils::IntToString(deck->getObjectWithOrder(order)->getDispOrder());
    int layerID = getDeckLayerID(deck);
    LayoutCacheList* list = m_208;
    LayoutCache* lc = list->getObject(makeUnitKey(order));
    GameSprite* sprite = getCacheSprite(key, iconName);
    if (!sprite) {
        sprite = GameSprite::init(CommonUtils::getTextureForResource("grand_unit_table_locked.png"));
        setCacheSprite(key, iconName, sprite);
    }
    GameLayer::shared()->addChild(layerID, 4000, sprite);
    float px = lc->getX() + 21.0f;
    sprite->setPosition(px, lc->getY() - 10.0f);
}
static inline cocos2d::CCPoint getHalfSize(std::string texName)
{
    cocos2d::CCPoint pt;
    texName += ".png";
    pt.x = BaseScene::getTextureForLocal(texName)->getPixelsWide() / 2;
    pt.y = BaseScene::getTextureForLocal(texName)->getPixelsHigh() / 2;
    return pt;
}
void PartyEditTopScene2::setLeaderIcon(UserPartyDeck* deck, int order)
{
    std::string leaderIcon = "leader_icon";
    std::string key = getDeckCacheKey(deck->getDeckNum());
    int layerID = getDeckLayerID(deck);
    LayoutCacheList* list = m_208;
    LayoutCache* lc = list->getObject(makeUnitKey(order));
    float x = lc->getX();
    float halfW = lc->getWidth() * 0.5f;
    float y = lc->getY();
    float py = y + lc->getHeight() * 0.5f + 2.0f;
    if (!m_378)
        py = py + 7.0f;
    SuperAnimEx* anime = (SuperAnimEx*)getCacheSwfAnime(key, leaderIcon);
    if (!anime) {
        anime = SuperAnimList::shared()->addAnime(layerID, CommonUtils::getLocalPath(std::string("LeaderMark4.sam")), 0.0f, 0.0f);
        setCacheSwfAnime(key, leaderIcon, anime);
    }
    float px = x + halfW;
    cocos2d::CCPoint size = getHalfSize("LeaderMark4_118x32");
    anime->setPosition(px + size.x * 0.5f, py - size.y * 0.5f);
    anime->setVisible(true);
    anime->setZorder(4000);
}
static inline std::string partyUnitKey(int idx)
{
    std::string k = "party_unit";
    k.append(CommonUtils::IntToString(idx));
    return k;
}
void PartyEditTopScene2::setGuestKeyIcon(UserPartyDeck* deck, int idx)
{
    std::string guest = "guest_key_icon";
    std::string key = getDeckCacheKey(deck->getDeckNum());
    key.append(CommonUtils::IntToString(deck->getObjectWithOrder(idx)->getDispOrder()));
    int layer = getDeckLayerID(deck);
    LayoutCacheList* list = m_208;
    LayoutCache* lc = list->getObject(partyUnitKey(idx));
    GameSprite* cache = getCacheSprite(key, guest);
    if (!cache) {
        cache = GameSprite::init(CommonUtils::getTextureForResource(std::string("grand_unit_table_lock.png")));
        setCacheSprite(key, guest, cache);
    }
    GameLayer::shared()->addChild(layer, 4000, cache);
    float px = lc->getX() - 5.0f;
    float py = lc->getY() + 8.0f;
    cache->setPosition(px, py);
}
int PartyEditTopScene2::fontHalfLen(std::string s, int n)
{
    return (int)s.length() * (n / 2);
}
GameSprite* PartyEditTopScene2::setUnitStatusLabel(cocos2d::CCSpriteBatchNode* batch, cocos2d::CCRect rect)
{
    GameSprite* s = new GameSprite();
    s->initWithTexture(batch->getTexture(), rect);
    s->setAnchorPoint(cocos2d::CCPoint(0, 1));
    batch->addChild(s);
    return s;
}
void PartyEditTopScene2::setElement(UserUnitInfo* info, cocos2d::CCSpriteBatchNode* batch, int x, int y)
{
    int elem = info->getElement();
    GameSprite* s = (GameSprite*)GameUtils::getElementIcon(batch, elem, 22.0f, 20.0f);
    s->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
    s->setPosition((float)x, (float)y);
    s->setScale(1.3f);
    batch->addChild(s);
}
void PartyEditTopScene2::setUnitStatusEasy(int p1, int p2, int p3, int p4, int p5, UserUnitInfo* info)
{
    std::string deck = "deck" + CommonUtils::IntToString(p2);
    std::string key = "deck" + CommonUtils::IntToString(p2) + "_" + CommonUtils::IntToString(p3);
    GameUtils::setLvIcon(this, key, deck, p1, info->getUnitID(), info->getUnitLv(), (float)p4, (float)p5, 100.0f, 20.0f, 2000);
    GameSprite* sprite = getCacheSprite(key, "lvmax_label");
    if (sprite) {
        sprite->setPositionY(sprite->getPositionY() - 16.0f);
    }
}
void PartyEditTopScene2::statusDrawChange(bool b)
{
    statusDrawChange(b, false);
}
static inline GameSprite* makeSprite(cocos2d::CCSpriteBatchNode* b, cocos2d::CCRect r) { GameSprite* g = new GameSprite(); g->initWithTexture(b->getTexture(), r); g->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f)); b->addChild(g); return g; }
static inline int lengthOfCopy(std::string s) { return (int)s.length(); }
void PartyEditTopScene2::setUnitStatusEasy(int p1, int p2, int p3, int p4, int p5, std::string s1, std::string s2, int p8, UserUnitInfo* info, cocos2d::CCSpriteBatchNode* b1, cocos2d::CCSpriteBatchNode* b2, cocos2d::CCSpriteBatchNode* b3, cocos2d::CCSpriteBatchNode* b4, cocos2d::CCSpriteBatchNode* b5, cocos2d::CCSpriteBatchNode* b6)
{
    int w = lengthOfCopy(s1) * 5 + 39;

    int y = (int)((float)w + 28.0f + 5.0f - 1.0f);
    int z = y + lengthOfCopy(s2) * 5 + 6;


    int q = (int)((float)z + 6.0f);
    int xpos = p4 - q / 2;
    GameUtils::setStatusFrame(p1, (float)xpos, (float)p5, (float)q, 2, 2000, b3, b4, b5);

    GameSprite* g1 = makeSprite(b1, cocos2d::CCRect(0.0f, 0.0f, 14.0f, 15.0f));
    GameSprite* g2 = makeSprite(b1, cocos2d::CCRect(0.0f, 75.0f, 28.0f, 15.0f));

    g1->setScale(1.0f);
    g2->setScale(1.0f);
    g1->setPosition((float)(xpos + 15), (float)p5 + 3.0f);
    g2->setPosition((float)(xpos + w), (float)p5 + 4.0f);

    BitmapLabelEx* l1 = BitmapLabelEx::create(s1.c_str(), b6, 0.7f, "num32_n_font.fnt");
    BitmapLabelEx* l2 = BitmapLabelEx::create(s2.c_str(), b6, 0.7f, "num32_n_font.fnt");
    l1->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
    l2->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
    l1->setUIPosition((float)(xpos + 34), (float)p5 + 6.0f);
    l2->setUIPosition((float)(xpos + y), (float)p5 + 6.0f);

    GameSprite* icon = (GameSprite*)GameUtils::getElementIcon(b2, p8, 20.0f, 20.0f);
    icon->setAnchorPoint(cocos2d::CCPoint(0.5f, 1.0f));
    icon->setPosition((float)xpos + 2.0f, (float)p5 + 3.0f);
    icon->setScale(1.2f);
    b2->addChild(icon);
}
void PartyEditTopScene2::statusDrawChange(bool a, bool b)
{
    bool ab = a || b;
    bool nb = !b;
    int maxCnt = DefineMst::shared()->getMaxPartyDeckCnt();
    int n = m_3b8 ? 3 : maxCnt;
    int t = m_3c0 ? 1 : n;
    if (m_3c8) {
        t = m_3d0->getPtNum();
    }
    int t2 = m_4f8 ? 2 : t;
    int count = m_583 ? 3 : t2;
    bool notAB = !ab;
    if (count >= 1) {
        float sN = (float)notAB;
        for (int i = 0; i < count; i++) {
            std::string name = "deck" + CommonUtils::IntToString(i);
            cocos2d::CCSpriteBatchNode* g1 = getCacheBatchNode("lvmax_batch" + name, std::string());
            cocos2d::CCSpriteBatchNode* g2 = getCacheBatchNode("lv_batch" + name, std::string());
            cocos2d::CCSpriteBatchNode* g3 = getCacheBatchNode("font_batch" + name, std::string());
            if (g1) {
                g1->cocos2d::CCNode::setScale(sN);
            }
            if (g2) {
                g2->cocos2d::CCNode::setScale(sN);
            }
            if (g3) {
                g3->cocos2d::CCNode::setScale(sN);
            }
        }
    }
    bool X = a && nb;
    int c400 = m_400->count();
    int c410 = m_410->count();
    int c420 = m_420->count();
    int c408 = m_408->count();
    int c418 = m_418->count();
    int c428 = m_428->count();
    int c430 = m_430->count();
    int c438 = m_438->count();
    for (int i = 0; i < c400; i++) {
        cocos2d::CCObject* o = m_400->getObjectAtIndex(i);
        if (o) {
            static_cast<cocos2d::CCNode*>(o)->cocos2d::CCNode::setScale(X);
        }
    }
    for (int i = 0; i < c410; i++) {
        cocos2d::CCObject* o = m_410->getObjectAtIndex(i);
        if (o) {
            static_cast<cocos2d::CCNode*>(o)->cocos2d::CCNode::setScale(X);
        }
    }
    for (int i = 0; i < c420; i++) {
        cocos2d::CCObject* o = m_420->getObjectAtIndex(i);
        if (o) {
            static_cast<cocos2d::CCNode*>(o)->cocos2d::CCNode::setScale(X);
        }
    }
    for (int i = 0; i < c408; i++) {
        cocos2d::CCObject* o = m_408->getObjectAtIndex(i);
        if (o) {
            static_cast<cocos2d::CCNode*>(o)->cocos2d::CCNode::setScale(notAB);
        }
    }
    for (int i = 0; i < c418; i++) {
        cocos2d::CCObject* o = m_418->getObjectAtIndex(i);
        if (o) {
            static_cast<cocos2d::CCNode*>(o)->cocos2d::CCNode::setScale(notAB);
        }
    }
    for (int i = 0; i < c428; i++) {
        cocos2d::CCObject* o = m_428->getObjectAtIndex(i);
        if (o) {
            static_cast<cocos2d::CCNode*>(o)->cocos2d::CCNode::setScale(notAB);
        }
    }
    for (int i = 0; i < c430; i++) {
        cocos2d::CCObject* o = m_430->getObjectAtIndex(i);
        if (o) {
            static_cast<cocos2d::CCNode*>(o)->cocos2d::CCNode::setScale(X);
        }
    }
    for (int i = 0; i < c438; i++) {
        cocos2d::CCObject* o = m_438->getObjectAtIndex(i);
        if (o) {
            static_cast<cocos2d::CCNode*>(o)->cocos2d::CCNode::setScale(notAB);
        }
    }
}
int PartyEditTopScene2::getDeckLayerID(UserPartyDeck* deck)
{
    int n = deck->getDeckNum();
    int target = m_3c0 ? 0 : n;
    PartyEditScrlPage* page = nullptr;
    for (int i = 0; i < m_340->getCount(); i++) {
        PartyEditScrlPage* p = (PartyEditScrlPage*)m_340->getObject(i);
        if (p->getDeckNum() == target) {
            page = p;
            break;
        }
    }
    return page->getLayerID();
}
void PartyEditTopScene2::setLeaderChangeBtn(bool b)
{
    if (m_368)
        m_368->setIsEnable(b);
}
cocos2d::CCPoint PartyEditTopScene2::getMarkPoint(int x, int y)
{
    cocos2d::CCPoint p;
    LayoutCache* lc = m_208->getObject(std::string("page_mark"));
    float dy = m_4f8 ? 57.0f : 0.0f;
    float gx = lc->getX();
    float w = lc->getWidth();
    float hx = (w + (float)y * -20.0f) * 0.5f;
    float sx = gx + hx;
    float px = (float)x * 18.0f + sx;
    px += 5.0f;
    p.x = px;
    p.y = dy + lc->getY() - 3.0f;
    return p;
}
void* PartyEditTopScene2::addImg(std::string s, int a, int b, int c, float d)
{
    return addImg(s, a, b, c, d, -1);
}
void PartyEditTopScene2::onSceneChange()
{
    GameScene::onSceneChange();
    hidePopupLsf();
}
void PartyEditTopScene2::onSceneVisible()
{
    if (!(m_170 & 1)) {
        m_578 = UserState::shared()->getEp3ModeFlg();
        UserState::shared()->setEp3ModeFlg(false);
    }
    m_450 = 20;
    GameScene::onSceneVisible();
    m_510 = true;
    m_230 |= 3;
    if (m_4f8 && m_559) {
        m_559 = false;
    } else {
        m_511 = false;
        ScriptEngine::shared()->setGameScene(this);
        bool sel = false;
        if (m_50a) {
            setHeader(0);
            sel = true;
        } else {
            if (m_3c1) {
                setMultiHeader();
                setHeaderMenu(true);
            }
        }
        slideInHeader();
        if (m_4f8) {
            slideOutFooter();
        } else {
            slideInFooter();
        }
        removeMask();
        setTickerMessage("PARTY_EDIT_TOP");
        if (m_390) {
            AreaMstList::shared()->getAreaMstWithAreaID(m_390->getAreaID())->getAreaType();
            sel = true;
        }
        if (m_3b4 || m_3b5 || m_3b6 || m_3b7 || m_3c1 || m_3b8 || m_3c0 || m_55a || m_3c8 || m_590
            || !((unsigned int)(m_514 - 0x369) > 2 && !sel)) {
            int top = (int)((double)(GameLayer::getOffsetY() + 511.0f) + 0.0);
            int h = BaseScene::getScreenHeight() - top;
            int bottom = (int)((float)h + 1.0f);
            GameLayer::shared()->getLayer(0x41)->setActive(false);
            GameScene::setMask(0x41, 0.0f, (float)top, (float)BaseScene::getScreenWidth(), (float)bottom);
        }
        if (m_50c == 0x4b7) {
            int sw = BaseScene::getScreenWidth();
            int sh = BaseScene::getScreenHeight();
            GameScene::setMask(GameLayer::shared()->getNextMaskTag(), 1, 0.0f, 0.0f, (float)sw, (float)sh, cocos2d::ccc3(0, 0, 0), 1000, 125);
        }
        if (m_4f8) {
            UserColosseumPartyDeckList::shared()->deckUnitCheck();
            ColosseumCommonInfo::shared()->deckInitSet();
            GameLayer::shared()->getLayer(0x41)->setActive(false);
        }
        SuperAnimList::shared()->visible();
        GameScene::setBgDLCAnimeVisible(FileLoader::shared()->getConnectStartFlag());
        if (m_170 & 1) {
            m_178 &= ~0x0c;
            int n = m_340->getCount();
            int page = (int)(m_340->getScrlX() / 320.0f) % m_340->getCount();
            if (page < 0) {
                page += m_340->getCount();
            }
            for (int i = 0; i < n; i++) {
                if (i == page) {
                    continue;
                }
                for (unsigned int j = 0; j < m_388->count(); j++) {
                    UserPartyDeck* d = m_388->getObjectAtIndex(j);
                    if (d->getDeckNum() == i) {
                        deckAnimDel(i);
                        removeDeck(i);
                        break;
                    }
                }
            }
            deckAnimDel(page);
            if (m_458) {
                EdgeAnimeList::shared()->removeAnime(m_458);
                m_458 = nullptr;
            }
    m_480.x = 0.0f; m_480.y = 0.0f;
    m_4a0.x = 0.0f; m_4a0.y = 0.0f;
    m_4c0.x = 0.0f; m_4c0.y = 0.0f;
            m_460.assign("", 0);
            deckAgainSet();
            if (!m_3c0) {
                m_3f8 = 2;
            }
            m_340->moveScrlX(0.0f);
            m_340->setAccel(0.0f);
            m_3d8 = 2;
            if (m_512) {
                changeCase(m_338, false);
            } else {
                m_338 = 0;
            }
            setLayerSlideEnable();
            resetSlideText();
            m_3fd = false;
            m_512 = false;
        } else {
            GameLayer::shared()->clearWork();
        }
    }
}
void PartyEditTopScene2::deckAnimDel(int idx)
{
    BasePartyInfoList* deck = nullptr;
    if (m_3b8) {
        deck = UserTrialPartyDeckList::shared()->getObject(idx);
    } else if (m_3c0) {
        deck = UserTrialPartyDeckList::shared()->getObject(99);
    } else if (m_3c8) {
        deck = CampaignPartyDeckList::shared()->getObject(idx);
    } else if (m_4f8) {
        deck = UserColosseumPartyDeckList::shared()->getObject(idx);
    } else if (m_583) {
        deck = static_cast<BasePartyInfoList*>(GuildPartyDeckList::shared()->getObject(idx));
    } else {
        deck = UserPartyDeckList::shared()->getObject(idx);
    }
    if (!deck) return;
    for (int i = 0; i < 5; i++) {
        UserPartyInfo* info = deck->getObjectWithOrder(i);
        if (!info) continue;
        int deckNum = static_cast<UserPartyDeck*>(deck)->getDeckNum();
        int w22 = m_3c0 ? 0 : deckNum;
        if (!info->isGuest()) {
            UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(info->getUserUnitID());
            std::string key = "";
            if (u->isMySummoner()) {
                key = getUnitAnimeCacheKey(static_cast<UserPartyDeck*>(deck)->getDeckNum(), i, "summoner_unit");
            } else {
                key = getUnitAnimeCacheKey(w22, i, u->getUnitID());
            }
            EdgeAnime* anime = EdgeAnimeCache::shared()->get(key);
            if (anime) EdgeAnimeList::shared()->removeAnime(anime);
            EdgeAnimeCache::shared()->removeObject(key);
        } else {
            GuestUnitMst* g = GuestUnitMstList::shared()->getObjectID(info->getGuestID());
            std::string key = getUnitAnimeCacheKey(w22, i, g->getUnitID());
            EdgeAnime* anime = EdgeAnimeCache::shared()->get(key);
            if (anime) EdgeAnimeList::shared()->removeAnime(anime);
            EdgeAnimeCache::shared()->removeObject(key);
        }
    }
}
static inline bool deckMissing(UserPartyDeck* deck, bool flg)
{
    return !deck && flg;
}
void PartyEditTopScene2::removeDeck(int id)
{
    UserPartyDeck* deck;
    if (m_3b8)
        deck = (UserPartyDeck*)UserTrialPartyDeckList::shared()->getObject(id);
    else if (m_3c0)
        deck = (UserPartyDeck*)UserTrialPartyDeckList::shared()->getObject(99);
    else if (m_3c8)
        deck = (UserPartyDeck*)CampaignPartyDeckList::shared()->getObject(id);
    else if (m_4f8)
        deck = (UserPartyDeck*)UserColosseumPartyDeckList::shared()->getObject(id);
    else if (m_583)
        deck = (UserPartyDeck*)GuildPartyDeckList::shared()->getObject(id);
    else
        deck = (UserPartyDeck*)UserPartyDeckList::shared()->getObject(id);

    int n;
    if (m_4f8) {
        if (!deck)
            return;
        n = 2;
    } else {
if (m_3b8) {
        n = 3;
    } else if (m_3c0) {
        n = 1;
    } else if (m_3c8) {
        n = m_3d0->getPtNum();
    } else if (m_583) {
        n = 3;
    } else {
        n = DefineMst::shared()->getMaxPartyDeckCnt();
    }
        if (deckMissing(deck, m_3c1)) return;
    }
    GameLayer::shared()->clear(id + 3);
    GameLayer::shared()->clear(n + (id + 3));

    for (unsigned int i = 0; i < m_388->count(); i++) {
        UserPartyDeck* d = m_388->getObjectAtIndex(i);
        if (d->getDeckNum() == id)
            m_388->removeObjectAtIndex(i);
    }

    std::string leader = "leader_icon";
    std::string key = getDeckCacheKey(deck->getDeckNum());
    if (getCacheSwfAnime(key, leader))
        delCacheKey(key);

    for (int i = 0; i < 5; i++) {
        delCacheKey("deck" + CommonUtils::IntToString(id) + "_" + CommonUtils::IntToString(i));
    }

    removeStatusIndex(m_400, id);
    removeStatusIndex(m_410, id);
    removeStatusIndex(m_420, id);
    removeStatusIndex(m_430, id);
    removeStatusIndex(m_408, id);
    removeStatusIndex(m_418, id);
    removeStatusIndex(m_428, id);
    removeStatusIndex(m_438, id);

    std::string deckKey = "deck" + CommonUtils::IntToString(id);
    cocos2d::CCSpriteBatchNode* lvmaxBatch = getCacheBatchNode("lvmax_batch" + deckKey, std::string());
    cocos2d::CCSpriteBatchNode* lvBatch = getCacheBatchNode("lv_batch" + deckKey, std::string());
    cocos2d::CCSpriteBatchNode* fontBatch = getCacheBatchNode("font_batch" + deckKey, std::string());
    if (lvmaxBatch)
        delCacheKey("lvmax_batch" + deckKey);
    if (lvBatch)
        delCacheKey("lv_batch" + deckKey);
    if (fontBatch)
        delCacheKey("font_batch" + deckKey);

    std::string totalF = "totalCostFrame_" + CommonUtils::IntToString(id);
    std::string totalM = "totalCostMsg_" + CommonUtils::IntToString(id);
    if (m_3b8 || m_3c0 || m_3c8) {
        totalF = "totalCostFrame";
        totalM = "totalCostMsg";
    }
    void* p = getCacheBase(totalF, std::string());
    if (p)
        delCacheKey(totalF);
    p = getCacheStringLabelList(totalM, std::string());
    if (p)
        delCacheKey(totalM);
}
void PartyEditTopScene2::deckAgainSet()
{
    int idx = (int)(m_340->getScrlX() / 320.0f);
    idx = idx % m_340->getCount();
    if (idx < 0)
        idx += m_340->getCount();
    removeDeck(idx);
    setPartyDeck(idx);
    if (m_4f8)
        return;
    if (m_3b8 || m_3c0)
        setPartyCost();
    else if (m_3c8)
        setPartyCostCampaign();
}
void PartyEditTopScene2::changeCase(int caseNum, bool slide) {
    switch (caseNum) {
    case 0:
        setTickerMessage("PARTY_EDIT_TOP");
        if (slide) {
            slideOutSubHeader();
            m_3d8 = 0;
        }
        if (m_368)
            m_368->setIsEnable(true);
        m_370->setIsEnable(true);
        organizeMaskOff();
        break;
    case 2:
        setTickerMessage("SPOT_CHANGE");
        if (slide) {
            slideOutSubHeader();
            m_3d8 = 0;
        }
        if (m_368)
            m_368->setIsEnable(true);
        m_370->setIsEnable(false);
        organizeMaskOn();
        setBackMaskOff();
        statusDrawChange(m_378, false);
        m_450 = 0x19;
        break;
    case 3:
        setTickerMessage("SPOT_CHANGE_ACT");
        if (m_368)
            m_368->setIsEnable(false);
        statusDrawChange(m_378, true);
        setBackMaskOn();
        break;
    case 1:
        setTickerMessage("LEADER_CHANGE");
        if (slide) {
            slideOutSubHeader();
            m_3d8 = 0;
        }
        if (m_368)
            m_368->setIsEnable(false);
        m_370->setIsEnable(true);
        organizeMaskOn();
        m_450 = 0x19;
        break;
    }
    m_338 = caseNum;
}
void PartyEditTopScene2::onSceneInvisible() {
    GameScene::onSceneInvisible();
    int n;
    if (m_4f8) {
        n = 2;
    } else if (m_3b8) {
        n = 3;
    } else if (m_3c0) {
        n = 1;
    } else if (m_3c8) {
        n = m_3d0->getPtNum();
    } else if (m_583) {
        n = 3;
    } else {
        n = DefineMst::shared()->getMaxPartyDeckCnt();
    }
    for (int i = 0; i < n; i++)
        deckAnimDel(i);
    GameLayer::shared()->getLayer(0x41)->setActive(true);
    GameLayer::shared()->clearWork();
    SuperAnimList::shared()->removeAllAnime();
    for (int i = 0; i < n; i++) {
        GameLayer::shared()->clear(i + 3);
        GameLayer::shared()->clear(n + i + 3);
    }
    if (m_50a) {
        if (m_50c == 0x4b7)
            removeMask();
        GameLayer::shared()->getLayer(0x41)->setActive(true);
    }
    UserState::shared()->setEp3ModeFlg(m_578);
}
void PartyEditTopScene2::initSubHeader() {
    switch (m_338) {
    case 0: {
        std::string title = getText("PARTY_EDIT");
        switch (m_514) {
        case 0x369:
            title = getText("PARTY_EDIT_REINFORCEMENT_1");
            break;
        case 0x36a:
            title = getText("PARTY_EDIT_REINFORCEMENT_2");
            break;
        case 0x36b:
            title = getText("PARTY_EDIT_REINFORCEMENT_3");
            break;
        }
        if (m_3b4 || m_588) {
            if (UserTeamInfo::shared()->getArenaDeckNum() >= 0)
                title = getText("MENU_OPTION_ARENTPT_TITLE");
        }
        if (m_3c1)
            setSubHeader(0.0f, 58.0f, 0x3a, title);
        else
            setSubHeader(0x3a, title);
        setSubHeaderInfoBtn(0x3a, -1.0f, 83.0f);
        break;
    }
    case 1: {
        bool multi = m_3c1;
        const std::string& title = getText("PARTY_EDIT_CHANGE_LEADER");
        if (multi)
            setSubHeader(0.0f, 58.0f, 0x3a, title);
        else
            setSubHeader(0x3a, title);
        break;
    }
    case 2: {
        bool multi = m_3c1;
        const std::string& title = getText("PARTY_SPOT");
        if (multi)
            setSubHeader(0.0f, 58.0f, 0x3a, title);
        else
            setSubHeader(0x3a, title);
        break;
    }
    }
}
void PartyEditTopScene2::updateEvent()
{
    if (m_3f0) {
        ScriptEngine::shared()->process();
        return;
    }
    if (m_540) {
        if (m_390) {
            MissionCheckScene* s = new MissionCheckScene();
            s->setParams(m_390, (MissionMst*)m_398, (ReinforcementInfo*)m_3a0, m_3b0, false);
            changeScene(s, false);
            return;
        }
        if (m_3b5) { changeStepScene(0x44d); return; }
        if (m_3b6) { changeStepScene(0x460); return; }
        if (m_3b7) { changeStepScene(0x642); return; }
        if (m_590) { changeStepScene(0x1d8aa); return; }
        if (m_55a) {
            SandbagCheckScene* s = new SandbagCheckScene();
            s->setParams((FriendInfo*)m_3a8);
            s->setParamUnitID(m_560);
            changeScene(s);
            return;
        }
        if (m_514 == -1) changeStepScene(0x136);
        else changeStepScene(0x35f);
        return;
    }
    int t = m_450 - 1;
    if (t >= 0) m_450 = t;
    if (!GameLayer::shared()->isSlide()) {
        if (m_340->getAccel() == 0.0f) {
            int c = m_3f8;
            if (c >= 1) {
                m_3f8 = --c;
                if (!c) {
                    int n = (int)(m_340->getScrlX() / 320.0f) % m_340->getCount();
                    if (n < 0) n += m_340->getCount();
                    if (n <= 0) {
                    if (m_3b8) setPartyDeck(2);
                    else if (m_3c0) setPartyDeck(0);
                    else if (m_3c8) setPartyDeck(m_3d0->getPtNum() - 1);
                    else if (m_4f8) setPartyDeck(1);
                    else if (m_583) setPartyDeck(2);
                    else setPartyDeck(DefineMst::shared()->getMaxPartyDeckCnt() - 1);
                    } else setPartyDeck(n - 1);
                    int a = n + 1;
                    int second;
                    if (m_3b8) second = (n > 1) ? 0 : a;
                    else if (m_3c0) second = (n >= 0) ? 0 : a;
                    else if (m_3c8) second = (a < m_3d0->getPtNum()) ? a : 0;
                    else if (m_4f8) second = (n > 0) ? 0 : a;
                    else if (m_583) second = (n > 1) ? 0 : a;
                    else second = (a < DefineMst::shared()->getMaxPartyDeckCnt()) ? a : 0;
                    setPartyDeck(second);
                }
            }
        }
    }
    switch (m_3d8) {
    case 0:
        m_3dc = 20;
        m_3d8 = 1;
        break;
    case 1: {
        int c = m_3dc - 1;
        if (c >= 0) {
            m_3dc = c;
            return;
        }
        initSubHeader();
        GameScene::slideInSubHeader(-1.0f);
        m_3d8 = 2;
        break;
    }
    }
    m_340->update();
    if (m_340->getAccel() == 0.0f) {
        int ad = saveActiveDeckNum();
        int n = (int)(m_340->getScrlX() / 320.0f) % m_340->getCount();
        if (n < 0) n += m_340->getCount();
        if (m_3b8) ad = m_3bc;
        if (m_3c0) ad = m_3bc;
        if (m_3c8) ad = m_3cc;
        if (m_4f8) ad = m_4fc;
        if (m_3c1) ad = UserTeamInfo::shared()->getMultiDeckNum();
        if (m_583) ad = m_58c;
        if (ad != n) {
            if (m_3b8 || m_3c0) m_3bc = n;
            else if (m_3c8) m_3cc = n;
            else if (m_4f8) m_4fc = n;
            else if (m_3c1) UserTeamInfo::shared()->setMultiDeckNum(n);
            else if (m_583) m_58c = n;
            else saveActiveDeckNumSet(n);
            positionMarkPos();
            setLayerSlideEnable();
            if (!m_3c0) m_3f8 = 2;
            if (m_510) resetSlideText();
            m_510 = false;
            if (m_4f8) colosseumSettingCheck();
        }
        if (m_580) updatePopUpLsf();
    } else {
        m_510 = true;
    }
    bool stopped = m_340->getAccel() == 0.0f;
    bool many = m_340->getCount() > 1;
    bool v = stopped & many;
    m_3e0->setVisible(v);
    m_3e8->setVisible(v);
    leaderChangeAnim();
    if (m_4f8) {
        if (m_338 == 0) {
            if (m_3f8 == 0) colosseumLaterCheckMove();
        }
    }
}
int PartyEditTopScene2::getBeforeDeckNum(int n) {
    if (n <= 0) {
        if (m_3b8) return 2;
        if (m_3c0) return 0;
        if (m_3c8) return m_3d0->getPtNum() - 1;
        if (m_4f8) return 1;
        if (m_583) return 2;
        return DefineMst::shared()->getMaxPartyDeckCnt() - 1;
    }
    return n - 1;
}
int PartyEditTopScene2::getNextDeckNum(int n) {
    int next = n + 1;
    if (m_3b8) return n > 1 ? 0 : next;
    if (m_3c0) return n >= 0 ? 0 : next;
    if (m_3c8) return next < m_3d0->getPtNum() ? next : 0;
    if (m_4f8) return n > 0 ? 0 : next;
    if (m_583) return n > 1 ? 0 : next;
    return next < DefineMst::shared()->getMaxPartyDeckCnt() ? next : 0;
}
void PartyEditTopScene2::saveActiveDeckNumSet(int n) {
    if (m_50a) {
        RaidInfo::shared()->setActiveDeckNum(n);
        return;
    }
    if (m_583) {
        GuildRaidInfo::shared()->setActiveDeckNum(n);
        return;
    }
    switch (m_514) {
    case 0x369:
        UserTeamInfo::shared()->setReinforcementDeckNum(n);
        return;
    case 0x36b:
        UserTeamInfo::shared()->setReinforcementDeckEx2Num(n);
        return;
    case 0x36a:
        UserTeamInfo::shared()->setReinforcementDeckEx1Num(n);
        return;
    }
    if (m_3b4) {
        if (UserTeamInfo::shared()->getArenaDeckNum() >= 0) {
            UserTeamInfo::shared()->setArenaDeckNum(n);
            return;
        }
    } else if (m_588) {
        if (UserTeamInfo::shared()->getArenaDeckNum() >= 0) {
            UserTeamInfo::shared()->setArenaDeckNum(n);
            return;
        }
    }
    bool multi = m_3c1;
    if (multi)
        UserTeamInfo::shared()->setMultiDeckNum(n);
    else
        UserTeamInfo::shared()->setActiveDeckNum(n);
}
void PartyEditTopScene2::updateArrow() {
    bool show = m_340->getAccel() == 0.0f;
    bool more = m_340->getCount() > 1;
    show = show && more;
    m_3e0->setVisible(show);
    m_3e8->setVisible(show);
}
void PartyEditTopScene2::leaderChangeAnim()
{
    if (m_4e8 == 0)
        return;
    m_4e8 = m_4e8 - 1;
    int idx = (int)(m_340->getScrlX() / 320.0f) % m_340->getCount();
    if (idx < 0)
        idx += m_340->getCount();
    UserPartyDeck* deck = (UserPartyDeck*)UserPartyDeckList::shared()->getObject(idx);
    if (!deck)
        return;
    std::string leaderIcon = "leader_icon";
    std::string key = getDeckCacheKey(deck->getDeckNum());
    SuperAnimEx* anim = (SuperAnimEx*)getCacheSwfAnime(key, leaderIcon);
    int h = m_4ec / 2;
    if (anim) {
        int r = h < m_4e8 ? 2 * h - m_4e8 : m_4e8;
        anim->setScale(0.2f * (float)r + 1.0f);
    }
}
bool PartyEditTopScene2::colosseumLaterCheckMove()
{
    if (m_558 && !GameLayer::shared()->isSlide() && m_340->getAccel() == 0.0f) {
        m_558 = false;
        int r = (int)(m_340->getScrlX() / 320.0f) % m_340->getCount();
        if (r < 0) r += m_340->getCount();
        if (r == 0) {
    std::string atkF = m_550->getAtkFormationID();
    std::string atkS = m_550->getAtkSupportID();
    std::string defF = m_550->getDefFormationID();
    std::string defS = m_550->getDefSupportID();
    void* atkFormation = ColosseumFormationMstList::shared()->getObjectID(atkF);
    void* atkSupport = ColosseumSupportMstList::shared()->getObjectID(atkS);
    void* defFormation = ColosseumFormationMstList::shared()->getObjectID(defF);
    void* defSupport = ColosseumSupportMstList::shared()->getObjectID(defS);
    bool ok = false;
    if (atkFormation && atkSupport && (!defFormation || !defSupport)) {
                GameScene::playReelSe();
                m_340->setAccel(30.0f);
                m_340->touchEnded();
                ok = true;
    }
    if (ok) return true;
        }
    }
    return false;
}
void* PartyEditTopScene2::getPartyEditScrlPage(int page) {
    for (int i = 0; i < m_340->getCount(); i++) {
        PartyEditScrlPage* p = (PartyEditScrlPage*)m_340->getObject(i);
        if (p->getDeckNum() == page) return p;
    }
    return nullptr;
}
static inline bool containsDeck(PartyEditTopScene2* s, int no) {
    for (unsigned int j = 0; j < s->m_388->count(); j++) {
        UserPartyDeck* d = s->m_388->getObjectAtIndex(j);
        if (d->getDeckNum() == no) return true;
    }
    return false;
}
bool PartyEditTopScene2::isLoadFinished() {
    int max = DefineMst::shared()->getMaxPartyDeckCnt();
    int want;
    if (m_3b8) want = 3;
    else if (m_3c0) want = 1;
    else if (m_3c8) {
        want = m_3d0->getPtNum();
        if (want < 1) return true;
    }
    else if (m_4f8) want = 2;
    else if (m_583) want = 3;
    else {
        want = max;
        if (want < 1) return true;
    }
    int cur = 0;
    do {
        if (m_388->count() == 0) return false;
        if (!containsDeck(this, cur)) return false;
        cur++;
    } while (cur != want);
    return true;
}
void PartyEditTopScene2::changeCase(int a0) { changeCase(a0, 1); }
void PartyEditTopScene2::organizeMaskOff()
{
    int idx = (int)(m_340->getScrlX() / 320.0f) % m_340->getCount();
    if (idx < 0)
        idx += m_340->getCount();
    if (m_4e0)
        m_4e0->setOpacity(0);
    if (m_440)
        m_440->cocos2d::CCNode::setScale(1.0f);
    if (m_3e0)
        m_3e0->setScale(1.0f);
    if (m_3e8)
        m_3e8->setScale(1.0f);
    std::string frameKey = "totalCostFrame_" + CommonUtils::IntToString(idx);
    std::string msgKey = "totalCostMsg_" + CommonUtils::IntToString(idx);
    void* base = getCacheBase(frameKey, "");
    StringLabelList* label = getCacheStringLabelList(msgKey, "");
    if (base)
        ((cocos2d::CCSprite*)base)->setScale(1.0f);
    if (label)
        label->cocos2d::CCNode::setScale(1.0f);
}
void PartyEditTopScene2::organizeMaskOn()
{
    int idx = (int)(m_340->getScrlX() / 320.0f) % m_340->getCount();
    if (idx < 0)
        idx += m_340->getCount();
    int layer = idx + 3;
    if (m_4e0) {
        if (m_4e0->retainCount())
            GameLayer::shared()->removeChild(m_4e0);
        m_4e0 = nullptr;
    }
    float oy = GameLayer::getOffsetY();
    float sw = (float)BaseScene::getScreenWidth();
    float sh = (float)BaseScene::getScreenHeight();
    m_4e0 = GameScene::setMask(layer, 0.0f, oy, sw, sh);
    m_4e0->retain();
    m_4e0->autorelease();
    m_4e0->_setZOrder(0);
    m_4e0->setOpacity(180);
    if (m_440)
        m_440->cocos2d::CCNode::setScale(0.0f);
    if (m_3e0)
        m_3e0->setScale(0.0f);
    if (m_3e8)
        m_3e8->setScale(0.0f);
    std::string frameKey = "totalCostFrame_" + CommonUtils::IntToString(idx);
    std::string msgKey = "totalCostMsg_" + CommonUtils::IntToString(idx);
    void* base = getCacheBase(frameKey, "");
    StringLabelList* label = getCacheStringLabelList(msgKey, "");
    if (base)
        ((cocos2d::CCSprite*)base)->setScale(0.0f);
    if (label)
        label->cocos2d::CCNode::setScale(0.0f);
}
static inline bool hasShortDeck()
{
    int n = UserColosseumPartyDeckList::shared()->getCount();
            for (int i = 0; i < n; i++) {
                BasePartyInfoList* l = UserColosseumPartyDeckList::shared()->getObject(i);
                if (l && l->getCount() < 5) {return true;}
            }
    return false;
}
bool PartyEditTopScene2::moveBackScene()
{
    switch (m_338) {
    case 1:
    case 2:
        changeCase(0, true);
        m_450 = 0x19;
        return true;
    case 0:
        break;
    default:
        return true;
    }
    setLayerSlideEnable();
    if (m_50a) {
        slideOutHeader();
        int w1 = m_50c;
        if (w1 == 0x4b7) {
            slideOutFooter();
            w1 = m_50c;
        }
        changeStepScene(w1);
        return true;
    }
    if (m_583) {
        changeStepScene(m_584);
        return true;
    }
    if (m_390) {
        if (checkReinforcementDeckSameUnit()) {
            if (m_509)
                slideOutHeader();
            MissionCheckScene* p = new MissionCheckScene();
            p->setParams(m_390, m_398, m_3a0, m_3b0, false);
            changeScene(p, false);
        }
        return true;
    }
    if (m_3b4) {
        changeStepScene(0x191);
        return true;
    }
    if (m_3b5) {
        if (checkReinforcementDeckSameUnit()) {
            slideOutHeader();
            changeStepScene(0x44d);
        }
        return true;
    }
    if (m_3b6) {
        if (checkReinforcementDeckSameUnit()) {
            slideOutHeader();
            changeStepScene(0x460);
        }
        return true;
    }
    if (m_3b7) {
        UserUnitInfo* u = UserUnitInfoList::sharedOriginal()->getObjectWithUserUnitID("20");
        if (u)
            GameUtils::setMySummonerData(u);
    } else if (!m_590) {
        if (m_3b8) {
            slideOutHeader();
            if (m_4f4 == 0x579) {
                changeStepScene(0x579);
            } else {
                MissionCheckScene* p = new MissionCheckScene();
                p->setParams(UserTrialInfo::shared()->getDungeonMst(), UserTrialInfo::shared()->getMissionMst(), nullptr, 1, false);
                changeScene(p, false);
            }
            return true;
        }
        if (m_3c0) {
            slideOutHeader();
            if (m_4f4 == 0x57d) {
                if (UserTrialInfo::shared()->getDeckInitFlg())
                    UserTrialInfo::shared()->setDeckInitFlg(false);
                changeStepScene(0x57d);
            } else {
                NewTrialMissionCheckScene* p = new NewTrialMissionCheckScene();
                p->setParams(UserTrialInfo::shared()->getDungeonMst(), UserTrialInfo::shared()->getMissionMst(), nullptr, 1, false);
                changeScene(p, false);
            }
            return true;
        }
        if (m_4f8) {
            if (hasShortDeck()) {
                std::string yes1 = "yes_btn_label1.png";
                    std::string yes2 = "yes_btn_label2.png";
                    std::string no1 = "no_btn_label1.png";
                    std::string no2 = "no_btn_label2.png";
                    std::string empty = "";
                    changeConfirmScene(0xd, empty, getText("ARENA_COLOSSEUM_PT_INSUFFICIENT"), true, yes1, yes2, no1, no2);
                    return true;
            }
            ColosseumPartySetScene* p = new ColosseumPartySetScene();
            p->setParam2(m_500, m_504);
            changeStepScene(p);
            return true;
        }
        if (m_3c8) {
            slideOutHeader();
            if (m_4f4 == 0x5de) {
                CampaignPartyScene* p = new CampaignPartyScene();
                p->setParam(m_3d0);
                changeStepScene(p);
            } else {
                MissionCheckScene* p = new MissionCheckScene();
                p->setCampaignParams(CampaignInfo::shared()->getDungeonMst(), CampaignInfo::shared()->getMissionMst(), nullptr, m_3b0, false);
                changeStepScene(p);
            }
            return true;
        }
        if (m_3c1)
            return true;
        if (m_55a) {
            if (!checkReinforcementDeckSameUnit())
                return true;
            SandbagCheckScene* p = new SandbagCheckScene();
            p->setParams(m_3a8);
            p->setParamUnitID(m_560);
            changeScene(p);
            return true;
        }
        if (m_514 != -1) {
            if (!checkReinforcementDeckOverlap())
                return true;
            if (!checkReinforcementDeckSameUnit())
                return true;
            changeStepScene(0x35f);
            return true;
        }
        if (!checkReinforcementDeckSameUnit())
            return true;
        changeStepScene(0x136);
        return true;
    }
    if (checkReinforcementDeckSameUnit()) {
        slideOutHeader();
        changeStepScene(0x642);
    }
    return true;
}
bool PartyEditTopScene2::checkReinforcementDeckSameUnit()
{
    int deckNum = UserTeamInfo::shared()->getReinforcementDeckNum();
    int deckEx1 = UserTeamInfo::shared()->getReinforcementDeckEx1Num();
    int deckEx2 = UserTeamInfo::shared()->getReinforcementDeckEx2Num();
    std::string u1 = "!";
    std::string u2 = "?";
    std::string u3 = "_";
    if (deckNum >= 0) {
        BasePartyInfoList* list = UserPartyDeckList::shared()->getObject(deckNum);
        UserPartyInfo* l = nullptr;
        for (int i = 0; i < 5; i++) {
            UserPartyInfo* p = list->getObject(i);
            if (p && p->isLeader()) {
                l = p;
                break;
            }
        }
        if (l)
            u1 = l->getUserUnitID();

    }
    if (deckEx1 >= 0) {
        BasePartyInfoList* list = UserPartyDeckList::shared()->getObject(deckEx1);
        UserPartyInfo* l = nullptr;
        for (int i = 0; i < 5; i++) {
            UserPartyInfo* p = list->getObject(i);
            if (p && p->isLeader()) {
                l = p;
                break;
            }
        }
        if (l)
            u2 = l->getUserUnitID();

    }
    if (deckEx2 >= 0) {
        BasePartyInfoList* list = UserPartyDeckList::shared()->getObject(deckEx2);
        UserPartyInfo* l = nullptr;
        for (int i = 0; i < 5; i++) {
            UserPartyInfo* p = list->getObject(i);
            if (p && p->isLeader()) {
                l = p;
                break;
            }
        }
        if (l)
            u3 = l->getUserUnitID();

    }
    bool a = false;
    if (u1 == u2)
        a = true;
    bool b = false;
    if (u1 == u3)
        b = true;
    bool c = false;
    if (u2 == u3)
        c = true;
    if (a && b && c) { this->changeNoticeScene(0xbb8, this->getText("PARTY_EDIT_REINFORCEMENT_NOTICE_SAME_UNIT_all"), false, -1); }
    else if (a) { this->changeNoticeScene(0xbb8, this->getText("PARTY_EDIT_REINFORCEMENT_NOTICE_SAME_UNIT_1_2"), false, -1); }
    else if (b) { this->changeNoticeScene(0xbb8, this->getText("PARTY_EDIT_REINFORCEMENT_NOTICE_SAME_UNIT_1_3"), false, -1); }
    else if (c) { this->changeNoticeScene(0xbb8, this->getText("PARTY_EDIT_REINFORCEMENT_NOTICE_SAME_UNIT_2_3"), false, -1); }
    else return true;
    return false;
}
bool PartyEditTopScene2::colosseumPartyDeckCheck() {
    int count = UserColosseumPartyDeckList::shared()->getCount();
    if (count < 1) return true;
    for (int i = 0; i < count; i++) {
        BasePartyInfoList* p = UserColosseumPartyDeckList::shared()->getObject(i);
        if (p && p->getCount() < 5) return false;
    }
    return true;
}
static inline int curSlot(PartyEditTopScene2* s) {
  int v = (int)(s->m_340->getScrlX() / 320.0f);
  int r = v % s->m_340->getCount();
  if (r < 0) r += s->m_340->getCount();
  return r;
}
static inline bool noticeOverlap(PartyEditTopScene2* s) {
  s->changeNoticeScene(s->getText("PARTY_EDIT_REINFORCEMENT_NOTICE_OVERLAP"));
  return false;
}
bool PartyEditTopScene2::checkReinforcementDeckOverlap() {
  switch (m_514) {
  case 0x369:
    if (UserTeamInfo::shared()->getReinforcementDeckEx1Num() == curSlot(this) ||
        UserTeamInfo::shared()->getReinforcementDeckEx2Num() == curSlot(this)) return noticeOverlap(this);
    break;
  case 0x36a:
    if (UserTeamInfo::shared()->getReinforcementDeckNum() == curSlot(this) ||
        UserTeamInfo::shared()->getReinforcementDeckEx2Num() == curSlot(this)) return noticeOverlap(this);
    break;
  case 0x36b:
    if (UserTeamInfo::shared()->getReinforcementDeckNum() == curSlot(this) ||
        UserTeamInfo::shared()->getReinforcementDeckEx1Num() == curSlot(this)) return noticeOverlap(this);
    break;
  }
  return true;
}
static inline bool hasShortDeck(int cnt)
{
    for (int i = 0; i < cnt; i++) {
        BasePartyInfoList* obj = UserColosseumPartyDeckList::shared()->getObject(i);
        if (!obj) continue;
        if (obj->getCount() < 5) return true;
    }
    return false;
}
bool PartyEditTopScene2::touchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    bool ret = true;
    GameScene::touchBegan(touch, event);
    m_348 = GameUtils::getTouchPoint(touch);
    do {
        if (m_3f0) {
            ScriptEngine::shared()->touchBegan(touch, event);
            break;
        }
        m_3fd = true;
        if (m_3f8 != 0) break;
        if (m_450 != 0 || m_511) break;
        if (m_340->getAccel() != 0.0f) break;

        if (isTouchObject(-0x7d0, touch)) {
            playCancelSe();
            switch (m_338) {
            case 1:
            case 2:
                changeCase(0, true);
                m_450 = 0x19;
                break;
            case 0:
            setLayerSlideEnable();
            if (m_50a) {
                slideOutHeader();
                if (m_50c == 0x4b7) slideOutFooter();
                int n = saveActiveDeckNum();
                if (n != m_4f0 && m_50a) {
                    RaidWorldMst* world = RaidInfo::shared()->getWorld();
                    RaidRoomInfo* room = RaidInfo::shared()->getRoom();
                    if (world && room && RaidInfo::shared()->getSelFriendInfo()) {
                        RaidFriendRemoveRequest* req = new RaidFriendRemoveRequest();
                        req->setParam(world->getWorldID(), room->getRoomID());
                        ConnectRequestList::shared()->addObject(req);
                        RaidInfo::shared()->setSelFriendInfo(nullptr);
                    }
                }
                changeStepScene(m_50c);
                break;
            }
            if (m_583) {
                changeStepScene(m_584);
                break;
            }
            if (m_390 != nullptr) {
                if (!checkReinforcementDeckSameUnit()) break;
                if (m_509) slideOutHeader();
                MissionCheckScene* s2 = new MissionCheckScene();
                s2->setParams(m_390, (MissionMst*)m_398, (ReinforcementInfo*)m_3a0, m_3b0, false);
                changeScene(s2, false);
                break;
            }
            if (m_3b4) {
                changeStepScene(0x191);
                break;
            }
            if (m_3b5) {
                if (!checkReinforcementDeckSameUnit()) break;
                slideOutHeader();
                changeStepScene(0x44d);
                break;
            }
            if (m_3b6) {
                if (!checkReinforcementDeckSameUnit()) break;
                slideOutHeader();
                changeStepScene(0x460);
                break;
            }
            if (m_3b7) {
                if (!checkReinforcementDeckSameUnit()) break;
                slideOutHeader();
                changeStepScene(0x642);
                break;
            }
            if (m_3b8) {
                slideOutHeader();
                if (m_4f4 == 0x579) {
                    changeStepScene(0x579);
                    break;
                }
                MissionCheckScene* s3 = new MissionCheckScene();
                DungeonMst* d = (DungeonMst*)UserTrialInfo::shared()->getDungeonMst();
                MissionMst* mm = UserTrialInfo::shared()->getMissionMst();
                s3->setParams(d, mm, nullptr, 1, false);
                changeScene(s3, false);
                break;
            }
            if (m_3c0) {
                slideOutHeader();
                if (m_4f4 == 0x57d) {
                    if (UserTrialInfo::shared()->getDeckInitFlg()) UserTrialInfo::shared()->setDeckInitFlg(false);
                    changeStepScene(0x57d);
                    break;
                }
                NewTrialMissionCheckScene* s4 = new NewTrialMissionCheckScene();
                DungeonMst* d2 = (DungeonMst*)UserTrialInfo::shared()->getDungeonMst();
                MissionMst* mm2 = UserTrialInfo::shared()->getMissionMst();
                s4->setParams(d2, mm2, nullptr, 1, false);
                changeScene(s4, false);
                break;
            }
            if (m_4f8) {
                int cnt = UserColosseumPartyDeckList::shared()->getCount();
                if (hasShortDeck(cnt)) {
                        std::string yes1 = "yes_btn_label1.png";
                        std::string yes2 = "yes_btn_label2.png";
                        std::string no1 = "no_btn_label1.png";
                        std::string no2 = "no_btn_label2.png";
                        std::string empty = "";
                        changeConfirmScene(13, empty, getText("ARENA_COLOSSEUM_PT_INSUFFICIENT"), true, yes1, yes2, no1, no2);
                        break;
                }
                ColosseumPartySetScene* s5 = new ColosseumPartySetScene();
                s5->setParam2(m_500, m_504);
                changeStepScene(s5);
                break;
            }
            if (m_3c8) {
                slideOutHeader();
                if (m_4f4 == 0x5de) {
                    CampaignPartyScene* s6 = new CampaignPartyScene();
                    s6->setParam(m_3d0);
                    changeStepScene(s6);
                    break;
                }
                MissionCheckScene* s7 = new MissionCheckScene();
                DungeonMst* d3 = (DungeonMst*)CampaignInfo::shared()->getDungeonMst();
                CampaignMissionMst* mm3 = CampaignInfo::shared()->getMissionMst();
                s7->setCampaignParams(d3, mm3, nullptr, m_3b0, false);
                changeStepScene(s7);
                break;
            }
            if (m_55a) {
                if (!checkReinforcementDeckSameUnit()) break;
                SandbagCheckScene* s8 = new SandbagCheckScene();
                s8->setParams((FriendInfo*)m_3a8);
                s8->setParamUnitID(m_560);
                changeScene(s8);
                break;
            }
            if (m_588) {
                changeStepScene(0x18ce1);
                break;
            }
            if (m_514 == -1) {
                if (!checkReinforcementDeckSameUnit()) break;
                changeStepScene(0x136);
                break;
            }
            if (!checkReinforcementDeckOverlap()) break;
            if (!checkReinforcementDeckSameUnit()) break;
            changeStepScene(0x35f);
            break;
            }
            break;
        }

        if (isTouchObject(-0x7cf, touch) && m_338 == 0) {
            playOkSe();
            TutorialInfoPopup* p = new TutorialInfoPopup(0);
            pushScene(p, false);
            m_3fd = false;
            ret = false;
            break;
        }

if ((m_338 == 0 || m_338 == 2) && isTouchObject(0x96, touch)) {
playOkSe();
for (int i = 0; i < m_340->getCount(); i++) {
PartyEditScrlPage* page = static_cast<PartyEditScrlPage*>(m_340->getObject(i));
if (!page) continue;
if (page->getSkillLayer() == -1) continue;
page->setClip();
}
changeCase(1, true);
m_3fd = false;
break;
}
if ((m_338 == 0 || m_338 == 1) && isTouchObject(0xc8, touch)) {
playOkSe();
for (int i = 0; i < m_340->getCount(); i++) {
PartyEditScrlPage* page = static_cast<PartyEditScrlPage*>(m_340->getObject(i));
if (!page) continue;
if (page->getSkillLayer() == -1) continue;
page->setClip();
}
changeCase(2, true);
m_3fd = false;
break;
}
if (m_338 != 2) break;

        float sx = m_340->getScrlX();
        int idx = (int)(sx / 320.0f);
        int cnt2 = m_340->getCount();
        int k = idx % cnt2;
        if (k < 0) k += m_340->getCount();
        BasePartyInfoList* deck = UserPartyDeckList::shared()->getObject(k);
        if (m_3b8) deck = UserTrialPartyDeckList::shared()->getObject(k);
        if (m_3c0) deck = UserTrialPartyDeckList::shared()->getObject(0x63);
        if (m_3c8) deck = CampaignPartyDeckList::shared()->getObject(k);
        if (m_4f8) deck = UserColosseumPartyDeckList::shared()->getObject(k);
        if (m_583) deck = static_cast<BasePartyInfoList*>(GuildPartyDeckList::shared()->getObject(k));
        if (!deck) break;
        int base = k * 100;
        for (int i = 0; i < 5; i++) {
            if (isTouchObject(base + 0xa + i, touch) && moveDummyUnitSet(touch, (UserPartyDeck*)deck, i)) {
                changeCase(3, true);
                break;
            }
        }
    } while (0);
    return ret;
}
void PartyEditTopScene2::setClip() {
  if (m_340->getCount() >= 1) {
    int i = 0;
    do {
      PartyEditScrlPage* p = (PartyEditScrlPage*)m_340->getObject(i);
      if (p && p->getSkillLayer() != -1) {
        p->setClip();
      }
      i++;
    } while (i < m_340->getCount());
  }
}
bool PartyEditTopScene2::moveDummyUnitSet(cocos2d::CCTouch* touch, UserPartyDeck* deck, int order)
{
    UserPartyInfo* partyInfo = deck->getObjectWithOrder(order);
    if (partyInfo) {
    UserUnitInfo* unit = UserUnitInfoList::shared()->getObjectWithUserUnitID(partyInfo->getUserUnitID());
    if (unit) {
    if (m_458) {
        EdgeAnimeList::shared()->removeAnime(m_458);
        m_458 = nullptr;
    }
    std::string key = "";
    if (unit->isMySummoner()) {
        key = getUnitAnimeCacheKey(deck->getDeckNum(), order, std::string("summoner_unit"));
    } else {
        int raw = deck->getDeckNum();
        int dn = m_3c0 ? 0 : raw;
        key = getUnitAnimeCacheKey(dn, order, unit->getUnitID());
    }
    EdgeAnime* anime = EdgeAnimeCache::shared()->get(key);
    if (anime) {
        int layer = anime->getLayerID();
        if (unit->isMySummoner()) {
            m_458 = GameUtils::getSummonerAnime(layer, SummonerImageMstList::shared()->getObjectMySelf());
        } else {
            m_458 = GameUtils::getUnitWaitAnime(layer, unit->getUnitID());
        }
        int ix = (int)anime->getAnimeX();
        int iy = (int)(anime->getAnimeY() - 15.0f);
        float fx = (float)ix;
        float fy = (float)iy;
        m_458->setPosition(fx, fy);
        m_458->setZorder(0x212);
        m_458->setTag(5);
        m_458->setOpacity(0x78);
        m_458->pauseAnime();
        EdgeAnimeList::shared()->addAnime(m_458);
        m_4a0.x = fx;
        m_4a0.y = fy;
        m_460 = partyInfo->getUserUnitID();
        m_480 = GameUtils::getTouchPoint(touch);
        return true;
    }
    }
    }
    return false;
}
void PartyEditTopScene2::touchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
  GameScene::touchMoved(touch, event);
  if (!m_3fd || m_511 || m_3f8 || m_450 || m_582) return;
  cocos2d::CCPoint pt = GameUtils::getTouchPoint(touch);
  if (m_338 == 0) {
    bool hit = GameUtils::isTouchRect(touch, m_208->getObject(std::string("slide_area")));
    if (hit) {
      if (m_340->getAccel() == 0.0f) {
        float dy = m_348.x - pt.x;
        float a = (float)((double)dy * 1.2);
        if (a > 18.0f) a = 18.0f;
        if (a < -18.0f) a = -18.0f;
        m_340->setAccel(a);
      }
      m_348 = pt;
    }
  }
  if (m_338 == 5 || m_338 == 3) {
    if (m_338 == 3) m_338 = 5;
    if (m_458) {
      float x = pt.x - m_480.x;
      float y = pt.y - m_480.y;
      m_458->setPosition(m_4a0.x + (float)(int)x, m_4a0.y + (float)(int)y);
      if (m_340->getCount() >= 1) {
        int i = 0;
        do {
          PartyEditScrlPage* p = (PartyEditScrlPage*)m_340->getObject(i);
          if (p && p->getSkillLayer() != -1) {
            p->setClip();
          }
          i++;
        } while (i < m_340->getCount());
      }
    }
  }
}
void PartyEditTopScene2::touchLong(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    if (m_3f0)
        return;
    if (!m_3fd)
        return;
    if (m_511)
        return;
    if (m_340->getAccel() != 0.0f)
        return;
    if (m_3f8 != 0)
        return;
    if (m_450 != 0)
        return;
    if (isTouchObject(2, touch))
        return;
    if (isTouchObject(3, touch))
        return;
    if (isTouchObject(0x96, touch))
        return;
    if (isTouchObject(0xc8, touch))
        return;
    if (m_581)
        return;
    if (!m_582 && m_338 == 0) {
        int idx = (int)(m_340->getScrlX() / 320.0f);
        int cnt = m_340->getCount();
        idx = idx % cnt;
        if (idx < 0)
            idx += m_340->getCount();
        if (isTouchObject(idx + 0x9c4, touch)) {
            m_582 = true;
            if (m_580)
                hidePopupLsf();
            else
                showPopupLsf();
            return;
        }
    }
    if (GameLayer::shared()->getMask(0x2b))
        return;
    if (m_338 != 0)
        return;
    int idx = (int)(m_340->getScrlX() / 320.0f);
    int cnt = m_340->getCount();
    idx = idx % cnt;
    if (idx < 0)
        idx += m_340->getCount();
    BasePartyInfoList* d = UserPartyDeckList::shared()->getObject(idx);
    if (m_3b8)
        d = UserTrialPartyDeckList::shared()->getObject(idx);
    if (m_3c0)
        d = UserTrialPartyDeckList::shared()->getObject(0x63);
    if (m_3c8)
        d = CampaignPartyDeckList::shared()->getObject(idx);
    if (m_4f8)
        d = UserColosseumPartyDeckList::shared()->getObject(idx);
    if (m_583)
        d = (BasePartyInfoList*)GuildPartyDeckList::shared()->getObject(idx);
    if (!d)
        return;
    int base = idx * 100;
    UserPartyInfo* party = nullptr;
    do {
        if (isTouchObject(base + 10, touch)) {
            setLayerSlideEnable();
            party = d->getObjectWithOrder(0);
            if (party)
                break;
        }
        if (isTouchObject(base + 11, touch)) {
            setLayerSlideEnable();
            party = d->getObjectWithOrder(1);
            if (party)
                break;
        }
        if (isTouchObject(base + 12, touch)) {
            setLayerSlideEnable();
            party = d->getObjectWithOrder(2);
            if (party)
                break;
        }
        if (isTouchObject(base + 13, touch)) {
            setLayerSlideEnable();
            party = d->getObjectWithOrder(3);
            if (party)
                break;
        }
        if (!isTouchObject(base + 14, touch))
            return;
        setLayerSlideEnable();
        party = d->getObjectWithOrder(4);
        if (!party)
            return;
    } while (0);
    if (!party->isGuest()) {
        UserUnitInfo* unit = UserUnitInfoList::shared()->getObjectWithUserUnitID(party->getUserUnitID());
        void* list = m_3c1 ? getMultiPartyUnitList((UserPartyDeck*)d) : getPartyUnitList((UserPartyDeck*)d);
        UnitDetailUserUnitScene* detail = new UnitDetailUserUnitScene();
        UnitStatusInfo* status = new UnitStatusInfo(unit, true, false);
        detail->setParams(this, status, 0x18, 0);
        detail->setNeedHeader(true);
        detail->setLowerLayerVisible(false);
        detail->setSendUnitList((cocos2d::CCMutableArray<UserUnitInfo*>*)list);
        m_178 |= 4;
        pushScene(detail, true);
        m_511 = true;
    } else {
        if (party->getGuestID() == "0" || party->getGuestID() == "-1")
            return;
        void* list = m_3c1 ? getMultiPartyUnitList((UserPartyDeck*)d) : getPartyUnitList((UserPartyDeck*)d);
        GuestUnitMst* mst = GuestUnitMstList::shared()->getObjectID(party->getGuestID());
        UserUnitInfo* guestUnit = (UserUnitInfo*)GameUtils::copyGuestUnitInfo(mst, -1);
        UnitDetailUserUnitScene* detail = new UnitDetailUserUnitScene();
        UnitStatusInfo* status = new UnitStatusInfo(guestUnit, true, false);
        detail->setParams(this, status, 0x18, 3);
        detail->setStatusFlgNext(0);
        detail->setNeedHeader(true);
        detail->setLowerLayerVisible(false);
        detail->setSendUnitList((cocos2d::CCMutableArray<UserUnitInfo*>*)list);
        m_178 |= 4;
        pushScene(detail, true);
    }
}
void* PartyEditTopScene2::getPartyUnitList(UserPartyDeck* deck) {
  cocos2d::CCMutableArray<UserUnitInfo*>* list = new cocos2d::CCMutableArray<UserUnitInfo*>();
  for (int i = 0; i < 5; i++) {
    UserPartyInfo* info = (UserPartyInfo*)deck->getObjectWithOrder(i);
    if (!info) continue;
    UserUnitInfo* unit;
    if (!info->isGuest()) {
      std::string id = info->getUserUnitID();
      unit = (UserUnitInfo*)UserUnitInfoList::shared()->getObjectWithUserUnitID(id);
    } else {
      GuestUnitMst* guest = GuestUnitMstList::shared()->getObjectID(info->getGuestID());
      if (!guest) continue;
      if (guest->getGuestID() == "-1" || guest->getGuestID() == "0") continue;
      unit = (UserUnitInfo*)GameUtils::copyGuestUnitInfo(guest, -1);
    }
    if (!unit) continue;
    list->addObject(unit);
  }
  return list;
}
static const int kMultiOrders[5] = {0, 3, 4, 1, 2};
void* PartyEditTopScene2::getMultiPartyUnitList(UserPartyDeck* deck)
{
    cocos2d::CCMutableArray<UserUnitInfo*>* list = new cocos2d::CCMutableArray<UserUnitInfo*>();
    for (int i = 0; i < 5; i++) {
        UserPartyInfo* info = deck->getObjectWithOrder(kMultiOrders[i]);
        if (!info) {
            continue;
        }
        UserUnitInfo* u;
        if (!info->isGuest()) {
            {
                std::string id = info->getUserUnitID();
                u = UserUnitInfoList::shared()->getObjectWithUserUnitID(id);
            }
        } else {
            GuestUnitMst* mst = GuestUnitMstList::shared()->getObjectID(info->getGuestID());
            if (!mst) {
                continue;
            }
            if (mst->getGuestID() == "-1" || mst->getGuestID() == "0") {
                continue;
            }
            u = (UserUnitInfo*)GameUtils::copyGuestUnitInfo(mst, -1);
        }
        if (u) {
            list->addObject(u);
        }
    }
    return list;
}
static inline int scrlIndex(ScrlObjectList* const& l)
{
    int i = (int)(l->getScrlX() / 320.0f);
    int r = i % l->getCount();
    if (r < 0) r += l->getCount();
    return r;
}
void PartyEditTopScene2::touchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* ev)
{
    if (m_3f0) {
        ScriptEngine::shared()->touchEnded(touch, ev);
        return;
    }
    GameScene::touchEnded(touch, ev);
    if (!m_3fd || m_511) return;
    int v3f8 = m_3f8;
    m_3fd = false;
    if (v3f8) return;
    if (m_450) return;
    if (isTouchObject(0x96, touch)) return;
    if (isTouchObject(0xc8, touch)) return;
    m_340->touchEnded();
    cocos2d::CCPoint pt = GameUtils::getTouchPoint(touch);
    if (m_582) {
        hidePopupLsf();
        m_582 = false;
        return;
    }
    if (m_338 == 0) {
        int idx = scrlIndex(m_340);
        if (isTouchObject(idx + 0x9c4, touch)) {
            if (m_580) hidePopupLsf();
            else showPopupLsf();
            m_581 = false;
            return;
        }
    }
    if (m_338 != 5) {
        float dx;
        {
            cocos2d::CCPoint now = GameUtils::getTouchPoint(touch);
            dx = fabsf(m_348.x - now.x);
        }
        if (dx > 16.0f) return;
    }
    if (m_340->getAccel() != 0.0f) return;
    if (!m_582 && isTouchObject(0x10, touch)) {
        hidePopupLsf();
        m_581 = false;
        return;
    }
    if (m_581) m_581 = false;
    if (m_582) m_582 = false;
    if (m_338 == 0) {
        int v = 0;
        if (isTouchObject(2, touch)) v = -30;
        if (isTouchObject(3, touch)) v = 30;
        if (v != 0) {
            playReelSe();
            m_340->setAccel((float)v);
            m_340->touchEnded();
            return;
        }
    }
    if (m_338 >= 3 && m_338 <= 5) {
        int base = scrlIndex(m_340);
        BasePartyInfoList* camp = CampaignPartyDeckList::shared()->getObject(base);
        int b = base * 100;
        for (int k = 0; k < 5; k++) {
            int id = b + k;
            if (!isTouchObject(id + 0xa, touch) && !isTouchObject(id + 0xfa, touch)) continue;
            if (m_460 == "") continue;
            if (!m_3c8) continue;
            UserPartyInfo* p = camp->getObjectWithOrder(k);
            if (!p) continue;
            if (!p->isGuest()) break;
            int i20 = scrlIndex(m_340);
            deckAnimDel(i20);
            if (m_458) {
                EdgeAnimeList::shared()->removeAnime(m_458);
                m_458 = nullptr;
            }
        m_480.x = 0.0f;
        m_480.y = 0.0f;
        m_4a0.x = 0.0f;
        m_4a0.y = 0.0f;
        m_4c0.x = 0.0f;
        m_4c0.y = 0.0f;
            m_460.assign(m_460.c_str(), 0);
            deckAgainSet();
            resetSlideText();
            for (int i = 0; i < m_340->getCount(); i++) {
                PartyEditScrlPage* pg = (PartyEditScrlPage*)m_340->getObject(i);
                if (!pg) continue;
                if (pg->getSkillLayer() == -1) continue;
                pg->setClip();
            }
            changeCase(2, false);
            m_512 = true;
            changeNoticeScene(1000, getText("GRAND_NOT_EDIT"), true, -1);
            return;
        }
        int i21 = scrlIndex(m_340);
        deckAnimDel(i21);
        deckDataChange(touch);
        if (m_458) {
            EdgeAnimeList::shared()->removeAnime(m_458);
            m_458 = nullptr;
        }
        m_480.x = 0.0f;
        m_480.y = 0.0f;
        m_4a0.x = 0.0f;
        m_4a0.y = 0.0f;
        m_4c0.x = 0.0f;
        m_4c0.y = 0.0f;
        m_460.assign(m_460.c_str(), 0);
        deckAgainSet();
        resetSlideText();
        for (int i = 0; i < m_340->getCount(); i++) {
            PartyEditScrlPage* pg = (PartyEditScrlPage*)m_340->getObject(i);
            if (!pg) continue;
            if (pg->getSkillLayer() == -1) continue;
            pg->setClip();
        }
        changeCase(2, false);
        m_450 = 10;
        return;
    }
    // L370: scroll list, no reel
    if (pt.y < 120.0f) return;
    if (m_581) return;
    int w22 = scrlIndex(m_340);
    int base = w22 * 100 + 10;
    for (int w21 = 0; w21 < 5; w21++) {
        if (!isTouchObject(base + w21, touch)) continue;
        if (m_338 == 1) {
            playOkSe();
            for (int i = 0; i < m_340->getCount(); i++) {
                PartyEditScrlPage* pg = (PartyEditScrlPage*)m_340->getObject(i);
                if (!pg) continue;
                if (pg->getSkillLayer() == -1) continue;
                pg->setClip();
            }
            BasePartyInfoList* x23 = UserPartyDeckList::shared()->getObject(w22);
            if (m_3b8) x23 = UserTrialPartyDeckList::shared()->getObject(w22);
            if (m_3c0) x23 = UserTrialPartyDeckList::shared()->getObject(99);
            if (m_3c8) x23 = CampaignPartyDeckList::shared()->getObject(w22);
            if (m_4f8) x23 = UserColosseumPartyDeckList::shared()->getObject(w22);
            if (m_583) x23 = (BasePartyInfoList*)GuildPartyDeckList::shared()->getObject(w22);
            if (!x23) return;
            for (int w24 = 0; w24 < x23->getCount(); w24++) {
                UserPartyInfo* q = x23->getObjectWithOrder(w24);
                if (!q) continue;
                if (!q->isGuest()) continue;
                if (!q->isLeader()) continue;
                m_512 = true;
                changeNoticeScene(1000, getText("GRAND_NOT_CHANGE_LEADER"), true, -1);
                return;
            }
            UserPartyInfo* p = x23->getObjectWithOrder(w21);
            if (!p) continue;
            if (p->isLeader()) return;
            if (p->isGuest()) return;
            x23->getLeaderInfo()->setMemberType(1);
            p->setMemberType(0);
            setLeaderSkillName((UserPartyDeck*)x23);
            setLeaderSkillDesc((UserPartyDeck*)x23);
            setLeaderIcon((UserPartyDeck*)x23, w21);
            resetSlideText();
            if (m_3b8 || m_3c0) {
                ConnectRequestList* l = ConnectRequestList::shared();
                TrialDeckEditRequest* r = new TrialDeckEditRequest();
                l->addObject(r);
            } else if (m_4f8) {
                ColosseumCommonInfo::shared()->setDeckEditFlg(true);
            } else if (m_3c8) {
                ConnectRequestList* l = ConnectRequestList::shared();
                CampaignDeckEditRequest* r = new CampaignDeckEditRequest();
                l->addObject(r);
            } else {
                if (m_583) {
                    ConnectRequestList::shared()->addObject(new GuildDeckEditRequest());
                } else {
                    ConnectRequestList::shared()->addObject(new DeckEditRequest());
                    if (m_50c != 0x4b7 && m_50c != 0x510 && m_50a) {
                        ConnectRequestList::shared()->addObject(new RaidUpDateCashRequest());
                    }
                }
            }
            m_4e8 = 10;
            m_4ec = 10;
            return;
        } else if (m_338 == 0) {
            playOkSe();
            if (m_4f8 && !colosseumSettingCheck()) return;
            setLayerSlideEnable();
            UserState::shared()->setPartyIndex(w21);
            if (m_3b8 || m_3c0) {
                m_3bc = w22;
            } else if (m_3c8) {
                m_3cc = w22;
            } else if (m_4f8) {
                m_4fc = w22;
            } else if (m_583) {
                m_58c = w22;
            } else if (m_514 == -1) {
                saveActiveDeckNumSet(w22);
            } else {
                if (!checkReinforcementDeckOverlap()) return;
                saveActiveDeckNum();
            }
            positionMarkPos();
            m_3fc = false;
            if (m_50a) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsRaid(m_50c);
                changeScene(n, false);
            }
            if (m_583) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsGuildRaid(m_584, m_58c);
                changeScene(n, false);
                return;
            }
            if (m_390) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParams(m_390, (MissionMst*)m_398, (ReinforcementInfo*)m_3a0, m_3b0);
                changeScene(n, false);
                return;
            }
            if (m_3b4) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParams(m_3b4);
                changeScene(n, false);
                return;
            }
            if (m_3b5) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsChallenge();
                changeScene(n, false);
                return;
            }
            if (m_3b6) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsSPChallenge();
                changeScene(n, false);
                return;
            }
            if (m_3b7) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsFrontierGate(false);
                changeScene(n, false);
                return;
            }
            if (m_3b8) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsTrial(m_3bc, m_4f4);
                changeScene(n, false);
                return;
            }
            if (m_3c0) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsNewTrial(99, m_4f4);
                changeScene(n, false);
                return;
            }
            if (m_4f8) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsColosseum(m_500, m_504, m_4fc);
                changeScene(n, false);
                return;
            }
            if (m_3c8) {
                BasePartyInfoList* camp = CampaignPartyDeckList::shared()->getObject(w22);
                UserPartyInfo* p = camp ? camp->getObjectWithOrder(w21) : nullptr;
                if (p && p->isGuest()) {
                    if (p->getGuestID() == "0" || p->getGuestID() == "-1") changeNoticeScene(1000, getText("GRAND_NOT_EDIT"), true, -1);
                    else changeNoticeScene(1000, getText("GRAND_NOT_REMOVE"), true, -1);
                    return;
                }
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsCampaign(m_3cc, m_4f4, m_3d0);
                changeScene(n, false);
                return;
            }
            if (m_55a) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsSandbag(false, (FriendInfo*)m_3a8, m_560);
                changeScene(n);
                return;
            }
            if (m_3a8) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsFriend((FriendInfo*)m_3a8);
                changeScene(n);
                return;
            }
            if (m_514 != -1) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsBack(m_514);
                changeScene(n, false);
                return;
            }
            if (m_588) {
                PartyEditListScene2* n = new PartyEditListScene2();
                n->setParamsVortexArena();
                changeScene(n, false);
                return;
            }
            changeSceneWithSceneID(0x61);
            return;
        }
    }
    // L7dc: no hit in the loop
    if (m_581) return;
    if (!m_4f8) return;
    if (isTouchObject(6, touch)) {
        playOkSe();
        int w20 = (m_4fc == 1) ? 2 : 1;
        ColosseumFormationSelectScene* n = new ColosseumFormationSelectScene();
        n->setParam(w20, m_500, m_504, m_4fc);
        changeScene(n);
        return;
    }
    if (isTouchObject(7, touch)) {
        playOkSe();
        int w20 = (m_4fc == 1) ? 2 : 1;
        ColosseumGivingSelectScene* n = new ColosseumGivingSelectScene();
        n->setParam(w20, m_500, m_504, m_4fc);
        changeScene(n);
        return;
    }
    if (isTouchObject(0xfa0, touch)) {
        playOkSe();
        NewTrialFriendSelectScene* n = new NewTrialFriendSelectScene();
        changeScene(n);
    }
}
static inline size_t lenOf(const std::string& s) { return s.length(); }
#define V 1
int PartyEditTopScene2::deckDataChange(cocos2d::CCTouch* touch)
{
    int idx = (int)(m_340->getScrlX() / 320.0f);
    int page = idx % m_340->getCount();
    if (page < 0)
        page += m_340->getCount();
    BasePartyInfoList* info = UserPartyDeckList::shared()->getObject(page);
    if (m_3b8)
        info = UserTrialPartyDeckList::shared()->getObject(page);
    else if (m_3c0)
        info = UserTrialPartyDeckList::shared()->getObject(99);
    else if (m_3c8)
        info = CampaignPartyDeckList::shared()->getObject(page);
    else if (m_4f8)
        info = UserColosseumPartyDeckList::shared()->getObject(page);
    else if (m_583)
        info = GuildPartyDeckList::shared()->getObject(page);

    int t = page * 100;
    int sel = -1;
#if V == 3
    const std::string& drag = m_460;
#else
#define drag m_460
#endif
    for (int j = 0; j < 5; j++) {
        int s = t + j;
        if (isTouchObject(s + 10, touch) || isTouchObject(s + 250, touch)) {
            if (lenOf(drag) > 0) {
#if V == 1
                info->changeObject(drag, j);
#endif
                sel = j;
                break;
            }
        }
    }
    if (sel < 0)
        return 0;
#if V == 0 || V == 3
    info->changeObject(drag, sel);
#elif V == 2
    {
        std::string name = drag;
        info->changeObject(name, sel);
    }
#endif
    if (m_3b8 || m_3c0) {
        ConnectRequestList::shared()->addObject(new TrialDeckEditRequest());
    } else if (m_3c8) {
        ConnectRequestList::shared()->addObject(new CampaignDeckEditRequest());
    } else if (m_4f8) {
        ColosseumCommonInfo::shared()->setDeckEditFlg(true);
    } else if (m_583) {
        ConnectRequestList::shared()->addObject(new GuildDeckEditRequest());
    } else {
        ConnectRequestList::shared()->addObject(new DeckEditRequest());
        if (m_50c != 0x4b7 && m_50c != 0x510 && m_50a) {
            ConnectRequestList::shared()->addObject(new RaidUpDateCashRequest());
        }
    }
    return 1;
}
void PartyEditTopScene2::newTrialFriendSelectMove()
{
    NewTrialFriendSelectScene* s = new NewTrialFriendSelectScene();
    this->changeScene(s);
}
void PartyEditTopScene2::removeStatusIndex(cocos2d::CCMutableArray<cocos2d::CCSpriteBatchNode*>* list, int pos)
{
    float target = (float)pos;
    for (unsigned int i = 0; i < list->count(); i++) {
        cocos2d::CCSpriteBatchNode* p = list->getObjectAtIndex(i);
        if (!p) {
            continue;
        }
        if (p->getPositionX() == target) {
            list->removeObjectAtIndex(i);
        }
    }
}
void PartyEditTopScene2::scriptEvent(const std::string& key, const std::string& value)
{
    if (key.length() == 0x1c && key == "change_party_edit_list_scene") {
        UserState::shared()->setPartyIndex(3);
        changeSceneWithSceneID(0x60);
    }
    if (key.length() == 0x15 && key == "change_town_top_scene") {
        changeSceneWithSceneID(0x384);
    }
    if (key.length() == 0x16 && key == "change_tuto_step_scene") {
        GameLayer::shared()->clear();
        changeStepScene(0x3b6);
    }
}
bool PartyEditTopScene2::isFinishedScriptEvent(const std::string& key, const std::string& value)
{
    bool r = false; size_t n = key.length(); switch (n) {
    case 13:
        if (key == "party_edit_ok") r = true; break;
    case 22:
        if (key == "change_touwn_top_scene") {
            GameScene::isSlideOutLayer();
        }
        break;
    case 23:
        if (key == "change_party_edit_scene") {
            r = !GameScene::isSlideOutLayer();
        }
        break;
    case 28:
        if (key == "change_party_edit_list_scene") {
            GameScene::isSlideOutLayer();
        }
        break;
    }
    return r;
}
void PartyEditTopScene2::onBackPressedTutorial()
{
    if (m_3f0) {
        ScriptEngine::shared()->onBackButtonPressedTutorial();
    }
}
void PartyEditTopScene2::onExit()
{
    GameScene::onExit();
    UserConfigInfo::shared()->setPartyEditDispMode(m_378);
    SaveData::shared()->saveUserConfigInfo();
    if (m_3b8 || m_3c0 || m_3c8 || m_3c1 || m_583) {
        return;
    }
    if (saveActiveDeckNum() == m_4f0) {
        return;
    }
    if (m_3c1) {
        return;
    }
    ConnectRequestList* list = ConnectRequestList::shared();
    DeckEditRequest* req = new DeckEditRequest();
    list->addObject(req);
    if (m_50c != 0x4b7 && m_50c != 0x510 && m_50a) {
        ConnectRequestList* list2 = ConnectRequestList::shared();
        RaidUpDateCashRequest* cash = new RaidUpDateCashRequest();
        list2->addObject(cash);
    }
}
