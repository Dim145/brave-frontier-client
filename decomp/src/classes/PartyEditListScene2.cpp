// PartyEditListScene2: functions in the order of the library
#include "PartyEditListScene2.hpp"
#include "AreaMst.hpp"
#include "AreaMstList.hpp"
#include "BasePartyInfoList.hpp"
#include "BaseScene.hpp"
#include "CampaignDeckEditRequest.hpp"
#include "CampaignInfo.hpp"
#include "CampaignPartyDeckList.hpp"
#include "ColosseumCommonInfo.hpp"
#include "CommonUtils.hpp"
#include "ConnectRequestList.hpp"
#include "DeckEditRequest.hpp"
#include "DungeonMst.hpp"
#include "FGPlusComInfo.hpp"
#include "FGPlusFormationScene.hpp"
#include "FGPlusMissionCheckScene.hpp"
#include "FGPlusPartyDeckInfo.hpp"
#include "FGPlusPartyDeckInfoList.hpp"
#include "FGPlusUserUnitInfoList.hpp"
#include "FrontierGateGivingScene.hpp"
#include "FrontierGateMstList.hpp"
#include "FrontierGatePartyDeckInfo.hpp"
#include "FrontierGatePartyDeckInfoList.hpp"
#include "FrontierGateUserUnitInfoList.hpp"
#include "FrontierGateUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "GuildDeckEditRequest.hpp"
#include "GuildPartyDeckList.hpp"
#include "GuildRaidDifficultyMst.hpp"
#include "GuildRaidDifficultyMstList.hpp"
#include "GuildRaidInfo.hpp"
#include "GuildRaidRoomInfo.hpp"
#include "GuildRaidRoomInfoList.hpp"
#include "GuildRaidRoomMember.hpp"
#include "GuildRaidRoomMemberList.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "MissionMst.hpp"
#include "MomentData.hpp"
#include "PartyEditTopScene2.hpp"
#include "RaidFriendRemoveRequest.hpp"
#include "RaidInfo.hpp"
#include "RaidMissionMst.hpp"
#include "RaidMissionMstList.hpp"
#include "RaidRoomInfo.hpp"
#include "RaidUpDateCashRequest.hpp"
#include "RaidUtils.hpp"
#include "RaidWorldMst.hpp"
#include "ReinforcementInfo.hpp"
#include "ReinforcementSelectScene2.hpp"
#include "SandbagCheckScene.hpp"
#include "ScriptEngine.hpp"
#include "ScrlLayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabel.hpp"
#include "TrialDeckEditRequest.hpp"
#include "UICacheList.hpp"
#include "UnitCacheList.hpp"
#include "UnitDetailUserUnitScene.hpp"
#include "UnitListBaseScene.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitStatusInfo.hpp"
#include "UserColosseumPartyDeckList.hpp"
#include "UserFontSetting.hpp"
#include "UserInfo.hpp"
#include "UserPartyDeck.hpp"
#include "UserPartyDeckList.hpp"
#include "UserPartyInfo.hpp"
#include "UserSortInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserTrialInfo.hpp"
#include "UserTrialPartyDeckList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
#include "VortexArenaUtils.hpp"
#include <cstring>
using namespace cocos2d;

PartyEditListScene2::PartyEditListScene2() : UnitListBaseScene("PartyEditListScene2")
{
    m_450 = UserState::shared()->getPartyIndex();
    m_460 = false;
    m_3e8 = nullptr;
    m_3f0 = nullptr;
    m_3f8 = nullptr;
    m_400 = nullptr;
    m_40c = false;
    m_40d = false;
    m_40e = false;
    m_40f = false;
    m_410 = false;
    m_411 = false;
    m_412 = false;
    m_413 = false;
    m_418.assign("");
    m_430 = false;
    m_431 = false;
    m_432 = false;
    m_43c = false;
    m_474 = false;
    m_478 = 0;
    m_47c = 0x29;
    m_480 = 0x29;
    m_484 = false;
    m_488 = 0x29;
    m_48c = false;
    m_490 = 0;
    m_498.assign("");
    m_4b8 = -1;
    m_4bc = 0;
    m_338 = 5;
    m_33c = 6;
    if (UserState::shared()->isMultiPlayingFlg())
        m_33c = 7;
    m_340 = m_338;
    m_344 = m_33c * m_338 + m_338;
    m_4c1 = false;
    m_4c2 = false;
    m_4c8 = false;
    m_4c9 = false;
    FGPlusPartyDeckInfoList::shared()->removeObjectWithFriend();
    m_4d0 = nullptr;
}
PartyEditListScene2::~PartyEditListScene2()
{
}
void PartyEditListScene2::initConnect() { m_170 &= 4294963199; }
void PartyEditListScene2::downloadFiles() { m_170 &= 4294959103; }
void PartyEditListScene2::loadFiles() { m_170 &= 4294950911; }
void PartyEditListScene2::initialize()
{
    if (UserInfo::shared()->isTutoPlaying())
        m_460 = true;
    m_394 = true;
    if (UnitCacheList::shared()->isThumbnailSpriteEmpty())
        UnitCacheList::shared()->loadThumbnailSprite();

    if (m_431 || m_432) {
        m_468 = UserTrialPartyDeckList::shared()->getObject(m_434);
        if (!m_468) {
            UserPartyDeck* n = new UserPartyDeck();
            m_468 = n;
            n->setDeckNum(m_434);
        }
    } else if (m_43c) {
        m_468 = CampaignPartyDeckList::shared()->getObject(m_440);
        if (!m_468) {
            UserPartyDeck* n = new UserPartyDeck();
            m_468 = n;
            n->setDeckNum(m_440);
        }
    } else if (m_474) {
        m_468 = UserColosseumPartyDeckList::shared()->getObject(m_478);
        if (!m_468) {
            UserPartyDeck* n = new UserPartyDeck();
            m_468 = n;
            n->setDeckNum(m_478);
        }
    } else if (m_48c) {
        m_468 = UserPartyDeckList::shared()->getObject(m_490);
        if (!m_468) {
            UserPartyDeck* n = new UserPartyDeck();
            m_468 = n;
            n->setDeckNum(m_490);
        }
    } else if (m_4c2) {
        m_468 = GuildPartyDeckList::shared()->getObject(m_438);
        if (!m_468) {
            UserPartyDeck* n = new UserPartyDeck();
            m_468 = n;
            n->setDeckNum(m_438);
        }
    } else {
        UserPartyDeckList* l = UserPartyDeckList::shared();
        int n = saveActiveDeckNum();
        m_468 = l->getObject(n);
    }
    if (m_468 && !m_410) {
        UserPartyInfo* p = ((BasePartyInfoList*)m_468)->getObjectWithOrder(m_450);
        if (p && !p->isLeader())
            m_4bc = 1;
    }

    setTickerMessage();
    const char* layout = UserState::shared()->isMultiPlayingFlg() ? "layout_multi_party_edit_list.csv" : "layout_party_edit_list.csv";
    GameScene::loadLayout(layout);
    sortUnitList();
    UnitListBaseScene::setPageNumMax();
    if (m_4bc)
        UnitListBaseScene::setLineNum(1);
    else
        UnitListBaseScene::setLineNum();
    UnitListBaseScene::setScrlH();
    UnitListBaseScene::setPageChangeButton(2, 0x32c9, 0x32c8);
    if ((m_410 || m_4c9) && m_411) {
        GameScene::changeConfirmScene(1, GameScene::getText("FRONTIERGATE_NOT_FOUND_UNIT"));
        return;
    }
    setUnitList(m_398, m_338 * m_33c);
    m_398 = m_338 * m_33c + m_398;
    setUnitList(m_39c, m_338 * 2);
    int k = m_338;
    m_39c = m_39c - k;
    if (m_410 && m_412)
        GameScene::changeConfirmScene(1, GameScene::getText("FRONTIERGATE_NOT_ENTRY_UNIT"));
}
int PartyEditListScene2::saveActiveDeckNum()
{
    int n = 0;
    if (m_484) {
        n = RaidInfo::shared()->getActiveDeckNum();
    } else if (m_4c2) {
        n = GuildRaidInfo::shared()->getActiveDeckNum();
    } else {
        switch (m_4b8) {
        case 0x369:
            return UserTeamInfo::shared()->getReinforcementDeckNum();
        case 0x36b:
            return UserTeamInfo::shared()->getReinforcementDeckEx2Num();
        case 0x36a:
            return UserTeamInfo::shared()->getReinforcementDeckEx1Num();
        }
        if (m_40c || m_4c1) {
            n = UserTeamInfo::shared()->getArenaDeckNum();
        } else {
            bool multi = m_48c;
            if (multi)
                n = UserTeamInfo::shared()->getMultiDeckNum();
            else
                return UserTeamInfo::shared()->getActiveDeckNum();
        }
    }
    if (n == -1)
        n = 0;
    return n;
}
void PartyEditListScene2::setTickerMessage()
{
    if (m_410 || m_430 || m_4c9)
        GameScene::setTickerMessage("FRONTIER_GATE_MY_REINFORCEMENT_SELECT");
    else if ((m_40f || m_4c8) && FrontierGateUtils::isEntryData())
        GameScene::setTickerMessage("PARTY_EDIT_LIST");
    else if (m_432)
        GameScene::setTickerMessage("TRIAL2_PARTY_EDIT_LIST");
    else
        GameScene::setTickerMessage("PARTY_EDIT_LIST");
}
void PartyEditListScene2::setLayoutControl(LayoutControl* lc)
{
    std::string key = lc->getCustomID();
    float offY = GameLayer::getOffsetY();
    if (offY != 0.0f) {
        if (key.compare("header_mask_area") == 0 || key.compare("unit_thum") == 0) {
            lc->setY(lc->getY() + offY * 0.5f);
        }
        float hk = -1.5f;
        if (key.compare("clip_area") == 0) {
            lc->setY(lc->getY() + offY * 0.5f);
            lc->setHeight(lc->getHeight() + offY * hk);
        } else if (key.compare("scroll_area") == 0) {
            lc->setY(lc->getY() + offY * 0.5f);
            lc->setHeight(lc->getHeight() + offY * hk);
        } else if (key.compare("scroll_bar") == 0) {
            lc->setY(lc->getY() + offY * 0.5f);
            lc->setHeight(lc->getHeight() + offY * hk);
        }
    }
    m_208->addObject(lc);
    float x = lc->getX();
    float y = lc->getY();
    y += GameLayer::getOffsetY() * 0.5f;
    float w = lc->getWidth();
    float h = lc->getHeight();
    if (!UserState::shared()->isMultiPlayingFlg()) {
        if (key.compare("sort_btn") == 0) {
            if (UserSortInfo::shared()->isFilterUse()) {
                std::string b1 = "sub_square2_r_btn1.png";
                cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
                std::string l1 = "sub_square2_r_btn_filter_label1.png";
                cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
                std::string b2 = "sub_square2_r_btn2.png";
                cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
                std::string l2 = "sub_square2_r_btn_filter_label2.png";
                cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource(l2);
                SpriteButton::initForChangeSprite(4, x, y, 0x2ee0, t1, t2, t3, t4);
            } else {
                std::string b1 = "sub_square2_btn1.png";
                cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(b1);
                std::string l1 = "sub_square2_btn_sort_label1.png";
                cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(l1);
                std::string b2 = "sub_square2_btn2.png";
                cocos2d::CCTexture2D* t3 = BaseScene::getTextureForResource(b2);
                std::string l2 = "sub_square2_btn_sort_label2.png";
                cocos2d::CCTexture2D* t4 = BaseScene::getTextureForResource(l2);
                SpriteButton::initForChangeSprite(4, x, y, 0x2ee0, t1, t2, t3, t4);
            }
        }
    }
    if (m_3c4) {
        if (key.compare("plate_possession") == 0) {
            int cnt = UserUnitInfoList::shared()->getCount();
            int sum = UserTeamInfo::shared()->getSumUnitCnt();
            GameUtils::drawPageLimitNumber(4, cnt, sum, (int)(x + 4.0f), (int)y, (int)w, (int)h);
        }
        if (key.compare("unit_num") == 0) {
            setPageNumInfo(5, false);
        }
    } else {
        if (key.compare("plate_possession") == 0) {
            GameSprite* s = nullptr;
            {
                std::string tn = "plate_unit.png";
                s = GameSprite::init(CommonUtils::getTextureForResource(tn));
            }
            s->setPosition(x, y);
            GameLayer::shared()->addChild(4, s);
        }
        if (key.compare("unit_num") == 0) {
            int cnt = UserUnitInfoList::shared()->getCount();
            int sum = UserTeamInfo::shared()->getSumUnitCnt();
            GameUtils::drawPageLimitNumber(4, cnt, sum, (int)x, (int)y, (int)w, (int)h);
        }
    }
}
void PartyEditListScene2::setParams(DungeonMst* d, MissionMst* m, ReinforcementInfo* r, int i)
{
    m_3e8 = d;
    m_3f0 = m;
    m_3f8 = r;
    m_400 = nullptr;
    m_408 = i;
    m_40c = false;
}
void PartyEditListScene2::setPartyDeck(UserPartyDeck* a0) { m_468 = a0; }
void PartyEditListScene2::setParams(bool b)
{
    m_3e8 = nullptr;
    m_3f0 = nullptr;
    m_3f8 = nullptr;
    m_400 = nullptr;
    m_40c = true;
}
void PartyEditListScene2::setParamsChallenge()
{
    m_3e8 = nullptr;
    m_3f0 = nullptr;
    m_3f8 = nullptr;
    m_400 = nullptr;
    m_40c = false;
    m_40d = true;
    m_40e = false;
}
void PartyEditListScene2::setParamsSPChallenge()
{
    m_3e8 = nullptr;
    m_3f0 = nullptr;
    m_3f8 = nullptr;
    m_400 = nullptr;
    m_40c = false;
    m_40d = false;
    m_40e = true;
}
void PartyEditListScene2::setParamsFrontierGate(bool b)
{
    m_3e8 = nullptr;
    m_3f0 = nullptr;
    m_3f8 = nullptr;
    m_400 = nullptr;
    m_40c = false;
    m_40d = false;
    m_40e = false;
    m_40f = true;
    m_410 = b;
}
void PartyEditListScene2::setParamsFGPlus(bool b, MissionMst* m)
{
    m_3e8 = nullptr;
    m_3f0 = m;
    m_3f8 = nullptr;
    m_400 = nullptr;
    m_40c = false;
    m_40d = false;
    m_40e = false;
    m_40f = false;
    m_410 = true;
    m_4c8 = true;
    m_4c9 = b;
}
void PartyEditListScene2::setParamsSandbag(bool b) {
    FriendInfo* f = m_400;
    std::string s = m_418;
    memset(&m_3e8, 0, 0x18);
    memset(&m_40c, 0, 4);
    m_413 = true;
    m_400 = f;
    m_418 = s;
    m_430 = b;
}
void PartyEditListScene2::setParamsSandbag(bool b, FriendInfo* f, std::string s) {
    memset(&m_3e8, 0, 0x18);
    m_413 = true;
    memset(&m_40c, 0, 4);
    m_400 = f;
    m_418 = s;
    m_430 = b;
}
void PartyEditListScene2::setParamsTrial(int a, int b) {
    m_431 = true;
    m_434 = a;
    m_470 = b;
    m_400 = nullptr;
}
void PartyEditListScene2::setParamsNewTrial(int a, int b) {
    m_432 = true;
    m_434 = a;
    m_470 = b;
    m_400 = nullptr;
}
void PartyEditListScene2::setParamsColosseum(int a, int b, int c) {
    m_40c = 0;
    m_40d = 0;
    m_40e = false;
    memset(&m_3e8, 0, 0x20);
    m_474 = true;
    m_478 = c;
    m_47c = a;
    m_480 = b;
}
void PartyEditListScene2::setParamsCampaign(int a, int b, CampaignMissionMst* c) {
    m_43c = true;
    m_440 = a;
    m_470 = b;
    m_448 = c;
    m_400 = nullptr;
}
void PartyEditListScene2::setParamsRaid(int a) {
    m_40c = 0;
    m_40d = 0;
    m_40e = false;
    memset(&m_3e8, 0, 0x20);
    m_484 = true;
    m_488 = a;
    RaidRoomInfo* room = RaidInfo::shared()->getRoom();
    if (room) {
        m_4d0 = RaidMissionMstList::shared()->getObjectID(room->getMissionID());
    }
}
void PartyEditListScene2::setParamsGuildRaid(int a, int b) {
    m_40c = 0;
    m_40d = 0;
    m_40e = false;
    m_484 = false;
    memset(&m_3e8, 0, 0x20);
    m_4c2 = true;
    m_4c4 = a;
    m_438 = b;
}
void PartyEditListScene2::setParamsMulti(MultiMissionMst* m, int n, std::string const& s) {
    memset(&m_3e8, 0, 0x20);
    m_4b0 = m;
    m_48c = true;
    m_490 = n;
    m_498 = s;
}
void PartyEditListScene2::setParamsVortexArena() {
    memset(&m_3e8, 0, 0x18);
    m_4c1 = true;
}
void PartyEditListScene2::setParamsBack(int a) {
    m_40c = 0;
    memset(&m_3e8, 0, 0x20);
    m_4b8 = a;
}
void PartyEditListScene2::setParamsFriend(FriendInfo* a0) { m_400 = a0; }
static inline bool hasMaskFlag(PartyEditListScene2* s)
{
    return s->m_40c || s->m_40d || s->m_431 || s->m_432 || s->m_40e || s->m_40f || s->m_413 || s->m_474 || s->m_48c || s->m_43c || s->m_4c1 || s->m_4c2 || s->m_4c8;
}
void PartyEditListScene2::onSceneVisible()
{
    if (!(m_170 & 1)) {
        m_4c0 = UserState::shared()->getEp3ModeFlg();
        UserState::shared()->setEp3ModeFlg(false);
    }
    UnitListBaseScene::onSceneVisible(0x61);
    m_230 |= 3;
    ScriptEngine::shared()->setGameScene(this);
    GameUtils::resetAnimeFlashing(getStopAnimeList(), getFlashAnimeList());
    GameLayer::shared()->setActive(2, true);
    setLongTouchEnable(true);
    m_3a4 = -1;
    if (m_410 || m_4c9) {
        setHeader();
    }
    slideInHeader();
    slideInFooter();
    if (m_484) {
        int y = 423.0f - GameLayer::getOffsetY();
        removeMask();
        GameLayer::shared()->getLayer(0x41)->setActive(false);
        GameScene::setMask(0x41, 0.0f, (float)y, (float)BaseScene::getScreenWidth(), (float)BaseScene::getScreenHeight());
        if (m_488 == 0x4b7) {
            int w = BaseScene::getScreenWidth();
            int h = BaseScene::getScreenHeight();
            std::string tag = GameLayer::shared()->getNextMaskTag();
            GameScene::setMask(tag, 1, 0.0f, 0.0f, (float)w, (float)h, cocos2d::ccc3(0, 0, 0), 1000, 125);
        }
    }
    if (m_43c) {
        removeMask();
    }
    if (m_4c2) {
        int y = 423.0f - GameLayer::getOffsetY();
        removeMask();
        GameLayer::shared()->getLayer(0x41)->setActive(false);
        GameScene::setMask(0x41, 0.0f, (float)y, (float)BaseScene::getScreenWidth(), (float)BaseScene::getScreenHeight());
        if (m_4c4 == 0x4b7) {
            int w = BaseScene::getScreenWidth();
            int h = BaseScene::getScreenHeight();
            std::string tag = GameLayer::shared()->getNextMaskTag();
            GameScene::setMask(tag, 1, 0.0f, 0.0f, (float)w, (float)h, cocos2d::ccc3(0, 0, 0), 1000, 125);
        }
    }
    if (!m_484) {
        removeMask();
        if (m_3e8) {
            GameLayer::shared()->getLayer(0x41)->setActive(false);
            float y = 423.0f - GameLayer::getOffsetY();
            GameScene::setMask(0x41, 0.0f, y, (float)BaseScene::getScreenWidth(), 57.0f);
            int areaType = AreaMstList::shared()->getAreaMstWithAreaID(m_3e8->getAreaID())->getAreaType();
            if (areaType != 1) {
                float off = GameLayer::getOffsetY();
                GameScene::setMask(1, 0.0f, off, (float)BaseScene::getScreenWidth(), (float)BaseScene::getScreenHeight());
            }
        }
            if (hasMaskFlag(this)) {
            GameLayer::shared()->getLayer(0x41)->setActive(false);
            float y = 0.0f;
            y += 423.0f - GameLayer::getOffsetY();
            GameScene::setMask(0x41, 0.0f, y, (float)BaseScene::getScreenWidth(), 57.0f);
            if (!m_474 && !m_43c) {
                float y2 = 0.0f;
                y2 += GameLayer::getOffsetY();
                GameScene::setMask(1, 0.0f, y2, (float)BaseScene::getScreenWidth(), (float)BaseScene::getScreenHeight());
            }
        }
        if ((unsigned)(m_4b8 - 0x369) <= 2u) {
            GameLayer::shared()->getLayer(0x41)->setActive(false);
            float y = 0.0f;
            y += 423.0f - GameLayer::getOffsetY();
            GameScene::setMask(0x41, 0.0f, y, (float)BaseScene::getScreenWidth(), (float)BaseScene::getScreenHeight());
        }
    }
    if (m_431) {
        m_468 = UserTrialPartyDeckList::shared()->getObject(m_434);
        if (!m_468) {
            UserPartyDeck* p = new UserPartyDeck();
            m_468 = p;
            p->setDeckNum(m_434);
        }
    } else if (m_432) {
        m_468 = UserTrialPartyDeckList::shared()->getObject(m_434);
        if (!m_468) {
            UserPartyDeck* p = new UserPartyDeck();
            m_468 = p;
            p->setDeckNum(0);
        }
    } else if (m_43c) {
        m_468 = CampaignPartyDeckList::shared()->getObject(m_440);
        if (!m_468) {
            UserPartyDeck* p = new UserPartyDeck();
            m_468 = p;
            p->setDeckNum(m_440);
        }
    } else if (m_474) {
        m_468 = UserColosseumPartyDeckList::shared()->getObject(m_478);
        if (!m_468) {
            UserPartyDeck* p = new UserPartyDeck();
            m_468 = p;
            p->setDeckNum(m_478);
        }
    } else if (m_4c2) {
        m_468 = (BasePartyInfoList*)GuildPartyDeckList::shared()->getObject(m_438);
        if (!m_468) {
            UserPartyDeck* p = new UserPartyDeck();
            m_468 = p;
            p->setDeckNum(m_438);
        }
    } else if (m_48c) {
        setHeaderMenu(true);
    } else {
        m_468 = UserPartyDeckList::shared()->getObject(saveActiveDeckNum());
    }
    clearVisibleUIList();
    setTickerMessage();
    if (!(m_170 & 1)) {
        GameLayer::shared()->clearWork();
    } else {
        onSceneVisibleResetUnit(2);
        onSceneVisibleResetParam(2, 4, 5, 0, m_4bc != 0);
        onSceneVisibleResetScroll(2);
        onSceneVisibleLoadUnit(2);
        onSceneVisibleEnd();
    }
}
void PartyEditListScene2::onSceneInvisible() {
    UnitListBaseScene::onSceneInvisible();
    if (m_484 && m_488 == 0x4b7) {
        GameScene::removeMask();
    }
    GameLayer::shared()->getLayer(0x41)->setActive(true);
    UserState::shared()->setEp3ModeFlg(m_4c0);
}
void PartyEditListScene2::initSubHeader()
{
    bool multi = UserState::shared()->isMultiPlayingFlg();
    std::string const& unitSelect = getText("UNIT_SELECT");
    if (multi) {
        setSubHeader(0.0f, 58.0f, 58, unitSelect);
    } else {
        setSubHeader(unitSelect);
    }
    LayoutCache* lc = m_208->getObject("sort_cap");
    float x = lc->getX();
    float y = lc->getY();
    float off = GameLayer::getOffsetY();
    float w = lc->getWidth();
    float h = lc->getHeight();
    int fs = lc->getFontSize();
    y += off * 0.5f;
    float fsf = (float)fs;
    {
        std::string sc = getText("SORT_CAP");
        GraphicUtils::drawString(0x3a, std::string(sc.c_str()), x, y, w, h, cocos2d::ccc3(255, 255, 255), 4, (int)fsf, 1, false, true);
        float lw;
        {
            std::string font = UserFontSetting::shared()->getActiveFont();
            StringLabel* lbl = StringLabel::init(sc.c_str(), 0.0f, 0.0f, 0.0f, 0.0f, cocos2d::ccc3(0, 0, 0), 1, font.c_str(), (int)fsf);
            lw = lbl->getContentSize().width;
        }
        x += lw;
        x += 5.0f;
    }
    LayoutCache* lc2 = m_208->getObject("sort_type");
    if (x == 0.0f) {
        x = lc2->getX();
    }
    float y2 = lc2->getY();
    float off2 = GameLayer::getOffsetY();
    float w2 = lc2->getWidth();
    float h2 = lc2->getHeight();
    int fs2 = lc2->getFontSize();
    y2 += off2 * 0.5f;
    float fsf2 = (float)fs2;
    {
        std::string sl = getSortUnitLabelStr(UserState::shared()->getUnitSortID());
        m_350 = GraphicUtils::drawString(0x3a, std::string(sl.c_str()), x, y2, w2, h2, cocos2d::ccc3(0xeb, 0xcb, 0x74), 4, (int)fsf2, 1, false);
        changeSortLabel();
        setFilterBtn(4, 0x2ee0);
        setPageNumInfo(5, true);
    }
}
void PartyEditListScene2::updateEvent() {
    if (m_460) {
        ScriptEngine::shared()->process();
    }
    UnitListBaseScene::updateEvent(2);
}
bool PartyEditListScene2::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchBegan(t, e);
    if (m_3c6) {
        m_3c6 = false;
    }
    if (m_460) {
        ScriptEngine::shared()->touchBegan(t, e);
    } else if (isTouchObject(-2000, t)) {
        playCancelSe();
        changeNextScene();
    } else if (isTouchObject(4, 0x2ee0, t)) {
        pushSortScene(2, 5, 0x61);
    } else {
        bool rect = GameUtils::isTouchRect(t, m_208->getObject("scroll_area"));
        if (rect && isTouchObject(0x4c4b49, t)) {
            UserPartyInfo* p = m_468->getObjectWithOrder(m_450);
            if (p && !p->isLeader()) {
                playOkSe();
                m_468->removeObjectWithUserUnitID(p->getUserUnitID());
                changeNextScene();
                requestConnect();
                return true;
            }
        }
        isTouchCheckPageChange(t, 2);
    }
    return true;
}
class FrontierGateMst {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10();
    virtual int s11() const;
};
void PartyEditListScene2::changeNextScene()
{
    PartyEditTopScene2* next = new PartyEditTopScene2();
    if (m_484) {
        next->setParamsRaid(m_488);
    } else if (m_4c2) {
        next->setParamsGuildRaid(m_4c4, m_438);
    } else if (m_3e8) {
        next->setParams((DungeonMst*)m_3e8, (MissionMst*)m_3f0, (ReinforcementInfo*)m_3f8, m_408);
    } else if (m_40c) {
        next->setParams(true);
    } else if (m_40d) {
        next->setParamsChallenge();
    } else if (m_40e) {
        next->setParamsSPChallenge();
    } else if (m_40f) {
        if (m_410) {
            FrontierGateMst* fg = MomentData::shared()->getFrontierGateMst();
            if (fg->s11() == 2) {
                changeFrontierGateScene(nullptr, nullptr, nullptr, -1);
            } else if (fg->s11() == 3) {
                ReinforcementSelectScene2* rs = new ReinforcementSelectScene2();
                rs->setParamsFrontierGate(MomentData::shared()->getDungeonMst(), MomentData::shared()->getMissionMst(), fg, MomentData::shared()->getAreaType());
                changeScene(rs);
            }
            return;
        }
        next->setParamsFrontierGate();
    } else if (m_4c8) {
        if (m_4c9) {
            FrontierGateMst* fg = MomentData::shared()->getFrontierGateMst();
            if (fg->s11() == 2) {
                if (m_4b8 == 0x1d8ab) {
                    FGPlusFormationScene* f = new FGPlusFormationScene();
                    changeScene(f, false);
                } else if (m_4b8 == 0x1d8ad) {
                    FGPlusMissionCheckScene* s = new FGPlusMissionCheckScene();
                    changeScene(s, true);
                }
            } else if (fg->s11() == 3) {
                ReinforcementSelectScene2* rs = new ReinforcementSelectScene2();
                rs->setParamsFGPlus(MomentData::shared()->getDungeonMst(), MomentData::shared()->getMissionMst(), fg, MomentData::shared()->getAreaType());
                changeScene(rs);
            }
            return;
        }
        next->setParamsFGPlus();
    } else if (m_413) {
        if (m_430) {
            changeSceneWithSceneID(0x6a4);
            return;
        }
        next->setParamsSandbag(m_400, m_418, 0x6a5);
        changeScene(next, false);
        return;
    } else if (m_431) {
        next->setParamTrial(m_434, m_470);
    } else if (m_432) {
        next->setParamNewTrial(m_434, m_470);
    } else if (m_43c) {
        next->setParamCampaign(m_440, m_470, (CampaignMissionMst*)m_448);
    } else if (m_474) {
        slideOutFooter();
        next->setParamsColosseum(m_47c, m_480, m_478, true);
    } else if (m_4b8 != -1) {
        next->setParamsBack(m_4b8);
    } else if (m_4c1) {
        next->setParamsVortexArena();
    } else {
        changeScene(next);
        return;
    }
    changeScene(next, false);
}
static inline bool isAllGuest(BasePartyInfoList* list) {
    int i = 0;
    while (i < list->getCount()) {
        if (!list->getObject(i)->isGuest()) {
            return false;
        }
        i++;
        if (i == list->getCount()) {
            return true;
        }
    }
    return false;
}
void PartyEditListScene2::requestConnect() {
    if (m_431 || m_432) {
        ConnectRequestList::shared()->addObject(new TrialDeckEditRequest());
        return;
    }
    if (m_43c) {
        BasePartyInfoList* list = CampaignPartyDeckList::shared()->getObject(0);
        if (list && !isAllGuest(list)) {
            ConnectRequestList::shared()->addObject(new CampaignDeckEditRequest());
        }
        return;
    }
    if (m_48c) {
        return;
    }
    if (m_474) {
        ColosseumCommonInfo::shared()->setDeckEditFlg(true);
        return;
    }
    if (m_4c2) {
        ConnectRequestList::shared()->addObject(new GuildDeckEditRequest());
        return;
    }
    ConnectRequestList::shared()->addObject(new DeckEditRequest());
    if (m_484) {
        RaidWorldMst* world = RaidInfo::shared()->getWorld();
        RaidRoomInfo* room = RaidInfo::shared()->getRoom();
        if (world && room && RaidInfo::shared()->getSelFriendInfo()) {
            RaidFriendRemoveRequest* req = new RaidFriendRemoveRequest();
            req->setParam(world->getWorldID(), room->getRoomID());
            ConnectRequestList::shared()->addObject(req);
            RaidInfo::shared()->setSelFriendInfo(nullptr);
        }
    }
    if (m_488 == 0x4b7 || m_488 == 0x510) {
        return;
    }
    if (m_484) {
        ConnectRequestList::shared()->addObject(new RaidUpDateCashRequest());
    }
}
void PartyEditListScene2::touchLong(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    if (m_460) {
        return;
    }
    GameScene::touchLong(t, e);
    if (m_3c6) {
        return;
    }
    int idx = isTouchUnitThumbnail(t, 2);
    if (idx < 0) {
        return;
    }
    GameLayer::shared()->setActive(2, false);
    GameLayer::shared()->setTransParentNodeList(2);
    playOkSe();
    UserUnitInfo* info = nullptr;
    if ((unsigned int)idx < m_358->count()) {
        info = m_358->getObjectAtIndex(idx);
    }
    m_178 |= 4;
    UnitDetailUserUnitScene* d = new UnitDetailUserUnitScene();
    switch (m_4b8) {
    case 0x369:
    case 0x36a:
    case 0x36b: {
        UnitStatusInfo* st = new UnitStatusInfo(info, true);
        d->setParams(this, st, 5, 1);
        break;
    }
    default:
    if (!m_40f && !m_4c8) {
        UnitStatusInfo* st = new UnitStatusInfo(info, true);
        d->setParams(this, st, 5, 0);
    } else {
        UnitStatusInfo* st = new UnitStatusInfo(info, true);
        d->setParams(this, st, 5, 1);
    }
        break;
    }
    d->setNeedHeader(true);
    d->setLowerLayerVisible(false);
    d->setSendUnitList(m_358);
    d->setParamPartyEdit(true);
    pushScene(d, true);
}
void PartyEditListScene2::touchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    if (m_460) return;
    GameScene::touchEnded(touch, event);
    if (m_3c6) return;
    int ti = isTouchUnitThumbnail(touch, 2);
    if (ti >= 0) {
        unsigned int ui = ti;
        playOkSe();
        UserUnitInfo* unit = nullptr;
        if (ui < m_358->count()) unit = m_358->getObjectAtIndex(ui);
        if ((m_40f || m_4c8) && FrontierGateUtils::isEntryData()) {
            if (!isEntryChange(unit)) {
                GameScene::changeNoticeScene(0x4c4b4a, getText("FRONTIERGATE_ENTRY_EDIT_NOT"), true, -1);
                return;
            }
        }
        if (m_4c8) {
            int r = FrontierGateUtils::checkFGPlusReinforcement(unit);
            if (r) {
                std::string s = FrontierGateUtils::getFGPlusUnitErrorString(r);
                changeNoticeScene(s);
                return;
            }
        }
        if (m_413 && unit->getUserUnitID() == m_418) {
            GameScene::changeNoticeScene(0x4c4b4a, getText("FRONTIERGATE_ENTRY_EDIT_NOT"), true, -1);
            return;
        }
        int vc = 0;
        if (m_4c1 && unit) vc = VortexArenaUtils::checkUnitConstraint(unit);
        if (vc) {
            std::string msg = getText("VORTEX_ARENA_CONSTRAINT_UNIT_FAIL");
            msg.append(VortexArenaUtils::generateConstraintErrorMessage(vc));
            GameScene::changeNoticeScene(0x4c4b4a, msg, true, -1);
            return;
        }
        if (m_410 && unit) {
            if (m_4c8) {
                FGPlusPartyDeckInfo* fr = FGPlusPartyDeckInfoList::shared()->getObjectFriendByID(unit->getUserUnitID(), "FROGATE_FRIEND_TEM");
                FGPlusPartyDeckInfo* nw = FGPlusPartyDeckInfoList::shared()->getObjectFriendNewAdd();
                if (!fr) {
                    if (nw) {
                        FGPlusUserUnitInfoList::shared()->removeObjectByID(nw->getUserUnitID(), nw->getFriendID());
                        FGPlusPartyDeckInfoList::shared()->removeObject(nw, true);
                    }
                    for (int i = 0; i < FGPlusPartyDeckInfoList::shared()->getCount(); i++)
                        FGPlusPartyDeckInfoList::shared()->getObject(i)->setIsActiveFriend(false);
                    FGPlusPartyDeckInfo* nd = new FGPlusPartyDeckInfo();
                    nd->setDeckNum(0);
                    nd->setBBGauge(0);
                    nd->setSBGauge(0);
                    nd->setMaxHP(0);
                    nd->setNowHP(0);
                    nd->setUserUnitID(unit->getUserUnitID());
                    nd->setMemberType(1);
                    nd->setDisplayOrder(5);
                    nd->setFriendID("FROGATE_FRIEND_TEM");
                    nd->setIsActiveFriend(true);
                    nd->setisNewAddFriend(true);
                    FGPlusPartyDeckInfoList::shared()->addObject(nd);
                    UserUnitInfo* cl = unit->clone();
                    cl->setFriendID("FROGATE_FRIEND_TEM");
                    nd->updateInfo(cl, true);
                    FGPlusUserUnitInfoList::shared()->addObject(cl);
                } else {
                    if (nw) {
                        if (strcmp(nw->getFriendID().c_str(), fr->getFriendID().c_str()) != 0 &&
                            strcmp(nw->getUserUnitID().c_str(), fr->getUserUnitID().c_str()) != 0) {
                            FGPlusUserUnitInfoList::shared()->removeObjectByID(nw->getUserUnitID(), nw->getFriendID());
                            FGPlusPartyDeckInfoList::shared()->removeObject(nw, true);
                        }
                    }
                    for (int i = 0; i < FGPlusPartyDeckInfoList::shared()->getCount(); i++)
                        FGPlusPartyDeckInfoList::shared()->getObject(i)->setIsActiveFriend(false);
                    fr->setIsActiveFriend(true);
                }
            } else {
                FrontierGatePartyDeckInfo* fg = new FrontierGatePartyDeckInfo();
                fg->setDeckNum(0);
                fg->setBbGauge(0);
                fg->setSbGauge(0);
                fg->setMaxHp(0);
                fg->setNowHp(0);
                fg->setDisporder(5);
                fg->setUserUnitID(unit->getUserUnitID());
                fg->setMemberType(1);
                fg->setFriendID("FROGATE_FRIEND_TEM");
                FrontierGatePartyDeckInfoList::shared()->removeObjectWithFriend();
                FrontierGatePartyDeckInfoList::shared()->addObject(fg);
                GameUtils::setMySummonerData(unit);
                UserUnitInfo* cl = unit->clone();
                cl->setFriendID("FROGATE_FRIEND_TEM");
                FrontierGateUserUnitInfoList::shared()->removeObjectWithFriend();
                FrontierGateUserUnitInfoList::shared()->addObject(cl);
            }
            BaseScene* sc;
            if (!m_4c8 || FrontierGateUtils::isFGPlusPreBattle())
                sc = new FrontierGateGivingScene(0x65f);
            else
                sc = new FGPlusMissionCheckScene();
            changeScene(sc, false);
        } else if (m_430 && unit) {
            SandbagCheckScene* sb = new SandbagCheckScene();
            sb->setParamUnitID(unit->getUserUnitID());
            changeScene(sb, false);
        } else {
            if (m_432 || isUnitChange(unit)) {
                m_458 = unit;
                exchangeUnit(unit);
                changeNextScene();
                return;
            }
            GameScene::changeNoticeScene(0x4c4b4a, getText("PARTY_EDIT_NOT_SELECT"), true, -1);
            return;
        }
    }
    if (!GameUtils::isTouchRect(touch, m_208->getObject("scroll_area"))) return;
    if (!isTouchObject(2, 0x4c4b40, touch)) return;
    if (!UserSortInfo::shared()->isFilterUse()) return;
    m_3a0 = true;
    pushRemoveFilter(this, 0x61);
}
bool PartyEditListScene2::isEntryChange(UserUnitInfo* info) {
    if (m_40f || m_4c8) {
        if (FrontierGateUtils::isEntryData() && info) {
            UnitMst* unit = UnitMstList::shared()->getObject(info->getUnitID());
            if (unit) {
                if (!FrontierGateUtils::isEntryUnit(unit, info)) {
                    return false;
                }
            }
        }
    }
    return true;
}
bool PartyEditListScene2::isUnitChange(UserUnitInfo* u)
{
    if (m_450 < 0)
        return false;
    int cost;
    if (m_431)
        cost = UserTrialPartyDeckList::shared()->getCost();
    else if (m_432)
        cost = UserTrialPartyDeckList::shared()->getCostForNewTrial();
    else if (m_43c)
        cost = CampaignPartyDeckList::shared()->getCost();
    else
        cost = m_468->getCost();
    if (m_4c2) {
        GuildRaidRoomMember* member = GuildRaidRoomMemberList::shared()->getObjectWithUserID(UserInfo::shared()->getUserID());
        int room = 0;
        if (member)
            room = member->getRoomID();
        int diff = GuildRaidRoomInfoList::shared()->getObject(room)->getDifficultyID();
        if (GuildRaidDifficultyMstList::shared()->getObject(diff)) {
            int sc = GuildRaidDifficultyMstList::shared()->getObject(diff)->getSquadCost();
            if (sc < cost)
                cost = sc;
        }
    }
    if (m_468) {
        UserPartyInfo* p = m_468->getObjectWithOrder(m_450);
        if (p) {
            UserUnitInfo* pu = UserUnitInfoList::shared()->getObjectWithUserUnitID(p->getUserUnitID());
            UnitMst* um = UnitMstList::shared()->getObject(pu->getUnitID());
            if (um)
                cost -= um->getCost();
        }
    }
    int maxCost = UserTeamInfo::shared()->getDeckCost();
    if (m_431)
        maxCost = UserTrialInfo::shared()->getUsefulDeckCost();
    if (m_432)
        maxCost = UserTrialInfo::shared()->getUsefulDeckCost();
    if (m_43c)
        maxCost = CampaignInfo::shared()->getMaxCost();
    if (m_40f || m_4c8) {
        int e = FrontierGateUtils::getEntryCostDown();
        if (e != -1)
            maxCost = e;
    }
    UnitMst* um = UnitMstList::shared()->getObject(u->getUnitID());
    if (!um)
        return false;
    return maxCost - cost >= um->getCost();
}
void PartyEditListScene2::exchangeUnit(UserUnitInfo* u)
{
    if (m_431) {
        if (!UserTrialPartyDeckList::shared()->getObject(static_cast<UserPartyDeck*>(m_468)->getDeckNum()))
            UserTrialPartyDeckList::shared()->addObject(static_cast<UserPartyDeck*>(m_468));
    } else if (m_432) {
        if (!UserTrialPartyDeckList::shared()->getObject(static_cast<UserPartyDeck*>(m_468)->getDeckNum()))
            UserTrialPartyDeckList::shared()->addObject(static_cast<UserPartyDeck*>(m_468));
    } else if (m_43c) {
        if (!CampaignPartyDeckList::shared()->getObject(static_cast<UserPartyDeck*>(m_468)->getDeckNum()))
            CampaignPartyDeckList::shared()->addObject(static_cast<UserPartyDeck*>(m_468));
    } else if (m_474) {
        if (!UserColosseumPartyDeckList::shared()->getObject(static_cast<UserPartyDeck*>(m_468)->getDeckNum()))
            UserColosseumPartyDeckList::shared()->addObject(static_cast<UserPartyDeck*>(m_468));
    } else if (m_4c2) {
        if (!GuildPartyDeckList::shared()->getObject(static_cast<UserPartyDeck*>(m_468)->getDeckNum()))
            GuildPartyDeckList::shared()->addObject(static_cast<UserPartyDeck*>(m_468));
    }
    bool trial = m_432;
    BasePartyInfoList* deck = m_468;
    const std::string& uid = u->getUserUnitID();
    if (trial)
        deck->changeObjectForNewTrial(uid, m_450);
    else
        deck->changeObject(uid, m_450);
    requestConnect();
}
void PartyEditListScene2::confirmAnswerYes(int v)
{
    if (v == 1) {
        FrontierGateGivingScene* s = new FrontierGateGivingScene(0x65f);
        changeScene(s, false);
    }
}
void PartyEditListScene2::confirmAnswerNo(int v)
{
    if (v == 1)
        changeNextScene();
}
void PartyEditListScene2::setUnitList(int a1, int a2)
{
    int n = a1 + a2;
    if (n < 0) return;
    int count = getDispUnitCount();
    LayoutCache* lc = m_208->getObject("unit_thum");
    cocos2d::CCSpriteBatchNode* favNode = (cocos2d::CCSpriteBatchNode*)GameUtils::getFavUnitIconNode(this, 2, 50);
    if (m_378.size() < (size_t)count) m_378.resize(count);
    float fx = lc->getX();
    float fy = lc->getY();
    float fw = lc->getWidth();
    float fh = lc->getHeight();
    int rb = setupRemoveUnitButton(fx, fy, fw, fh);
    if (a2 >= 1) {
        for (int i = a1; i < n; i++) {
            if (i < 0) continue;
            if (i >= count) break;
            int slot = m_3ac * 1000 + i;
            unsigned int idx = slot - 1000;
            if (idx >= m_358->count()) break;
            UserUnitInfo* unit = m_358->getObjectAtIndex(idx);
            float x1 = lc->getX();
            int cols = m_338;
            float w1 = lc->getWidth();
            float y1 = lc->getY();
            int rows = m_338;
            float h1 = lc->getHeight();
            float w2 = lc->getWidth();
            float h2 = lc->getHeight();
            std::string key = GameUtils::getCacheKeyUserUnit(unit->getUserUnitID());
            m_360.push_back(key);
            UnitListBaseScene::UnitSpriteBuffer sb = {};
            int id = rb + i;
            float nx = x1 + (w1 + 11.0f) * (float)(id % cols);
            float ny = y1 + (h1 + 8.0f) * (float)(id / rows);
            setupUnitThumbnail(unit, key, 2, slot, nx, ny, &sb);
            bool flag = false;
            if (m_40f || m_4c8) {
                if (FrontierGateUtils::isEntryData()) flag = !isEntryChange(unit);
            }
            if (m_413) {
                if (m_418 != "" && m_418 != "0") {
                    if (unit->getUserUnitID() == m_418) flag = true;
                }
            }
            if (m_4c8) flag |= FrontierGateUtils::checkFGPlusReinforcement(unit) != 0;
            if (unit && m_4c1) flag |= VortexArenaUtils::checkUnitConstraint(unit) != 0;
            if (!isUnitChange(unit) && !m_410 && !m_430 && !m_432) flag = true;
            if (flag) setupMask(2, key, nx, ny);
            GameUtils::setEquipSphereIcon(this, key, 2, unit, nx, ny, w2, h2, 0x13, (GameSprite**)&sb.b, (GameSprite**)&sb.c);
            GameUtils::setAddExtraSkillIcon(this, key, 2, unit, nx, ny, nx, h2, 0x13);
            GameUtils::setDbbFusedIcon(this, key, 2, unit, nx, ny, nx, h2, 0x13);
            int sel = UserSortInfo::shared()->getSelectState1();
            GameUtils::setParamIcon(this, key, 2, unit, sel, nx, ny, w2, h2);
            setupNewIcon(unit, 2, key, nx, ny, w2, h2);
            GameUtils::setFavUnitIcon(this, key, unit, favNode, (int)nx, (int)ny);
            m_210->setIsVisible(key, true);
            m_378[i] = sb;
        }
    }
    setupRemoveFilterButton(2, 5000000, rb + count);
    setupScrollBar(2, 4);
    updateUnitVisible(2);
}
int PartyEditListScene2::setupRemoveUnitButton(float x, float y, float c, float d) {
    if (m_468 == nullptr) {
        return 0;
    }
    if (m_410 || m_430 || m_432) {
        return 0;
    }
    UserPartyInfo* leader = m_468->getObjectWithOrder(m_450);
    if (leader == nullptr || leader->isLeader()) {
        return 0;
    }
    std::string name = "removeBtn";
    float ax = c + 11.0f;
    float ay = d + 8.0f;
    ax = ax * 0.0f;
    ay = ay * 0.0f;
    float px = x + ax;
    float py = y + ay;
    SpriteButton* btn = getCacheSpriteButton(name, std::string());
    px -= 8.0f;
    py += 3.0f;
    if (btn == nullptr) {
        {
            std::string f1 = "remove_frame1.png";
            cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource(f1);
            std::string f2 = "remove_frame2.png";
            cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource(f2);
            btn = SpriteButton::initForChangeSprite(2, px, py, 0x4c4b49, t1, t2);
        }
        setCacheSpriteButton(name, std::string(), btn);
    }
    btn->setPosition(px, py);
    m_360.push_back(name);
    m_210->setIsVisible(name, true);
    m_348 = true;
    return 1;
}
void PartyEditListScene2::sortUnitList() {
    m_358->removeAllObjects();
    cocos2d::CCMutableArray<UserUnitInfo*>* units = new cocos2d::CCMutableArray<UserUnitInfo*>();
    units->autorelease();

    {
    std::vector<std::string> keys;
    if (m_40c || m_474 || m_48c || m_43c || m_484 || m_4c1 || m_4c2 || m_4c8) {
        keys = UserUnitInfoList::shared()->getAllKeys();
    } else {
        keys = UserUnitInfoList::shared()->getAllKeysWithSummoner();
    }

    std::vector<int> allowed;
    if (m_3f0 != NULL && m_4c8) {
        allowed = FrontierGateUtils::getVectorOfAllowedElementsByMissionID(((MissionMst*)m_3f0)->getMissionID());
    }
    if (m_484) {
        std::string missionID = "";
        if (m_4d0) {
            missionID = ((RaidMissionMst*)m_4d0)->getMissionID();
        }
        if (missionID.length() == 0) {
            RaidMissionMst* quest = RaidInfo::shared()->getSelQuest();
            if (quest) {
                missionID = quest->getMissionID();
            } else {
                RaidRoomInfo* room = RaidInfo::shared()->getRoom();
                if (room) {
                    missionID = room->getMissionID();
                }
            }
        }
        if (missionID.length() > 0) {
            allowed = RaidUtils::getVectorOfAllowedElementsByMissionID(missionID);
        }
    }

    for (size_t i = 0; keys.size() > i; i++) {
        UserUnitInfo* unit = UserUnitInfoList::shared()->getObjectWithUserUnitID(keys[i]);
        if (m_431) {
            int count = UserTrialPartyDeckList::shared()->getCount()
                + UserTrialPartyDeckList::shared()->getCountForNewTrial()
                + UserTrialPartyDeckList::shared()->getCountForEp3Trial();
            bool found = false;
            for (int j = 0; j < count; j++) {
                UserPartyDeck* deck = (UserPartyDeck*)UserTrialPartyDeckList::shared()->getObjectAtIndex(j);
                if (deck && deck->exist(unit->getUserUnitID())) {
                    if (deck->getDeckNum() != 99 && deck->getDeckNum() != 10) {
                        found = true;
                        break;
                    }
                }
            }
            if (found) continue;
        } else if (m_432) {
            if (!UserTrialInfo::shared()->unitSelectListCheck(unit->getUserUnitID())) continue;
            UserPartyDeck* deck = (UserPartyDeck*)UserTrialPartyDeckList::shared()->getObjectForNewTrial();
            UserPartyInfo* member = (UserPartyInfo*)deck->getObjectWithUserUnitID(unit->getUserUnitID());
            if (deck) {
                bool used = deck->exist(unit->getUserUnitID()) && member->getMemberType() != 2;
                if (used) continue;
            }
        } else if (m_43c) {
            bool found = false;
            for (int j = 0; j < CampaignPartyDeckList::shared()->getCount(); j++) {
                UserPartyDeck* deck = (UserPartyDeck*)CampaignPartyDeckList::shared()->getObjectAtIndex(j);
                if (deck && deck->exist(unit->getUserUnitID())) {
                    found = true;
                    break;
                }
            }
            if (found) continue;
        } else if (m_474) {
            if (!ColosseumCommonInfo::shared()->unitSelectListCheck(unit->getUserUnitID())) continue;
            UserPartyDeck* deck = (UserPartyDeck*)UserColosseumPartyDeckList::shared()->getObjectAtIndex(m_478);
            if (deck) {
                if (deck->exist(unit->getUserUnitID())) continue;
            }
        } else if (m_4c2) {
            int count = GuildPartyDeckList::shared()->getCount();
            bool found = false;
            for (int j = 0; j < count; j++) {
                UserPartyDeck* deck = (UserPartyDeck*)GuildPartyDeckList::shared()->getObjectAtIndex(j);
                if (deck && deck->exist(unit->getUserUnitID())) {
                    found = true;
                    break;
                }
            }
            if (found) continue;
        } else if (m_4c8) {
if (allowed.size() != 0) { bool match = false; size_t k = 0; while (true) { int element = allowed[k]; bool same = unit->getElement() == element; match |= same; if (same) break; k++; if (allowed.size() <= k) break; } if (!match) continue; }
unsigned int j; bool found = false;
for (j = 0; j < ((cocos2d::CCMutableArray<FGPlusPartyDeckInfo*>*)FGPlusPartyDeckInfoList::shared()->getActiveList())->count(); j++) { FGPlusPartyDeckInfo* deck = (FGPlusPartyDeckInfo*)FGPlusPartyDeckInfoList::shared()->getActiveObject(j); bool same = strcmp(deck->getUserUnitID().c_str(), unit->getUserUnitID().c_str()) == 0; found |= same; if (same) break; } if (found) continue;
for (j = 0; j < ((cocos2d::CCMutableArray<FGPlusPartyDeckInfo*>*)FGPlusPartyDeckInfoList::shared()->getReserveList())->count(); j++) { FGPlusPartyDeckInfo* deck = (FGPlusPartyDeckInfo*)FGPlusPartyDeckInfoList::shared()->getReserveObject(j); bool same = strcmp(deck->getUserUnitID().c_str(), unit->getUserUnitID().c_str()) == 0; found |= same; if (same) break; } if (found) continue;

            FGPlusPartyDeckInfo* deck = (FGPlusPartyDeckInfo*)FGPlusPartyDeckInfoList::shared()->getObjectFriend();
            if (deck) {
                if (strcmp(deck->getUserUnitID().c_str(), unit->getUserUnitID().c_str()) == 0) continue;
            }
        } else if (m_484) {
            bool excluded = false;
            if (allowed.size() != 0) {
                bool match = false;
                for (size_t k = 0; allowed.size() > k; k++) {
                    int element = allowed[k];
                    bool same = unit->getElement() == element;
                    match |= same;
                    if (same) break;
                }
                excluded = !match;
            }
            ReinforcementInfo* friendInfo = RaidInfo::shared()->getSelFriendInfo();
            if (friendInfo) {
                if (friendInfo->getUserUnitID() == unit->getUserUnitID()) excluded = true;
            }
            bool used = m_468->exist(unit->getUserUnitID());
            if (excluded || used) continue;
        } else {
            if (m_468->exist(unit->getUserUnitID())) continue;
        }
        if (unit) {
            units->addObject(unit);
        }
    }

    m_411 = units->count() == 0;
    if (m_4c8) {
        std::string gateID = FGPlusComInfo::shared()->getFrogateID();
        FrontierGateMstList* list = FrontierGateMstList::shared();
        void* gate = list->getObjectwithFrogateID(gateID);
        int count = 0;
        if (gate) {
            for (unsigned int i = 0; i < units->count(); i++) {
                UserUnitInfo* unit = units->getObjectAtIndex(i);
                if (unit) {
                    if (!FrontierGateUtils::checkFGPlusReinforcement(unit)) count++;
                }
            }
        }
        m_411 = count == 0;
    }
    if (FrontierGateUtils::isEntryData()) {
        bool all = true;
        for (unsigned int i = 0; i < units->count(); i++) {
            UserUnitInfo* unit = units->getObjectAtIndex(i);
            if (unit && isEntryChange(unit)) {
                all = false;
                break;
            }
        }
        if (all) m_412 = true;
    }
    cocos2d::CCMutableArray<UserUnitInfo*>* sorted = (cocos2d::CCMutableArray<UserUnitInfo*>*)GameUtils::sortUnitList(units);
    m_358->addObjectsFromArray(sorted);
    }
    m_378.clear();
}
bool PartyEditListScene2::isEntrySetUnitChange(cocos2d::CCMutableArray<UserUnitInfo*>* arr) {
    for (unsigned int i = 0; i < arr->count(); i++) {
        UserUnitInfo* u = arr->getObjectAtIndex(i);
        if (u != nullptr && isEntryChange(u)) {
            return true;
        }
    }
    return false;
}
bool PartyEditListScene2::checkExitUserUnitInDeckNum1() {
    BasePartyInfoList* list = CampaignPartyDeckList::shared()->getObject(0);
    if (list == nullptr) {
        return false;
    }
    for (int i = 0; i < list->getCount(); ) {
        if (!list->getObject(i)->isGuest()) break;
        if (++i == list->getCount()) return false;
    }
    return true;
}
void PartyEditListScene2::messageEvent(const std::string& event) {
    if (event == "UNIT_CONFIRM_OK") {
        exchangeUnit((UserUnitInfo*)m_458);
        changeNextScene();
    }
}
void PartyEditListScene2::scriptEvent(const std::string& event, const std::string& arg) {
    if (event == "party_edit_ok") {
        UserUnitInfo* u = nullptr;
        if (m_358->count() > 0) {
            u = m_358->getObjectAtIndex(0);
        }
        m_458 = u;
        exchangeUnit(u);
        changeNextScene();
    }
}
bool PartyEditListScene2::isFinishedScriptEvent(const std::string& event, const std::string& arg) {
    return event == "change_party_edit_list_scene" && !isSlideOutLayer();
}
void PartyEditListScene2::setLineNum() {
    int n;
    if (m_3c4) {
        if (m_3ac != m_3b4) {
            n = 1000;
        } else {
            int c = m_358->count();
            if (c == 0) {
                n = 0;
            } else {
                int r = c % 1000;
                n = (r == 0) ? 1000 : r;
            }
        }
    } else {
        n = m_358->count();
    }
    n += UserSortInfo::shared()->isFilterUse();
    if (m_468 != nullptr && !m_410) {
        UserPartyInfo* p = m_468->getObjectWithOrder(m_450);
        if (p != nullptr) {
            if (!p->isLeader()) {
                n++;
            }
        }
    }
    m_3a8 = n / m_338 + (n % m_338 != 0);
}
void PartyEditListScene2::onBackPressedTutorial() {
    if (m_460) {
        ScriptEngine::shared()->onBackButtonPressedTutorial();
    }
}
