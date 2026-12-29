// BattleParty: functions in the order of the library
#include "BattleParty.hpp"
#include "ArenaBattleLog.hpp"
#include "BattleItemList.hpp"
#include "BattleLog.hpp"
#include "BattleManager.hpp"
#include "BattlePartyPassiveList.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitBuff.hpp"
#include "BattleUnitBuffList.hpp"
#include "BattleUnitLeaderSkill.hpp"
#include "ChallengeBattleResultList.hpp"
#include "ColosseumBattleEnemyInfo.hpp"
#include "ColosseumBattlePartyInfo.hpp"
#include "ColosseumCommonInfo.hpp"
#include "ColosseumSupportMst.hpp"
#include "ColosseumSupportMstList.hpp"
#include "CommonUtils.hpp"
#include "DamageLogList.hpp"
#include "DefineMst.hpp"
#include "EdgeAnime.hpp"
#include "ExtraPassiveSkillMst.hpp"
#include "ExtraPassiveSkillMstList.hpp"
#include "FGPlusBattleInfo.hpp"
#include "FieldUnit.hpp"
#include "FrontierBattleInfo.hpp"
#include "FrontierSupportMst.hpp"
#include "FrontierSupportMstList.hpp"
#include "GameLayer.hpp"
#include "GameUtils.hpp"
#include "GuildExtraSkillMst.hpp"
#include "GuildLeaderSkillMst.hpp"
#include "GuildLeaderSkillMstList.hpp"
#include "GuildRaidInfo.hpp"
#include "GuildRaidOutpostBuffMst.hpp"
#include "GuildUtils.hpp"
#include "ItemMst.hpp"
#include "ItemMstList.hpp"
#include "LeaderSkillMst.hpp"
#include "LeaderSkillMstList.hpp"
#include "MissionMst.hpp"
#include "MissionMstList.hpp"
#include "MonsterUnit.hpp"
#include "PlayerUnit.hpp"
#include "SafeInt.hpp"
#include "SoundPlayer.hpp"
#include "TrialMissionMst.hpp"
#include "TrialMissionMstList.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UserArenaRuleInfo.hpp"
#include "UserInfo.hpp"
#include "UserState.hpp"
#include <algorithm>
#include <cstring>
#include <stdlib.h>
#include <string.h>
using namespace cocos2d;

int BattleParty::getOverDriveGageLimit() const { return m_f0; }
void BattleParty::setOverDriveGageLimit(int a0) { m_f0 = a0; }
int BattleParty::getOverDriveGage() const { return m_f4; }
void BattleParty::setOverDriveGage(int a0) { m_f4 = a0; }
void* BattleParty::getLeaderSkillList() const { return m_f8; }
void BattleParty::setLeaderSkillList(cocos2d::CCMutableArray<BattleUnitLeaderSkill*>* list)
{
    m_f8 = list;
}
int BattleParty::getDeckNum() const { return m_100; }
void BattleParty::setDeckNum(int a0) { m_100 = a0; }
bool BattleParty::getStartPassiveEnable() const { return m_104; }
void BattleParty::setStartPassiveEnable(bool a0) { m_104 = a0; }
extern bool FUNC_UNIT_VIRTUALLY;
struct Z16 { char b[16]; };
BattleParty::BattleParty() {
    m_30 = new cocos2d::CCMutableArray<BattleUnit*>();
    m_38 = new cocos2d::CCMutableArray<BattleUnit*>();
    m_114 = 1.0f;
    m_40 = new BattlePartyPassiveList();
    m_108 = SafeInt(0);
    m_118 = SafeInt(0);
    m_124 = SafeInt(0);
    m_100 = 0;
    m_130 = false;
    m_f4 = 0;
    *(Z16*)((char*)this + 0x90) = Z16();
    m_a0 = 0;
    m_f0 = DefineMst::shared()->getDefaultOverDriveGageLimit();
    m_f8 = new cocos2d::CCMutableArray<BattleUnitLeaderSkill*>();
    if (FUNC_UNIT_VIRTUALLY) {
        memset(m_a4, 0, 30);  // m_a4 and m_bc
        memset(m_c4, 0, 30);  // m_c4 and m_dc
    }
    m_e8 = 0;
    m_ec = 0;
    m_104 = true;
    m_138 = nullptr;
    m_140 = 0;
    m_144 = 0;
    m_148 = 0;
    m_14c = 0;
    m_150 = 0;
    m_154 = 0;
}
void BattleParty::feElementBonusInit() {
    for (int i = 0; i < 6; i++) {
        m_a4[i] = 0;
        m_bc[i] = false;
    }
    for (int i = 0; i < 6; i++) {
        m_c4[i] = 0;
        m_dc[i] = false;
    }
}
BattleParty::~BattleParty() {
    m_30->removeAllObjects();
    m_30->release();
    if (m_38 != nullptr) {
        m_38->removeAllObjects();
        m_38->release();
    }
    ((cocos2d::CCObject*)m_40)->release();
    ((cocos2d::CCObject*)m_f8)->release();
}
cocos2d::CCMutableArray<BattleUnit*>* BattleParty::getBattleUnitList() { return m_30; }
void* BattleParty::getReserveBattleUnitList() { return m_38; }
BattleUnit* BattleParty::getBattleUnit(int a0) { return m_30->getObjectAtIndex(a0); }
BattleUnit* BattleParty::getBattleUnitWithPosition(int pos) {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->getPartyPosition() == pos) return u;
    }
    return nullptr;
}
void* BattleParty::getBattleUnitWithUnitID(std::string unitID) {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->getUnitID() == unitID) {
            return u;
        }
    }
    return nullptr;
}
BattleUnit* BattleParty::getBattleUnitWithMonsterID(std::string id)
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (((MonsterUnit*)u)->getMonsterID() == id)
            return (BattleUnit*)u;
    }
    return nullptr;
}
void* BattleParty::getBattleUnitWithMonsterID(std::string id, float x, float y) {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        MonsterUnit* m = (MonsterUnit*)m_30->getObjectAtIndex(i);
        if (m->getMonsterID() == id && m->getDefaultX() == x && m->getDefaultY() == y) return m;
    }
    return nullptr;
}
void* BattleParty::getBattleUnitWithGroupOrder(int order) {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        MonsterUnit* u = (MonsterUnit*)m_30->getObjectAtIndex(i);
        if (u->getGroupOrder() == order) return u;
    }
    return nullptr;
}
void* BattleParty::getBattleUnitWithMonsterIDRev(std::string a0) {
    for (int i = m_30->count() - 1; i >= 0; --i) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (static_cast<MonsterUnit*>(u)->getMonsterID() == a0) return u;
    }
    return nullptr;
}
BattleUnit* BattleParty::getBattleUserUnitDisID(std::string disID) {
    bool player = isPlayer();
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (!u) continue;
        bool same = false;
        if (player) same = u->getUserUnitDisID() == disID;
        else same = u->getMonsterDisID() == disID;
        if (same) return u;
    }
    return nullptr;
}
void* BattleParty::getBattleUserDisUnitTop(std::string id) {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        FieldUnit* u = static_cast<FieldUnit*>(m_30->getObjectAtIndex(i));
        if (u) {
            bool same = u->getUserDisID() == id;
            if (same) return u;
        }
    }
    return nullptr;
}
void* BattleParty::getBattleUserDisUserUnitID(std::string disID, std::string unitID)
{
    for (unsigned int i = 0; i < ((cocos2d::CCMutableArray<BattleUnit*>*)m_30)->count(); i++) {
        BattleUnit* unit = ((cocos2d::CCMutableArray<BattleUnit*>*)m_30)->getObjectAtIndex(i);
        if (!unit) continue;
        bool same = unit->getUserDisID() == disID && unit->getUserUnitID() == unitID;
        if (same) return unit;
    }
    return nullptr;
}
BattleUnit* BattleParty::getReserveBattleUnit(int a0) { return m_38->getObjectAtIndex(a0); }
BattleUnit* BattleParty::getReserveBattleUnitWithPosition(int pos) {
    for (unsigned int i = 0; i < m_38->count(); i++) {
        BattleUnit* u = m_38->getObjectAtIndex(i);
        if (u->getPartyPosition() == pos) return u;
    }
    return nullptr;
}
BattleUnit* BattleParty::getBattleUnitWithfieldAI(std::string name)
{
    if (m_30 == nullptr) return nullptr;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u == nullptr) continue;
        if (static_cast<FieldUnit*>(u)->getFieldAI() == name) return u;
    }
    return nullptr;
}
BattleUnit* BattleParty::getBattleUnitWithfieldAIRev(std::string name) {
    if (m_30 == nullptr) return nullptr;
    for (int i = m_30->count() - 1; i >= 0; i--) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u == nullptr) continue;
        if (static_cast<FieldUnit*>(u)->getFieldAI() == name) return u;
    }
    return nullptr;
}
void* BattleParty::getBattleUnitWithfieldAIIndex(int i) {
    if (m_30 != nullptr) {
        if ((unsigned int)i < m_30->count()) {
            BattleUnit* u = m_30->getObjectAtIndex(i);
            if (u) return u;
        }
    }
    return nullptr;
}
int BattleParty::getCount() { return m_30->count(); }
int BattleParty::getReserveUnitCount() { return m_38->count(); }
void BattleParty::update() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        FieldUnit* u = static_cast<FieldUnit*>(m_30->getObjectAtIndex(i));
        u->update();
    }
    updateChild();
}
void BattleParty::updateFieldAI()
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u == nullptr) continue;
        if (static_cast<FieldUnit*>(u)->isEffective()) u->BattleUnit::updateFieldAI();
    }
    updateChild();
}
void BattleParty::initTurn() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        u->initTurn();
    }
    int v = m_108.get() + 1;
    m_108.m_val = v;
    m_108.m_key = SafeInt::random();
    m_108.m_enc = v ^ m_108.m_key;
    int seed = BattleState::shared()->getRandomSeed();
    seed = BattleState::shared()->getBattleOrder() * 10000 + seed;
    seed = seed + BattleState::shared()->getBattleManager()->getTurnCnt();
    GameUtils::initBattleRandom(seed);
    m_48 = 0;
    m_124 = SafeInt(0);
    initTurnChild();
    m_a0 = 0;
    m_148 = 0;
    m_14c = 0;
    m_144 = 0;
}
void BattleParty::initTurnCritical() { m_a0 = 0; }
void BattleParty::exitTurn()
{
    BattleParty* party = (BattleState::shared()->getPlayerParty() == this)
        ? BattleState::shared()->getEnemyParty()
        : BattleState::shared()->getPlayerParty();
    for (unsigned int i = 0; i < party->m_30->count(); i++)
        party->m_30->getObjectAtIndex(i)->decStateTurn();
    for (unsigned int i = 0; i < party->m_38->count(); i++)
        party->m_38->getObjectAtIndex(i)->decStateTurn();
    for (unsigned int i = 0; i < m_30->count(); i++)
        m_30->getObjectAtIndex(i)->exitTurn();
    for (unsigned int i = 0; i < m_38->count(); i++)
        m_38->getObjectAtIndex(i)->exitTurn();

    if (isPlayer()) {
        MissionMst* mission = MissionMstList::shared()->getObjectWithMissionID(UserState::shared()->getLastMissionID());
        if (mission) {
            TrialMissionMst* trial = TrialMissionMstList::shared()->getObject(mission->getMissionID());
            if (trial) {
                for (unsigned int i = 0; i < m_38->count(); i++) {
                    BattleUnit* unit = m_38->getObjectAtIndex(i);
                    if (!unit->isDead()) {
                        unit->incHpSubUnit(CommonUtils::calcPercent(unit->getTotalMaxHp(), trial->getRecoveryHpNum()));
                        unit->incSkillGageSubUnit(unit->getSkillValurPer(trial->getRecoveryBbNum()));
                    }
                    static_cast<PlayerUnit*>(unit)->decRestChangeLimit();
                }
            }
        }
    }

    if (!(BattleState::shared()->isPlayChallengeArena() && BattleState::shared()->getPlayerParty() != this && BattleState::shared()->getBattleManager()->isBattleEnd()))
        BattleItemList::shared()->getAll();
    exitTurnChild();
    if (BattleState::shared()->isPlayChallengeMission() && isPlayer() && m_124.get() >= 2)
        ChallengeBattleResultList::shared()->incMultiKillCnt(BattleState::shared()->getBattleOrder(), m_124.get());
    if (isPlayer()) {
        if (m_124.get() >= 2)
            BattleLog::shared()->incMultiKillCnt(m_124.get());
        if (BattleState::shared()->isPlayAreana())
            ArenaBattleLog::shared()->setMaxMultiKillCnt(m_124.get());
    }
    m_124 = SafeInt(0);
    memset(&m_90, 0, 16);
    incOverDriveGage(turnRecoverOverDriveGage(DefineMst::shared()->getIncOverDriveGageTurn(), std::string()));
}
void BattleParty::decStateTurn() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(i));
        u->decStateTurn();
    }
    for (unsigned int i = 0; i < m_38->count(); i++) {
        BattleUnit* u = m_38->getObjectAtIndex(i);
        u->decStateTurn();
    }
}
static inline size_t lenOf(const std::string& s) { return s.length(); }
int BattleParty::turnRecoverOverDriveGage(int gage, std::string unitID) {
    int inc = DefineMst::shared()->getIncOverDriveGageTurn();
    int best = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u == nullptr) continue;
        if (lenOf(unitID) != 0 && unitID != u->getUserDisID()) continue;
        int total = 0;
        BattleUnitBuffList* bl = u->getUnitBuffList();
        if (bl != nullptr) {
            cocos2d::CCMutableArray<BattleUnitBuff*>* list = bl->getList(0x94);
            {
                for (unsigned int j = 0; j < list->count(); j++) {
                    BattleUnitBuff* b = list->getObjectAtIndex(j);
                    if (b == nullptr) continue;
                    float p0 = b->getParam(0);
                    float p1 = b->getParam(1);
                    float p2 = b->getParam(2);
                    int r = GameUtils::getBattleRandom((int)p0, (int)p1);
                    total = CommonUtils::calcPercent(inc, r) + p2 + total;
                }
            }
        }
        if (total > best) best = total;
    }
    return gage + best;
}
static inline bool haveUlt(cocos2d::CCMutableArray<BattleUnit*>* const& list) {
    bool r = false;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnit* u = list->getObjectAtIndex(i);
        bool h = u->isHaveUltimateSkill();
        r |= h;
        if (h) break;
    }
    return r;
}
static inline bool isStartOD(cocos2d::CCMutableArray<BattleUnit*>* const& list) {
    bool r = false;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnit* u = list->getObjectAtIndex(i);
        r |= u->isStartOverDrive();
    }
    return r;
}
void BattleParty::incOverDriveGage(int v) {
    bool hasUlt = haveUlt(m_30);
    if (!hasUlt) return;
    bool started = isStartOD(m_30);
    if (started) return;
    int old = m_f4;
    m_f4 = old + v;
    if (m_f4 >= m_f0) {
        m_f4 = m_f0;
        if (old < m_f0) SoundPlayer::shared()->playLocalSe("bf232_se_skill_max.mp3");
    }
    if (m_f4 < 0) m_f4 = 0;
    BattleState::shared()->getBattleManager()->updateOverDriveBar();
}
void BattleParty::exitFieldTurn() {
    BattleParty* fieldParty = BattleState::shared()->getFieldParty();
    for (unsigned int i = 0; i < fieldParty->m_30->count(); i++) {
        BattleUnit* u = fieldParty->m_30->getObjectAtIndex(i);
        u->decStateTurn();
    }
    for (unsigned int i = 0; i < fieldParty->m_38->count(); i++) {
        BattleUnit* u = fieldParty->m_38->getObjectAtIndex(i);
        u->decStateTurn();
    }
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        u->exitTurn();
    }
    exitTurnChild();
    m_124 = SafeInt(0);
    memset(&m_90, 0, 16);
    incOverDriveGage(DefineMst::shared()->getIncOverDriveGageTurn());
}
void BattleParty::changeTurn() {
    if (FUNC_UNIT_VIRTUALLY) {
        for (int i = 0; i != 6;) {
            int k = i++;
            bool active = m_bc[k];
            m_dc[k] = false;
            if (!active) continue;
            if (m_c4[k]-- > 1) continue;
            m_a4[k] = 0;
            m_bc[k] = false;
            m_c4[k] = 0;
            for (unsigned int j = 0; j < m_30->count(); j++) {
                BattleUnit* u = m_30->getObjectAtIndex(j);
                if (u != nullptr) u->FeElementRelease(i);
            }
        }
    }
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        u->changeTurn();
    }
    if (BattleState::shared()->isPlayNewTrial()) {
        isPlayer();
    }
    DamageLogList::shared()->removeAllObjects();
}
void BattleParty::feElementSparkTurnEndCheck()
{
    for (int i = 0; i != 6; ) {
        int k = i++;
        m_dc[k] = false;
        if (!m_bc[k]) continue;
        int n = m_c4[k];
        m_c4[k] = n - 1;
        if (n > 1) continue;
        m_a4[k] = 0;
        m_bc[k] = false;
        m_c4[k] = 0;
        for (unsigned int j = 0; j < m_30->count(); j++) {
            BattleUnit* u = m_30->getObjectAtIndex(j);
            if (u) u->FeElementRelease(i);
        }
    }
}
void BattleParty::changeTurnField()
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = (BattleUnit*)m_30->getObjectAtIndex(i);
        u->changeTurn();
    }
}
bool BattleParty::isEndTurn() {
    for (unsigned int i = 0; i < m_30->count(); ++i) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isDead()) continue;
        if (!u->isEndAction()) return false;
    }
    return true;
}
bool BattleParty::isMultiEndTurn() { return 0; }
bool BattleParty::isAction() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isAction()) return true;
    }
    return false;
}
bool BattleParty::isActionEnable() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isActionEnable()) return true;
    }
    return false;
}
void BattleParty::forcedEndAction()
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = (BattleUnit*)m_30->getObjectAtIndex(i);
        u->forcedEndAction();
    }
}
bool BattleParty::isDead() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u) {
            if (!u->isDead()) return false;
        }
    }
    return true;
}
bool BattleParty::isSubUnitDead() {
    for (unsigned int i = 0; i < m_38->count(); i++) {
        BattleUnit* u = m_38->getObjectAtIndex(i);
        if (!u->isDead()) return false;
    }
    return true;
}
void BattleParty::initBattle()
{
    setPartyPassiveList();
    if (GuildRaidInfo::shared()->getRaidEnterFlg()) {
        setGuildUnitSkills();
    }
    for (unsigned int i = 0; i < m_30->count(); i++) {
        m_30->getObjectAtIndex(i)->initBattle();
    }
    for (unsigned int i = 0; i < m_38->count(); i++) {
        m_38->getObjectAtIndex(i)->initBattle();
    }
    m_108 = SafeInt(0);
    m_124 = SafeInt(0);
    m_48 = 0;
    initBattleChild();
    if (FUNC_UNIT_VIRTUALLY) {
        memset(m_a4, 0, 30);
        memset(m_c4, 0, 30);
    }
    m_150 = 0;
    m_154 = 0;
}
static std::vector<int>::iterator findInt(std::vector<int>::iterator first, std::vector<int>::iterator last, int v) {
    if (first == last) return last;
    if (*first == v) return first;
    for (++first; first != last; ) {
        if (*first++ == v) return first - 1;
    }
    return last;
}
void BattleParty::setPartyPassiveList() {
    if (BattleState::shared()->isPlayNewTrial()) {
        setNewTrialPartyPassiveList();
        return;
    }
    checkOmniPlusConditions();
    m_f8->removeAllObjects();
    m_40->removeAllObjects();
    std::vector<int> ids;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* unit = m_30->getObjectAtIndex(i);
        std::string userUnitId = "";
        if (unit) userUnitId = unit->getUserDisID();

        if ((unit->getIsLeader() || unit->isFriend() || unit->isGuestFriend()) && !unit->isSummonerFlg()) {
            if (unit->getUnitID().empty()) continue;
            if (UserArenaRuleInfo::shared()->checkEnable(7) && unit->getIsLeader()) {
                setPartyPassiveFromUnitType(unit, ids, i, userUnitId);
                continue;
            }
            if (!unit->getIsPVPSkillLeaderEnabled()) {
                setPartyPassiveFromUnitType(unit, ids, i, userUnitId);
                continue;
            }
            UnitMst* unitMst = UnitMstList::shared()->getObject(unit->getUnitID());
            if (!unitMst) continue;
            std::string leaderId = unitMst->getLeaderSkillID();
            if (unit->isGuestFriend()) {
                std::string guestId = unit->getGuestLeaderSkillID();
                if (LeaderSkillMstList::shared()->getObject(guestId)) {
                    leaderId = guestId;
                } else {
                    leaderId = unitMst->getLeaderSkillID();
                }
            }
            LeaderSkillMst* leader = (LeaderSkillMst*)LeaderSkillMstList::shared()->getObject(leaderId);
            if (!leader) {
                BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
                skill->setSkillName("");
                skill->setDesc("");
                m_f8->addObject(skill);
                skill->release();
                setPartyPassiveFromUnitType(unit, ids, i, userUnitId);
                continue;
            }
            std::string feParams = "";
            if (FUNC_UNIT_VIRTUALLY) feParams = unit->getFeSkillParams();
            BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
            skill->setSkillName(leader->getLeaderSkillName());
            skill->setDesc(leader->getDescription());
            m_f8->addObject(skill);
            skill->release();

            std::vector<std::string> processIds = CommonUtils::parseList(leader->getProcessID(), "@");
            std::vector<std::string> processParams = CommonUtils::parseList(leader->getProcessParam(), "@");
            for (size_t k = 0; processIds.size() > k; k++) {
                int processId = CommonUtils::StrToInt(processIds[k]);
                std::string param = processParams[k];
                GameUtils::addBattlPartyPassiveEfAdd(m_40, processId, param, true, feParams, 1, userUnitId);
            }

            if (unit) {
                std::vector<std::string> unitIds;
                for (int m = 0; m < (int)m_30->count(); m++) {
                    BattleUnit* other = m_30->getObjectAtIndex(m);
                    unitIds.push_back(other->getUnitID());
                }
                std::vector<std::string> extraIds = unit->getExtraPassiveSkillIDList();
                bool isRule8 = UserArenaRuleInfo::shared()->checkEnable(8);
                bool isRule9 = UserArenaRuleInfo::shared()->checkEnable(9);
                GameUtils::addBattlPartyLeaderSkillAdd(m_40, unit->getEquipItemID(), unit->getEquipItemID2(), extraIds, unit->getExtraSkillLv(), feParams, unitIds, isRule8, isRule9, userUnitId);
            }
        }

        if (unit->isSummonerFlg()) {
            if (UserArenaRuleInfo::shared()->checkEnable(7) && unit->getIsLeader()) continue;
            if (!unit->isFriend() && !unit->getIsLeader()) continue;
            ItemMst* item = ItemMstList::shared()->getObject(unit->getLsShpereID());
            if (item) {
                std::vector<std::string> processIds;
                processIds = CommonUtils::parseList(item->getProcessID(), "@");
                std::vector<std::string> processParams;
                processParams = CommonUtils::parseList(item->getProcessParam(), "@");
                for (size_t k = 0; processParams.size() > k; k++) {
                    const std::string& param = processParams[k];
                    GameUtils::addSummonerLsSpherePassive(m_40, CommonUtils::StrToInt(processIds[k]), param);
                }
                BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
                skill->setSkillName(item->getItemName());
                skill->setDesc(item->getDescription());
                m_f8->addObject(skill);
                skill->release();
            } else {
                BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
                m_f8->addObject(skill);
                skill->release();
            }
        }

        if (unit->getIsLeader() && BattleState::shared()->isPlayGuildRaidMission()) {
            if (!m_138) m_138 = (cocos2d::CCMutableArray<GuildRaidOutpostBuffMst*>*)GuildUtils::getGuildOutpostBuff(1);
            if (m_138) {
                for (unsigned int j = 0; j < m_138->count(); j++) {
                    std::string process;
                    std::string param;
                    GuildRaidOutpostBuffMst* buff = m_138->getObjectAtIndex(j);
                    if (buff->getStatus() == 2) {
                        process = buff->getNegProcess();
                        param = buff->getNegParam();
                    } else if (buff->getStatus() == 1) {
                        process = buff->getPosProcess();
                        param = buff->getPosParam();
                    } else {
                        process = buff->getDefaultProcess();
                        param = buff->getDefaultParam();
                    }
                    std::vector<std::string> processIds = CommonUtils::parseList(process, "@");
                    std::vector<std::string> processParams = CommonUtils::parseList(param, "@");
                    for (size_t k = 0; processIds.size() > k; k++) {
                        int processId = CommonUtils::StrToInt(processIds[k]);
                        std::string processParam = processParams[k];
                        GameUtils::addBattlPartyPassiveEfAdd(m_40, processId, processParam, true, "", 1, userUnitId);
                    }
                }
            }
        }

        if (!UserArenaRuleInfo::shared()->checkEnable(9)) {
            std::vector<std::string> extraIds = unit->getExtraPassiveSkillIDList();
            std::vector<int>::iterator found = findInt(ids.begin(), ids.end(), unit->getUnitTypeID());
            std::vector<int>::iterator endBefore = ids.end();
            for (size_t e = 0; extraIds.size() > e; e++) {
                ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(extraIds[e]);
                if (!mst) continue;
                std::vector<int> procIds = mst->getProcessIDList();
                std::vector<std::string> procParams = mst->getProcessParamList();
                std::vector<int> procTargets = mst->getProcessTargetList();
                std::vector<std::string> terms = mst->getTermList();
                int skillType = mst->getSkillType();
                bool isDup = endBefore != found && skillType == 3;
                for (size_t k = 0; procIds.size() > k; k++) {
                    if (procTargets[k] != 2) continue;
                    if (skillType == 3) ids.push_back(unit->getUnitTypeID());
                    if (isDup) continue;
                    if (!unit->isEnableExtraPassive(mst, terms[k])) continue;
                    GameUtils::addBattlPartyPassive(m_40, i, mst->getGroupID(), mst->getPriority(), procIds[k], procParams[k], false, 3, userUnitId);
                }
            }
        }
        if (BattleState::shared()->isPlayGuildRaidMission()) {
            GuildExtraSkillMst* guildSkill = unit->getGRExtraPassiveSkillMst();
            if (guildSkill) {
                std::string extraId = CommonUtils::IntToString(guildSkill->getExtraSkillId());
                ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(extraId);
                if (mst) {
                    std::vector<int> procIds = mst->getProcessIDList();
                    std::vector<std::string> procParams = mst->getProcessParamList();
                    std::vector<int> procTargets = mst->getProcessTargetList();
                    std::vector<std::string> terms = mst->getTermList();
                    for (size_t k = 0; procIds.size() > k; k++) {
                        if (procTargets[k] != 2) continue;
                        if (!unit->isEnableExtraPassive(mst, terms[k])) continue;
                        GameUtils::addBattlPartyPassive(m_40, i, mst->getGroupID(), mst->getPriority(), procIds[k], procParams[k], false, 0xd, userUnitId);
                    }
                }
            }
        }
    }

    if (ColosseumCommonInfo::shared()->isColosseumBattle()) {
        int status = ColosseumCommonInfo::shared()->getBattleStatus();
        std::string supportId = "";
        if (isPlayer()) {
            if (status == 1) supportId = ColosseumBattlePartyInfo::shared()->getAtkSupportID();
            else if (status == 2) supportId = ColosseumBattlePartyInfo::shared()->getDefSupportID();
        } else {
            if (status == 1) supportId = ColosseumBattleEnemyInfo::shared()->getAtkSupportID();
            else if (status == 2) supportId = ColosseumBattleEnemyInfo::shared()->getDefSupportID();
        }
        ColosseumSupportMst* support = (ColosseumSupportMst*)ColosseumSupportMstList::shared()->getObjectID(supportId);
        if (support && support->getSupportType() == 1) {
            std::vector<std::string> processIds = CommonUtils::parseList(support->getProcessType(), "@");
            std::vector<std::string> processParams = CommonUtils::parseList(support->getProcessParam(), "@");
            for (size_t k = 0; processIds.size() > k; k++) {
                int processId = CommonUtils::StrToInt(processIds[k]);
                std::string param = processParams[k];
                GameUtils::addBattlPartyPassiveColosseum(m_40, processId, param);
            }
        }
    }

    if (BattleState::shared()->isFrontierGate() || BattleState::shared()->isFGPlus()) {
        std::string supportId = BattleState::shared()->isFGPlus() ? FGPlusBattleInfo::shared()->getSupportID() : FrontierBattleInfo::shared()->getSupportID();
        FrontierSupportMst* support = (FrontierSupportMst*)FrontierSupportMstList::shared()->getObjectID(supportId);
        if (support && support->getSupportType() == 1) {
            std::vector<std::string> processIds = CommonUtils::parseList(support->getProcessType(), "@");
            std::vector<std::string> processParams = CommonUtils::parseList(support->getProcessParam(), "@");
            for (size_t k = 0; processIds.size() > k; k++) {
                int processId = CommonUtils::StrToInt(processIds[k]);
                std::string param = processParams[k];
                GameUtils::addBattlPartyPassiveFrogate(m_40, processId, param);
            }
        }
    }

    if (m_e8 > 0) {
        std::string id = "";
        switch (m_e8) {
            case 1: id = "8100100"; break;
            case 2: id = "8100200"; break;
            case 3: id = "8100300"; break;
        }
        LeaderSkillMst* leader = (LeaderSkillMst*)LeaderSkillMstList::shared()->getObject(id);
        std::vector<std::string> processIds = CommonUtils::parseList(leader->getProcessID(), "@");
        std::vector<std::string> processParams = CommonUtils::parseList(leader->getProcessParam(), "@");
        for (size_t k = 0; processIds.size() > k; k++) {
            int processId = CommonUtils::StrToInt(processIds[k]);
            std::string param = processParams[k];
            std::string floor = CommonUtils::IntToString(m_ec) + ",";
            param = CommonUtils::strReplace(param, "X,", floor);
            GameUtils::addBattlPartyPassiveEfAdd(m_40, processId, param, false, "", 0xe, "");
        }
    }
    m_40->checkPassiveList();
}
void BattleParty::setGuildUnitSkills() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        std::string disId = "";
        if (u) disId = u->getUserDisID();
        if (u->getUnitID().empty()) continue;
        if (u->getIsLeader() || u->isFriend() || u->isGuestFriend()) {
            UnitMst* um = UnitMstList::shared()->getObject(u->getUnitID());
            if (!um) continue;
            GuildLeaderSkillMst* gm = (GuildLeaderSkillMst*)GuildLeaderSkillMstList::shared()->getObject(u->getUnitID());
            if (!gm) continue;
            std::string idStr = CommonUtils::IntToString(gm->getLeaderSkillId());
            if (u->isGuestFriend()) {
                std::string guestId = u->getGuestLeaderSkillID();
                LeaderSkillMst* g = LeaderSkillMstList::shared()->getObject(guestId);
                if (g) {
                    idStr = guestId;
                } else {
                    idStr = um->getLeaderSkillID();
                }
            }
            LeaderSkillMst* lsm = LeaderSkillMstList::shared()->getObject(idStr);
            if (!lsm) {
                BattleUnitLeaderSkill* empty = new BattleUnitLeaderSkill();
                empty->setSkillName(std::string());
                empty->setDesc(std::string());
                m_f8->addObject(empty);
                empty->release();
                continue;
            }
            std::string fe = "";
            if (FUNC_UNIT_VIRTUALLY) {
                fe = u->getFeSkillParams();
            }
            BattleUnitLeaderSkill* bls = new BattleUnitLeaderSkill();
            bls->setSkillName(lsm->getLeaderSkillName());
            bls->setDesc(lsm->getDescription());
            m_f8->addObject(bls);
            bls->release();
            std::vector<std::string> procIds = CommonUtils::parseList(lsm->getProcessID(), "@");
            std::vector<std::string> params = CommonUtils::parseList(lsm->getProcessParam(), "@");
            for (size_t k = 0; procIds.size() > k; k++) {
                int id = CommonUtils::StrToInt(procIds[k]);
                std::string p = params[k];
                GameUtils::addBattlPartyPassiveEfAdd(m_40, id, p, true, fe, 1, disId);
            }
            if (u) {
                std::vector<std::string> names;
                for (int j = 0; j < (int)m_30->count(); j++) {
                    BattleUnit* m = m_30->getObjectAtIndex(j);
                    names.push_back(m->getUnitID());
                }
                std::vector<std::string> extras = u->getExtraPassiveSkillIDList();
                bool en8 = UserArenaRuleInfo::shared()->checkEnable(8);
                bool en9 = UserArenaRuleInfo::shared()->checkEnable(9);
                GameUtils::addBattlPartyLeaderSkillAdd(m_40, u->getEquipItemID(), u->getEquipItemID2(), extras, u->getExtraSkillLv(), fe, names, en8, en9, disId);
            }
        }
    }
}
void BattleParty::initBattleChild() {  }
void BattleParty::exitBattle()
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        u->exitBattle();
    }
}
cocos2d::CCMutableArray<BattleUnit*>* BattleParty::getTargetUnitList() {
    cocos2d::CCMutableArray<BattleUnit*>* r = new cocos2d::CCMutableArray<BattleUnit*>();
    r->autorelease();
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isTargetSelect()) r->addObject(u);
    }
    return r;
}
bool BattleParty::isHpActive() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isHpActive()) return true;
    }
    return false;
}
bool BattleParty::isChangeTurn() {
    bool r = false;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        r |= m_30->getObjectAtIndex(i)->isHpActive();
    }
    for (unsigned int j = 0; j < m_30->count(); j++) {
        FieldUnit* u = static_cast<FieldUnit*>(m_30->getObjectAtIndex(j));
        if (u->getHp() <= 0) r &= u->isDead();
    }
    return r;
}
int BattleParty::getMaxPosition() {
    int max = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (max < u->getPartyPosition()) max = u->getPartyPosition();
    }
    return max;
}
void* BattleParty::getPositionUnit(int pos) {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->getPartyPosition() == pos) return u;
    }
    return nullptr;
}
void* BattleParty::getNextPositionUnit(int pos) {
    int maxPos = getMaxPosition();
    for (unsigned int c = 0; c < m_30->count(); c++) {
        pos = (pos >= maxPos) ? 0 : pos + 1;
        BattleUnit* u = (BattleUnit*)getPositionUnit(pos);
        if (u && u->isTargetSelect()) return u;
    }
    return nullptr;
}
int BattleParty::getTurnCount() { return m_108.get(); }
void BattleParty::setTurnCount(int v)
{
    m_108 = SafeInt(v);
}
void BattleParty::debugSlow(float a0) { m_114 = a0; }
void* BattleParty::getHeartCrystalTarget() {
    cocos2d::CCMutableArray<BattleUnit*>* cands = new cocos2d::CCMutableArray<BattleUnit*>();
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isDead()) continue;
        if (u->getTotalMaxHp() != u->getHp()) cands->addObject(u);
    }
    BattleUnit* target = nullptr;
    if (cands->count() == 0) {
        target = getActiveUnitForRandom();
    } else {
        int r = GameUtils::getBattleRandom(0, cands->count() - 1);
        target = cands->getObjectAtIndex(r);
    }
    cands->release();
    return target;
}
void* BattleParty::multiBattleCrystalTarget() {
    cocos2d::CCMutableArray<BattleUnit*>* list = new cocos2d::CCMutableArray<BattleUnit*>();
    list->autorelease();
    for (unsigned int i = 0; i < m_30->count(); i++) {
        list->addObject(reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(i)));
    }
    unsigned int n = list->count();
    if (n > 0) {
        unsigned int idx = GameUtils::getBattleRandom(0, n - 1);
        if (idx < list->count()) return list->getObjectAtIndex(idx);
    }
    return nullptr;
}
long long BattleParty::getTotalTurnDamge() { return m_48; }
void BattleParty::incTotalTurnDamge(long long damage)
{
    m_48 += damage;
    int v = (m_118.get()) + (int)damage;
    m_118.set(v);
    damageLog();
}
void* BattleParty::getPartyPassiveList() { return m_40; }
void BattleParty::clearPartyPassiveList() { m_40->removeAllObjects(); }
bool BattleParty::existUnit(float x, float y) {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(i));
        if (u->isDead()) continue;
        if (u->getDefaultX() != x) continue;
        if (u->getDefaultY() != y) continue;
        return true;
    }
    return false;
}
void BattleParty::setNewTrialPartyPassiveList()
{
    m_f8->removeAllObjects();
    m_40->removeAllObjects();

    BattleUnitLeaderSkill* leaderSkill = nullptr;
    BattleUnitLeaderSkill* friendSkill = nullptr;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* unit = m_30->getObjectAtIndex(i);
        std::string disID = "";
        if (unit) disID = unit->getUserDisID();

        if ((unit->getIsLeader() || unit->isFriend() || unit->isGuestFriend()) && !unit->isSummonerFlg()) {
            if (unit->getUnitID().empty()) continue;
            if (UserArenaRuleInfo::shared()->checkEnable(7) && unit->getIsLeader()) continue;
            UnitMst* unitMst = UnitMstList::shared()->getObject(unit->getUnitID());
            if (!unitMst) continue;
            std::string leaderSkillID = unitMst->getLeaderSkillID();
            if (unit->isGuestFriend()) {
                std::string guestID = unit->getGuestLeaderSkillID();
                if (LeaderSkillMstList::shared()->getObject(guestID)) {
                    leaderSkillID = guestID;
                } else {
                    leaderSkillID = unitMst->getLeaderSkillID();
                }
            }
            LeaderSkillMst* leaderMst = LeaderSkillMstList::shared()->getObject(leaderSkillID);
            if (!leaderMst) {
                BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
                skill->setSkillName(std::string());
                skill->setDesc(std::string());
                if (unit->getIsLeader()) leaderSkill = skill;
                else friendSkill = skill;
                continue;
            }
            std::string feParams = "";
            if (FUNC_UNIT_VIRTUALLY) feParams = unit->getFeSkillParams();
            BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
            skill->setSkillName(leaderMst->getLeaderSkillName());
            skill->setDesc(leaderMst->getDescription());
            if (unit->getIsLeader()) leaderSkill = skill;
            else friendSkill = skill;

            std::vector<std::string> processIDs = CommonUtils::parseList(leaderMst->getProcessID(), "@");
            std::vector<std::string> processParams = CommonUtils::parseList(leaderMst->getProcessParam(), "@");
            for (size_t j = 0; processIDs.size() > j; j++) {
                int processID = CommonUtils::StrToInt(processIDs[j]);
                std::string param = processParams[j];
                GameUtils::addBattlPartyPassiveEfAdd(m_40, processID, param, true, feParams, 1, disID);
            }

            if (unit) {
                std::vector<std::string> unitIDs;
                for (int j = 0; j < (int)m_30->count(); j++) {
                    BattleUnit* member = m_30->getObjectAtIndex(j);
                    unitIDs.push_back(member->getUnitID());
                }
                std::vector<std::string> extraIDs = unit->getExtraPassiveSkillIDList();
                bool enable8 = UserArenaRuleInfo::shared()->checkEnable(8);
                bool enable9 = UserArenaRuleInfo::shared()->checkEnable(9);
                GameUtils::addBattlPartyLeaderSkillAdd(m_40, unit->getEquipItemID(), unit->getEquipItemID2(), extraIDs, unit->getExtraSkillLv(), feParams, unitIDs, enable8, enable9, disID);
            }
        }

        if (unit && unit->isSummonerFlg()) {
            if (!unit->isFriend() && !unit->getIsLeader()) continue;
            ItemMst* item = ItemMstList::shared()->getObject(unit->getLsShpereID());
            if (item) {
                std::vector<std::string> processIDs;
                std::vector<std::string> processParams;
                processIDs = CommonUtils::parseList(item->getProcessID(), "@");
                processParams = CommonUtils::parseList(item->getProcessParam(), "@");
                for (size_t j = 0; processParams.size() > j; j++) {
                    const std::string& param = processParams[j];
                    GameUtils::addSummonerLsSpherePassive(m_40, CommonUtils::StrToInt(processIDs[j]), param);
                }
                BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
                skill->setSkillName(item->getItemName());
                skill->setDesc(item->getDescription());
                m_f8->addObject(skill);
                skill->release();
            } else {
                BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
                m_f8->addObject(skill);
                skill->release();
            }
        }

        if (UserArenaRuleInfo::shared()->checkEnable(9)) continue;

        {
            std::vector<std::string> extraIDs = unit->getExtraPassiveSkillIDList();
            for (size_t j = 0; extraIDs.size() > j; j++) {
                ExtraPassiveSkillMst* passive = ExtraPassiveSkillMstList::shared()->getObject(extraIDs[j]);
                if (passive) {
                    std::vector<int> processIDs = passive->getProcessIDList();
                    std::vector<std::string> processParams = passive->getProcessParamList();
                    std::vector<int> targets = passive->getProcessTargetList();
                    std::vector<std::string> terms = passive->getTermList();
                    for (size_t k = 0; k < processIDs.size(); k++) {
                        if (targets[k] != 2) continue;
                        if (unit->isEnableExtraPassive(passive, terms[k])) {
                            GameUtils::addBattlPartyPassive(m_40, i, passive->getGroupID(), passive->getPriority(), processIDs[k], processParams[k], false, 3, disID);
                        }
                    }
                }
            }
        }

        if (!BattleState::shared()->isPlayGuildRaidMission()) continue;
        GuildExtraSkillMst* guildSkill = unit->getGRExtraPassiveSkillMst();
        if (guildSkill) {
            std::string skillID = CommonUtils::IntToString(guildSkill->getExtraSkillId());
            ExtraPassiveSkillMst* passive = ExtraPassiveSkillMstList::shared()->getObject(skillID);
            if (passive) {
                std::vector<int> processIDs = passive->getProcessIDList();
                std::vector<std::string> processParams = passive->getProcessParamList();
                std::vector<int> targets = passive->getProcessTargetList();
                std::vector<std::string> terms = passive->getTermList();
                for (size_t k = 0; k < processIDs.size(); k++) {
                    if (targets[k] != 2) continue;
                    if (unit->isEnableExtraPassive(passive, terms[k])) {
                        GameUtils::addBattlPartyPassive(m_40, i, passive->getGroupID(), passive->getPriority(), processIDs[k], processParams[k], false, 13, disID);
                    }
                }
            }
        }
    }

    CCLOG("setNewTrialPartyPassiveList: enemy party");
    for (unsigned int i = 0; i < m_38->count(); i++) {
        BattleUnit* unit = m_38->getObjectAtIndex(i);
        std::string disID = "";
        if (unit) disID = unit->getUserDisID();

        if ((unit->getIsLeader() || unit->isFriend() || unit->isGuestFriend()) && !unit->isSummonerFlg()) {
            if (unit->getUnitID().empty()) continue;
            if (UserArenaRuleInfo::shared()->checkEnable(7) && unit->getIsLeader()) continue;
            UnitMst* unitMst = UnitMstList::shared()->getObject(unit->getUnitID());
            if (!unitMst) continue;
            std::string leaderSkillID = unitMst->getLeaderSkillID();
            if (unit->isGuestFriend()) {
                std::string guestID = unit->getGuestLeaderSkillID();
                if (LeaderSkillMstList::shared()->getObject(guestID)) {
                    leaderSkillID = guestID;
                } else {
                    leaderSkillID = unitMst->getLeaderSkillID();
                }
            }
            LeaderSkillMst* leaderMst = LeaderSkillMstList::shared()->getObject(leaderSkillID);
            if (!leaderMst) {
                BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
                skill->setSkillName(std::string());
                skill->setDesc(std::string());
                if (unit->getIsLeader()) leaderSkill = skill;
                else friendSkill = skill;
                continue;
            }
            std::string feParams = "";
            if (FUNC_UNIT_VIRTUALLY) feParams = unit->getFeSkillParams();
            BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
            skill->setSkillName(leaderMst->getLeaderSkillName());
            skill->setDesc(leaderMst->getDescription());
            if (unit->getIsLeader()) leaderSkill = skill;
            else friendSkill = skill;

            std::vector<std::string> processIDs = CommonUtils::parseList(leaderMst->getProcessID(), "@");
            std::vector<std::string> processParams = CommonUtils::parseList(leaderMst->getProcessParam(), "@");
            for (size_t j = 0; processIDs.size() > j; j++) {
                int processID = CommonUtils::StrToInt(processIDs[j]);
                std::string param = processParams[j];
                GameUtils::addBattlPartyPassiveEfAdd(m_40, processID, param, true, feParams, 1, disID);
            }

            if (unit) {
                std::vector<std::string> unitIDs;
                for (int j = 0; j < (int)m_30->count(); j++) {
                    BattleUnit* member = m_30->getObjectAtIndex(j);
                    unitIDs.push_back(member->getUnitID());
                }
                std::vector<std::string> extraIDs = unit->getExtraPassiveSkillIDList();
                bool enable8 = UserArenaRuleInfo::shared()->checkEnable(8);
                bool enable9 = UserArenaRuleInfo::shared()->checkEnable(9);
                GameUtils::addBattlPartyLeaderSkillAdd(m_40, unit->getEquipItemID(), unit->getEquipItemID2(), extraIDs, unit->getExtraSkillLv(), feParams, unitIDs, enable8, enable9, disID);
            }
        }

        if (unit && unit->isSummonerFlg() && (unit->isFriend() || unit->getIsLeader())) {
            ItemMst* item = ItemMstList::shared()->getObject(unit->getLsShpereID());
            if (item) {
                std::vector<std::string> processIDs;
                std::vector<std::string> processParams;
                processIDs = CommonUtils::parseList(item->getProcessID(), "@");
                processParams = CommonUtils::parseList(item->getProcessParam(), "@");
                for (size_t j = 0; processParams.size() > j; j++) {
                    const std::string& param = processParams[j];
                    GameUtils::addSummonerLsSpherePassive(m_40, CommonUtils::StrToInt(processIDs[j]), param);
                }
                BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
                skill->setSkillName(item->getItemName());
                skill->setDesc(item->getDescription());
                m_f8->addObject(skill);
                skill->release();
            } else {
                BattleUnitLeaderSkill* skill = new BattleUnitLeaderSkill();
                m_f8->addObject(skill);
                skill->release();
            }
        }
    }

    if (leaderSkill) {
        m_f8->addObject(leaderSkill);
        leaderSkill->release();
    }
    if (friendSkill) {
        m_f8->addObject(friendSkill);
        friendSkill->release();
    }
    m_40->checkPassiveList();
}
void BattleParty::setMultiPartyPassiveList() {  }
void BattleParty::setUnitPassiveList() {
    if (BattleState::shared()->isPlayNewTrial()) {
        for (unsigned int i = 0; i < m_30->count(); i++) {
            m_30->getObjectAtIndex(i)->setPassiveList();
        }
        for (unsigned int i = 0; i < m_38->count(); i++) {
            m_38->getObjectAtIndex(i)->setPassiveList();
        }
    } else {
        for (unsigned int i = 0; i < m_30->count(); i++) {
            m_30->getObjectAtIndex(i)->setPassiveList();
        }
    }
}
void BattleParty::setNewTrialUnitPassiveList() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        m_30->getObjectAtIndex(i)->setPassiveList();
    }
    for (unsigned int i = 0; i < m_38->count(); i++) {
        m_38->getObjectAtIndex(i)->setPassiveList();
    }
}
static int helperPos(int pos, int xy) {
    UserInfo::shared()->isTutoPlaying();
    int t[6][2];
    t[0][0] = 226; t[0][1] = 126.0f - GameLayer::shared()->getOffsetY() + 0.0f;
    t[1][0] = 251; t[1][1] = 196.0f - GameLayer::shared()->getOffsetY() + 0.0f;
    t[2][0] = 207; t[2][1] = 166.0f - GameLayer::shared()->getOffsetY() + 0.0f;
    t[3][0] = 273; t[3][1] = 136.0f - GameLayer::shared()->getOffsetY() + 0.0f;
    t[4][0] = 295; t[4][1] = 177.0f - GameLayer::shared()->getOffsetY() + 0.0f;
    t[5][0] = 0; t[5][1] = 0;
    return t[pos][xy];
}
static inline int fieldPos(int pos, int xy) {
    UserInfo::shared()->isTutoPlaying();
    int t[6][2];
    t[0][0] = 201; t[0][1] = 126;
    t[1][0] = 213; t[1][1] = 200;
    t[2][0] = 231; t[2][1] = 163;
    t[3][0] = 261; t[3][1] = 136;
    t[4][0] = 272; t[4][1] = 188;
    t[5][0] = 298; t[5][1] = 159;
    return t[pos][xy];
}
void BattleParty::setUnitPosition(BattleUnit* u, int pos, int mode) {
    float x, y;
    if (mode != 2) {
        if (mode == 1) {
            UserInfo::shared()->isTutoPlaying();
            UserInfo::shared()->isTutoPlaying();
        }
        x = fieldPos(pos, 0);
        y = fieldPos(pos, 1);
    } else {
        if (u->getType() == 2) {
            x = (float)(CommonUtils::getScreenWidth() - helperPos(pos, 0));
            y = (float)helperPos(pos, 1);
            if (ColosseumCommonInfo::shared()->isColosseumBattle()) y = (float)helperPos(pos, 1);
        } else {
            x = (float)helperPos(pos, 0);
            y = (float)helperPos(pos, 1);
        }
        y += 56.0f;
    }
    u->setX(x);
    u->setY(y);
    u->setDefaultX(x);
    u->setDefaultY(y);
    u->setPartyPosition(pos);
}
void BattleParty::setDefaultUnitPosition(BattleUnit* unit, int pos)
{
    unit->setX(0.0f);
    unit->setY(0.0f);
    unit->setDefaultX(0.0f);
    unit->setDefaultY(0.0f);
    unit->setPartyPosition(pos);
}
static inline float posX(int a0) {
    UserInfo::shared()->isTutoPlaying();
    int tbl[6][2];
    tbl[0][0] = 201; tbl[0][1] = 126; tbl[1][0] = 213; tbl[1][1] = 200;
    tbl[2][0] = 231; tbl[2][1] = 163; tbl[3][0] = 261; tbl[3][1] = 136;
    tbl[4][0] = 272; tbl[4][1] = 188; tbl[5][0] = 298; tbl[5][1] = 159;
    return tbl[a0][0] - 32.0f;
}
static inline float posY(int a0) {
    UserInfo::shared()->isTutoPlaying();
    int tbl[6][2];
    tbl[0][0] = 201; tbl[0][1] = 126; tbl[1][0] = 213; tbl[1][1] = 200;
    tbl[2][0] = 231; tbl[2][1] = 163; tbl[3][0] = 261; tbl[3][1] = 136;
    tbl[4][0] = 272; tbl[4][1] = 188; tbl[5][0] = 298; tbl[5][1] = 159;
    return tbl[a0][1] - 64.0f;
}
cocos2d::CCRect BattleParty::getPositionRect(int a0) {
    float x = posX(a0);
    float y = posY(a0);
    return cocos2d::CCRect(x, y, 64.0f, 64.0f);
}
void BattleParty::addBattleUnit(BattleUnit* unit)
{
    unit->setActionOrder(m_30->count());
    m_30->addObject(unit);
}
void BattleParty::addReserveBattleUnit(BattleUnit* unit)
{
    m_38->addObject(unit);
}
void BattleParty::removeBattleUnit(BattleUnit* u) {
    if (u) m_30->removeObject(u);
}
void BattleParty::removeReserveBattleUnit(BattleUnit* u) {
    if (u) m_38->removeObject(u);
}
void BattleParty::removeAllBattleUnit() {
    m_30->removeAllObjects();
}
void BattleParty::removeAllReserveBattleUnit() {
    m_38->removeAllObjects();
}
void BattleParty::setPartyLevel(int v)
{
    m_50 = SafeInt(v);
}
int BattleParty::getPartyLevel() { return m_50.get(); }
void BattleParty::setPartyName(std::string a0) { m_60 = a0; }
std::string BattleParty::getPartyName() { return m_60; }
void BattleParty::setArenaRankID(std::string a0) { m_78 = a0; }
std::string BattleParty::getArenaRankID() { return m_78; }
void* BattleParty::getLeaderUnit() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = (BattleUnit*)m_30->getObjectAtIndex(i);
        if (u->getIsLeader()) {
            return u;
        }
    }
    return nullptr;
}
void BattleParty::setVisible(bool v) {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        bool vis = v & !u->isDead();
        u->getAnime()->setIsVisible(vis);
    }
}
int BattleParty::getTotalDamage() { return m_118.get(); }
void BattleParty::sparkLog() {  }
void BattleParty::damageLog() {  }
int BattleParty::getAliveCnt() {
    int cnt = 0;
    for (unsigned int i = 0; i < m_30->count(); ++i) {
        if (m_30->getObjectAtIndex(i)->getHp() > 0) cnt++;
    }
    return cnt;
}
bool BattleParty::isErase() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (!u->isErase()) return false;
    }
    return true;
}
int BattleParty::getDeadCnt() {
    int cnt = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        if (m_30->getObjectAtIndex(i)->getHp() < 1) cnt++;
    }
    return cnt;
}
bool BattleParty::isStartAction() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isStartAction()) return true;
    }
    return false;
}
int BattleParty::getActiveIndex(BattleUnit* target) {
    int idx = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (!u->isActionEnable()) continue;
        if (u == target) break;
        idx++;
    }
    return idx;
}
void BattleParty::incTurnKoCnt(int n) {
    int v = m_124.get() + n;
    m_124.m_val = v;
    m_124.m_key = SafeInt::random();
    m_124.m_enc = v ^ m_124.m_key;
}
template <class T> static inline int indexOf(cocos2d::CCMutableArray<T>* list, T unit) {
typename cocos2d::CCMutableArray<T>::CCMutableArrayIterator it; if (list->begin() == list->end() || !unit) return 0; int i = 0; for (it = list->begin(); it != list->end(); ++it) { if (*it == unit) return i; i++; } return 0;
}
void BattleParty::replaceUnit(BattleUnit* oldUnit, BattleUnit* newUnit) { m_30->replaceObjectAtIndex(indexOf<BattleUnit*>(m_30, oldUnit), newUnit); }
int BattleParty::getElementNum() {
    int elem[6] = {0, 0, 0, 0, 0, 0};
    for (unsigned int i = 0; i < m_30->count(); ++i) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        int e = u->getElement();
        if (elem[e - 1] == 0) elem[e - 1] = 1;
    }
    int n = 0;
    for (int j = 0; j < 6; ++j) n += elem[j];
    return n;
}
int BattleParty::getAliveNum() {
    int cnt = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        cnt += !u->isDead();
    }
    return cnt;
}
int BattleParty::getCntByElement(int element, bool flag, bool aliveOnly) {
    int cnt = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isElement(element, flag)) {
            if (!aliveOnly || !u->isDead()) cnt++;
        }
    }
    return cnt;
}
int BattleParty::getCntByElementFull(int elem, bool a, bool) {
    int cnt = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        cnt += m_30->getObjectAtIndex(i)->isElement(elem, a);
    }
    return cnt;
}
bool BattleParty::isEscape() { return 0; }
GameScene* BattleParty::getBattleScene()
{
    return BattleState::shared()->getBattleManager()->getBattleScene();
}
BattleManager* BattleParty::getBattleManager()
{
    return BattleState::shared()->getBattleManager();
}
bool BattleParty::isUseActionCount(int n)
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = (BattleUnit*)m_30->getObjectAtIndex(i);
        if (u->getActionCount() == n) return true;
    }
    return false;
}
void BattleParty::setBossFlg(bool a0) { m_130 = a0; }
bool BattleParty::getBossFlg() { return m_130; }
void BattleParty::incTurnBattleCrystalNum(int v) {
    m_90 += v;
    BattleLog::shared()->setMaxTurnBattleCrystalNum(m_90);
}
int BattleParty::getTurnBattleCrystalNum() { return m_90; }
void BattleParty::incTurnHeartCrystalNum(int v) {
    m_94 += v;
    BattleLog::shared()->setMaxTurnHeartCrystalNum(m_94);
}
int BattleParty::getTurnHeartCrystalNum() { return m_94; }
void BattleParty::incTurnOverKill(int a0) { m_98 += a0; }
int BattleParty::getTurnOverKill() { return m_98; }
void BattleParty::incTurnCritical(int v)
{
    int t = m_9c + v;
    m_9c = t;
    m_a0 = t;
}
int BattleParty::getTurnCritical() { return m_9c; }
int BattleParty::getTurnCriticalStock() { return m_a0; }
bool BattleParty::existUnitCategory(int category) {
    bool exist = false;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
        if (mst != nullptr) {
            exist |= mst->getCategoryNo() == category;
        }
    }
    return exist;
}
bool BattleParty::isEnableOverDrive() {
    bool ret = false;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isHaveUltimateSkill()) {
            ret = true;
            break;
        }
    }
    return ret;
}
bool BattleParty::isStartOverDrive() {
    bool r = false;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        r |= u->isStartOverDrive();
    }
    return r;
}
bool BattleParty::isUseOverDriveGageIncItem() {
    bool found = false;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        bool have = u->isHaveUltimateSkill();
        if (have) { found = true; break; }
        found |= have;
    }
    if (found && m_f4 < m_f0) {
        bool any = false;
        for (unsigned int i = 0; i < m_30->count(); i++) {
            BattleUnit* u = m_30->getObjectAtIndex(i);
            any |= u->isStartOverDrive();
        }
        return !any;
    }
    return false;
}
bool BattleParty::isFullOverDriveGage()
{
    return m_f4 >= m_f0;
}
void BattleParty::fullOverDriveGage()
{
    incOverDriveGage(m_f0);
}
int BattleParty::getOverDriveGage() { return m_f4; }
int BattleParty::get0verDriveGageLimit() { return m_f0; }
void BattleParty::clearOverDriveGage()
{
    m_f4 = 0;
    BattleState::shared()->getBattleManager()->updateOverDriveBar();
}
void BattleParty::incOverDriveGageLimit(int v) {
    m_f0 += v;
    int max = DefineMst::shared()->getMaxOverDriveGageLimit();
    if (m_f0 > max)
        m_f0 = max;
}
void BattleParty::startOverDrive() {
    m_f4 = 0;
    BattleState::shared()->getBattleManager()->updateOverDriveBar();
    m_f0 += DefineMst::shared()->getIncOverDriveGageLimit();
    int mx = DefineMst::shared()->getMaxOverDriveGageLimit();
    if (m_f0 > mx) m_f0 = mx;
}
void BattleParty::endOverDrive()
{
    BattleState::shared()->getBattleManager()->updateOverDriveBar();
}
static inline void passByValue(std::string s) {}
int BattleParty::multiIsUseOverDriveGageIncItem(std::string a0) {
    if (!multiIsEnableOverDrive(a0)) return false;
    passByValue(a0);
    bool r = multiIsStartOverDrive(a0);
    return !r;
}
bool BattleParty::multiIsEnableOverDrive(std::string a0) {
    for (unsigned int i = 0; i < m_30->count(); ++i) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u) {
            if (u->getUserDisID() == a0) {
                if (u->isHaveUltimateSkill()) return true;
            }
        }
    }
    return false;
}
bool BattleParty::multiIsFullOverDriveGage(std::string a0) { return 0; }
bool BattleParty::multiIsStartOverDrive(std::string id) {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (!u) continue;
        if (u->getUserDisID() == id && u->isStartOverDrive()) return 1;
    }
    return 0;
}
bool BattleParty::multiIsAllUseOverDriveGageIncItem() { return 0; }
void BattleParty::multiFullOverDriveGage(std::string a0) {  }
bool BattleParty::multiGetOverDriveGage(std::string a0) { return 0; }
bool BattleParty::multiGetOverDriveGageLimit(std::string a0) { return 0; }
void BattleParty::multiClearOverDriveGage(std::string s) {
    BattleState::shared()->getBattleManager()->updateOverDriveBar();
}
int BattleParty::multiIsUbbPlayTurn(std::string id) {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (!u) continue;
        if (u->getUserDisID() == id && u->isMultiUbbPlayTurn()) return 1;
    }
    return 0;
}
void BattleParty::multiIncOverDriveGageAll(int a0) {  }
void BattleParty::multiIncOverDriveGage(std::string a0, int a1) {  }
void BattleParty::multiIncOverDriveGage(std::string a0, int a1, bool a2) {  }
void BattleParty::multiIncOverDriveGageLimit(std::string a0, int a1) {  }
void BattleParty::multiStartOverDrive(std::string a0) {  }
void BattleParty::multiEndOverDrive(std::string a0) {  }
void BattleParty::turnSkillUsedListClear() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u) u->turnSkillUsedListClear();
    }
}
void BattleParty::raidSharingBuffListClear() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u) u->raidSharingBuffListClear();
    }
}
void BattleParty::passiveCounTerBuffKeyClear() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u) u->passiveCounTerBuffKeyClear();
    }
}
bool BattleParty::multiFieldRecoverOverDriveGage(int a0) { return 0; }
int BattleParty::getFeElementSparkCnt(int i) {
    int* a = &m_a0;
    return (i <= 6) ? a[i] : 0;
}
bool BattleParty::incFeElementSparkCnt(int i, int v) {
    if (i > 6 || m_dc[i - 1]) return false;
    m_a4[i - 1] += v;
    return setFeElementSparkBonusCheck(i);
}
bool BattleParty::setFeElementSparkBonusCheck(int idx)
{
    int spark = DefineMst::shared()->getFeInfoSpark();
    int turn = DefineMst::shared()->getFeInfoTurn();
    int v = 0;
    if (idx <= 6)
        v = m_a4[idx - 1];
    bool ret = false;
    if (v > spark) {
        m_a4[idx - 1] = 0;
        m_c4[idx - 1] = turn * 2;
        if (!m_bc[idx - 1]) {
            ret = true;
            m_bc[idx - 1] = true;
            m_dc[idx - 1] = true;
            setFeElementSparkUnit(idx);
        }
    }
    return ret;
}
template <class A>
static inline unsigned int countElement(A* const& list, int element)
{
    unsigned int n = 0;
    for (unsigned int j = 0; j < list->count(); j++) {
        if (list->getObjectAtIndex(j)->isElement(element, false))
            n++;
    }
    return n;
}
void BattleParty::setFeElementSparkUnit(int element)
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* unit = m_30->getObjectAtIndex(i);
        if (!unit)
            continue;
        if (unit->getElement() == element) {
            unsigned int n = countElement(m_30, element);
            if (n >= 2) {
                int od = DefineMst::shared()->getFeInfoOD() * (int)(n - 1);
                int atk = DefineMst::shared()->getFeInfoAtkUP() * (int)(n - 1);
                int def = DefineMst::shared()->getFeInfoDefUP() * (int)(n - 1);
                int hel = DefineMst::shared()->getFeInfoHelUP() * (int)(n - 1);
                unit->setFeBonusOD(od);
                unit->setFeBonusStatusPer(atk, def, hel);
            }
            unit->updateFeBonusAnim();
        }
        unit->setFeBonusElementGuard(element, DefineMst::shared()->getFeInfoDamageGuard());
    }
}
std::string BattleParty::feElementSaveData()
{
    std::string result = "";
    for (int j = 0; j < 6; j++) {
        if (result.size() != 0)
            result += "&";
        std::string a = CommonUtils::IntToString(m_a4[j]);
        std::string b = CommonUtils::IntToString(m_bc[j]);
        std::string c = CommonUtils::IntToString(m_c4[j]);
        std::string d = CommonUtils::IntToString(m_dc[j]);
        result += a;
        result += "#";
        result += b;
        result += "#";
        result += c;
        result += "#";
        result += d;
    }
    return result;
}
void BattleParty::feElementLoadData(std::string s)
{
    if (s != "") {
        std::vector<std::string> rows = CommonUtils::parseList(s, "&");
        if (rows.size() == 6) {
            for (unsigned int i = 0; i < 6; i++) {
                std::vector<std::string> f = CommonUtils::parseList(rows[i], "#");
                if (f.size() >= 4) {
                    m_a4[i] = CommonUtils::StrToInt(f[0]);
                    m_bc[i] = CommonUtils::StrToInt(f[1]) != 0;
                    m_c4[i] = CommonUtils::StrToInt(f[2]);
                    m_dc[i] = CommonUtils::StrToInt(f[3]) != 0;
                }
            }
        }
        for (int i = 0; i < 6; i++) {
            if (m_bc[i])
                setFeElementSparkUnit(i + 1);
        }
    }
}
void BattleParty::multiPartyFixedPlay() {  }
void BattleParty::multiFeElementParamSet(int i, int v, bool f) {
    int k = i - 1;
    if (i > 6) return;
    m_a4[k] = v;
    m_bc[k] = f;
}
void BattleParty::multiFeElementSparkUp() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u != nullptr) u->setFeBonusClean();
    }
    memset(m_a4, 0, sizeof m_a4 + sizeof m_bc);
    memset(m_c4, 0, sizeof m_c4 + sizeof m_dc);
}
bool BattleParty::multiFeElementOkTimeCheck(int a0) { return 1; }
bool BattleParty::isMainUnitLifeCheck(std::string unitID) {
    cocos2d::CCMutableArray<BattleUnit*>* list = m_30;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnit* u = list->getObjectAtIndex(i);
        if (u == nullptr) continue;
        bool same = u->getUserDisID() == unitID;
        if (same) {
            if (!u->isDead()) return true;
        }
    }
    return false;
}
int BattleParty::getArenaDeadFlgCount() {
    int count = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = (BattleUnit*)m_30->getObjectAtIndex(i);
        if (u)
            count += u->getArenaDeadFlg();
    }
    return count;
}
bool BattleParty::isMultiParent() { return 0; }
void BattleParty::stopEdgeActions() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(i));
        u->getAnime()->stopEdgeActions();
    }
}
bool BattleParty::isActionTypeOverDrive() {
    for (unsigned int i = 0; i < m_30->count(); ++i) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u && u->getActionType() == 5) return true;
    }
    return false;
}
void* BattleParty::getBattleUnitWithUnitSeries(int category) {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        UnitMst* mst = UnitMstList::shared()->getObject(u->getUnitID());
        if (mst && mst->getCategoryNo() == category)
            return u;
    }
    return nullptr;
}
static inline bool haveUltimate(cocos2d::CCMutableArray<BattleUnit*>* const& list)
{
    bool any = false;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnit* u = list->getObjectAtIndex(i);
        bool has = u->isHaveUltimateSkill();
        any |= has;
        if (has)
            break;
    }
    return any;
}
static inline bool anyStartOD(cocos2d::CCMutableArray<BattleUnit*>* const& list)
{
    bool any = false;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnit* u = list->getObjectAtIndex(i);
        any |= u->isStartOverDrive();
    }
    return any;
}
void BattleParty::decOverDriveGage(int v)
{
    if (!haveUltimate(m_30))
        return;
    if (anyStartOD(m_30))
        return;

    int before = m_f4;
    float dec = (float)((before / 100) * v);
    m_f4 = (int)((float)before - dec);
    if (m_f0 <= m_f4) {
        m_f4 = m_f0;
        if (before < m_f0)
            SoundPlayer::shared()->playLocalSe("bf232_se_skill_max.mp3");
    }
    if (m_f4 < 0)
        m_f4 = 0;
    BattleState::shared()->getBattleManager()->updateOverDriveBar();
}
void BattleParty::resetTurnHealCap() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u) u->resetTurnHealCap();
    }
}
void BattleParty::incrementUBBActivationCountPerTurn() { m_144 += 1; }
int BattleParty::getUBBActivationCountPerTurn() { return m_144; }
void BattleParty::incrementUBBActivationCountTotalForODModifier() { m_148 += 1; }
int BattleParty::getUBBActivationCountTotalForODModifier() { return m_148; }
void BattleParty::incrementBBSBBActivationCountTotalForODModifier() { m_14c += 1; }
int BattleParty::getBBSBBActivationCountTotalForODModifier() { return m_14c; }
