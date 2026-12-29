// BattleParty: functions added later, a file of their own in the library
#include "BattleParty.hpp"
#include "BattleManager.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "EdgeAnime.hpp"
#include "ExtraPassiveSkillMst.hpp"
#include "ExtraPassiveSkillMstList.hpp"
#include "FieldUnit.hpp"
#include "GameUtils.hpp"
#include "SafeInt.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UserArenaRuleInfo.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
#include <algorithm>
using namespace cocos2d;

bool BattleParty::isTargetSelect() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isTargetSelect()) {
            if (u->isTaunting()) return true;
            return !u->isStealth();
        }
    }
    return false;
}
bool BattleParty::isPartyTaunting() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isDead()) continue;
        if (u->isTaunting()) return true;
    }
    return false;
}
int BattleParty::getTauntUnitCount() {
    int n = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (!u->isDead()) n += u->isTaunting();
    }
    return n;
}
bool BattleParty::isPartyUnitStealth() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isDead()) continue;
        if (u->isStealth()) return true;
    }
    return false;
}
int BattleParty::getStealthUnitCount() {
    int n = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (!u->isDead()) n += u->isStealth();
    }
    return n;
}
BattleUnit* BattleParty::getActiveUnitForRandom() {
    cocos2d::CCMutableArray<BattleUnit*>* list = new cocos2d::CCMutableArray<BattleUnit*>();
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isTargetSelect()) list->addObject(u);
    }
    BattleUnit* r = nullptr;
    if (list->count() > 0) {
        int k = GameUtils::getBattleRandom(0, list->count() - 1);
        if ((unsigned int)k < list->count()) r = list->getObjectAtIndex(k);
    }
    list->release();
    return r;
}
int BattleParty::checkOmniPlusConditions() {
    std::vector<int> counts;
    for (int k = 0; k < 6; k++) counts.push_back(0);
    int n3 = 0;
    int n2 = 0;
    int total = 0;
    bool fA = true;
    bool fB = true;
    bool fC = true;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isFriend()) continue;
        UnitMst* m = UnitMstList::shared()->getObject(u->getUnitID());
        if (m) {
            int rare = m->getRare();
            int el = m->getElement();
            if (rare >= 8 && el >= 1) {
            int e = el - 1;
        int rank;
        if (BattleState::shared()->getPlayerParty() == this) {
            UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(u->getUserUnitID());
            if (!info) rank = 0;
            else rank = info->getOmniLevel();
        } else {
            rank = u->m_b74;
        }
        if (rank >= 1) counts[e]++;
        if (rank >= 3) n3++;
        if (rank >= 2) n2++;
        if (rank >= 1) total++;
        fA = fA && rank >= 0;
        fB = fB && rank >= 0;
        fC = fC && rank >= 0;
            continue; }
        }
        { m_e8 = 0; m_ec = -1; return 0; }
    }
    int tier = 0;
    int idx;
    for (size_t i = 0; counts.size() > i; i++) {
        int c = counts[i];
        if (n3 >= 3 && c >= 5 && fA) { tier = 3; idx = i; }
        else if (n2 >= 3 && c >= 4 && fB && tier <= 1) { tier = 2; idx = i; }
        else if (total >= 3 && c >= 3 && fC && tier < 1) { tier = 1; idx = i; }
    }
    m_e8 = tier;
    m_ec = idx + 1;
    return 1;
}
void BattleParty::addOmniBuffs() {  }
int BattleParty::getOmniPardigmElement() { return m_ec; }
int BattleParty::getOmniPardigmElementLvl() { return m_e8; }
void BattleParty::incDbbGauge(int v) {
    bool bonded = false;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(i));
        bonded |= u->isDbbBonded();
    }
    if (bonded) {
        int n = m_140 + (v < 10 ? v : 10);
        m_140 = n;
        if (n > 9) m_140 = 10;
        else if (n <= 0) m_140 = 0;
        getBattleManager()->updateDbbGauge();
    }
}
bool BattleParty::isDbbBondedUnitAvailable() {
    bool r = false;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        r |= u->isDbbBonded();
    }
    return r;
}
void BattleParty::setDbbGauge(int v)
{
    m_140 = v;
    getBattleManager()->updateDbbGauge();
}
int BattleParty::getDbbGauge() { return m_140; }
bool BattleParty::isUseDbb() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(i));
        if (u != nullptr && u->isUseDbbSkill()) return true;
    }
    return false;
}
void BattleParty::resetDbbGauge()
{
    m_140 = 0;
    getBattleManager()->updateDbbGauge();
}
bool BattleParty::isDbbAbleUnitStartOverDrive()
{
    bool ok = false;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isStartOverDrive())
            ok |= u->isDbbFused();
    }
    return ok;
}
bool BattleParty::isDbbFusedUnitAvailable() {
    bool r = false;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        r |= u->isDbbFused();
    }
    return r;
}
void BattleParty::battleFadeOutForDbb() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(i));
        if (u != nullptr) {
            u->battleFadeOutForDbb();
            u->setStateIconVisibilityOff();
        }
    }
}
void* BattleParty::getUnitWithLowestHp() {
    BattleUnit* lowest = nullptr;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isDead()) continue;
        if (lowest == nullptr) {
            lowest = u;
        } else if (u->getHp() < lowest->getHp()) {
            lowest = u;
        }
    }
    return lowest;
}
void* BattleParty::getUnitWithLowestHpPercentage() {
    BattleUnit* lowest = nullptr;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (u->isDead()) continue;
        if (lowest == nullptr) {
            lowest = u;
        } else {
            int hp = u->getHpPercentage();
            if (hp < lowest->getHpPercentage()) lowest = u;
        }
    }
    return lowest;
}
bool BattleParty::isUseDbbSkillEnabled() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (!u->isUseDbbSkillEnabled()) return false;
    }
    return true;
}
int BattleParty::getShardBoostCoolDownActivationTurn() { return m_150; }
void BattleParty::setShardBoostCoolDownActivationTurn(int a0) { m_150 = a0; }
int BattleParty::getShardBoostCoolDownTurns() { return m_154; }
void BattleParty::setShardBoostCoolDownTurns(int a0) { m_154 = a0; }
static std::vector<int>::iterator findInt(std::vector<int>::iterator first, std::vector<int>::iterator last, int v) {
    if (first == last) return last;
    if (*first == v) return first;
    for (++first; first != last; ) {
        if (*first++ == v) return first - 1;
    }
    return last;
}
void BattleParty::setPartyPassiveFromUnitType(BattleUnit* unit, std::vector<int>& ids, int n, std::string name) {
    if (UserArenaRuleInfo::shared()->checkEnable(9)) return;
    std::vector<std::string> extras = unit->getExtraPassiveSkillIDList();
    std::vector<int>::iterator found = findInt(ids.begin(), ids.end(), unit->getUnitTypeID());
    std::vector<int>::iterator endBefore = ids.end();
    for (size_t i = 0; extras.size() > i; i++) {
        ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(extras[i]);
        if (!mst) continue;
        if (mst->getSkillType() != 3) continue;
        std::vector<int> procIds = mst->getProcessIDList();
        std::vector<std::string> procParams = mst->getProcessParamList();
        std::vector<int> procTargets = mst->getProcessTargetList();
        std::vector<std::string> terms = mst->getTermList();
        for (size_t k = 0; k < procIds.size(); k++) {
            if (procTargets[k] != 2) continue;
            ids.push_back(unit->getUnitTypeID());
            if (endBefore != found) continue;
            if (!unit->isEnableExtraPassive(mst, terms[k])) continue;
            GameUtils::addBattlPartyPassive(m_40, n, mst->getGroupID(), mst->getPriority(), procIds[k], procParams[k], false, 3, name);
        }
    }
}
