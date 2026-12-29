// BattleUnit: functions added later, a file of their own in the library
#include "BattleUnit.hpp"
#include "ActiveLimitData.hpp"
#include "BattleActionStatus.hpp"
#include "BattleManager.hpp"
#include "BattleParty.hpp"
#include "BattlePartyPassive.hpp"
#include "BattlePartyPassiveList.hpp"
#include "BattleState.hpp"
#include "BattleUnitBadStateList.hpp"
#include "BattleUnitBuff.hpp"
#include "BattleUnitBuffList.hpp"
#include "BattleUnitDropMaterial.hpp"
#include "BattleUnitPassive.hpp"
#include "BattleUnitSkill.hpp"
#include "BattleUnitStatusCheck.hpp"
#include "ChallengeArenaBattleManager.hpp"
#include "CommonUtils.hpp"
#include "DamageList.hpp"
#include "DamageParam.hpp"
#include "DbbMst.hpp"
#include "DbbMstList.hpp"
#include "DefineMst.hpp"
#include "EdgeAnime.hpp"
#include "EnemyParty.hpp"
#include "EventSkillInfo.hpp"
#include "EventSkillInfoList.hpp"
#include "FieldUnit.hpp"
#include "GameDirector.hpp"
#include "GameUtils.hpp"
#include "GuildExtraSkillMstList.hpp"
#include "LeaderSkillMst.hpp"
#include "LeaderSkillMstList.hpp"
#include "MissionBattleManager.hpp"
#include "MonsterUnit.hpp"
#include "PlayerParty.hpp"
#include "PlayerUnit.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitSkillLevelMst.hpp"
#include "UnitSkillLevelMstList.hpp"
#include "UnitSkillMst.hpp"
#include "UnitSkillMstList.hpp"
#include "UserUnitDbbInfo.hpp"
#include "UserUnitDbbInfoList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

bool BattleUnit::isTaunting() { return m_1e8->isTaunting(); }
bool BattleUnit::isStealth() { return m_1e8->isStealth(); }
bool BattleUnit::isShielded() { return m_1e8->isShielded(); }
bool BattleUnit::isAnimatingSkill() { return m_b5f; }
bool BattleUnit::isScreened() { return m_1e8->isScreened(); }
bool BattleUnit::isSkillTargetAllOrRandom(BattleUnitSkill* skill, bool flag)
{
    bool result = false;
    int cnt = skill ? skill->getProcessIDCnt() : 0;
        for (int i = 0; i < cnt; i++) {
            int tt = skill->getTargetType(i);
            int ta = skill->getTargetArea(i);
            int pid = skill->getProcessID(i);
            if (tt != 2) result = true;
            else if (ta == 2) result = true;
            else if (ta == 1) result = pid == 0xd && !flag;
        }
    return result;
}
long long BattleUnit::getShieldDefense() {
    if (m_1e8->isShielded()) return m_1e8->getShieldDefense();
    return getTotalDef();
}
long long BattleUnit::getShieldHP() {
    if (m_1e8->isShielded()) return m_1e8->getShieldHP();
    return getHp();
}
int BattleUnit::getShieldElement() {
    if (m_1e8->isShielded()) return m_1e8->getShieldElement();
    return getElement();
}
int BattleUnit::getShieldMaxHp() { return m_1e8->getShieldMaxHP(); }
void BattleUnit::decShield(int a0, long long a1) {
    if (m_1e8->isShielded()) {
        m_1e8->decShield(a0, a1);
        if (getType() == 2) {
            BattleState::shared()->getBattleManager()->updateEnemyStatus();
            return;
        }
    } else {
        decHp(a0, a1);
    }
}
long long BattleUnit::getScreenDefense() {
    if (m_1e8->isScreened()) return m_1e8->getScreenDefense();
    return getTotalDef();
}
long long BattleUnit::getScreenHP() {
    if (m_1e8->isScreened()) return m_1e8->getScreenHP();
    return getHp();
}
int BattleUnit::getScreenElement() {
    if (m_1e8->isScreened()) return m_1e8->getScreenElement();
    return getElement();
}
int BattleUnit::getScreenMaxHP() { return m_1e8->getScreenMaxHP(); }
void BattleUnit::decScreen(int a, long long b)
{
    if (m_1e8->isScreened()) {
        m_1e8->decScreen(a, b);
        if (getType() == 2) {
            static_cast<ChallengeArenaBattleManager*>(BattleState::shared()->getBattleManager())->updateEnemyStatus();
        }
    }
}
float BattleUnit::elemScreenRevise(BattleUnit* target, int elem) {
    int e = m_1e8->isScreened() ? m_1e8->getScreenElement() : getElement();
    float base = getElementRevise(elem, e);
    float r = getElementRevise(target->getElement(), e);
    if (r == 1.5f) {
        float v = base;
        if (v < 1.0f) {
            v = 1.0f;
        }
        float up = 0.0f;
        if (target->existUnitPassive(50)) {
            up = target->m_4f8->getStrongElementDamageUp();
        }
        float sum = up + target->m_1e8->getStrongElementDamageUp();
        if (sum < 0.0f) {
            sum = 0.0f;
        }
        base = v + sum;
    }
    return base;
}
float BattleUnit::damageToScreen(float a, float b, float c, float d, float e, bool) {
  long long def;
  if (m_1e8->isScreened()) def = m_1e8->getScreenDefense();
  else def = getTotalDef();
  if (m_1e8->isScreened()) {
    float v = (a - ((float)def / 3.0f + b)) * e * c + d;
    if (v < 1.0f) v = 1.0f;
    m_1e8->decScreen(1, (long long)v);
    if (getType() == 2) BattleState::shared()->getBattleManager()->updateEnemyStatus();
  }
  return 0.0f;
}
int BattleUnit::calcAttackNoShield(BattleUnit* a1, BattleUnit* a2, bool a3, int a4, bool a5)
{
    long long atk = a1->getTotalAtk();
    float dmgDef = (float)(a2->getTotalDef() / 3);
    if (a5) {
        if (a1->m_4f8->isIgnoreDef() || a1->m_1e8->isIgnoreDef())
            dmgDef = 0;
    } else if (a1->m_4f8->isIgnoreDefReserve() || a1->m_1e8->isIgnoreDefReserve()) {
        dmgDef = 0;
    }
    float elemRev = getElementRevise(a4, a2->getElement());
    float s10 = elemRev;
    if (elemRev == 1.5f && a1->existUnitPassive(50))
        s10 = a1->m_4f8->getStrongElementDamageUp() + 1.5f;
    float atkF = (float)atk;
    float rnd = GameUtils::getBattleRandomForFloat(0.9f, 1.0f);
    float s8 = a5 ? rnd : 0.9f;
    if (a3) {
        float r2 = GameUtils::getBattleRandomForFloat(1.5f, 1.6f);
        float cr = a1->m_4f8->getCriticalDamageRate();
        float t = r2;
        if (cr > 0)
            t = r2 + cr;
        if (t > 7.0f)
            t = 7.0f;
        s8 = t;
    }
    int r3 = GameUtils::getBattleRandom(25, 32);
    float den = a5 ? (float)r3 : 25.0f;
    float part = atkF / den;
    float dmg = (atkF - dmgDef) * s10 * s8 + part;
    float ad = a1->getActionStatus()->getReviseDamagePer();
    float dd = calcDecDamagePer(a1, a2, ad + a1->getDamageUpPer(), a5);
    double pct = CommonUtils::calcPercent((double)dmg, (double)dd);
    m_640 = a4;
    return (int)(float)(pct + (double)dmg);
}
bool BattleUnit::isEventSkillActive() { return m_b60; }
void BattleUnit::setEventSkillPassive()
{
    m_b60 = false;
    for (int i = 0; i < EventSkillInfoList::shared()->getCount(); i++) {
        EventSkillInfo* info = (EventSkillInfo*)EventSkillInfoList::shared()->getObject(i);
        BattleState::shared()->getEnemyParty();
        std::vector<std::string> missions = CommonUtils::parseList(info->getMissionIdParams(), ",");
        std::vector<std::string> units = CommonUtils::parseList(info->getUnitIdParams(), ",");
        std::vector<std::string> monsters = CommonUtils::parseList(info->getMonsterIdParams(), ",");
        std::string missionId = BattleState::shared()->getMissionBattleManager()->getMissioID();
        for (size_t k = 0; missions.size() > k; k++) {
            for (size_t j = 0; units.size() > j; j++) {
                if (missions.at(k).compare(missionId) != 0 || units.at(j).compare(getUnitID()) != 0)
                    continue;
                BattleParty* party = BattleState::shared()->getEnemyParty();
                for (int e = 0; e < party->getCount(); e++) {
                    MonsterUnit* mu = (MonsterUnit*)((EnemyParty*)party)->getEnemyUnit(e);
                    if (!mu)
                        continue;
                    for (size_t m = 0; monsters.size() > m; m++) {
                        if (monsters[m].compare(mu->getMonsterID()) != 0)
                            continue;
                        LeaderSkillMst* lm = (LeaderSkillMst*)LeaderSkillMstList::shared()->getObject(info->getEventSkillId());
                        if (!lm)
                            continue;
                        std::vector<std::string> processList = CommonUtils::parseList(lm->getProcessID(), "@");
                        std::vector<std::string> params = CommonUtils::parseList(lm->getProcessParam(), "@");
                        for (size_t q = 0; processList.size() > q; q++) {
                            int pid = CommonUtils::StrToInt(processList[q]);
                            std::string s = params[q];
                            BattlePartyPassive* pp = new BattlePartyPassive();
                            pp->setProcessID(pid);
                            pp->setProcessParam(s);
                            bool frog = pp->getFrogateFlg();
                            int out = pp->getProcessID();
                            if (!frog) {
                                setPassiveParam(out, pp->getProcessParam(), true, false, pp->getPassiveType(), getUserDisID(), false);
                            } else {
                                setPassiveParam(out, pp->getProcessParam(), false, true, pp->getPassiveType(), getUserDisID(), false);
                            }
                            m_b60 = true;
                        }
                    }
                }
            }
        }
    }
}
void BattleUnit::setPartyPassive() {
    BattlePartyPassiveList* list = static_cast<BattlePartyPassiveList*>(getMyParty()->getPartyPassiveList());
    for (int i = 0; i < list->getCount(); i++) {
        BattlePartyPassive* p = static_cast<BattlePartyPassive*>(list->getObject(i));
        if (p->getPassiveType() == 14) {
            UnitMst* mst = UnitMstList::shared()->getObject(getUnitID());
            if (!mst) continue;
            if (getMyParty()->getOmniPardigmElement() != mst->getElement()) continue;
        }
        setPassiveParam(p->getProcessID(), p->getProcessParam(), p->getLeaderSkillFlg(), p->getFrogateFlg(), p->getPassiveType(), p->getUseUserDisID(), false);
    }
}
void BattleUnit::checkBuffManipulation() {
    int elem = getMyParty()->getOmniPardigmElement();
    UnitMst* m = UnitMstList::shared()->getObject(getUnitID());
    BattlePartyPassiveList* l = (BattlePartyPassiveList*)getMyParty()->getPartyPassiveList();
    for (int i = 0; i < l->getCount(); i++) {
        BattlePartyPassive* p = (BattlePartyPassive*)l->getObject(i);
        if (p->getPassiveType() == 14 && (!m || elem != m->getElement())) continue;
        if (p->getProcessID() != 0x2b01) continue;
        if (p->getPassiveType() == 14) {
            BattleParty* pp = BattleState::shared()->getPlayerParty();
            pp->m_18.clear();
            buffManipParser(p->getProcessParam(), pp->m_18);
        } else {
            buffManipParser(p->getProcessParam(), m_428);
            m_180 = true;
        }
    }
}
bool BattleUnit::isUnitStateWait() {
    if (m_198 == 1) return true;
    if (m_198 == 7) return true;
    return false;
}
bool BattleUnit::isImmuneToDamageType(int type, int subType) {
    bool immune = false;
    switch (type) {
    case 4:
    case 6:
    case 7:
    case 10:
        immune = true;
        if (m_1e8->getObjectWithBuffID(0x2714)->getParamSg(4) != 1.0f) immune = false;
        break;
    case 1:
        immune = true;
        if (m_1e8->getObjectWithBuffID(0x2714)->getParamSg(3) != 1.0f) immune = false;
        break;
    case 2:
        switch (subType) {
        case 1:
            immune = true;
            if (m_1e8->getObjectWithBuffID(0x2714)->getParamSg(0) != 1.0f) immune = false;
            break;
        case 2:
            immune = true;
            if (m_1e8->getObjectWithBuffID(0x2714)->getParamSg(1) != 1.0f) immune = false;
            break;
        case 3:
            immune = true;
            if (m_1e8->getObjectWithBuffID(0x2714)->getParamSg(2) != 1.0f) immune = false;
            break;
        }
        break;
    }
    return immune;
}
void BattleUnit::setActiveSkillLimitData(int activeID, int value) {
    ActiveLimitData* found = nullptr;
    for (unsigned int i = 0; i < m_b68->count(); i++) {
        ActiveLimitData* d = m_b68->getObjectAtIndex(i);
        if (d->getActiveID() == activeID) found = d;
    }
    if (!found) {
        found = new ActiveLimitData;
        found->m_1c = 0;
        found->m_20 = 0;
        found->m_24 = 0;
        found->m_28 = 0;
        found->m_2c = 0;
        found->m_30 = 0;
        found->m_18 = activeID;
        m_b68->addObject(found);
    }
    found->setCount(value);
}
void* BattleUnit::getActiveSkillLimitData(int a0) {
    ActiveLimitData* r = 0;
    for (unsigned i = 0; i < (unsigned)m_b68->count(); i++) {
        ActiveLimitData* s = m_b68->getObjectAtIndex(i);
        if (s->getActiveID() == a0) r = s;
    }
    return r;
}
void BattleUnit::removeActiveSkillLimitData(int a0)
{
    for (unsigned int i = 0; i < m_b68->count(); i++) {
        ActiveLimitData* d = m_b68->getObjectAtIndex(i);
        if (d->getActiveID() == a0) {
            m_b68->removeObject(d);
        }
    }
}
GuildExtraSkillMst* BattleUnit::getGRExtraPassiveSkillMst() {
    return (GuildExtraSkillMst*)GuildExtraSkillMstList::shared()->getObject(getUnitID());
}
long long BattleUnit::getTurnHealCap(int i) { return m_b78[i]; }
void BattleUnit::incTurnHealCap(int i, long long v) { m_b78[i] += v; }
void BattleUnit::resetTurnHealCap() {
    memset(m_b78, 0, 16);
}
int BattleUnit::getOmniLevel() { return m_b74; }
void BattleUnit::setVortexArenaReraiseCount(int a0) { m_b88 = a0; }
int BattleUnit::getVortexArenaReraiseCount() { return m_b88; }
void BattleUnit::setTurnCountFromDoom(int a0) { m_b8c = a0; }
int BattleUnit::getTurnCountFromDoom() { return m_b8c; }
void BattleUnit::procCommand_SG(int a1, int procId, std::string params, BattleUnit* a4, BattleUnit* target, bool miss, int a7, std::string a8, int turns, int a10, bool flag1, bool flag2)
{
    std::vector<std::string> p;
    p = getCommandParams(params);

    if (procId == 10025) {
        if (miss) return;
        int buffId = CommonUtils::StrToInt(p[0]);
        int rate = CommonUtils::StrToInt(p[1]);
        int v1 = CommonUtils::StrToInt(p[2]);
        int v2 = CommonUtils::StrToInt(p[3]);
        int random = CommonUtils::StrToInt(p[4]);
        if (CommonUtils::judgePercent(rate)) {
            if (BattleState::shared()->isArenaPVP()) {
                BattleParty* party = target->getMyParty();
                if (random) {
                    BattleUnit* unit = (BattleUnit*)party->getActiveUnitForRandom();
                    if (unit) {
                        unit->m_1e8->set(buffId, turns, 0, params, v1, v2, flag1, flag2);
                    }
                } else {
                    for (int i = 0; i < party->getCount(); i++) {
                        BattleUnit* unit = party->getBattleUnit(i);
                        if (unit && !unit->isDead()) {
                            unit->m_1e8->set(buffId, turns, 0, params, v1, v2, flag1, flag2);
                        }
                    }
                }
            } else {
                target->m_1e8->set(buffId, turns, 0, params, v1, v2, flag1, flag2);
            }
        }
    }
    if (procId == 10026) {
        if (miss) return;
        if (!target->existUnitBuff(10107) && !target->existUnitBuff(10521)) {
        int rate = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[3]);
        if (CommonUtils::judgePercent(rate)) {
            target->m_1e8->set(10511, turns, 0, params, v1, v2, flag1, flag2);
        }
        }
    }
    if (procId == 11001) {
        if (miss) return;
        std::string s = p[0] + "," + p[1];
        int v1 = CommonUtils::StrToInt(p[8]);
        if (CommonUtils::StrToInt(p[target->getElement() + 1]) != 0) {
            target->m_1e8->set(11001, turns, 0, s, v1, 0, flag1, flag2);
        }
    }
    if (procId == 11002) {
        if (miss) return;
        std::string s = p[0] + "," + p[1] + "," + p[2];
        int v1 = CommonUtils::StrToInt(p[3]);
        int v2 = CommonUtils::StrToInt(p[4]);
        target->m_1e8->set(11002, turns, 0, s, v1, v2, flag1, flag2);
        target->updateHp();
    }
    if (procId == 11003) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[6]);
        int v2 = CommonUtils::StrToInt(p[7]);
        for (int i = 0; i < 6; i++) {
            if (CommonUtils::judgePercent(CommonUtils::StrToInt(p[i]))) {
                switch (i) {
                case 0:
                    target->m_1e8->set(10101, turns, 0, p[i], v1, v2, flag1, flag2);
                    break;
                case 1:
                    target->m_1e8->set(10102, turns, 0, p[i], v1, v2, flag1, flag2);
                    target->m_1e8->set(10103, turns, 0, p[i], v1, v2, flag1, flag2);
                    break;
                default:
                    target->m_1e8->set(10102 + i, turns, 0, p[i], v1, v2, flag1, flag2);
                    break;
                }
            }
        }
    }
    if (procId == 10027) {
        if (miss) return;
        if (!target->existUnitBuff(10108)) {
        if (CommonUtils::judgePercent(CommonUtils::StrToInt(p[0]))) {
            int v1 = CommonUtils::StrToInt(p[5]);
            int v2 = CommonUtils::StrToInt(p[6]);
            target->m_1e8->set(10518, turns, 0, params, v1, v2, flag1, flag2);
            target->setAmnesiaTriggerTotal(0);
        }
        }
    }
    if (procId == 11004) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[6]);
        int v2 = CommonUtils::StrToInt(p[7]);
        for (int i = 0; i < 6; i++) {
            if (CommonUtils::judgePercent(CommonUtils::StrToInt(p[i]))) {
                target->m_1e8->set(10108 + i, turns, 0, p[i], v1, v2, flag1, flag2);
            }
        }
    }
    if (procId == 11005) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[7]);
        int v2 = CommonUtils::StrToInt(p[8]);
        if (CommonUtils::StrToInt(p[target->getElement()]) != 0) {
            target->m_1e8->set(100553, turns, target->getElement(), params, v1, v2, flag1, flag2);
        }
    }
    if (procId == 10028) {
        if (miss) return;
        BattleParty* enemyParty = BattleState::shared()->getEnemyParty();
        int v1 = CommonUtils::StrToInt(p[7]);
        int v2 = CommonUtils::StrToInt(p[8]);
        BattleUnit* lockTarget = (BattleUnit*)((PlayerParty*)BattleState::shared()->getPlayerParty())->getLockTarget();
        if (!lockTarget) {
            lockTarget = (BattleUnit*)enemyParty->getUnitWithLowestHpPercentage();
        }
        int damage = CommonUtils::calcPercent((long long)lockTarget->getTotalMaxHp(), CommonUtils::StrToInt(p[5]));
        float x = lockTarget->getX();
        float y = lockTarget->getY();
        y += lockTarget->getAnimeHeight() * -0.5f;
        DamageList::shared()->setDamageDec(6, this, lockTarget, x, y, DamageParam::create(damage), 0);
        BattleParty* party = getMyParty();
        for (int i = 0; i < party->getCount(); i++) {
            BattleUnit* unit = party->getBattleUnit(i);
            if (unit && unit != this && !unit->isDead() && !unit->existUnitBuff(10521)) {
                unit->m_1e8->set(10520, turns, 0, params, v1, v2, flag1, flag2);
                unit->m_1e8->set(10008, turns, 0, p[3], v1, v2, flag1, flag2);
            }
        }
        setDeathByMartyr(true);
    }
    if (procId == 10029) {
        if (miss) return;
        int gauge = CommonUtils::StrToInt(p[0]);
        target->getMyParty()->setShardBoostCoolDownTurns(CommonUtils::StrToInt(p[1]));
        bool isPlayer = isPlayerUnit();
        int turn = BattleState::shared()->getBattleManager()->getTurnCnt();
        int half;
        bool early;
        int activation;
        if (isPlayer) {
            half = (turn + 1) / 2;
            early = half < DefineMst::shared()->getDBBFixedSettingsShardBoostStartTurnDelay(getBattleUnitDbbBondLevel());
            activation = target->getMyParty()->getShardBoostCoolDownActivationTurn() + 1;
        } else {
            half = turn / 2;
            early = half < DefineMst::shared()->getDBBFixedSettingsShardBoostStartTurnDelay(getBattleUnitDbbBondLevel());
            activation = target->getMyParty()->getShardBoostCoolDownActivationTurn();
        }
        if (half - activation / 2 < target->getMyParty()->getShardBoostCoolDownTurns()) {
            early |= target->getMyParty()->getShardBoostCoolDownActivationTurn() > 0;
        }
        if (!early) {
            target->getMyParty()->setShardBoostCoolDownActivationTurn(BattleState::shared()->getBattleManager()->getTurnCnt());
            target->getMyParty()->incDbbGauge(gauge);
        }
    }
    if (procId == 10031) {
        if (miss) return;
        if (!target->existUnitBuff(10109)) {
        if (CommonUtils::judgePercent(CommonUtils::StrToInt(p[0]))) {
            int v1 = CommonUtils::StrToInt(p[4]);
            int v2 = CommonUtils::StrToInt(p[5]);
            params += ",0,0,0";
            target->m_1e8->set(10519, turns, 0, params, v1, v2, flag1, flag2);
        }
        }
    }
    if (procId == 10032) {
        if (miss) return;
        BattleParty* enemyParty = BattleState::shared()->getEnemyParty();
        int v1 = CommonUtils::StrToInt(p[2]);
        int v2 = CommonUtils::StrToInt(p[3]);
        BattleUnit* lockTarget = (BattleUnit*)((PlayerParty*)BattleState::shared()->getPlayerParty())->getLockTarget();
        if (!lockTarget) {
            lockTarget = (BattleUnit*)enemyParty->getUnitWithLowestHpPercentage();
        }
        int damage = CommonUtils::calcPercent((long long)lockTarget->getTotalMaxHp(), CommonUtils::StrToInt(p[0]));
        float x = lockTarget->getX();
        float y = lockTarget->getY();
        y += lockTarget->getAnimeHeight() * -0.5f;
        DamageList::shared()->setDamageDec(6, this, lockTarget, x, y, DamageParam::create(damage), 0);
        BattleParty* party = getMyParty();
        for (int i = 0; i < party->getCount(); i++) {
            BattleUnit* member = party->getBattleUnit(i);
            if (member) {
                PlayerUnit* unit = dynamic_cast<PlayerUnit*>(member);
                if (unit && !unit->existUnitBuff(10520) && !unit->getDeathByMartyr() && unit->m_b8c == 0) {
                    if (unit != this && unit->isDead()) {
                        unit->revive(100);
                    } else {
                        unit->setHp((long long)unit->getTotalMaxHp());
                    }
                    unit->m_1e8->set(10521, turns, 0, params, v1, v2, flag1, flag2);
                    if (unit->m_1e8->isScreened()) {
                        unit->m_1e8->removeObject(10500, 0);
                    }
                    if (unit->m_1e8->isShielded()) {
                        unit->m_1e8->removeObject(10002, 0);
                    }
                    unit->m_1e8->set(30, turns, 0, 100, v1, v2, flag1, flag2);
                    unit->m_1e8->set(31, turns, 0, 100, v1, v2, flag1, flag2);
                    unit->m_1e8->set(32, turns, 0, 100, v1, v2, flag1, flag2);
                    unit->m_1e8->set(33, turns, 0, 100, v1, v2, flag1, flag2);
                    unit->m_1e8->set(34, turns, 0, 100, v1, v2, flag1, flag2);
                    unit->m_1e8->set(35, turns, 0, 100, v1, v2, flag1, flag2);
                    unit->updateUnitStatus();
                }
            }
        }
    }
    if (procId == 10033) {
        if (miss) return;
        if (m_400) {
        MissionBattleManager* manager = dynamic_cast<MissionBattleManager*>(m_400);
        if (manager) {
            int v1 = CommonUtils::StrToInt(p[0]);
            int limit = CommonUtils::StrToInt(p[1]);
            if (m_ba0 < limit) {
                manager->refreshItems(v1);
                m_ba0++;
            }
        }
        }
    }
    if (procId == 10034) {
        if (miss) return;
        if (p.size() >= 12) {
        int v1 = CommonUtils::StrToInt(p[10]);
        int v2 = CommonUtils::StrToInt(p[11]);
        target->m_1e8->set(10522, turns, 0, p[0] + "," + p[1], v1, v2, flag1, flag2);
        target->m_1e8->set(10523, turns, 0, p[2] + "," + p[3], v1, v2, flag1, flag2);
        target->m_1e8->set(10524, turns, 0, p[4] + "," + p[5], v1, v2, flag1, flag2);
        target->m_1e8->set(10525, turns, 0, p[6] + "," + p[7], v1, v2, flag1, flag2);
        target->m_1e8->set(10526, turns, 0, p[8] + "," + p[9], v1, v2, flag1, flag2);
        }
    }
}
static inline size_t lenOf(const std::string& s) { return s.length(); }
int BattleUnit::getBattleUnitDbbBondLevel() {
  UserUnitDbbInfo* info = UserUnitDbbInfoList::shared()->objectForKey(getUserUnitID());
  if (info) {
    size_t n = lenOf(info->getDbbBondedUserUnitId());
    if (n > 0) return info->getBondLevel();
  }
  return 0;
}
void BattleUnit::setUnitDbbSkill(UnitMst* mst, std::string name, int level)
{
    if (UnitSkillMstList::shared()->getObject(name)) {
        m_248 = new BattleUnitSkill();
        setSkillParam(m_248, name, level);
        if (m_248->getDamageFrame().empty())
            m_248->setDamageFrame(mst->getDamageFrame());
        if (m_248->getEffectFrame().empty())
            m_248->setEffectFrame(mst->getEffectFrame());
        m_248->retain();
        m_248->setDbbFlg(true);
    }
}
void BattleUnit::setUnitBondedSkillForDbb(UnitMst* a0, std::string a1, int a2) {
    if (!UnitSkillMstList::shared()->getObject(a1)) return;
    BattleUnitSkill* s = new BattleUnitSkill();
    m_250 = s;
    setSkillParam(s, a1, a2);
    if (m_250->getDamageFrame().empty()) m_250->setDamageFrame(a0->getDamageFrame());
    if (m_250->getEffectFrame().empty()) m_250->setEffectFrame(a0->getEffectFrame());
    m_250->retain();
}
void BattleUnit::setUnitBondedExtraSkillForDbb(UnitMst* mst, std::string name, int level)
{
    if (UnitSkillMstList::shared()->getObject(name)) {
        m_258 = new BattleUnitSkill();
        setSkillParam(m_258, name, level);
        if (m_258->getDamageFrame().empty())
            m_258->setDamageFrame(mst->getDamageFrame());
        if (m_258->getEffectFrame().empty())
            m_258->setEffectFrame(mst->getEffectFrame());
        m_258->retain();
        m_258->setExtraFlg(true);
    }
}
BattleUnitSkill* BattleUnit::getBattleUnitDbbSkills() { return m_248; }
void BattleUnit::exitDbbFadeOut() {
    m_1b8 = false;
    m_4e4 = 0;
    m_188->pauseAnime();
    m_188->setIsVisible(false);
    changeState(4);
}
bool BattleUnit::isUseDbbSkill()
{
UserUnitDbbInfo* info = UserUnitDbbInfoList::shared()->objectForKey(getUserUnitID());
 bool result; if (info != nullptr && lenOf(info->getDbbBondedUserUnitId()) != 0) { UserUnitInfo* unit = UserUnitInfoList::sharedOriginal()->getObjectWithUserUnitID(info->getDbbBondedUserUnitId());
        std::string bondedCombo = unit ? unit->getUnitID() : std::string();
        DbbMst* mst = (DbbMst*)DbbMstList::shared()->getDbbMstByUnitIdsCombo(getUnitID(), bondedCombo);
if (mst == nullptr || lenOf(mst->getSkillId()) == 0) return false;
UnitSkillLevelMst* level = UnitSkillLevelMstList::shared()->getObject(mst->getSkillId(), info->getBondLevel());
 if (level == nullptr) return false; result = getMyParty()->getDbbGauge() >= level->getBraveBurstCost() / 100; } else { result = false; } return result;

}
void BattleUnit::setStateIconVisibilityOn() { m_b90 = false; }
void BattleUnit::setStateIconVisibilityOff() { m_b90 = 1; }
BattleUnitSkill* BattleUnit::getBattleUnitDbbBondedSkill() { return m_250; }
BattleUnitSkill* BattleUnit::getBattleUnitDbbBondedExtraSkill() { return m_258; }
bool BattleUnit::isDbbEligible() {
    if (m_410 != nullptr && m_410->getRare() >= 8 && getExtraSkillLv() > 9) return true;
    return false;
}
bool BattleUnit::isDbbFused() {
    UserUnitDbbInfo* info = UserUnitDbbInfoList::shared()->objectForKey(getUserUnitID());
    return info != nullptr;
}
bool BattleUnit::isDbbBonded() {
    UserUnitDbbInfo* info = UserUnitDbbInfoList::shared()->objectForKey(getUserUnitID());
    if (info) {
        std::string id = info->getDbbBondedUserUnitId();
        if (!id.empty()) return 1;
    }
    return 0;
}
void BattleUnit::battleFadeOutForDbb()
{
    CCFiniteTimeAction* fade = CCFadeOut::create(0.2f);
    CCFiniteTimeAction* call = CCCallFunc::create(this, callfunc_selector(BattleUnit::unitInvisible));
    CCFiniteTimeAction* seq = CCSequence::create(CCSpawn::create(fade, NULL), call, NULL);
    m_188->runEdgeAction(seq, false);
}
void BattleUnit::battleFadeInForDbb()
{
    CCFiniteTimeAction* fade = CCFadeIn::create(0.2f);
    CCFiniteTimeAction* call = CCCallFunc::create(this, callfunc_selector(BattleUnit::onBattleFadeInForDbbFinish));
    CCFiniteTimeAction* seq = CCSequence::create(CCSpawn::create(fade, NULL), call, NULL);
    m_188->runEdgeAction(seq, false);
}
void BattleUnit::onBattleFadeInForDbbFinish()
{
    unitVisible();
    if (!isDead() && getDeathByMartyr())
        forceDeath();
}
void BattleUnit::initTurn_SG() {
    m_b93 = false;
    m_b91 = false;
    m_b92 = false;
    BattleUnitBuff* buff = m_1e8->getObjectWithBuffID(0x2917);
    if (buff) {
        m_b91 = buff->getParam(6) > 0.0f;
        m_b92 = buff->getParam(7) > 0.0f;
        m_b93 = buff->getParam(8) > 0.0f;
    }
    if (m_1e8->exist(0x2916)) {
        BattleUnitBuff* b = m_1e8->getObjectWithBuffID(0x2916);
        int n = (int)b->getParam(4);
        if (n == 0 || m_b94 < n) {
            float p1 = b->getParam(1);
            float p2 = b->getParam(2);
            float p3 = b->getParam(3);
            bool stop1 = m_b91 ? false : CommonUtils::judgePercent((float)(int)p1);
            bool stop2 = m_b92 ? false : CommonUtils::judgePercent((float)(int)p2);
            bool stop3 = m_b93 ? false : CommonUtils::judgePercent((float)(int)p3);
            if (n != 0 && (stop1 || stop2 || stop3)) m_b94++;
            m_b91 |= stop1;
            m_b92 |= stop2;
            m_b93 |= stop3;
        }
    }
}
bool BattleUnit::isUseSkillIgnoreAmnesia()
{
    if (isStartOverDrive())
        return false;
    if (!isHaveSkill())
        return false;
    if (isDead())
        return false;
    if (m_1f8->exist(5))
        return false;
    if (isSkillFree())
        return true;
    int cur = m_200.get();
    return cur >= getSkillCost(false);
}
bool BattleUnit::isUseExtraSkillIgnoreAmnesia()
{
    if (isStartOverDrive())
        return false;
    if (!isHaveExtraSkill())
        return false;
    if (isDead())
        return false;
    if (m_1f8->exist(5))
        return false;
    if (isSkillFree())
        return true;
    int cur = m_20c.get();
    return cur >= getExtraSkillCost(false);
}
bool BattleUnit::isUseUltimateSkillIgnoreAmnesia() {
    if (!isEnableUltimateSkill()) {
        return false;
    }
    if (m_1f8->exist(5)) {
        return false;
    }
    int cur = m_218;
    return cur >= getUltimateSkillCost(false);
}
std::string BattleUnit::getProcessParams(std::vector<std::string>& keys, std::vector<std::string>& vals, int n) {
    std::string r;
    if (keys.size() > 0) {
        size_t i = 0;
        do {
            if (CommonUtils::StrToInt(keys[i]) == n) {
                r = vals[i];
                break;
            }
            i++;
        } while (keys.size() > i);
    }
    return r;
}
static inline std::string findParam(const std::vector<std::string>& ids, const std::vector<std::string>& params, int key)
{
    std::string ret = "";
    for (size_t i = 0; ids.size() > i; i++) {
        if (CommonUtils::StrToInt(ids[i]) == key) {
            ret = params[i];
            break;
        }
    }
    return ret;
}
bool BattleUnit::isUseDbbSkillEnabled()
{
    if (existUnitBuff(0x2919)) return false;
    BattleParty* enemy = BattleState::shared()->getEnemyParty();
    if (enemy) {
        bool ok = true;
        bool noDbb = false;
        {
        UserUnitDbbInfo* info = UserUnitDbbInfoList::shared()->objectForKey(getUserUnitID());
        UserUnitInfo* bonded = UserUnitInfoList::sharedOriginal()->getObjectWithUserUnitID(info->getDbbBondedUserUnitId());
        std::string combo = bonded ? bonded->getUnitID() : std::string();
        DbbMst* dbb = (DbbMst*)DbbMstList::shared()->getDbbMstByUnitIdsCombo(getUnitID(), combo);
        if (!dbb) {
            noDbb = true;
        } else {
        UnitSkillLevelMst* lvl = UnitSkillLevelMstList::shared()->getObject(dbb->getSkillId(), info->getBondLevel());
        UnitSkillMst* skill = UnitSkillMstList::shared()->getObject(dbb->getSkillId());
        std::vector<std::string> ids = CommonUtils::parseList(skill->getProcessID(), "@");
        std::vector<std::string> params = CommonUtils::parseList(lvl->getProcessParam(), "@");
        std::string param = findParam(ids, params, 10028);
        if (!param.empty()) {
            std::vector<std::string> args = getCommandParams(param);
            float rate = CommonUtils::StrToFloat(args[6]);
            BattleUnit* target = (BattleUnit*)((PlayerParty*)BattleState::shared()->getPlayerParty())->getLockTarget();
            if (!target) target = (BattleUnit*)enemy->getUnitWithLowestHpPercentage();
            int percent = (int)(target->getHp() / (double)std::max(1LL, (long long)target->getTotalMaxHp()) * 100.0);
            ok = rate >= (float)percent;
        }
        param = findParam(ids, params, 10032);
        if (!param.empty()) {
            std::vector<std::string> args = getCommandParams(param);
            float rate = CommonUtils::StrToFloat(args[1]);
            BattleUnit* target = (BattleUnit*)((PlayerParty*)BattleState::shared()->getPlayerParty())->getLockTarget();
            if (!target) target = (BattleUnit*)enemy->getUnitWithLowestHpPercentage();
            int percent = (int)(target->getHp() / (double)std::max(1LL, (long long)target->getTotalMaxHp()) * 100.0);
            ok = rate >= (float)percent;
        }
        }
        }
        if (!ok || noDbb) return noDbb;
    }
    std::vector<std::string> ids = CommonUtils::parseList(m_248->getProcessID(), "@");
    for (std::vector<std::string>::iterator it = ids.begin(); it != ids.end(); ++it) {
        if (CommonUtils::StrToInt(*it) == 10029) {
            bool player = isPlayerUnit();
            int turn = BattleState::shared()->getBattleManager()->getTurnCnt();
            int activation;
            if (player) {
                turn++;
                activation = getMyParty()->getShardBoostCoolDownActivationTurn() + 1;
            } else {
                activation = getMyParty()->getShardBoostCoolDownActivationTurn();
            }
            int half = turn / 2;
            if (getMyParty()->getShardBoostCoolDownActivationTurn() >= 1) {
                if (half - activation / 2 < getMyParty()->getShardBoostCoolDownTurns()) return false;
                getMyParty()->setShardBoostCoolDownActivationTurn(0);
                getMyParty()->setShardBoostCoolDownTurns(0);
                break;
            }
            return DefineMst::shared()->getDBBFixedSettingsShardBoostStartTurnDelay(getBattleUnitDbbBondLevel()) <= half;
        }
    }
    return true;
}
int BattleUnit::getHpPercentage() {
  double hp = (double)getHp();
  long long mx = getTotalMaxHp();
  long long d = mx > 1 ? mx : 1;
  return (int)(hp / (double)d * 100.0);
}
void BattleUnit::exitAction_SG()
{
    if (!m_4f2) return;
    if (m_240 == nullptr) return;
    BattleUnitBuff* buff = m_1e8->getObjectWithBuffID(0x2917);
    if (buff == nullptr) return;
    buff->getParam(0);
    if (m_240->isNormal()) {
        int n = (int)buff->getParam(1);
        if (n < 1) return;
        buff->setParam(6, n + 1);
        m_b91 = true;
    } else if (m_240->isExtra()) {
        int n = (int)buff->getParam(2);
        if (n < 1) return;
        buff->setParam(7, n + 1);
        m_b92 = true;
    } else if (m_240->isUltimate()) {
        int n = (int)buff->getParam(3);
        if (n < 1) return;
        buff->setParam(8, n + 1);
        m_b93 = true;
    }
}
