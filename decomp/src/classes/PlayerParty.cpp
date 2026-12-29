// PlayerParty: functions in the order of the library
#include "PlayerParty.hpp"
#include "ArenaBattleBaseInfo.hpp"
#include "ArenaBattlePartyInfo.hpp"
#include "ArenaBattlePlayerInfo.hpp"
#include "BasePartyInfoList.hpp"
#include "BattleLog.hpp"
#include "BattleManager.hpp"
#include "BattleParty.hpp"
#include "BattleState.hpp"
#include "BattleTreasure.hpp"
#include "BattleUnit.hpp"
#include "BattleUseItemLogList.hpp"
#include "CampaignFriendInfo.hpp"
#include "CampaignFriendInfoList.hpp"
#include "CampaignInfo.hpp"
#include "CampaignMissionPartyDeckInfo.hpp"
#include "CampaignMissionPartyDeckInfoList.hpp"
#include "ChallengeArenaBattleManager.hpp"
#include "ChallengeBattleResultList.hpp"
#include "ColosseumBattleEnemyInfo.hpp"
#include "ColosseumBattlePartyInfo.hpp"
#include "ColosseumCommonInfo.hpp"
#include "ColosseumFormationMst.hpp"
#include "CommonCacheUnit.hpp"
#include "CommonUtils.hpp"
#include "DamageList.hpp"
#include "DamageParam.hpp"
#include "DbbMst.hpp"
#include "DbbMstList.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeCgg.hpp"
#include "EdgeAnimeCgs.hpp"
#include "EdgeAnimeList.hpp"
#include "EnemyUnit.hpp"
#include "FGPlusPartyDeckInfo.hpp"
#include "FieldUnit.hpp"
#include "FixedReinforcementInfoList.hpp"
#include "FriendInfo.hpp"
#include "FriendInfoList.hpp"
#include "FrontierGatePartyDeckInfo.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GuestUnitMst.hpp"
#include "GuestUnitMstList.hpp"
#include "GuildMemberInfo.hpp"
#include "GuildRaidInfo.hpp"
#include "GuildRaidRoomMember.hpp"
#include "GuildRaidRoomMemberList.hpp"
#include "GuildUserGuildInfo.hpp"
#include "GuildUserPartyDeckInfo.hpp"
#include "GuildUserPartyDeckInfoList.hpp"
#include "ItemMstList.hpp"
#include "MissionBattleManager.hpp"
#include "MissionMst.hpp"
#include "MissionMstList.hpp"
#include "MissionScene.hpp"
#include "MonsterUnit.hpp"
#include "NpcMst.hpp"
#include "NpcMstList.hpp"
#include "NpcPartyParse.hpp"
#include "NpcPartyParseList.hpp"
#include "NpcTeamParse.hpp"
#include "NpcUnitParse.hpp"
#include "NpcUnitParseList.hpp"
#include "PlayerUnit.hpp"
#include "RaidBattleMonsterGroupInfo.hpp"
#include "RaidBattleMonsterGroupInfoList.hpp"
#include "RaidBossDamageLogList.hpp"
#include "RaidBossMemberDamageDisp.hpp"
#include "RaidBossMemberDamageDispList.hpp"
#include "RaidBossMemberDamageLogList.hpp"
#include "RaidBossMemberRecoverLogList.hpp"
#include "RaidBossRecoverLogList.hpp"
#include "RaidInfo.hpp"
#include "RaidMissionBossBuffInfo.hpp"
#include "RaidMissionBossBuffInfoList.hpp"
#include "RaidMissionBossStatusInfo.hpp"
#include "RaidMissionBossStatusInfoList.hpp"
#include "RaidMissionClientEventList.hpp"
#include "RaidMissionUesrInfo.hpp"
#include "RaidMissionUesrInfoList.hpp"
#include "RaidRoomMissionUserPerformanceInfoList.hpp"
#include "RaidRoomUserInfo.hpp"
#include "RaidRoomUserInfoList.hpp"
#include "ReinforcementInfo.hpp"
#include "ReinforcementInfoList.hpp"
#include "SoundPlayer.hpp"
#include "SummonerFriendInfoList.hpp"
#include "SummonerReinforcementInfo.hpp"
#include "SummonerReinforcementInfoList.hpp"
#include "SummonerUnit.hpp"
#include "SuperAnimEx.hpp"
#include "TrialMissionMst.hpp"
#include "TrialMissionMstList.hpp"
#include "UnitCgsMst.hpp"
#include "UnitCgsMstList.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UserArenaInfo.hpp"
#include "UserColosseumPartyDeckList.hpp"
#include "UserFixPartyDeckList.hpp"
#include "UserInfo.hpp"
#include "UserPartyDeckList.hpp"
#include "UserPartyInfo.hpp"
#include "UserPartyInfoList.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserTrialFriendInfo.hpp"
#include "UserTrialFriendInfoList.hpp"
#include "UserTrialPartyDeckList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoBase.hpp"
#include "UserUnitInfoList.hpp"
#include "Utils.hpp"
#include <CCMutableDictionary.h>
#include <algorithm>
#include <cstring>
#include <utility>
using namespace cocos2d;

bool PlayerParty::getReserveStatusDispFlg() const { return m_1cd; }
void PlayerParty::setReserveStatusDispFlg(bool a0) { m_1cd = a0; }
bool PlayerParty::getLeaderSkillChangeFlg() const { return m_1ce; }
void PlayerParty::setLeaderSkillChangeFlg(bool a0) { m_1ce = a0; }
PlayerParty::PlayerParty() {
    m_160 = nullptr; m_168 = nullptr; m_170 = nullptr;
    m_190 = nullptr;
    m_198 = nullptr;
    m_188 = nullptr;
    m_178 = SafeInt(0);
    m_1a8 = nullptr;
    m_1b0 = SafeInt(0);
    cocos2d::CCMutableDictionary<std::string, PlayerUnit*>* dict = new cocos2d::CCMutableDictionary<std::string, PlayerUnit*>();
    m_158 = dict;
    m_1be = false;
    m_1bc = false;
    m_1bd = false;
    m_1c0 = 0;
    m_1cd = false;
    m_1ce = false;
    m_200 = false;
    m_1d8 = nullptr;
    m_1e0 = nullptr;
    m_1e8.assign("");
    m_1d0 = nullptr;
}
PlayerParty::~PlayerParty() {
    if (m_190) m_190->release();
    if (m_198) m_198->release();
    ((cocos2d::CCObject*)m_158)->release();
}
void PlayerParty::entryWithNpcID(std::string id)
{
    NpcMst* npc = NpcMstList::shared()->getObject(id);
    NpcPartyParseList* partyList = new NpcPartyParseList(npc->getPartyInfo());
    NpcUnitParseList* unitList = new NpcUnitParseList(npc->getUnitInfo());
    if (unitList->getCount() >= 1) {
        int i = 0;
        do {
            NpcUnitParse* up = unitList->getObject(i);
            PlayerUnit* pu = new PlayerUnit();
            NpcPartyParse* pp = partyList->getObjectWithUserUnitID(up->getUserUnitID());
            setUnitPosition(pu, pp->getDispOrder(), 2);
            if (pp->getMemberType() == 0)
                pu->setIsLeader(true);
            pu->initializeNpc(up);
            addBattleUnit(pu);
            i++;
        } while (i < unitList->getCount());
    }
    NpcTeamParse* team = new NpcTeamParse(npc->getTeamInfo());
    setPartyLevel(team->getTeamLevel());
    setPartyName(npc->getHandleName());
    setArenaRankID(npc->getArenaRankID());
}
extern bool FUNC_SUMMONER_UNIT;
void PlayerParty::entry()
{
    BattleManager* manager = BattleState::shared()->getBattleManager();
    bool isArena = manager->isArena();
    int side = isArena ? 2 : 1;
    bool isEntried = false;

    if (isArena) {
        if (UserState::shared()->isArenaRestartFlg()) {
            std::string partyInfo = ArenaBattlePartyInfo::shared()->getUserPartyInfo();
            std::string unitInfo = ArenaBattlePartyInfo::shared()->getUserUnitInfo();
            NpcUnitParseList* unitList = new NpcUnitParseList(unitInfo);
            NpcPartyParseList* partyList = new NpcPartyParseList(partyInfo);
            CCLOG("party count = %d", partyList->getCount());
            for (int i = 0; i < partyList->getCount(); i++) {
                NpcPartyParse* party = partyList->getObject(i);
                if (!party) continue;
                std::string userUnitID = party->getUserUnitID();
                if (!userUnitID.empty()) {
                    NpcUnitParse* npc = (NpcUnitParse*)unitList->getObjectWithUserUnitID(userUnitID);
                    if (npc) {
                        PlayerUnit* unit = new PlayerUnit();
                        setUnitPosition(unit, party->getDispOrder(), 2);
                        switch (party->getMemberType()) {
                        case 0:
                            unit->setIsLeader(true);
                            break;
                        }
                        unit->initializeNpc(npc);
                        addBattleUnit(unit);
                    }
                }
            }
            isEntried = true;
        } else {
            int deckNum = UserTeamInfo::shared()->getArenaDeckNum();
            if (deckNum >= 0) {
                BasePartyInfoList* list = UserPartyDeckList::shared()->getObject(deckNum);
                if (list) {
                    int count = list->getCount();
                    for (int i = 0; i < count; i++) {
                        UserPartyInfo* info = list->getObject(i);
                        if (!info) continue;
                        PlayerUnit* unit = new PlayerUnit();
                        setUnitPosition(unit, info->getDispOrder(), side);
                        if (info->isLeader()) {
                            unit->setIsLeader(true);
                        }
                        unit->initialize(info, false);
                        addBattleUnit(unit);
                    }
                    isEntried = true;
                }
            }
        }
    }

    if (!isEntried) {
        std::string fixPt;
        if (BattleState::shared()->isPlayNormalChallengeMission()) {
            fixPt = BattleState::shared()->getChallengeFixPt();
        }
        if (BattleState::shared()->isPlayNormalMission()) {
            fixPt = BattleState::shared()->getNormalMissionFixPt();
        }

        if (!fixPt.empty() && fixPt.find(":") != std::string::npos) {
            std::vector<std::string> list = CommonUtils::split(fixPt, ",");
            int count = list.size();
            bool isFixDeck = false;
            for (int i = 0; i < count; i++) {
                std::vector<std::string> param = CommonUtils::split(list[i], ":");
                if (param.size() < 2) continue;
                std::string type = param[0];
                if (type.empty()) continue;
                if (type == "1" || type == "2" || type == "3") {
                    isFixDeck = true;
                    break;
                }
            }

            if (isFixDeck) {
                BasePartyInfoList* deck = (BasePartyInfoList*)UserFixPartyDeckList::shared()->getObjectAtIndex(0);
                if (!deck) {
                    UserFixPartyDeckList::shared()->loadDeckData();
                    deck = (BasePartyInfoList*)UserFixPartyDeckList::shared()->getObjectAtIndex(0);
                    if (!deck) return;
                }
                int deckCount = deck->getCount();
                bool isLeaderSet = false;
                for (int i = 0; i < deckCount; i++) {
                    UserPartyInfo* info = deck->getObject(i);
                    if (!info) continue;
                    bool isSummoner = info->isSummoner();
                    if (FUNC_SUMMONER_UNIT && isSummoner) {
                        SummonerUnit* unit = new SummonerUnit();
                        setUnitPosition(unit, info->getDispOrder(), side);
                        unit->initializeSummoner();
                        if (info->isLeader()) {
                            unit->setIsLeader(true);
                        }
                        addBattleUnit(unit);
                        std::string key = CommonUtils::IntToString(i);
                        m_158->setObject(unit, key);
                    } else if (info->isGuest()) {
                        GuestUnitMst* guest = (GuestUnitMst*)GuestUnitMstList::shared()->getObjectID(info->getGuestID());
                        bool isNone = info->getGuestID() == "-1";
                        if (!guest || isNone) continue;
                        CommonCacheUnit* unit = new CommonCacheUnit();
                        unit->summonerCheckSet(guest);
                        if (!isLeaderSet && info->isLeader()) {
                            isLeaderSet = true;
                            unit->setIsLeader(true);
                        }
                        setUnitPosition(unit, info->getDispOrder(), side);
                        unit->initialize(guest);
                        unit->setGuestID(guest->getGuestID());
                        unit->setUserUnitID("guest" + guest->getGuestID());
                        addBattleUnit(unit);
                        std::string key = CommonUtils::IntToString(i);
                        m_158->setObject(unit, key);
                    } else {
                        CommonCacheUnit* unit = new CommonCacheUnit();
                        unit->summonerCheckSet(info);
                        setUnitPosition(unit, info->getDispOrder(), side);
                        unit->initialize(info, UserState::shared()->getEp3ModeFlg());
                        if (info->isLeader()) {
                            unit->setIsLeader(true);
                        }
                        addBattleUnit(unit);
                        std::string key = CommonUtils::IntToString(i);
                        m_158->setObject(unit, key);
                    }
                }
                UserFixPartyDeckList::shared()->saveDeckData();
            } else {
                bool isLeaderSet = false;
                for (int i = 0; i < count; i++) {
                    std::vector<std::string> param = CommonUtils::split(list[i], ":");
                    if (param.size() < 2) continue;
                    std::string type = param[0];
                    if (type.empty()) continue;
                    if (i == 5) {
                        UserState::shared()->setReinforcementGuestID(type);
                    } else {
                        GuestUnitMst* guest = (GuestUnitMst*)GuestUnitMstList::shared()->getObjectID(type);
                        if (guest) {
                            CommonCacheUnit* unit = new CommonCacheUnit();
                            unit->summonerCheckSet(guest);
                            if (!isLeaderSet && CommonUtils::StrToInt(param[1]) == 0) {
                                isLeaderSet = true;
                                unit->setIsLeader(true);
                            }
                            setUnitPosition(unit, i, 1);
                            unit->initialize(guest);
                            unit->setGuestID(guest->getGuestID());
                            unit->setUserUnitID("guest" + guest->getGuestID());
                            addBattleUnit(unit);
                            std::string key = CommonUtils::IntToString(i);
                            m_158->setObject(unit, key);
                        }
                    }
                }
            }
        } else {
            int count = UserPartyInfoList::shared()->getCount();
            for (int i = 0; i < count; i++) {
                UserPartyInfo* info = UserPartyInfoList::shared()->getObject(i);
                bool isSummoner = info->isSummoner();
                if (FUNC_SUMMONER_UNIT && isSummoner) {
                    SummonerUnit* unit = new SummonerUnit();
                    setUnitPosition(unit, info->getDispOrder(), side);
                    unit->initializeSummoner();
                    if (info->isLeader()) {
                        unit->setIsLeader(true);
                    }
                    addBattleUnit(unit);
                    std::string key = CommonUtils::IntToString(i);
                    m_158->setObject(unit, key);
                } else if (Utils::unitMstExists(info)) {
                    CommonCacheUnit* unit = new CommonCacheUnit();
                    unit->summonerCheckSet(info);
                    setUnitPosition(unit, info->getDispOrder(), side);
                    unit->initialize(info, UserState::shared()->getEp3ModeFlg());
                    if (info->isLeader()) {
                        unit->setIsLeader(true);
                    }
                    addBattleUnit(unit);
                    std::string key = CommonUtils::IntToString(i);
                    m_158->setObject(unit, key);
                }
            }
        }
    }

    if (manager->isMission()) {
        BattleState::shared()->setReinforcementInfo(NULL);
        BattleState::shared()->setSummonerReinforcementInfo(NULL);
        GuestUnitMst* guest = (GuestUnitMst*)GuestUnitMstList::shared()->getObjectID(UserState::shared()->getReinforcementGuestID());
        if (guest && UnitMstList::shared()->getObject(guest->getUnitID())) {
            CommonCacheUnit* unit = new CommonCacheUnit();
            unit->summonerCheckSet(guest);
            setUnitPosition(unit, 5, 1);
            unit->initialize(guest);
            unit->setGuestID(guest->getGuestID());
            unit->setUserUnitID("guest");
            unit->setFriendFLg(true);
            unit->setGuestLeaderSkillID(guest->getLeaderSkillID());
            addBattleUnit(unit);
            std::string key = CommonUtils::IntToString(5);
            m_158->setObject(unit, key);
        } else if (UserState::shared()->getReinforcementGuestID() != "-1") {
            if (UserState::shared()->getSummonerReinforcementFlg()) {
                SummonerReinforcementInfo* info = (SummonerReinforcementInfo*)SummonerReinforcementInfoList::shared()->getObjectWithUserID(UserState::shared()->getReinforcementUserID());
                if (info) {
                    SummonerUnit* unit = new SummonerUnit();
                    setUnitPosition(unit, 5, 1);
                    unit->initializeSummonerReinforcement(info);
                    addBattleUnit(unit);
                    BattleState::shared()->setSummonerReinforcementInfo(info);
                    m_198 = info;
                    info->retain();
                    std::string key = CommonUtils::IntToString(5);
                    m_158->setObject(unit, key);
                }
            } else {
                ReinforcementInfo* info = (ReinforcementInfo*)ReinforcementInfoList::shared()->getObjectWithUserID(UserState::shared()->getReinforcementUserID(), UserState::shared()->getReinforcementUserDeckNo());
                if (info) {
                    CommonCacheUnit* unit = new CommonCacheUnit();
                    unit->summonerCheckSet(info);
                    setUnitPosition(unit, 5, 1);
                    unit->initializeReinforcement(info);
                    addBattleUnit(unit);
                    BattleState::shared()->setReinforcementInfo(info);
                    m_190 = info;
                    info->retain();
                    std::string key = CommonUtils::IntToString(5);
                    m_158->setObject(unit, key);
                } else {
                    FixedReinforcementInfo* fixedInfo = (FixedReinforcementInfo*)FixedReinforcementInfoList::shared()->getObjectWithHandleID(UserState::shared()->getReinforcementUserID());
                    if (fixedInfo) {
                        info = GameUtils::convertToReinforcementInfo(fixedInfo);
                        PlayerUnit* unit = new PlayerUnit();
                        setUnitPosition(unit, 5, 1);
                        unit->initializeReinforcement(info);
                        addBattleUnit(unit);
                        BattleState::shared()->setReinforcementInfo(info);
                        m_190 = info;
                        info->retain();
                        std::string key = CommonUtils::IntToString(5);
                        m_158->setObject(unit, key);
                    }
                }
            }
        }
    }

    setPartyLevel(UserTeamInfo::shared()->getLv());
    setPartyName(UserInfo::shared()->getHandleName());
    setArenaRankID(UserArenaInfo::shared()->getArenaRankID());
}
void PlayerParty::entryArena()
{
    std::string partyInfo = ArenaBattlePlayerInfo::shared()->getUserPartyInfo();
    std::string teamInfo = ArenaBattlePlayerInfo::shared()->getUserTeamInfo();
    std::string unitInfo = ArenaBattlePlayerInfo::shared()->getUserUnitInfo();

    NpcPartyParseList* partyList = new NpcPartyParseList(partyInfo);
    for (int i = 0; i < partyList->getCount(); i++) {
        NpcPartyParse* p = partyList->getObject(i);
        PlayerUnit* u = new PlayerUnit();
        u->setUserUnitID(p->getUserUnitID());
        int dispOrder = p->getDispOrder();
        if (p->getMemberType() == 0) {
            u->setIsLeader(true);
        }
        addBattleUnit(u);
        setUnitPosition(u, dispOrder, 2);
    }

    NpcUnitParseList* unitList = new NpcUnitParseList(unitInfo);
    for (int i = 0; i < unitList->getCount(); i++) {
        NpcUnitParse* np = unitList->getObject(i);
        UserUnitInfoBase* b = reinterpret_cast<UserUnitInfoBase*>(np);
        PlayerUnit* pu = getBattleUnitWithUserUnitID(b->getUserUnitID());
        if (pu) {
            pu->copyNpcParams(np);
        }
    }
}
PlayerUnit* PlayerParty::getBattleUnitWithUserUnitID(std::string id)
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (((BattleUnit*)u)->getUserUnitID() == id)
            return (PlayerUnit*)u;
    }
    return nullptr;
}
void PlayerParty::entryTrial()
{
    entryTrial(UserTrialPartyDeckList::shared()->getActiveDeckNum());
}
void PlayerParty::entryTrial(int idx)
{
    setDeckNum(idx);
    m_30->removeAllObjects();
    BasePartyInfoList* deck = UserTrialPartyDeckList::shared()->getObject(idx);
    if (deck) {
        for (int i = 0; i != 6; ++i) {
            std::string key = CommonUtils::IntToString(i);
            UserPartyInfo* info = deck->getObjectWithOrder(i);
            if (info) {
                CommonCacheUnit* unit = static_cast<CommonCacheUnit*>(m_158->objectForKey(key));
                if (!unit) {
                    unit = new CommonCacheUnit();
                    m_158->setObject(unit, key);
                }
                unit->summonerCheckSet(info);
                addBattleUnit(unit);
                setUnitPosition(unit, info->getDispOrder(), 1);
                unit->setIsLeader(false);
                if (info->isLeader())
                    unit->setIsLeader(true);
                unit->setDeckNum(idx);
                unit->initialize(info, false);
                unit->resetCheckStatus();
            }
        }
        UserTrialFriendInfo* fi = UserTrialFriendInfoList::shared()->getObject(idx);
        if (fi) {
            FriendInfo* f = fi->getFriendInfo();
            if (f) {
                std::string key = CommonUtils::IntToString(5);
                CommonCacheUnit* unit = static_cast<CommonCacheUnit*>(m_158->objectForKey(key));
                if (!unit) {
                    unit = new CommonCacheUnit();
                    m_158->setObject(unit, key);
                }
                unit->summonerCheckSet(f);
                addBattleUnit(unit);
                setUnitPosition(unit, 5, 1);
                unit->initialize(f);
                unit->resetCheckStatus();
            }
        }
        setPartyPassiveList();
        setUnitPassiveList();
    }
}
void PlayerParty::entryNewTrial()
{
    m_30->removeAllObjects();
    BasePartyInfoList* deck = UserTrialPartyDeckList::shared()->getObject(99);
    for (int i = 0; i < 5; i++) {
        std::string key = CommonUtils::IntToString(i);
        UserPartyInfo* info = deck->getObjectWithOrder(i);
        if (info) {
            CommonCacheUnit* unit = static_cast<CommonCacheUnit*>(m_158->objectForKey(key));
            if (!unit) {
                unit = new CommonCacheUnit();
                m_158->setObject(unit, key);
            }
            unit->summonerCheckSet(info);
            addBattleUnit(unit);
            setUnitPosition(unit, info->getDispOrder(), 1);
            unit->setIsLeader(false);
            if (info->isLeader())
                unit->setIsLeader(true);
            unit->setDeckNum(99);
            unit->initialize(info, false);
            unit->resetCheckStatus();
        }
    }
    UserTrialFriendInfo* fi = UserTrialFriendInfoList::shared()->getObject(0);
    if (fi) {
        FriendInfo* f = fi->getFriendInfo();
        if (f) {
            std::string key = CommonUtils::IntToString(5);
            CommonCacheUnit* unit = static_cast<CommonCacheUnit*>(m_158->objectForKey(key));
            if (!unit) {
                unit = new CommonCacheUnit();
                m_158->setObject(unit, key);
            }
            unit->summonerCheckSet(f);
            addBattleUnit(unit);
            setUnitPosition(unit, 5, 1);
            unit->initialize(f);
            unit->setSubFriendFLg(true);
            unit->resetCheckStatus();
        }
    }
    int slot = 6;
    MissionMst* mm = MissionMstList::shared()->getObjectWithMissionID(UserState::shared()->getLastMissionID());
    if (mm) {
        TrialMissionMst* tm = TrialMissionMstList::shared()->getObject(mm->getMissionID());
        if (tm) {
            int n = tm->getMaxReserveNum();
            int total = n + 5u;
            for (int order = 5; order < total; order++) {
                std::string key = CommonUtils::IntToString(slot);
                UserPartyInfo* info = deck->getObjectWithOrder(order);
                if (info) {
                    CommonCacheUnit* unit = static_cast<CommonCacheUnit*>(m_158->objectForKey(key));
                    if (!unit) {
                        unit = new CommonCacheUnit();
                        m_158->setObject(unit, key);
                    }
                    unit->summonerCheckSet(info);
                    addReserveBattleUnit(unit);
                    setDefaultUnitPosition(unit, slot);
                    unit->setIsLeader(false);
                    unit->setDeckNum(99);
                    unit->initialize(info, false);
                    unit->resetCheckStatus();
                    unit->unitInvisible();
                    slot++;
                }
            }
        }
    }
    int count = UserTrialFriendInfoList::shared()->getCount();
    for (int j = 1; j < count; j++) {
        UserTrialFriendInfo* fj = UserTrialFriendInfoList::shared()->getObject(j);
        if (fj) {
            FriendInfo* f = fj->getFriendInfo();
            if (f) {
                std::string key = CommonUtils::IntToString(slot);
                CommonCacheUnit* unit = static_cast<CommonCacheUnit*>(m_158->objectForKey(key));
                if (!unit) {
                    unit = new CommonCacheUnit();
                    m_158->setObject(unit, key);
                }
                unit->summonerCheckSet(f);
                addReserveBattleUnit(unit);
                setDefaultUnitPosition(unit, slot);
                unit->initialize(f);
                unit->setFriendFLg(false);
                unit->setSubFriendFLg(true);
                unit->resetCheckStatus();
                unit->unitInvisible();
                slot++;
            }
        }
    }
    setNewTrialPartyPassiveList();
    setUnitPassiveList();
}
void PlayerParty::entryEp3Trial()
{
    setDeckNum(10);
    auto* list = m_30;
    list->removeAllObjects();

    BasePartyInfoList* partyList = UserTrialPartyDeckList::shared()->getObject(10);
    for (int i = 0; i < 6; ++i) {
        std::string key = CommonUtils::IntToString(i);
        UserPartyInfo* info = partyList->getObjectWithOrder(i);
        if (info) {
            if (!m_158->objectForKey(key)) {
                PlayerUnit* a = new PlayerUnit();
                m_158->setObject(a, key);
            }
            bool isSum = info->isSummoner();
            PlayerUnit* unit;
            if (FUNC_SUMMONER_UNIT && isSum) {
                SummonerUnit* s = new SummonerUnit();
                setUnitPosition(s, info->getDispOrder(), 1);
                s->initializeSummoner();
                unit = s;
            } else {
                PlayerUnit* p = new PlayerUnit();
                setUnitPosition(p, info->getDispOrder(), 1);
                p->initialize(info, UserState::shared()->getEp3ModeFlg());
                unit = p;
            }
            if (info->isLeader())
                unit->setIsLeader(true);
            addBattleUnit(unit);
            std::string key2 = CommonUtils::IntToString(i);
            m_158->setObject(unit, key2);
        }
    }

    SummonerFriendInfo* info = nullptr;
    {
        SummonerFriendInfoList* friends = SummonerFriendInfoList::shared();
        info = friends->getObjectWithUserID(UserState::shared()->getReinforcementUserID());
    }
    if (info) {
        SummonerReinforcementInfo* reinf = GameUtils::copySummonerReinforcementInfo(info);
        if (!reinf)
            return;
        SummonerUnit* s = new SummonerUnit();
        setUnitPosition(s, 5, 1);
        s->initializeSummonerReinforcement(reinf);
        addBattleUnit(s);
        BattleState::shared()->setSummonerReinforcementInfo(reinf);
        m_198 = reinf;
        reinf->retain();
        std::string key = CommonUtils::IntToString(5);
        m_158->setObject(s, key);
    }
    setPartyPassiveList();
    setUnitPassiveList();
}
class RaidUserPartyDeckInfo {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual std::string getUnitID();
  bool isFriend();
  bool isLeader();
};
class RaidUserPartyDeckInfoList {
public:
  static RaidUserPartyDeckInfoList* shared();
  cocos2d::CCMutableArray<RaidUserPartyDeckInfo*>* getList(std::string);
};
void PlayerParty::entryRaid() {
  BattleState::shared()->setReinforcementInfo(nullptr);
  BattleState::shared()->setSummonerReinforcementInfo(nullptr);
  UserTeamInfo* uti = UserTeamInfo::shared();
  if (uti) {
    RaidUserPartyDeckInfoList* dl = RaidUserPartyDeckInfoList::shared();
    cocos2d::CCMutableArray<RaidUserPartyDeckInfo*>* list = dl->getList(uti->getUserID());
    if (list) {
      for (unsigned int i = 0; i < list->count(); i++) {
        RaidUserPartyDeckInfo* d = list->getObjectAtIndex(i);
        if (d != nullptr && !d->isFriend()) {
          PlayerUnit* pu = new PlayerUnit();
          int order = GameUtils::getBattlePartyOrder(d->getUnitID());
          setUnitPosition(pu, order, 1);
          if (d->isLeader()) pu->setIsLeader(true);
          UserUnitInfo* uui = UserUnitInfoList::shared()->getObjectWithUserUnitID(d->getUnitID());
          pu->initialize(uui);
          addBattleUnit(pu);
        }
      }
    }
  }
  RaidInfo* ri = RaidInfo::shared();
  FriendInfo* fi = (FriendInfo*)ri->getSelFriendInfo();
  if (fi) {
    PlayerUnit* pu = new PlayerUnit();
    setUnitPosition(pu, GameUtils::getBattleFriendOrder(), 1);
    pu->initialize(fi);
    addBattleUnit(pu);
  }
}
void PlayerParty::entryGuildRaid()
{
    BattleState::shared()->setReinforcementInfo(nullptr);
    if (UserTeamInfo::shared()) {
        cocos2d::CCMutableArray<GuildUserPartyDeckInfo*>* party = GuildUserPartyDeckInfoList::shared()->getActiveParty();
        if (party) {
            for (unsigned int i = 0; i < party->count(); i++) {
                GuildUserPartyDeckInfo* info = party->getObjectAtIndex(i);
                if (info && !info->isFriend()) {
                    PlayerUnit* unit = new PlayerUnit();
                    int order = GameUtils::getBattlePartyOrder(info->getUserUnitID());
                    setUnitPosition(unit, order, 1);
                    if (info->isLeader()) unit->setIsLeader(true);
                    UserUnitInfo* uui = UserUnitInfoList::shared()->getObjectWithUserUnitID(info->getUserUnitID());
                    unit->initialize(uui);
                    addBattleUnit(unit);
                }
            }
        }
    }
    FriendInfo* friendInfo = GuildRaidInfo::shared()->getSelFriendInfo();
    if (friendInfo) {
        PlayerUnit* unit = new PlayerUnit();
        setUnitPosition(unit, GameUtils::getBattleFriendOrder(), 1);
        unit->initialize(friendInfo);
        addBattleUnit(unit);
    }
}
class FrontierGatePartyDeckInfoList {
public:
  static FrontierGatePartyDeckInfoList* shared();
  int getCount();
  void* getObject(int);
};
class FrontierGateUserUnitInfoList {
public:
  static UserUnitInfoList* shared();
};
void PlayerParty::entryFroGate() {
  BattleState::shared()->setReinforcementInfo(nullptr);
  BattleState::shared()->setSummonerReinforcementInfo(nullptr);
  int n = FrontierGatePartyDeckInfoList::shared()->getCount();
  if (n >= 1) {
    for (int i = 0; i < n; i++) {
      if (i > 5) continue;
      FrontierGatePartyDeckInfo* d = (FrontierGatePartyDeckInfo*)FrontierGatePartyDeckInfoList::shared()->getObject(i);
      if (d == nullptr) continue;
      CommonCacheUnit* cu = new CommonCacheUnit();
      setUnitPosition(cu, d->getDisporder(), 1);
      if (d->isLeader()) cu->setIsLeader(true);
      UserUnitInfo* info;
      if (!d->isFriend()) {
        info = UserUnitInfoList::shared()->getObjectWithUserUnitID(d->getUserUnitID());
      } else {
        cu->setFriendFLg(true);
        if (d->isMyFriend()) cu->setMyFriendFlg(true);
        info = (UserUnitInfo*)FrontierGateUserUnitInfoList::shared()->getObjectWithFriendID(d->getFriendID());
      }
      if (info == nullptr) continue;
      cu->summonerCheckSet(info);
      cu->initialize(info);
      cu->setFroGateUnitInfo(d);
      addBattleUnit(cu);
    }
  }
  setPartyLevel(UserTeamInfo::shared()->getLv());
  setPartyName(UserInfo::shared()->getHandleName());
  setArenaRankID(UserArenaInfo::shared()->getArenaRankID());
}
class FGPlusPartyDeckInfoList {
public:
    static FGPlusPartyDeckInfoList* shared();
    void removeAllFromBattleList(bool a0);
    cocos2d::CCMutableArray<FGPlusPartyDeckInfo*>* getActiveList();
    FGPlusPartyDeckInfo* getActiveObject(int a0);
    void addBattleObject(FGPlusPartyDeckInfo* a0);
    FGPlusPartyDeckInfo* getObjectFriend();
    cocos2d::CCMutableArray<FGPlusPartyDeckInfo*>* getBattleList();
    FGPlusPartyDeckInfo* getBattleObject(int a0);
};
class FGPlusUserUnitInfoList {
public:
    static FGPlusUserUnitInfoList* shared();
    UserUnitInfo* getObjectByUserUnitIDAndFriendID(std::string a0, std::string a1);
};
void PlayerParty::entryFGPlus() {
    BattleState::shared()->setReinforcementInfo(nullptr);
    BattleState::shared()->setSummonerReinforcementInfo(nullptr);
    FGPlusPartyDeckInfoList::shared()->removeAllFromBattleList(false);
    for (unsigned int i = 0; i < FGPlusPartyDeckInfoList::shared()->getActiveList()->count(); ++i) {
        FGPlusPartyDeckInfo* o = FGPlusPartyDeckInfoList::shared()->getActiveObject(i);
        FGPlusPartyDeckInfoList::shared()->addBattleObject(o);
    }
    FGPlusPartyDeckInfo* f = FGPlusPartyDeckInfoList::shared()->getObjectFriend();
    if (f) FGPlusPartyDeckInfoList::shared()->addBattleObject(f);
    int m = FGPlusPartyDeckInfoList::shared()->getBattleList()->count();
    for (int i = 0; i < m; i++) {
        if ((unsigned int)i > 5) continue;
        FGPlusPartyDeckInfo* o = FGPlusPartyDeckInfoList::shared()->getBattleObject(i);
        if (!o) continue;
        PlayerUnit* u = new PlayerUnit();
        setUnitPosition(reinterpret_cast<BattleUnit*>(u), o->getDisplayOrder(), 1);
        if (o->isLeader()) reinterpret_cast<BattleUnit*>(u)->setIsLeader(true);
        UserUnitInfo* info;
        if (!o->isFriend()) {
            info = UserUnitInfoList::shared()->getObjectWithUserUnitID(o->getUserUnitID());
        } else {
            reinterpret_cast<BattleUnit*>(u)->setFriendFLg(true);
            if (o->isMyFriend()) reinterpret_cast<BattleUnit*>(u)->setMyFriendFlg(true);
            info = FGPlusUserUnitInfoList::shared()->getObjectByUserUnitIDAndFriendID(o->getUserUnitID(), o->getFriendID());
        }
        if (!info) continue;
        u->initialize(info);
        u->setFGPlusUnitInfo(o);
        addBattleUnit(reinterpret_cast<BattleUnit*>(u));
    }
    setPartyLevel(UserTeamInfo::shared()->getLv());
    setPartyName(UserInfo::shared()->getHandleName());
    setArenaRankID(UserArenaInfo::shared()->getArenaRankID());
}
class CampaignMissionDeckInfoList : public cocos2d::CCObject {
public:
    static CampaignMissionDeckInfoList* shared();
    int getActiveDeckNum();
};
void PlayerParty::entryCampaign()
{
    entryCampaign(CampaignMissionDeckInfoList::shared()->getActiveDeckNum());
}
void PlayerParty::entryCampaign(int mission)
{
    m_30->removeAllObjects();
    int battleType = CampaignInfo::shared()->getBattleType();
    std::vector<std::string> parts;
    if (battleType == 3) {
        std::string member = CampaignInfo::shared()->getBattleMember();
        std::vector<std::string> members = CommonUtils::split(member, "#");
        parts.swap(members);
    }
    size_t partCount = parts.size();
    for (int i = 0; i < 6; i++) {
        std::string key = CommonUtils::IntToString(i);
        CampaignMissionPartyDeckInfo* deck = CampaignMissionPartyDeckInfoList::shared()->getObjectDisp(mission, i);
        if (!deck)
            continue;
        if (battleType == 3) {
            if (partCount == 0)
                continue;
            bool match = false;
            for (size_t j = 0; partCount > j; j++) {
                if (CommonUtils::StrToInt(parts[j]) == deck->getDisporder()) {
                    match = true;
                    break;
                }
            }
            if (!match)
                continue;
        }
        PlayerUnit* unit = m_158->objectForKey(key);
        if (!unit) {
            unit = new PlayerUnit();
            m_158->setObject(unit, key);
        }
        addBattleUnit(unit);
        unit->setCampUnitInfo(deck);
        setUnitPosition(unit, deck->getDisporder(), 1);
        unit->setIsLeader(false);
        if (deck->isLeader())
            unit->setIsLeader(true);
        unit->setGuestID(std::string());
        unit->setUnitImgType(1);
        if (deck->isFriend()) {
            CampaignFriendInfoList* friends = CampaignFriendInfoList::shared();
            CampaignFriendInfo* f = friends->getObjectFriendID(deck->getFriendID());
            if (!f)
                continue;
            unit->initialize(f->getFriendInfo());
        } else if (deck->isGuest()) {
            GuestUnitMstList* guests = GuestUnitMstList::shared();
            GuestUnitMst* g = guests->getObjectID(deck->getGuestID());
            if (!g)
                continue;
            unit->initialize(g);
            unit->setGuestID(deck->getGuestID());
            if (deck->isGuestFriend()) {
                unit->setFriendFLg(true);
                unit->setGuestLeaderSkillID(g->getLeaderSkillID());
            }
        } else {
            UserUnitInfoList* infos = UserUnitInfoList::shared();
            UserUnitInfo* info = infos->getObjectWithUserUnitID(deck->getUserUnitID());
            if (!info)
                continue;
            unit->initialize(info);
        }
        unit->resetCheckStatus();
    }
    setPartyPassiveList();
    setUnitPassiveList();
}
void PlayerParty::entrySandbag()
{
    BattleManager* mgr = BattleState::shared()->getSandbagBattleManager();
    {
        std::string challenge = "";
        if (BattleState::shared()->isPlayNormalChallengeMission()) {
            challenge = BattleState::shared()->getChallengeFixPt();
        }
        if (challenge != "") {
            std::vector<std::string> entries = CommonUtils::split(challenge, ",");
            int count = entries.size();
            bool leader = false;
            if (count >= 1) {
                for (unsigned int i = 0; i < count; i++) {
                    std::vector<std::string> parts = CommonUtils::split(entries[i], ":");
                    if (parts.size() >= 2) {
                        std::string key = parts[0];
                        if (key != "") {
                            if (i == 5) {
                                UserState::shared()->setReinforcementGuestID(key);
                            } else {
                                GuestUnitMst* mst = (GuestUnitMst*)GuestUnitMstList::shared()->getObjectID(key);
                                if (mst) {
                                    CommonCacheUnit* unit = new CommonCacheUnit();
                                    unit->summonerCheckSet(mst);
                                    if (leader) {
                                        leader = true;
                                    } else if (CommonUtils::StrToInt(parts[1]) == 0) {
                                        unit->setIsLeader(true);
                                        leader = true;
                                    } else {
                                        leader = false;
                                    }
                                    setUnitPosition(unit, i, 1);
                                    unit->initialize(mst);
                                    unit->setGuestID(mst->getGuestID());
                                    unit->setUserUnitID("guest" + mst->getGuestID());
                                    addBattleUnit(unit);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            int n = UserPartyInfoList::shared()->getCount();
            if (n >= 1) {
                for (int i = 0; i < n; i++) {
                    UserPartyInfo* info = UserPartyInfoList::shared()->getObject(i);
                    CommonCacheUnit* unit = new CommonCacheUnit();
                    unit->summonerCheckSet(info);
                    setUnitPosition(unit, info->getDispOrder(), 1);
                    if (info->isLeader()) {
                        unit->setIsLeader(true);
                    }
                    unit->initialize(info, false);
                    addBattleUnit(unit);
                }
            }
        }
    }
    if (mgr->isMission()) {
        BattleState::shared()->setReinforcementInfo(nullptr);
        BattleState::shared()->setSummonerReinforcementInfo(nullptr);
        UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(UserState::shared()->getMyUserUnitID());
        if (u) {
            CommonCacheUnit* unit = new CommonCacheUnit();
            setUnitPosition(unit, 5, 1);
            UserUnitInfo* my = UserUnitInfoList::shared()->getObjectWithUserUnitID(UserState::shared()->getMyUserUnitID());
            unit->summonerCheckSet(my);
            unit->initializeMyUnitFriend(my);
            unit->setFriendFLg(true);
            unit->setGuestLeaderSkillID(my->getLeaderSkillID());
            addBattleUnit(unit);
        } else {
            FriendInfo* f = (FriendInfo*)FriendInfoList::shared()->getObjectWithUserID(UserState::shared()->getReinforcementUserID(), UserState::shared()->getReinforcementUserDeckNo());
            if (f) {
                CommonCacheUnit* unit = new CommonCacheUnit();
                unit->summonerCheckSet(f);
                setUnitPosition(unit, 5, 1);
                unit->initialize(f);
                unit->setIsReinforcement(true);
                addBattleUnit(unit);
            }
        }
    }
    setPartyLevel(UserTeamInfo::shared()->getLv());
    setPartyName(UserInfo::shared()->getHandleName());
    setArenaRankID(UserArenaInfo::shared()->getArenaRankID());
}
void PlayerParty::entryMulti() {  }
void PlayerParty::preliminaryEntryMulti(std::string a0) {  }
bool PlayerParty::entryUnitChange(GameScene* scene, UserUnitInfo* info, int pos, bool leader) {
    if (info) {
        for (unsigned int i = 0; i < m_30->count(); i++) {
            BattleUnit* u = m_30->getObjectAtIndex(i);
            bool same = false;
            if (u) same = u->getUserUnitID() == info->getUserUnitID();
            if (same) return false;
        }
    }
    for (unsigned int i = 0; i < m_30->count(); i++) {
        PlayerUnit* u = (PlayerUnit*)(m_30->getObjectAtIndex(i));
        if (u && u->getPartyPosition() == pos) {
            u->edgeAnimeRemove();
            u->offElemMatchIcon();
            m_30->removeObjectAtIndex(i);
            break;
        }
    }
    if (info) {
        std::string key = CommonUtils::IntToString(pos);
        PlayerUnit* unit = ((cocos2d::CCMutableDictionary<std::string, PlayerUnit*>*)m_158)->objectForKey(key);
        if (!unit) {
            unit = new PlayerUnit();
            ((cocos2d::CCMutableDictionary<std::string, PlayerUnit*>*)m_158)->setObject(unit, key);
        }
        addBattleUnit(unit);
        setUnitPosition(unit, pos, 1);
        unit->setUserDisID(info->getUserDisID());
        unit->setIsLeader(leader);
        unit->initialize(info);
        unit->resetCheckStatus();
    }
    setPartyPassiveList();
    setUnitPassiveList();
    return true;
}
void PlayerParty::entryColosseumPlayer(int type)
{
    std::string userUnitInfo = ColosseumBattlePartyInfo::shared()->getUserUnitInfo();
    std::string sel;
    if (type == 1) {
        sel = ColosseumBattlePartyInfo::shared()->getAtkPartyInfo();
    } else if (type == 2) {
        sel = ColosseumBattlePartyInfo::shared()->getDefpartyInfo();
    }
    if (sel.empty() || sel == "[]") {
        sel = ColosseumBattlePartyInfo::shared()->getAtkPartyInfo();
    }
    ColosseumFormationMst* formation = nullptr;
    if (ColosseumCommonInfo::shared()->getFormationResult() != 2) {
        formation = static_cast<ColosseumFormationMst*>(ColosseumCommonInfo::shared()->getFormationMstPlater(type));
    }
    NpcUnitParseList* unitList = new NpcUnitParseList(userUnitInfo);
    NpcPartyParseList* partyList = new NpcPartyParseList(sel);
    for (int i = 0; i < partyList->getCount(); i++) {
        NpcPartyParse* party = partyList->getObject(i);
        if (!party) {
            continue;
        }
        std::string uid = party->getUserUnitID();
        if (!uid.empty() && party->getDispOrder() <= 4) {
            NpcUnitParse* unit = static_cast<NpcUnitParse*>(unitList->getObjectWithUserUnitID(uid));
            if (unit) {
                PlayerUnit* u = new PlayerUnit();
                setUnitPosition(u, party->getDispOrder(), 2);
                if (party->getMemberType() == 0) {
                    u->setIsLeader(true);
                }
                u->initializeNpc(unit);
                if (formation) {
                    u->setFormationParam(formation->getSupportParamIndex(party->getDispOrder()));
                }
                addBattleUnit(u);
            }
        }
    }
    setPartyLevel(UserTeamInfo::shared()->getLv());
    setPartyName(UserInfo::shared()->getHandleName());
}
void PlayerParty::entryColosseumPlayerMy(int idx)
{
    bool second = idx == 2;
    BasePartyInfoList* list = UserColosseumPartyDeckList::shared()->getObject(second);
    ColosseumFormationMst* mst = nullptr;
    if (ColosseumCommonInfo::shared()->getFormationResult() != 2) {
        mst = ColosseumCommonInfo::shared()->getFormationMstPlater(idx);
    }
    if (list) {
        int n = list->getCount();
        for (int i = 0; i < n; i++) {
            UserPartyInfo* p = list->getObject(i);
            if (p) {
                PlayerUnit* unit = new PlayerUnit();
                setUnitPosition(unit, p->getDispOrder(), 2);
                if (p->isLeader()) unit->setIsLeader(true);
                unit->initialize(p, false);
                if (mst) {
                    unit->setFormationParam(mst->getSupportParamIndex(p->getDispOrder()));
                }
                addBattleUnit(unit);
            }
        }
    }
    setPartyLevel(UserTeamInfo::shared()->getLv());
    setPartyName(UserInfo::shared()->getHandleName());
}
void PlayerParty::entryColosseumEnemyLater()
{
    std::string atkPartyInfo = ColosseumBattleEnemyInfo::shared()->getAtkPartyInfo();
    std::string userUnitInfo = ColosseumBattleEnemyInfo::shared()->getUserUnitInfo();
    std::string userTeamInfo = ColosseumBattleEnemyInfo::shared()->getUserTeamInfo();

    NpcUnitParseList* unitList = new NpcUnitParseList(userUnitInfo);
    NpcPartyParseList* partyList = new NpcPartyParseList(atkPartyInfo);

    for (int i = 0; i < partyList->getCount(); i++) {
        NpcPartyParse* party = partyList->getObject(i);
        if (!party) {
            continue;
        }
        std::string unitId = party->getUserUnitID();
        if (!unitId.empty()) {
            NpcUnitParse* unit = static_cast<NpcUnitParse*>(unitList->getObjectWithUserUnitID(unitId));
            if (unit) {
                PlayerUnit* playerUnit = new PlayerUnit();
                setUnitPosition(playerUnit, party->getDispOrder(), 2);
                if (party->getMemberType() == 0) {
                    playerUnit->setIsLeader(true);
                }
                playerUnit->initializeNpc(unit);
                addBattleUnit(playerUnit);
            }
        }
    }

    std::string handleName = ColosseumBattleEnemyInfo::shared()->getHandleName();
    NpcTeamParse* teamParse = new NpcTeamParse(userTeamInfo);
    setPartyLevel(teamParse->getTeamLevel());
    setPartyName(handleName);
}
void PlayerParty::entryChange()
{
    std::string guestID = UserState::shared()->getReinforcementGuestID();
    m_30->removeAllObjects();
    int count = UserPartyInfoList::shared()->getCount();
    for (int i = 0; i < count; i++) {
        std::string key = CommonUtils::IntToString(i);
        UserPartyInfo* info = UserPartyInfoList::shared()->getObject(i);
        if (info) {
            PlayerUnit* unit = m_158->objectForKey(key);
            if (!unit) {
                unit = new PlayerUnit();
                m_158->setObject(unit, key);
            }
            addBattleUnit(unit);
            setUnitPosition(unit, info->getDispOrder(), 1);
            unit->setIsLeader(false);
            if (info->isLeader())
                unit->setIsLeader(true);
            unit->initialize(info, false);
        }
    }
    std::string key5 = CommonUtils::IntToString(5);
    PlayerUnit* unit = m_158->objectForKey(key5);
    if (!unit) {
        unit = new PlayerUnit();
        m_158->setObject(unit, key5);
    }
    GuestUnitMst* gm = GuestUnitMstList::shared()->getObjectID(guestID);
    UnitMst* um = nullptr;
    if (gm)
        um = UnitMstList::shared()->getObject(gm->getUnitID());
    if (um) {
        setUnitPosition(unit, 5, 1);
        unit->initialize(gm);
        unit->setGuestID(gm->getGuestID());
        unit->setUserUnitID("guest");
        unit->setFriendFLg(true);
        unit->setGuestLeaderSkillID(gm->getLeaderSkillID());
        addBattleUnit(unit);
    } else {
        ReinforcementInfo* ri = ReinforcementInfoList::shared()->getObjectWithUserID(UserState::shared()->getReinforcementUserID(), UserState::shared()->getReinforcementUserDeckNo());
        if (ri) {
            setUnitPosition(unit, 5, 1);
            unit->initializeReinforcement(ri);
            addBattleUnit(unit);
            BattleState::shared()->setReinforcementInfo(ri);
            m_190 = ri;
            ri->retain();
        }
    }
    setPartyPassiveList();
    setUnitPassiveList();
}
class RaidRoomMissionItemInfo { public: std::string getItemID(); };
class RaidRoomMissionItemInfoList { public: static RaidRoomMissionItemInfoList* shared(); int getCount(); RaidRoomMissionItemInfo* getObject(int a0); };
void PlayerParty::updateRaidBuff() {
    for (int i = 0; i < getCount(); ++i) {
        BattleUnit* u = (unsigned long)i < m_30->count() ? reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(i)) : nullptr;
        u->clearRaidBuffList();
    }
    int n = RaidRoomMissionItemInfoList::shared()->getCount();
    if (n != 0) {
        for (int i = 0; i < n; ++i) {
            RaidRoomMissionItemInfo* info = RaidRoomMissionItemInfoList::shared()->getObject(i);
            ItemMst* it = ItemMstList::shared()->getObject(info->getItemID());
            if (it) {
                for (int j = 0; j < getCount(); ++j) {
                    BattleUnit* u = (unsigned long)j < m_30->count() ? reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(j)) : nullptr;
                    u->procItem(it, u, false);
                    u->updateStateIcon();
                }
            }
        }
    } else {
        for (int j = 0; j < getCount(); ++j) {
            reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(j))->updateStateIcon();
        }
    }
}
PlayerUnit* PlayerParty::getPlayerUnit(int a0) { return (PlayerUnit*)m_30->getObjectAtIndex(a0); }
void PlayerParty::sortBattleUnit() {
    (new cocos2d::CCMutableArray<UserUnitInfo*>())->autorelease();
    std::vector<std::pair<double, PlayerUnit*> > units;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = getBattleUnit(i);
        units.push_back(std::make_pair((double)(int)u->getDefaultY(), static_cast<PlayerUnit*>(u)));
    }
    std::sort(units.begin(), units.end());
    m_30->removeAllObjects();
    for (auto it = units.begin(); it != units.end(); ++it) {
        addBattleUnit(it->second);
    }
}
BattleUnit* PlayerParty::getBattlPlayer(int a0) { return BattleParty::getBattleUnit(a0); }
PlayerUnit* PlayerParty::getPlayerSubUnit(int a0) { return (PlayerUnit*)m_38->getObjectAtIndex(a0); }
void PlayerParty::updateChild() {
    if (m_170) {
        if (m_188->isVisible()) {
            if (m_170->isErase() || m_170->isStealth() || (BattleState::shared()->getEnemyParty()->isPartyTaunting() && !m_170->isTaunting())) {
                m_170 = nullptr;
                if (m_188) {
                    m_188->setVisible(false);
                    m_188->stopAllActions();
                    for (unsigned int i = 0; i < m_30->count(); i++) {
                        static_cast<PlayerUnit*>(getBattleUnit(i))->offElemMatchIcon();
                    }
                }
                static_cast<ChallengeArenaBattleManager*>(getBattleManager())->updateEnemyStatus();
            } else if (static_cast<EnemyUnit*>(m_170)->isMyTurn()) {
                if (m_188) {
                    m_188->setVisible(false);
                }
            }
        } else if (isMyTurn()) {
            if (m_188) {
                m_188->setVisible(true);
            }
            if (m_170 == nullptr || m_170->isStealth()) {
                m_170 = nullptr;
                if (m_188) {
                    m_188->setVisible(false);
                    m_188->stopAllActions();
                    for (unsigned int i = 0; i < m_30->count(); i++) {
                        static_cast<PlayerUnit*>(getBattleUnit(i))->offElemMatchIcon();
                    }
                }
                static_cast<ChallengeArenaBattleManager*>(getBattleManager())->updateEnemyStatus();
            } else {
                BattleParty* enemy = BattleState::shared()->getEnemyParty();
                if (!enemy->isPartyTaunting()) {
                    lockOn(m_170);
                } else if (m_170->isTaunting()) {
                    lockOn(m_170);
                } else {
                    m_170 = nullptr;
                    if (m_188) {
                        m_188->setVisible(false);
                        m_188->stopAllActions();
                        for (unsigned int i = 0; i < m_30->count(); i++) {
                            static_cast<PlayerUnit*>(getBattleUnit(i))->offElemMatchIcon();
                        }
                    }
                    static_cast<ChallengeArenaBattleManager*>(getBattleManager())->updateEnemyStatus();
                }
            }
        }
    }
    m_1bc = false;
    if (BattleState::shared()->isPlayRaidMission() && isMyTurn()) {
        if (checkRaidPartyDamage()) {
            return;
        }
        if (BattleState::shared()->getBattleManager()->isTurnInterval()) {
            MissionScene* scene = static_cast<MissionScene*>(getBattleScene());
            if (m_1c0 >= 180 && m_1c0 % 180 == 0) {
                if (BattleState::shared()->isRaidBossBattle()) {
                    setRaidPartyDamage(false);
                    setRaidBossRecover();
                }
                useRaidItem();
                scene->requestRaidUpdateProgress();
                BattleState::shared()->getMissionBattleManager()->updateTalkCnt();
            }
        }
        if (m_1c0 % 30 == 0) {
            updateRaidBuff();
        }
        m_1c0++;
    }
    if (BattleState::shared()->isPlayGuildRaidMission() && isMyTurn()) {
        if (!checkGuildRaidPartyDamage()) {
            m_1c0++;
        }
    }
}
void PlayerParty::lockOff() {
    m_170 = nullptr;
    if (m_188) {
        m_188->setVisible(false);
        reinterpret_cast<cocos2d::CCNode*>(m_188)->stopAllActions();
        for (unsigned int i = 0; i < m_30->count(); ++i) {
            reinterpret_cast<PlayerUnit*>(getBattleUnit(i))->offElemMatchIcon();
        }
    }
}
void PlayerParty::setLockMarkVisible(bool a0) { if (m_188) m_188->setVisible(a0); }
void PlayerParty::lockOn(BattleUnit* u) {
  m_160 = u;
  m_170 = u;
  if (m_188) {
    m_188->setVisible(true);
    m_188->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
    cocos2d::CCPoint pos = u->getTargetCursorDispPos();
    m_188->setPosition(pos.x, pos.y);
    m_188->stopAllActions();
    cocos2d::CCAction* rep = cocos2d::CCRepeatForever::create((cocos2d::CCActionInterval*)cocos2d::CCSequence::create(cocos2d::CCRotateBy::create(2.0f, 180.0f), nullptr));
    m_188->runAction(rep);
    for (unsigned int i = 0; i < m_30->count(); i++) {
      PlayerUnit* p = (PlayerUnit*)getBattleUnit(i);
      p->setElemMatchIcon(m_170->getElement());
    }
  }
}
static inline size_t strLen(const std::string& v)
{
    return v.length();
}
bool PlayerParty::checkRaidPartyDamage()
{
    bool result = false;
    do {
        if (!BattleState::shared()->isRaidBossBattle()) {
            break;
        }
        int left = m_1c8 - 1;
        if (left >= 0) {
            m_1c8 = left;
            break;
        }
        if (RaidBossMemberDamageDispList::shared()->getCount() == 0) {
            if (!setSharingBoss()) {
                break;
            }
            RaidInfo::shared()->setReinComment("buff");
            m_1c8 = 0xf;
            result = true;
            break;
        }
        std::string key = "";
        cocos2d::CCMutableArray<RaidBossMemberDamageDisp*>* list = nullptr;
        if (RaidRoomUserInfoList::shared()->getCount() > 0) {
            for (int i = 1; ; i++) {
            if (m_1c4 >= RaidRoomUserInfoList::shared()->getCount()) {
                m_1c4 = 0;
            }
            key = RaidRoomUserInfoList::shared()->getObject(m_1c4)->getUserID();
            list = static_cast<cocos2d::CCMutableArray<RaidBossMemberDamageDisp*>*>(RaidBossMemberDamageDispList::shared()->getList(key));
            m_1c4++;
            if (list->count() != 0) {
                break;
            }
            if (i >= RaidRoomUserInfoList::shared()->getCount()) {
                    break;
                }
            }
        }
        if (list->count() == 0) {
            break;
        }
        BattleParty* enemy = getBattleManager()->getEnemyParty();
        int hits = 0;
        for (unsigned int j = 0; j < list->count(); j++) {
            RaidBossMemberDamageDisp* member = list->getObjectAtIndex(j);
            BattleUnit* unit = enemy->getBattleUnitWithMonsterID(member->getMonsterID());
            if (unit == nullptr) {
                continue;
            }
            cocos2d::CCRect rect = unit->getEffectDispRect();
            float fx = rect.origin.x + rect.size.width * 0.5f + CommonUtils::getRandom(-8, 8);
            float fy = rect.origin.y + rect.size.height * 0.5f + CommonUtils::getRandom(-8, 8);
            std::string s = CommonUtils::IntToString(50);
            int group = hits * 8;
            GameUtils::playEffectWithGroupID(3, s, rect, group, 0);
            DamageList::shared()->setDamage(8, nullptr, unit, 1, fx, fy, DamageParam::create(member->getDamage()), group | 4, -1);
            hits++;
        }
        if (strLen(RaidInfo::shared()->getReinComment()) == 0) {
            RaidMissionUesrInfo* user = RaidMissionUesrInfoList::shared()->getObjectUserID(key);
            if (user != nullptr) {
                std::string comment = user->getUserName() + ",user";
                RaidInfo::shared()->setReinComment(comment);
            }
        }
        RaidBossMemberDamageDispList::shared()->removeObjects(list);
        m_1c8 = 0xf;
        result = true;
    } while (0);
    return result;
}
void PlayerParty::setRaidPartyDamage(bool flag)
{
    BattleParty* enemy = getBattleManager()->getEnemyParty();
    for (int i = 0; i < RaidMissionUesrInfoList::shared()->getCount(); i++) {
        RaidMissionUesrInfo* info = RaidMissionUesrInfoList::shared()->getObject(i);
        std::string infoUid = info->getUserID();
        if (UserInfo::shared()->getUserID() == infoUid) {
            continue;
        }
        for (int j = 0; j < enemy->getCount(); j++) {
            std::string monsterID = static_cast<MonsterUnit*>(enemy->getBattleUnit(j))->getMonsterID();
            RaidRoomMissionUserPerformanceInfoList* perf = RaidRoomMissionUserPerformanceInfoList::shared();
            int dmg = perf->getBossDamage(infoUid, monsterID, RaidInfo::shared()->getBossEncID());
            if (dmg >= 1) {
                RaidBossMemberDamageLogList::shared()->set(infoUid, monsterID, dmg, flag);
                long long disp = RaidBossMemberDamageLogList::shared()->getDispDamage(infoUid, monsterID);
                if (disp >= 1) {
                    if (getBattleManager()->isStartBattle()) {
                        RaidBossMemberDamageDispList::shared()->add(infoUid, monsterID, disp);
                    }
                }
            }
        }
    }
}
void PlayerParty::setRaidBossRecover()
{
    BattleParty* enemy = getBattleManager()->getEnemyParty();
    int recoverCnt = 0;
    for (int i = 0; i < RaidBattleMonsterGroupInfoList::shared()->getCount(); i++) {
        RaidBattleMonsterGroupInfo* info = RaidBattleMonsterGroupInfoList::shared()->getObject(i);
        int total = info->getTotalRecover();
        if (total < 1)
            continue;
        RaidBossMemberRecoverLogList::shared()->set(info->getMonsterID(), total);
        long long disp = RaidBossMemberRecoverLogList::shared()->getDispRecover(info->getMonsterID());
        if (disp < 1 || !getBattleManager()->isStartBattle())
            continue;
        BattleUnit* unit = enemy->getBattleUnitWithMonsterID(info->getMonsterID());
        cocos2d::CCRect rect = unit->getEffectDispRect();
        float fx = rect.origin.x + rect.size.width * 0.5f + CommonUtils::getRandom(-8, 8);
        float fy = rect.origin.y + rect.size.height * 0.5f + CommonUtils::getRandom(-8, 8);
        std::string s = CommonUtils::IntToString(50);
        int group = recoverCnt * 8;
        GameUtils::playEffectWithGroupID(3, s, rect, group, 0);
        DamageList::shared()->setRecover(9, unit, unit, fx, fy, DamageParam::create(disp), group | 4);
        recoverCnt++;
    }
}
class RaidUseMissionItemInfo { public: std::string getMissionUserItemID(); std::string getItemID(); };
class RaidUseMissionItemInfoList { public: static RaidUseMissionItemInfoList* shared(); int getCount(); RaidUseMissionItemInfo* getObject(int a0); };
class RaidItemUseLogList { public: static RaidItemUseLogList* shared(); bool exists(std::string a0); void add(std::string a0, std::string a1); };
void PlayerParty::useRaidItem() {
    for (int i = 0; i < RaidUseMissionItemInfoList::shared()->getCount(); ++i) {
        RaidUseMissionItemInfo* info = RaidUseMissionItemInfoList::shared()->getObject(i);
        if (!RaidItemUseLogList::shared()->exists(info->getMissionUserItemID())) {
            for (int j = 0; j < getCount(); ++j) {
                BattleUnit* u = getBattleUnit(j);
                ItemMst* it = ItemMstList::shared()->getObject(info->getItemID());
                if (it) u->procItem(it, u);
            }
            RaidItemUseLogList::shared()->add(info->getMissionUserItemID(), info->getItemID());
        }
    }
}
static inline size_t lenOf(const std::string& s) { return s.length(); }
bool PlayerParty::checkGuildRaidPartyDamage()
{
    if (!BattleState::shared()->isGuildRaidBossBattle())
        return false;
    if (RaidBossMemberDamageDispList::shared()->getCount() == 0) {
        if (!setSharingBoss())
            return false;
        GuildRaidInfo::shared()->setReinComment("buff");
        return true;
    }
    std::string userId = "";
    cocos2d::CCMutableArray<RaidBossMemberDamageDisp*>* list = nullptr;
    if (GuildRaidRoomMemberList::shared()->getCount() > 0) {
        for (int i = 1; ; i++) {
            if (m_1c4 >= GuildRaidRoomMemberList::shared()->getCount())
                m_1c4 = 0;
            userId = GuildRaidRoomMemberList::shared()->getObjectAtIndex(m_1c4)->getUserID();
            list = RaidBossMemberDamageDispList::shared()->getList(userId);
            m_1c4++;
            if (list->count() != 0)
                break;
            if (i >= GuildRaidRoomMemberList::shared()->getCount())
                break;
        }
    }
    if (list->count() == 0)
        return false;
    BattleParty* enemy = getBattleManager()->getEnemyParty();
    int hits = 0;
    for (unsigned int j = 0; j < list->count(); j++) {
        RaidBossMemberDamageDisp* d = list->getObjectAtIndex(j);
        BattleUnit* unit = enemy->getBattleUnitWithMonsterID(d->getMonsterID());
        if (unit) {
            cocos2d::CCRect rect = unit->getEffectDispRect();
            float px = rect.origin.x + rect.size.width * 0.5f + CommonUtils::getRandom(-8, 8);
            float py = rect.origin.y + rect.size.height * 0.5f + CommonUtils::getRandom(-8, 8);
            std::string s = CommonUtils::IntToString(50);
            int tag = hits * 8;
            GameUtils::playEffectWithGroupID(3, s, rect, tag, 0);
            DamageList::shared()->setDamage(8, nullptr, unit, 1, px, py,
                DamageParam::create(d->getDamage()), tag | 4, -1);
            hits++;
        }
    }
    size_t n = lenOf(GuildRaidInfo::shared()->getReinComment());
    if (n != 0) {
        RaidBossMemberDamageDispList::shared()->removeObjects(list);
        return true;
    }
    GuildRaidRoomMember* member = GuildRaidRoomMemberList::shared()->getObjectWithUserID(userId);
    GuildMemberInfo* guildMember = GuildUserGuildInfo::shared()->getGuildMemberObjectWithUserID(member->getUserID());
    if (guildMember) {
        std::string name = guildMember->getHandleName() + ",user";
        GuildRaidInfo::shared()->setReinComment(name);
    }
    RaidBossMemberDamageDispList::shared()->removeObjects(list);
    return true;
}
bool PlayerParty::isTouchFlg() { return m_1bc; }
void PlayerParty::touchPlayer(BattleUnit* unit, int v) {
  if (m_1bc) return;
  BattleParty* ep = BattleState::shared()->getEnemyParty();
  if (ep && ep->isDead()) return;
  BattleState::shared()->isRaidBossBattle();
  ((PlayerUnit*)unit)->touch(v);
  m_1bc = true;
}
void PlayerParty::multiTouchPlayer(BattleUnit* unit, int id) {
    BattleParty* enemy = BattleState::shared()->getEnemyParty();
    if (!enemy || !enemy->isErase()) {
        static_cast<PlayerUnit*>(unit)->touch(id);
        m_1bc = true;
    }
}
void PlayerParty::touchPlayerAnime(BattleUnit* unit)
{
    static_cast<PlayerUnit*>(unit)->touchAnime();
}
void PlayerParty::touchMonster(BattleUnit* u) {
    if (u->getHp() >= 1) {
        if (!reinterpret_cast<BattleParty*>(this)->getBattleManager()->isTargetEnable()) return;
        if (reinterpret_cast<BattleParty*>(this)->getBattleManager()->getEnemyParty()->isPartyUnitStealth()) {
            if (u->isStealth()) return;
        }
        if (reinterpret_cast<BattleParty*>(this)->getBattleManager()->getEnemyParty()->isPartyTaunting()) {
            if (!u->isTaunting()) return;
        }
        SoundPlayer::shared()->playLocalSe("bf247_se_town_get.mp3");
        if (m_170 == u) {
            m_170 = nullptr;
            if (m_188) {
                m_188->setVisible(false);
                reinterpret_cast<cocos2d::CCNode*>(m_188)->stopAllActions();
                for (unsigned int i = 0; i < m_30->count(); ++i) {
                    reinterpret_cast<PlayerUnit*>(getBattleUnit(i))->offElemMatchIcon();
                }
            }
        } else {
            lockOn(u);
        }
        BattleUnit* r = static_cast<BattleUnit*>(getTarget(nullptr));
        BattleUnit* old = m_160;
        m_160 = r;
        if (old != r) m_168 = old;
        getBattleManager()->updateEnemyStatus();
    }
}
void PlayerParty::changeNextTarget() {
    BattleUnit* t = getTarget(nullptr);
    BattleUnit* old = m_160;
    m_160 = t;
    if (old != t) {
        m_168 = old;
    }
    static_cast<ChallengeArenaBattleManager*>(getBattleManager())->updateEnemyStatus();
}
void* PlayerParty::getGuestBattlePlayer(std::string id)
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->getGuestID() == id)
            return u;
    }
    return nullptr;
}
bool PlayerParty::isMyTurn()
{
    return BattleState::shared()->isMyTurn(1);
}
bool PlayerParty::isMultiMyTurn() { return 1; }
BattleUnit* PlayerParty::getTarget(BattleUnit* unit)
{
    BattleParty* enemy = BattleState::shared()->getEnemyParty();
    bool taunting = enemy->isPartyTaunting();
    if (m_170 && m_170->isTargetSelect()) {
        if ((taunting ? m_170->isTaunting() && !m_170->isStealth() : !m_170->isStealth()))
            return m_170;
    }
    if (m_160 && m_160->isTargetSelect() && m_160->getHp() >= 1 && m_160->getHp() > m_160->getReserveDamage()) {
        if ((taunting ? m_160->isTaunting() && !m_160->isStealth() : !m_160->isStealth()))
            return m_160;
    }
    cocos2d::CCMutableArray<BattleUnit*>* list = enemy->getBattleUnitList();
    cocos2d::CCMutableArray<BattleUnit*>* a = new cocos2d::CCMutableArray<BattleUnit*>();
    a->autorelease();
    cocos2d::CCMutableArray<BattleUnit*>* b = new cocos2d::CCMutableArray<BattleUnit*>();
    b->autorelease();
    bool raid = false;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnit* u = list->getObjectAtIndex(i);
        if (!u->isTargetSelect())
            continue;
        b->addObject(u);
        if (u->getHp() >= 1 && u->getHp() > u->getReserveDamage()) {
            if (!u->isStealth()) {
                if (!taunting || u->isTaunting())
                    a->addObject(u);
            }
        } else {
            if (BattleState::shared()->isRaidBossBattle())
                raid |= u->isRaidBossBodyMain();
            else if (u->isPartsEnemy())
                raid |= u->isBodyMain();
        }
    }
    if (raid)
        a->removeAllObjects();
    if (b->count() != 0) {
        if (m_170) {
            if (a->count() != 0)
                lockOn(a->getObjectAtIndex(0));
            return nullptr;
        }
        if (a->count() != 0) {
            BattleUnit* f = a->getObjectAtIndex(0);
            m_160 = f;
            return f;
        }
        for (unsigned int i = 0; i < b->count(); i++) {
            BattleUnit* x = b->getObjectAtIndex(i);
            if (!x)
                continue;
            if (unit) {
                if (unit->getActionType() == 1 || unit->getActionType() == 0x3e9) {
                    if (enemy->isPartyUnitStealth()) {
                        if (unit->isSkillTargetAllOrRandom(unit->getSelectSkill(), false))
                            return x;
                        continue;
                    }
                    return b->getObjectAtIndex(GameUtils::getBattleRandom(0, b->count() - 1));
                } else if (unit->getActionType() == 5) {
                    return x;
                }
            }
            if (x->isStealth())
                continue;
            if (taunting && !x->isTaunting())
                continue;
            return x;
        }
    } else {
    m_170 = nullptr;
    if (m_188) {
        m_188->setVisible(false);
        m_188->stopAllActions();
        for (unsigned int i = 0; i < m_30->count(); i++) {
            static_cast<PlayerUnit*>(getBattleUnit(i))->offElemMatchIcon();
        }
    }
    }
    return nullptr;
}
BattleUnit* PlayerParty::getHpDispEnemyUnit() {
  if (m_170 && m_170->isTargetSelect()) {
    m_1a8 = m_170;
    return m_1a8;
  }
  if (m_1a8 && m_1a8->getHp() > 0) return m_1a8;
  if (m_160 && m_160->getHp() > 0) m_1a8 = m_160;
  return m_1a8;
}
void PlayerParty::initTurnChild()
{
    BattleParty* enemy = BattleState::shared()->getEnemyParty();
    for (int i = 0; i < enemy->getCount(); i++) {
        BattleTreasure* t = enemy->getBattleUnit(i)->getBattleTreasure();
        if (t)
            t->judgeDrop();
    }
    m_1b0 = 0;
    BattleLog::shared()->setTurnSparkCnt(0);
    BattleLog::shared()->setTurnDamage(0);
    BattleLog::shared()->setTurnSparkUpDamage(0);
    BattleLog::shared()->setTurnStrongElemDamage(0);
    if (isEscape())
        m_1be = true;
    if (BattleState::shared()->isPlayRaidMission()) {
        if (BattleState::shared()->isRaidBossBattle()) {
            setRaidPartyDamage(false);
            setRaidBossRecover();
        }
        useRaidItem();
        updateRaidBuff();
        BattleState::shared()->getMissionBattleManager()->updateTalkCnt();
    }
    if (BattleState::shared()->isPlayGuildRaidMission())
        BattleState::shared()->getMissionBattleManager()->updateTalkCnt();
    if (BattleState::shared()->isPlayNewTrial())
        BattleState::shared()->getMissionBattleManager()->setChangeUnitFlg(false);
    m_1c0 = 0;
}
bool PlayerParty::setSharingBoss()
{
    BattleParty* enemy = getBattleManager()->getEnemyParty();
    if (!enemy)
        return false;

    int ret = 0;
    int count = RaidMissionBossBuffInfoList::shared()->getCount();
    if (count != 0) {
        ret = 0;
        for (int i = 0; i < count; i++) {
            RaidMissionBossBuffInfo* info = RaidMissionBossBuffInfoList::shared()->getObject(i);
            if (!info)
                continue;
            std::string monsterID = info->getMonsterID();
            BattleUnit* unit = enemy->getBattleUnitWithMonsterID(monsterID);
            if (unit) {
                int buffID = info->getBuffID();
                int evaluate = info->getEvaluate();
                int ubb = info->getUbbFlg();
                int dbb = info->getDbbFlg();
                std::vector<std::string> parts = CommonUtils::split(info->getParam(), "%");
                if (parts.size() >= 5) {
                    int p0 = CommonUtils::StrToInt(parts[0]);
                    int p1 = CommonUtils::StrToInt(parts[1]);
                    int p3 = CommonUtils::StrToInt(parts[3]);
                    int p4 = CommonUtils::StrToInt(parts[4]);
                    int r = unit->setSharingBossBuff(buffID, p0, p1, parts[2], p3, p4, ubb != 0, evaluate, dbb != 0);
                    if (r & 1)
                        ret = 1;
                }
            }
        }
        RaidMissionBossBuffInfoList::shared()->removeAllObjects();
    }

    int statusCount = RaidMissionBossStatusInfoList::shared()->getCount();
    if (statusCount != 0) {
        for (int i = 0; i < statusCount; i++) {
            RaidMissionBossStatusInfo* info = RaidMissionBossStatusInfoList::shared()->getObject(i);
            if (!info)
                continue;
            std::string monsterID = info->getMonsterID();
            BattleUnit* unit = enemy->getBattleUnitWithMonsterID(monsterID);
            if (unit) {
                int status = info->getStatus();
                int evaluate = info->getEvaluate();
                std::vector<std::string> parts = CommonUtils::split(info->getParam(), ",");
                if (parts.size() != 0) {
                    int r = unit->setSharingBossStatus(status, evaluate, CommonUtils::StrToInt(parts[0]));
                    if (r & 1)
                        ret = 1;
                }
            }
        }
        RaidMissionBossStatusInfoList::shared()->removeAllObjects();
    }
    return ret & 1;
}
void PlayerParty::setGuildRaidPartyDamage(bool flag)
{
    BattleParty* enemy = getBattleManager()->getEnemyParty();
    for (int i = 0; i < GuildRaidRoomMemberList::shared()->getCount(); i++) {
        GuildRaidRoomMember* member = GuildRaidRoomMemberList::shared()->getObjectAtIndex(i);
        std::string memberId = member->getUserID();
        if (UserInfo::shared()->getUserID() == memberId) {
            continue;
        }
        for (int j = 0; j < enemy->getCount(); j++) {
            std::string monsterId = static_cast<MonsterUnit*>(enemy->getBattleUnit(j))->getMonsterID();
            RaidRoomMissionUserPerformanceInfoList* perf = RaidRoomMissionUserPerformanceInfoList::shared();
            int dmg = perf->getBossDamage(memberId, monsterId, GuildRaidInfo::shared()->getBossEncID());
            RaidRoomMissionUserPerformanceInfoList::shared()->removeObject(memberId, monsterId, GuildRaidInfo::shared()->getBossEncID());
            if (dmg >= 1) {
                RaidBossMemberDamageLogList::shared()->set(memberId, monsterId, dmg, flag);
                long long disp = RaidBossMemberDamageLogList::shared()->getDispDamage(memberId, monsterId);
                if (disp >= 1) {
                    if (getBattleManager()->isStartBattle()) {
                        RaidBossMemberDamageDispList::shared()->add(memberId, monsterId, disp);
                    }
                }
            }
        }
    }
}
static inline cocos2d::CCMutableArray<BattleUnit*>* myUnits(PlayerParty* p) {
  return (cocos2d::CCMutableArray<BattleUnit*>*)p->getMyUnitList();
}
void PlayerParty::exitTurnChild() {
  if (m_188) m_188->setVisible(false);
  BattleLog::shared()->setMaxTurnBattleCrystalNum(getTurnBattleCrystalNum());
  BattleLog::shared()->setMaxTurnHeartCrystalNum(getTurnHeartCrystalNum());
  BattleLog::shared()->setMaxTurnOverKill(getTurnOverKill());
  BattleLog::shared()->setMaxTurnCriticalCnt(getTurnCritical());
  for (unsigned int i = 0; i < myUnits(this)->count(); i++) {
    BattleUnit* u = myUnits(this)->getObjectAtIndex(i);
    if (u == nullptr) continue;
    if (u->isSummonerFlg()) {
      if (u->isFriend() || u->isGuest() || u->getIsReinforcement()) continue;
      BattleLog::shared()->setSummonerOneAttackDamage((long long)myUnits(this)->getObjectAtIndex(i)->getDamageCnt());
    } else {
      BattleLog::shared()->setOneAttackDamage((long long)myUnits(this)->getObjectAtIndex(i)->getDamageCnt());
    }
  }
  if (BattleState::shared()->isPlayGuildRaidMission()) {
    if (BattleState::shared()->isGuildRaidBossBattle()) updateGuildPusherData();
    MissionBattleManager* mm = BattleState::shared()->getMissionBattleManager();
    mm->updateTalkCnt();
    mm->disableEscapeButton();
  }
}
void PlayerParty::updateGuildPusherData()
{
    {
        std::string csv = RaidBossDamageLogList::shared()->getGuildCsv();
        if (!csv.empty()) {
            RaidMissionClientEventList::shared()->addBossDamage(csv);
        }
        RaidBossDamageLogList::shared()->removeAllObjects();
    }
    {
        std::string csv = BattleUseItemLogList::shared()->getCsv();
        if (!csv.empty()) {
            RaidMissionClientEventList::shared()->addUseItem(csv);
        }
        BattleUseItemLogList::shared()->removeAllObjects();
    }
    {
        std::string csv = RaidBossRecoverLogList::shared()->getCsv();
        if (!csv.empty()) {
            RaidMissionClientEventList::shared()->addBossRecover(csv);
        }
        RaidBossRecoverLogList::shared()->removeAllObjects();
    }

    BattleParty* enemy = BattleState::shared()->getEnemyParty();
    if (enemy) {
        for (int i = 0; i < enemy->getCount(); i++) {
            BattleUnit* unit = enemy->getBattleUnit(i);
            if (!unit)
                continue;
            if (!unit->isRaidBoss())
                continue;
            std::vector<std::string> buffs = unit->getRaidSharingBuffList();
            for (std::size_t j = 0; buffs.size() > j; j++) {
                std::vector<std::string> parts = CommonUtils::split(buffs[j], "@");
                if (parts.size() >= 2) {
                    if (parts[0] == "buff") {
                        RaidMissionClientEventList::shared()->addSharingBossBuff(parts[1]);
                    }
                    if (parts[0] == "status") {
                        RaidMissionClientEventList::shared()->addSharingBossStatus(parts[1]);
                    }
                }
            }
        }
        enemy->raidSharingBuffListClear();
    }

    static_cast<MissionScene*>(getBattleScene())->requestGuildRaidUpdateProgress();
    setGuildRaidPartyDamage(false);
    setRaidBossRecover();
}
void* PlayerParty::getMyUnitList()
{
    return BattleState::shared()->getPlayerParty()->getBattleUnitList();
}
void* PlayerParty::getOtherUnitList()
{
    return BattleState::shared()->getEnemyParty()->getBattleUnitList();
}
bool PlayerParty::isTargetChange() {
  for (unsigned int i = 0; i < m_30->count(); i++) {
    BattleUnit* u = (BattleUnit*)m_30->getObjectAtIndex(i);
    if (u->isAction()) return false;
  }
  return true;
}
void PlayerParty::initBattle() {
    m_1bd = false;
    m_1be = false;
    m_1b0 = SafeInt(0);
    BattleParty::initBattle();
    m_170 = nullptr;
    if (m_188) {
        m_188->setVisible(false);
        m_188->stopAllActions();
        for (unsigned int i = 0; i < m_30->count(); i++) {
            static_cast<PlayerUnit*>(getBattleUnit(i))->offElemMatchIcon();
        }
    }
    m_1c8 = 0;
    m_1c4 = 0;
    if (BattleState::shared()->isPlayRaidMission()) {
        setRaidPartyDamage(true);
    }
    if (BattleState::shared()->isPlayGuildRaidMission()) {
        setGuildRaidPartyDamage(true);
    }
}
void PlayerParty::exitBattle()
{
    BattleParty::exitBattle();
    m_160 = nullptr;
    m_170 = nullptr;
    m_1a8 = nullptr;
}
void PlayerParty::updateUnitFrame()
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        PlayerUnit* u = (PlayerUnit*)m_30->getObjectAtIndex(i);
        u->updateUnitFrame();
        if (m_188 != nullptr && m_170 != nullptr)
            u->setElemMatchIcon(m_170->getElement());
    }
}
void PlayerParty::updateSubUnitFrame()
{
    for (unsigned int i = 0; i < m_38->count(); i++) {
        PlayerUnit* u = (PlayerUnit*)m_38->getObjectAtIndex(i);
        u->updateUnitFrame();
        if (m_188 != nullptr && m_170 != nullptr)
            u->setElemMatchIcon(m_170->getElement());
    }
}
void PlayerParty::updateItemFrame()
{
    if (BattleState::shared()->getBattleManager()->isArena()) return;
    MissionBattleManager* m = BattleState::shared()->getMissionBattleManager();
    if (m) m->updateItemArea();
}
void PlayerParty::incBattleCrystal(int n) {
    int v = m_178.get() + n;
    m_178.m_val = v;
    m_178.m_key = SafeInt::random();
    m_178.m_enc = v ^ m_178.m_key;
}
int PlayerParty::getBattleCrystal() { return m_178.get(); }
bool PlayerParty::isReady() { return 1; }
void PlayerParty::exitMission() {
    for (unsigned int i = 0; i < m_30->count(); ++i) {
        static_cast<PlayerUnit*>(m_30->getObjectAtIndex(i))->ArenaUnit::offSkillLight();
    }
}
void* PlayerParty::getReinforcementUnit() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = (BattleUnit*)m_30->getObjectAtIndex(i);
        if (u->getIsReinforcement()) {
            return u;
        }
    }
    return nullptr;
}
void PlayerParty::setLockTarget(BattleUnit* a0) { m_170 = a0; }
BattleUnit* PlayerParty::getLockTarget() { return m_170; }
void* PlayerParty::getLockMark() { return m_188; }
void PlayerParty::setLockMark(GameSprite* a0) { m_188 = a0; }
void PlayerParty::continueRevive()
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        PlayerUnit* u = (PlayerUnit*)m_30->getObjectAtIndex(i);
        u->continueRevive();
    }
}
void PlayerParty::revive()
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        u->revive();
    }
}
void PlayerParty::setTouchNaviVisible(bool v) {
  for (unsigned int i = 0; i < m_30->count(); i++) {
    BattleUnit* u = (BattleUnit*)m_30->getObjectAtIndex(i);
    ((cocos2d::CCNode*)u->getTouchNaviAnime())->setVisible(v);
  }
}
void PlayerParty::setSubUnitTouchNaviVisible(bool visible) {
    for (unsigned int i = 0; i < ((cocos2d::CCMutableArray<BattleUnit*>*)getReserveBattleUnitList())->count(); i++) {
        BattleUnit* u = ((cocos2d::CCMutableArray<BattleUnit*>*)getReserveBattleUnitList())->getObjectAtIndex(i);
        if (u && u->getTouchNaviAnime()) {
            ((cocos2d::CCNode*)u->getTouchNaviAnime())->setVisible(visible);
        }
    }
}
void PlayerParty::touchNaviGuestOFf() {
    for (unsigned int i = 0; i < m_30->count(); ++i) {
        BattleUnit* u = reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(i));
        if (u && u->getGuestID().length() > 0) u->getTouchNaviAnime()->setVisible(false);
    }
}
bool PlayerParty::isPlayer() { return 1; }
ReinforcementInfo* PlayerParty::getReinforcementInfo() { return m_190; }
SummonerReinforcementInfo* PlayerParty::getSummonerReinforcementInfo() { return m_198; }
void PlayerParty::setFocusTarget(BattleUnit* a0) { m_160 = a0; }
BattleUnit* PlayerParty::getFocusTarget() { return m_160; }
void PlayerParty::sparkLog()
{
    int n = m_1b0.get() + 1;
    m_1b0.set(n);
    BattleLog::shared()->incSparkCnt(1);
    BattleLog::shared()->setTurnSparkCnt(m_1b0.get());
    BattleLog::shared()->setMaxTurnSparkCnt(m_1b0.get());
    if (BattleState::shared()->isPlayChallengeMission()) {
        ChallengeBattleResultList::shared()->incSparkCnt(BattleState::shared()->getBattleOrder(), 1);
    }
}
void PlayerParty::damageLog()
{
    BattleLog::shared()->setMaxTurnDamage(m_48);
}
void* PlayerParty::getReserveBattleUnitWithUserUnitID(std::string id)
{
    for (unsigned int i = 0; i < m_38->count(); i++) {
        BattleUnit* u = m_38->getObjectAtIndex(i);
        if (u->getUserUnitID() == id)
            return u;
    }
    return nullptr;
}
BattleUnit* PlayerParty::getBattleFriendUnit() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isFriend()) {
            return u;
        }
    }
    return nullptr;
}
void PlayerParty::setEscapeFlg(bool a0) { m_1bd = a0; }
void PlayerParty::setEscapeExecFlg(bool a0) { m_1be = a0; }
bool PlayerParty::isEscape() {
    if (BattleState::shared()->isPlayRaidMission() || BattleState::shared()->isPlayGuildRaidMission()) {
        return m_1bd != 0;
    }
    return false;
}
bool PlayerParty::isEscapeExec()
{
    if (isEscape()) return m_1be != 0;
    return false;
}
bool PlayerParty::isOverDriveReady() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->getActionType() == 5) return true;
    }
    for (unsigned int i = 0; i < m_38->count(); i++) {
        BattleUnit* u = m_38->getObjectAtIndex(i);
        if (u->getActionType() == 5) return true;
    }
    return false;
}
bool PlayerParty::multiIsOverDriveReady(std::string id)
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u == nullptr)
            continue;
        bool same = u->getUserDisID() == id;
        if (same && u->getActionType() == 5)
            return true;
    }
    return false;
}
int PlayerParty::getBadStateCount() {
    int n = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u) {
            n += u->getBadStateCount();
        }
    }
    return n;
}
void* PlayerParty::getNewTrialUnitList()
{
    cocos2d::CCArray* list = new cocos2d::CCArray();
    list->autorelease();
    for (int i = 0; i < getCount(); i++) list->addObject(getBattleUnit(i));
    for (int i = 0; i < getReserveUnitCount(); i++) list->addObject(getReserveBattleUnit(i));
    return list;
}
void* PlayerParty::getNewTrialReserveList() {
    cocos2d::CCArray* ret = new cocos2d::CCArray();
    ret->autorelease();
    std::vector<std::pair<int, PlayerUnit*> > list;
    for (int i = 0; i < getReserveUnitCount(); i++) {
        BattleUnit* u = getReserveBattleUnit(i);
        int pos = u->getPartyPosition();
        list.emplace_back(pos, static_cast<PlayerUnit*>(u));
    }
    std::sort(list.begin(), list.end());
    for (std::pair<int, PlayerUnit*>& p : list) {
        ret->addObject(p.second);
    }
    return ret;
}
bool PlayerParty::isReserve(PlayerUnit* unit) {
    return m_38->containsObject((BattleUnit*)unit);
}
bool PlayerParty::isReserveStatusDisp() { return m_1cd; }
void PlayerParty::activateDbbAnimation()
{
    DbbMst* dbb = DbbMstList::shared()->getDbbMstById(m_1e8);
    bool sheet = !dbb->getDbbCgg().empty() && !dbb->getDbbCgs().empty() && !dbb->getDbbAnimeSpriteSheet().empty();
    if (sheet) {
        cocos2d::CCTexture2D* tex = CommonUtils::getTextureForLocal(dbb->getDbbAnimeSpriteSheet());
        EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(dbb->getDbbCgg()));
        EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(dbb->getDbbCgs()));
        EdgeAnime* anime = new EdgeAnime();
        m_1d8 = anime;
        anime->init(2, tex, cgg, true);
        m_1d8->addCgs(1, cgs, 1);
        UserInfo::shared()->isTutoPlaying();
        m_1d8->setPosition(206.0f, 163.0f);
        m_1d8->setScale(UserState::shared()->getUnitScale());
        m_1d8->setZorder(3200);
        EdgeAnimeList::shared()->addAnime(m_1d8);
    } else {
        {
            UnitMst* unit = UnitMstList::shared()->getObject(dbb->getUnit1Id());
            m_1d8 = new EdgeAnime();
            std::string sam = GameUtils::getUnitAnmSAM(unit->getUnitID());
            if (CommonUtils::existsLocalFile(sam)) {
                std::string local = CommonUtils::getLocalPath(sam);
                m_1d8->initSam(2, local, 0);
                m_1d8->addCgs(4, 1, -1);
                m_1d8->changeLayer(2);
                m_1d8->setActiveCgs(4);
            } else {
                cocos2d::CCTexture2D* tex = CommonUtils::getTextureForLocal(GameUtils::getUnitAnmImage(unit->getUnitID()));
                EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath(unit->getAnmCgg()));
                UnitCgsMst* cgsMst = UnitCgsMstList::shared()->getObject(unit->getUnitID(), 4);
                EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getLocalPath(cgsMst->getAnmCgs()));
                m_1d8->init(2, tex, cgg, true);
                m_1d8->addCgs(4, cgs, 1);
            }
            UserInfo::shared()->isTutoPlaying();
            m_1d8->setPosition(206.0f, 113.0f);
            m_1d8->setScale(UserState::shared()->getUnitScale());
            m_1d8->setZorder(3200);
            EdgeAnimeList::shared()->addAnime(m_1d8);
        }
        {
            UnitMst* unit = UnitMstList::shared()->getObject(dbb->getUnit2Id());
            m_1e0 = new EdgeAnime();
            std::string sam = GameUtils::getUnitAnmSAM(unit->getUnitID());
            if (CommonUtils::existsLocalFile(sam)) {
                std::string local = CommonUtils::getLocalPath(sam);
                m_1e0->initSam(2, local, 0);
                m_1e0->addCgs(4, 1, -1);
                m_1e0->changeLayer(2);
                m_1e0->setActiveCgs(4);
            } else {
                cocos2d::CCTexture2D* tex = CommonUtils::getTextureForLocal(GameUtils::getUnitAnmImage(unit->getUnitID()));
                EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath(unit->getAnmCgg()));
                UnitCgsMst* cgsMst = UnitCgsMstList::shared()->getObject(unit->getUnitID(), 4);
                EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getLocalPath(cgsMst->getAnmCgs()));
                m_1e0->init(2, tex, cgg, true);
                m_1e0->addCgs(4, cgs, 1);
            }
            UserInfo::shared()->isTutoPlaying();
            m_1e0->setPosition(206.0f, 178.0f);
            m_1e0->setScale(UserState::shared()->getUnitScale());
            m_1e0->setZorder(3200);
            EdgeAnimeList::shared()->addAnime(m_1e0);
        }
    }
}
void PlayerParty::deactivateDbbAnimationStart()
{
    cocos2d::CCFiniteTimeAction* fade = cocos2d::CCFadeOut::create(0.2f);
    cocos2d::CCFiniteTimeAction* call = cocos2d::CCCallFunc::create(this, (cocos2d::SEL_CallFunc)&PlayerParty::deactivateDbbAnimationFinish);
    cocos2d::CCFiniteTimeAction* spawn = cocos2d::CCSpawn::create(fade, NULL);
    cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(spawn, call, NULL);
    m_1d8->runEdgeAction(seq, false);
    if (m_1e0) {
        fade = cocos2d::CCFadeOut::create(0.2f);
        call = cocos2d::CCCallFunc::create(this, (cocos2d::SEL_CallFunc)&PlayerParty::deactivateDbbAnimationFinish);
        spawn = cocos2d::CCSpawn::create(fade, NULL);
        seq = cocos2d::CCSequence::create(spawn, call, NULL);
        m_1e0->runEdgeAction(seq, false);
    }
}
void PlayerParty::deactivateDbbAnimationFinish() {
    if (m_1d8) {
        EdgeAnimeList::shared()->removeAnime(m_1d8);
        m_1d8 = nullptr;
    }
    if (m_1e0) {
        EdgeAnimeList::shared()->removeAnime(m_1e0);
        m_1e0 = nullptr;
    }
    if (m_1d8 == nullptr) {
        for (unsigned int i = 0; i < m_30->count(); i++) {
            BattleUnit* u = m_30->getObjectAtIndex(i);
            if (u) {
                u->setStateIconVisibilityOn();
                u->battleFadeInForDbb();
            }
        }
    }
}
bool PlayerParty::isDbbAnimationEnd() {
  bool r = true;
  if (m_1d8) r = m_1d8->isEnd();
  if (m_1e0) r &= m_1e0->isEnd();
  m_200 = !r;
  return r;
}
bool PlayerParty::isDbbSequenceComplete() {
    bool done = true;
    if (m_1d8) {
        done = m_1d8->isEnd();
    }
    if (m_1e0) {
        done &= m_1e0->isEnd();
    }
    m_200 = !done;
    if (m_1d0) {
        if (m_1d0->getActionType() == 0x3e9) {
            done = false;
        }
    }
    return done;
}
void PlayerParty::chargingDbbActivation(BattleUnit* unit) {
    if (m_200) return;
    if (!unit->isPlayerUnit()) return;
    if (unit->getActionType() != 1001) return;
    activateDbbAnimation();
    m_200 = true;
}
void PlayerParty::selectDbbUnit(BattleUnit* a0) { m_1d0 = a0; }
void PlayerParty::clearSelectDbbUnit() { m_1d0 = 0; }
void* PlayerParty::getSelectedDbbUnit() { return m_1d0; }
std::string PlayerParty::getActivatedDbbId() { return m_1e8; }
void PlayerParty::setActivatedDbbId(std::string a0) { m_1e8 = a0; }
