// BattleUnitPassive: functions in the order of the library
#include "BattleUnitPassive.hpp"
#include "BattleActionStatus.hpp"
#include "BattleManager.hpp"
#include "BattleParty.hpp"
#include "BattlePassiveParam.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitBuff.hpp"
#include "BattleUnitBuffList.hpp"
#include "CommonUtils.hpp"
#include "GameUtils.hpp"
#include "PvpFixedSettingMst.hpp"
#include "PvpFixedSettingMstList.hpp"
#include "UserState.hpp"
#include <cmath>
using namespace cocos2d;

BattleUnitPassive::BattleUnitPassive(BattleUnit* unit)
    : m_28(unit)
{
    m_20 = new cocos2d::CCMutableArray<BattlePassiveParam*>();
    m_20->removeAllObjects();
    m_18 = 0;
    m_1c = 0;
    m_30 = false;
}
void BattleUnitPassive::clear()
{
    m_20->removeAllObjects();
    m_18 = 0;
    m_1c = 0;
    m_30 = false;
}
BattleUnitPassive::~BattleUnitPassive() {
    m_20->release();
}
void BattleUnitPassive::add(BattlePassiveParam* p)
{
    do {
        if (p->getProcID() == 2) {
            if (m_28->getElement() != p->getIntParam(0)) {
                if (m_28->getElement() != p->getIntParam(1)) {
                    break;
                }
            }
        }
        if (p->getProcID() == 3) {
            if (m_28->getUnitTypeID() != p->getIntParam(0)) {
                break;
            }
        }
        if (p->getProcID() == 0x2afc || p->getProcID() == 0x2afd) {
            if (m_28->getElement() != p->getIntParam(0)) {
                break;
            }
        }
        if (p->getProcID() == 0x29) {
            if (m_28->getPartyElementNum() < p->getIntParam(0)) {
                break;
            }
        }
        if (p->getProcID() == 0x2a) {
            if (m_28->getSex() != p->getParam(0)) {
                break;
            }
        }
        p->setPassiveIndex(m_20->count());
        m_20->addObject(p);
    } while (0);
}
extern template class cocos2d::CCMutableArray<BattlePassiveParam*>;
int BattleUnitPassive::getAtkUp()
{
    float total = 0;
    auto l = getList(0x2c);
    for (unsigned int i = 0; i < l->count(); i++) {
        total += l->getObjectAtIndex(i)->getParam(0);
    }
    return (int)total;
}
float BattleUnitPassive::getTotalParam(int id, int idx)
{
    float total = 0;
    auto list = getList(id);
    for (unsigned int i = 0; i < list->count(); i++) {
        total += list->getObjectAtIndex(i)->getParam(idx);
    }
    return total;
}
int BattleUnitPassive::getDefUp()
{
    float total = 0;
    auto l = getList(0x2c);
    for (unsigned int i = 0; i < l->count(); i++) {
        total += l->getObjectAtIndex(i)->getParam(1);
    }
    return (int)total;
}
int BattleUnitPassive::getHealUp()
{
    float total = 0;
    auto l = getList(0x2c);
    for (unsigned int i = 0; i < l->count(); i++) {
        total += l->getObjectAtIndex(i)->getParam(2);
    }
    return (int)total;
}
int BattleUnitPassive::getCriticalUp()
{
    float total = 0;
    auto l = getList(0x2c);
    for (unsigned int i = 0; i < l->count(); i++) {
        total += l->getObjectAtIndex(i)->getParam(3);
    }
    return (int)total;
}
int BattleUnitPassive::getHpUp()
{
    float total = 0;
    auto l = getList(0x2c);
    for (unsigned int i = 0; i < l->count(); i++) {
        total += l->getObjectAtIndex(i)->getParam(4);
    }
    return (int)total;
}
float BattleUnitPassive::getAtkUpPer()
{
    float total = 0;
    auto l1 = getList(1);
    for (unsigned int i = 0; i < l1->count(); i++) {
        total += l1->getObjectAtIndex(i)->getParam(0);
    }
    total += 0.0f;
    float t2 = 0;
    auto l2 = getList(2);
    for (unsigned int i = 0; i < l2->count(); i++) {
        t2 += l2->getObjectAtIndex(i)->getParam(2);
    }
    total += t2;
    float t3 = 0;
    auto l3 = getList(3);
    for (unsigned int i = 0; i < l3->count(); i++) {
        t3 += l3->getObjectAtIndex(i)->getParam(1);
    }
    total += t3;
    float t4 = 0;
    auto l4 = getList(0x29);
    for (unsigned int i = 0; i < l4->count(); i++) {
        t4 += l4->getObjectAtIndex(i)->getParam(1);
    }
    float ret = total + t4;
    float t5 = 0;
    auto l5 = getList(0x2a);
    for (unsigned int i = 0; i < l5->count(); i++) {
        t5 += l5->getObjectAtIndex(i)->getParam(1);
    }
    ret += t5;
    ret += getStUpPerByHpCondition(0);
    ret += getStUpPerBySkillGageCondition(0);
    ret += getRealtimeStUpPerByHpCondition(0);
    ret += getStUpPerByTurnNum(1);
    return ret + getStUpPerByAliveCnt(0);
}
float BattleUnitPassive::getStUpPerByHpCondition(int idx)
{
    float total = 0;
    auto list = getList(0xb);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        BattleUnit* u = nullptr;
        if (p->getParamSize() >= 7)
        {
            float g = p->getParam(6);
            u = m_28->getBattleUnitWithGroupOrder((int)g);
        }
        if (!u)
            u = m_28;
        float ratio = CommonUtils::getPercent(u->getTotalMaxHp(), u->getHp());
        int t = p->getIntParam(5);
        float thr = p->getParam(4);
        if (t == 1) {
            if (ratio >= thr)
                total += p->getParam(idx);
        } else if (ratio < thr) {
            total += p->getParam(idx);
        }
    }
    return total;
}
float BattleUnitPassive::getStUpPerBySkillGageCondition(int a0) {
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(30);
    float sum = 0;
    if (m_28->isBattleStart()) {
        for (unsigned i = 0; i < list->count(); i++) {
            BattlePassiveParam* p = list->getObjectAtIndex(i);
            float cost = m_28->getSkillCost(false);
            float gage = m_28->getNowSkillGage();
            float pct = CommonUtils::getPercent(cost, m_28->getActionType() == 1 ? cost : gage);
            int mode = p->getIntParam(5);
            float lim = p->getParam(4);
            if (mode == 1) {
                if (pct >= lim) sum += p->getParam(a0);
            } else {
                if (pct < lim) sum += p->getParam(a0);
            }
        }
    }
    return sum;
}
float BattleUnitPassive::getRealtimeAtkUpPerByHpCondition() { return getRealtimeStUpPerByHpCondition(0); }
static inline int halfTurn(int t)
{
    int k = t - 1u;
    if (k < 0)
        return t >> 1;
    return k >> 1;
}
float BattleUnitPassive::getStUpPerByTurnNum(int turnNum)
{
    float total = 0.0f;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattlePassiveParam* p = m_20->getObjectAtIndex(i);
        if (p->getProcID() != 0x69 || !isEnable(p))
            continue;
        unsigned int lv = turnNum - 1;
        if (lv > 2)
            return total;
        int sel20 = (int)(lv * 2);
        int sel21 = (int)(lv * 2 + 1);
        auto lst = getList(0x69);
        if (!m_28->isBattleStart())
            return total;
        if (lst->count() == 0)
            return total;
        total = 0.0f;
        for (unsigned int j = 0; j < lst->count(); j++) {
            BattlePassiveParam* q = lst->getObjectAtIndex(j);
            int turnCnt = BattleState::shared()->getBattleManager()->getTurnCnt();
            int k = halfTurn(turnCnt);
            int period = k + 1;
            int step = (int)q->getParam(7);
            int w23;
            if (q->getIntParam(6)) {
                w23 = q->getIntParam(sel20);
                int b = q->getIntParam(sel21);
                int c = q->getIntParam(sel20);
                w23 += ((b - c) / step) * period;
                if (w23 > q->getIntParam(sel21))
                    w23 = q->getIntParam(sel21);
                if (period >= step)
                    w23 = q->getIntParam(sel21);
            } else {
                w23 = q->getIntParam(sel21);
                int b = q->getIntParam(sel21);
                int c = q->getIntParam(sel20);
                w23 -= ((b - c) / step) * period;
                if (w23 < q->getIntParam(sel20))
                    w23 = q->getIntParam(sel20);
                if (period >= step)
                    w23 = q->getIntParam(sel20);
            }
            total += (float)w23;
        }
        return total;
    }
    return total;
}
float BattleUnitPassive::getStUpPerByAliveCnt(int n)
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(94);
    float sum = 0;
    if (m_28->isBattleStart()) {
        for (unsigned int i = 0; i < list->count(); i++) {
            BattlePassiveParam* p = list->getObjectAtIndex(i);
            int alive = m_28->getMyParty()->getAliveNum();
            int a = p->getIntParam(5);
            int b = p->getIntParam(4);
            if (a == 1) {
                if (alive >= b) sum += p->getParam(n);
            } else {
                if (alive < b) sum += p->getParam(n);
            }
        }
    }
    return sum;
}
float BattleUnitPassive::getDefUpPer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(1);
    float a = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        a += list->getObjectAtIndex(i)->getParam(1);
    }
    a += 0.0f;
    list = getList(2);
    float b = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        b += list->getObjectAtIndex(i)->getParam(3);
    }
    a = a + b;
    list = getList(3);
    float c = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        c += list->getObjectAtIndex(i)->getParam(2);
    }
    a += c;
    list = getList(41);
    float d = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        d += list->getObjectAtIndex(i)->getParam(2);
    }
    d = a + d;
    list = getList(42);
    float e = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        e += list->getObjectAtIndex(i)->getParam(2);
    }
    float total = d + e;
    total += getStUpPerByHpCondition(1);
    total += getStUpPerBySkillGageCondition(1);
    total += getStUpPerByTurnNum(2);
    total += getRealtimeStUpPerByHpCondition(2);
    total += getStUpPerByAliveCnt(1);
    return total;
}
float BattleUnitPassive::getRealtimeDefUpPerByHpCondition() { return getRealtimeStUpPerByHpCondition(2); }
float BattleUnitPassive::getHealUpPer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(1);
    float a = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        a += list->getObjectAtIndex(i)->getParam(2);
    }
    a += 0.0f;
    list = getList(2);
    float b = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        b += list->getObjectAtIndex(i)->getParam(4);
    }
    a = a + b;
    list = getList(3);
    float c = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        c += list->getObjectAtIndex(i)->getParam(3);
    }
    a += c;
    list = getList(41);
    float d = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        d += list->getObjectAtIndex(i)->getParam(3);
    }
    d = a + d;
    list = getList(42);
    float e = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        e += list->getObjectAtIndex(i)->getParam(3);
    }
    float total = d + e;
    total += getStUpPerByHpCondition(2);
    total += getStUpPerBySkillGageCondition(2);
    total += getStUpPerByTurnNum(3);
    total += getRealtimeStUpPerByHpCondition(4);
    total += getStUpPerByAliveCnt(2);
    return total;
}
float BattleUnitPassive::getRealtimeHealUpPerByHpCondition() { return getRealtimeStUpPerByHpCondition(4); }
float BattleUnitPassive::getCriticalUpPer() {
    float a = 0;
    cocos2d::CCMutableArray<BattlePassiveParam*>* l = getList(1);
    for (unsigned i = 0; i < l->count(); i++) a += l->getObjectAtIndex(i)->getParam(3);
    a += 0.0f;
    float b = 0;
    l = getList(2);
    for (unsigned i = 0; i < l->count(); i++) b += l->getObjectAtIndex(i)->getParam(5);
    a += b;
    float c = 0;
    l = getList(3);
    for (unsigned i = 0; i < l->count(); i++) c += l->getObjectAtIndex(i)->getParam(4);
    a += c;
    float d = 0;
    l = getList(0x29);
    for (unsigned i = 0; i < l->count(); i++) d += l->getObjectAtIndex(i)->getParam(4);
    d = a + d;
    float e = 0;
    l = getList(0x2a);
    for (unsigned i = 0; i < l->count(); i++) e += l->getObjectAtIndex(i)->getParam(4);
    d = d + e;
    d += getStUpPerByHpCondition(3);
    d += getStUpPerBySkillGageCondition(3);
    return d + getStUpPerByAliveCnt(3);
}
float BattleUnitPassive::getHpUpPer() {
    float a = 0;
    cocos2d::CCMutableArray<BattlePassiveParam*>* l = getList(1);
    for (unsigned i = 0; i < l->count(); i++) a += l->getObjectAtIndex(i)->getParam(4);
    a += 0.0f;
    float b = 0;
    l = getList(2);
    for (unsigned i = 0; i < l->count(); i++) b += l->getObjectAtIndex(i)->getParam(6);
    a += b;
    float c = 0;
    l = getList(3);
    for (unsigned i = 0; i < l->count(); i++) c += l->getObjectAtIndex(i)->getParam(5);
    a += c;
    float d = 0;
    l = getList(0x29);
    for (unsigned i = 0; i < l->count(); i++) d += l->getObjectAtIndex(i)->getParam(5);
    d = a + d;
    float e = 0;
    l = getList(0x2a);
    for (unsigned i = 0; i < l->count(); i++) e += l->getObjectAtIndex(i)->getParam(5);
    return d + e;
}
float BattleUnitPassive::getResistBadState(int arg)
{
    int idx = arg - 1;
    float a = 0.0f;
    float z = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(4);
    for (unsigned int i = 0; i < list->count(); i++) {
        a += list->getObjectAtIndex(i)->getParam(idx);
    }
    a += z;
    float b = 0.0f;
    list = getList(0x49);
    for (unsigned int i = 0; i < list->count(); i++) {
        b += list->getObjectAtIndex(i)->getParam(idx);
    }
    return a + b;
}
float BattleUnitPassive::getDamageUpPer()
{
    float ret = 0.0f;
    if (m_28->getActionCount() >= 1) {
        cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x24);
        if (list->count() != 0) {
            float sum = 0.0f;
            for (unsigned int i = 0; i < list->count(); i++) {
                sum += list->getObjectAtIndex(i)->getParam(1);
            }
            ret = 0.0f;
            ret += sum;
        }
    }
    return ret;
}
extern bool FUNC_VA_SP_SKILL;
float BattleUnitPassive::getDecDamagePer(BattleUnit* unit, int type, bool flag)
{
    int element = unit->getElement();
    float result = 0.0f;
    float base = 0.0f;
    float total = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(8);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        total += p->getParam(0);
    }
    base = total + 0.0f;
    list = getList(5);
    float e = (float)element;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (p->getParam(0) == e)
            result += p->getParam(1);
    }
    result = base + result;
    list = getList(0x3e);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        for (int k = 0; k < 6; k++)
            if (p->getParam(k) == e)
                result += p->getParam(6);
    }
    list = getList(0x0e);
    for (unsigned int i = 0; i < list->count(); i++) {
        if (!flag)
            continue;
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (GameUtils::judgeBattlePercent(p->getParam(1)))
            result += p->getParam(0);
    }
    PvpFixedSettingMst* pvp = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
    if (pvp) {
        float cap = pvp->getMitigationCap(m_28->getOmniLevel());
        float lim = cap;
        if (!(cap >= 0.0f))
            lim = 50.0f;
        if (result > cap)
            result = lim;
    } else {
        if (m_28->getType() == 1 && result > 50.0f)
            result = 50.0f;
        if (FUNC_VA_SP_SKILL) {
            BattleManager* mgr = BattleState::shared()->getBattleManager();
            if (mgr && mgr->isVortexArena() && m_28->getType() == 2 && result > 50.0f)
                result = 50.0f;
        }
    }
    if (unit->getActionStatus()->getProcId() == 0x2728) {
        result -= unit->getActionStatus()->getMitigationPer(type, false);
        if (result < 0.0f)
            result = 0.0f;
    }
    void* raw = unit->getBattleUnitPassive();
    if (raw) {
        BattleUnitPassive* up = (BattleUnitPassive*)raw;
        float bonus = 0.0f;
        list = up->getList(0x2aff);
        for (unsigned int i = 0; i < list->count(); i++) {
            BattlePassiveParam* p = list->getObjectAtIndex(i);
            for (int k = 1; k <= 6; k++) {
                float v = p->getParam(k);
                if (type == k && v == 1.0f)
                    bonus += p->getParam(0);
            }
        }
        if (bonus > 0.0f)
            result = result - bonus;
        if (result < 0.0f)
            result = 0.0f;
    }
    return result;
}
float BattleUnitPassive::getTotalParam(int a1, int a2, int a3, int a4)
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(a1);
    if (list->count() == 0)
        return 0.0f;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (p->getParam(a3) == (float)a4)
            sum += p->getParam(a2);
    }
    return sum;
}
cocos2d::CCMutableArray<BattlePassiveParam*>* BattleUnitPassive::getList(int id)
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* ret = new cocos2d::CCMutableArray<BattlePassiveParam*>();
    ret->autorelease();
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattlePassiveParam* p = m_20->getObjectAtIndex(i);
        if (p->getProcID() == id && isEnable(p)) {
            ret->addObject(p);
        }
    }
    return ret;
}
int BattleUnitPassive::calcDecDamage(int a0, int a1, bool a2) {
    int dmg = a0;
    cocos2d::CCMutableArray<BattlePassiveParam*>* l = getList(8);
    for (unsigned i = 0; i < l->count(); i++) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        double d = dmg;
        double pct = p->getIntParam(0);
        dmg = (int)(d - CommonUtils::calcPercent(d, pct));
    }
    l = getList(5);
    for (unsigned i = 0; i < l->count(); i++) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (p->getIntParam(0) == a1) {
            double d = dmg;
            double pct = p->getIntParam(1);
            dmg = (int)(d - CommonUtils::calcPercent(d, pct));
        }
    }
    l = getList(0x3e);
    for (unsigned i = 0; i < l->count(); i++) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (p->getIntParam(0) == a1) { double d = dmg; double pct = p->getIntParam(6); dmg = (int)(d - CommonUtils::calcPercent(d, pct)); }
        if (p->getIntParam(1) == a1) { double d = dmg; double pct = p->getIntParam(6); dmg = (int)(d - CommonUtils::calcPercent(d, pct)); }
        if (p->getIntParam(2) == a1) { double d = dmg; double pct = p->getIntParam(6); dmg = (int)(d - CommonUtils::calcPercent(d, pct)); }
        if (p->getIntParam(3) == a1) { double d = dmg; double pct = p->getIntParam(6); dmg = (int)(d - CommonUtils::calcPercent(d, pct)); }
        if (p->getIntParam(4) == a1) { double d = dmg; double pct = p->getIntParam(6); dmg = (int)(d - CommonUtils::calcPercent(d, pct)); }
        if (p->getIntParam(5) == a1) { double d = dmg; double pct = p->getIntParam(6); dmg = (int)(d - CommonUtils::calcPercent(d, pct)); }
    }
    l = getList(0xe);
    for (unsigned i = 0; i < l->count(); i++) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (a2 && GameUtils::judgeBattlePercent(p->getParam(1))) {
            double d = dmg;
            double pct = p->getIntParam(0);
            dmg = (int)(d - CommonUtils::calcPercent(d, pct));
        }
    }
    return dmg > 1 ? dmg : 1;
}
int BattleUnitPassive::getTurnRecoverSkillGage()
{
    float total = 0;
    auto list = getList(9);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        total += p->getParam(0);
    }
    float r = 0;
    r += total;
    int v = (int)r;
    if (v > 9999)
        v = 10000;
    return v;
}
float BattleUnitPassive::getReviseHeartCrystalRecoverPer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0xa);
    if (list->count() == 0)
        return 0.0f;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(0);
    }
    float ret = 0.0f;
    ret += sum;
    return ret;
}
float BattleUnitPassive::getBattleCrystalDropUpPer(bool useA)
{
    float total = 0.0f;
    auto l0 = getList(0x13);
    if (l0->count() != 0) {
        for (unsigned int i = 0; i < l0->count(); i++) {
            BattlePassiveParam* p = l0->getObjectAtIndex(i);
            total += p->getParam(0);
        }
        total += 0.0f;
    } else {
        total = 0.0f;
    }
    total += getDropPerByHpCondition(0);
    if (useA) {
        float t1 = 0.0f;
        auto l1 = getList(0x1f);
        if (l1->count() != 0) {
            for (unsigned int i = 0; i < l1->count(); i++) {
                BattlePassiveParam* p = l1->getObjectAtIndex(i);
                t1 += p->getParam(1);
            }
        }
        total += t1;
        float t2 = 0.0f;
        auto l2 = getList(0x2afc);
        if (l2->count() != 0) {
            for (unsigned int i = 0; i < l2->count(); i++) {
                BattlePassiveParam* p = l2->getObjectAtIndex(i);
                t2 += p->getParam(2);
            }
        }
        total += t2;
        total += getSparkUpPerByHpCondition(1);
    }
    if (m_28->getActionCount() >= 1) {
        float t4 = 0.0f;
        auto l3 = getList(0x24);
        if (l3->count() != 0) {
            for (unsigned int i = 0; i < l3->count(); i++) {
                BattlePassiveParam* p = l3->getObjectAtIndex(i);
                t4 += p->getParam(2);
            }
        }
        total += t4;
    }
    return total;
}
float BattleUnitPassive::getDropPerByHpCondition(int a0) {
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(12);
    float sum = 0;
    for (unsigned i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        float pct = CommonUtils::getPercent(m_28->getTotalMaxHp(), m_28->getHp());
        int mode = p->getIntParam(6);
        float lim = p->getParam(5);
        if (mode == 1) {
            if (pct >= lim) sum += p->getParam(a0);
        } else {
            if (pct < lim) sum += p->getParam(a0);
        }
    }
    return sum;
}
float BattleUnitPassive::getSparkUpPerByHpCondition(int idx)
{
    float total = 0;
    auto list = getList(0x68);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnit* u = m_28;
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        float ratio = CommonUtils::getPercent(u->getTotalMaxHp(), u->getHp());
        int t = p->getIntParam(7);
        float thr = p->getParam(6);
        if (t == 1) {
            if (ratio >= thr)
                total += p->getParam(idx);
        } else if (ratio < thr) {
            total += p->getParam(idx);
        }
    }
    return total;
}
float BattleUnitPassive::getHeartCrystalDropUpPer(bool flag)
{
    float r = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x13);
    float base = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        r += list->getObjectAtIndex(i)->getParam(1);
    }
    r += base;
    r += getDropPerByHpCondition(1);
    if (flag) {
        list = getList(0x1f);
        float a = 0.0f;
        float b = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            b += list->getObjectAtIndex(i)->getParam(2);
        }
        r += b;
        list = getList(0x2afc);
        for (unsigned int i = 0; i < list->count(); i++) {
            a += list->getObjectAtIndex(i)->getParam(3);
        }
        r += a;
        r += getSparkUpPerByHpCondition(2);
    }
    if (m_28->getActionCount() >= 1) {
        list = getList(0x24);
        float c = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            c += list->getObjectAtIndex(i)->getParam(3);
        }
        r += c;
    }
    return r;
}
float BattleUnitPassive::getMaterialDropUpPer(bool flag)
{
    float r = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x13);
    float base = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        r += list->getObjectAtIndex(i)->getParam(2);
    }
    r += base;
    r += getDropPerByHpCondition(2);
    if (flag) {
        list = getList(0x1f);
        float a = 0.0f;
        float b = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            b += list->getObjectAtIndex(i)->getParam(3);
        }
        r += b;
        list = getList(0x2afc);
        for (unsigned int i = 0; i < list->count(); i++) {
            a += list->getObjectAtIndex(i)->getParam(4);
        }
        r += a;
        r += getSparkUpPerByHpCondition(3);
    }
    if (m_28->getActionCount() >= 1) {
        list = getList(0x24);
        float c = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            c += list->getObjectAtIndex(i)->getParam(4);
        }
        r += c;
    }
    return r;
}
float BattleUnitPassive::getZelDropUpPer(bool flag)
{
    float r = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x13);
    float base = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        r += list->getObjectAtIndex(i)->getParam(3);
    }
    r += base;
    r += getDropPerByHpCondition(3);
    if (flag) {
        list = getList(0x1f);
        float a = 0.0f;
        float b = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            b += list->getObjectAtIndex(i)->getParam(4);
        }
        r += b;
        list = getList(0x2afc);
        for (unsigned int i = 0; i < list->count(); i++) {
            a += list->getObjectAtIndex(i)->getParam(5);
        }
        r += a;
        r += getSparkUpPerByHpCondition(4);
    }
    if (m_28->getActionCount() >= 1) {
        list = getList(0x24);
        float c = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            c += list->getObjectAtIndex(i)->getParam(5);
        }
        r += c;
    }
    return r;
}
float BattleUnitPassive::getKarmaDropUpPer(bool a0) {
    float k = 0;
    cocos2d::CCMutableArray<BattlePassiveParam*>* l = getList(0x13);
    for (unsigned i = 0; i < l->count(); i++) k += l->getObjectAtIndex(i)->getParam(4);
    k += 0.0f;
    k += getDropPerByHpCondition(4);
    if (a0) {
        float a = 0;
        l = getList(0x1f);
        for (unsigned i = 0; i < l->count(); i++) a += l->getObjectAtIndex(i)->getParam(5);
        k += a;
        float b = 0;
        l = getList(0x2afc);
        for (unsigned i = 0; i < l->count(); i++) b += l->getObjectAtIndex(i)->getParam(6);
        k += b;
        k += getSparkUpPerByHpCondition(5);
    }
    return k;
}
void* BattleUnitPassive::getBattleUnitWithGroupOrder(BattlePassiveParam* p, int order) {
    BattleUnit* u;
    if (order != -1 && p->getParamSize() > order) {
        int group = (int)p->getParam(order);
        u = m_28->getBattleUnitWithGroupOrder(group);
        if (u == nullptr) u = m_28;
    } else {
        u = m_28;
    }
    return u;
}
float BattleUnitPassive::getRealtimeStUpPerByHpCondition(int idx)
{
    BattleUnit* u = m_28;
    float total = 0;
    auto list = getList(0x2e);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        float ratio = CommonUtils::getPercent(u->getTotalMaxHp(), u->getHp());
        float lo = p->getParam(idx);
        float hi = p->getParam(idx + 1);
        float diff = hi - lo;
        int inv = p->getIntParam(6);
        double dlo = lo;
        double add;
        if (inv != 0) add = CommonUtils::calcPercent(diff, 100.0f - ratio);
        else add = CommonUtils::calcPercent(diff, ratio);
        total += (float)(add + dlo);
    }
    return total;
}
float BattleUnitPassive::getAttackSkillUpPerByHpCondition(int idx)
{
    float total = 0;
    auto list = getList(0x67);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnit* u = m_28;
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        float ratio = CommonUtils::getPercent(u->getTotalMaxHp(), u->getHp());
        int t = p->getIntParam(4);
        float thr = p->getParam(3);
        if (t == 1) {
            if (ratio >= thr)
                total += p->getParam(idx);
        } else if (ratio < thr) {
            total += p->getParam(idx);
        }
    }
    return total;
}
bool BattleUnitPassive::exist(int id)
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattlePassiveParam* p = m_20->getObjectAtIndex(i);
        if (p->getProcID() == id && isEnable(p))
            return true;
    }
    return false;
}
int BattleUnitPassive::getDefeatRecoverSkillGage()
{
    int total = 0;
    auto list = getList(0xd);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (GameUtils::judgeBattlePercent(p->getParam(2))) {
            int lo = p->getIntParam(0);
            int hi = p->getIntParam(1);
            total += GameUtils::getBattleRandom(lo, hi);
        }
    }
    return total;
}
float BattleUnitPassive::getDefeatRecoverHpPer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0xf);
    if (list->count() == 0)
        return 0.0f;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (GameUtils::judgeBattlePercent(p->getParam(2))) {
            int lo = p->getIntParam(0);
            int hi = p->getIntParam(1);
            sum += GameUtils::getBattleRandom(lo, hi);
        }
    }
    return sum;
}
float BattleUnitPassive::getBattleEndRecoverHpPer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x10);
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int lo = p->getIntParam(0);
        int hi = p->getIntParam(1);
        sum += (float)GameUtils::getBattleRandom(lo, hi);
    }
    return sum;
}
float BattleUnitPassive::getDorainHpPer()
{
    float total = 0;
    auto list = getList(0x11);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (GameUtils::judgeBattlePercent(p->getParam(2))) {
            int lo = p->getParam(0);
            int hi = p->getParam(1);
            total += GameUtils::getBattleRandom(lo, hi);
        }
    }
    return total;
}
float BattleUnitPassive::getGiveBadStatePer(int id)
{
    float total = 0;
    auto l = getList(0x14);
    float ef = (float)id;
    for (unsigned int i = 0; i < l->count(); i++) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (p->getParam(0) == ef) {
            total += p->getParam(1);
        }
        if (p->getParam(2) == ef) {
            total += p->getParam(3);
        }
        if (p->getParam(4) == ef) {
            total += p->getParam(5);
        }
        if (p->getParam(6) == ef) {
            total += p->getParam(7);
        }
    }
    return total;
}
bool BattleUnitPassive::isEnable(BattlePassiveParam* p)
{
    if (p->isLeaderSkill()) {
        if (m_28->existUnitBuff(0x3c))
            return false;
        if (!m_28->getIsPVPSkillLeaderEnabled())
            return false;
    }
    if (p != nullptr) {
        int type = p->getPassiveType();
        if ((unsigned int)type <= 13) {
            unsigned int bit = 1u << type;
            if (bit & 0x3208) {
                if (m_28->existUnitBuff(0x93))
                    return false;
            } else if (bit & 0x104) {
                if (m_28->existUnitBuff(0x92))
                    return false;
                if (!m_28->getIsPVPSphereEnabled())
                    return false;
                if (type == 3 && m_28->existUnitBuff(0x93))
                    return false;
            }
        }
    }
    if (p->isSphereFlg()) {
        if (m_28->existUnitBuff(0x2713))
            return false;
    }
    return true;
}
bool BattleUnitPassive::isEnableSpExs(BattlePassiveParam* param)
{
    if (param) {
        int type = param->getPassiveType();
        switch (type) {
        case 2:
        case 8:
            if (m_28->existUnitBuff(0x92)) return false;
            if (!m_28->getIsPVPSphereEnabled()) return false;
            if (type != 3) break;
        case 3:
        case 9:
        case 12:
        case 13:
            if (m_28->existUnitBuff(0x93)) return false;
            break;
        }
    }
    return true;
}
int BattleUnitPassive::getBattleEndRecoverSkillGage()
{
    int total = 0;
    auto list = getList(0x17);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int lo = p->getIntParam(0);
        int hi = p->getIntParam(1);
        total += GameUtils::getBattleRandom(lo, hi);
    }
    return total;
}
float BattleUnitPassive::getDamageRecoverHpPer()
{
    int total = 0;
    auto l = getList(0x18);
    for (unsigned int i = 0; i < l->count(); i++) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (GameUtils::judgeBattlePercent(p->getParam(2))) {
            int lo = (int)p->getParam(0);
            int hi = (int)p->getParam(1);
            total += GameUtils::getBattleRandom(lo, hi);
        }
    }
    return (float)total;
}
int BattleUnitPassive::getDamageRecoverSkillGage()
{
    int total = 0;
    auto l = getList(0x19);
    for (unsigned int i = 0; i < l->count(); i++) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (GameUtils::judgeBattlePercent(p->getParam(2))) {
            int lo = (int)p->getParam(0);
            int hi = (int)p->getParam(1);
            total += GameUtils::getBattleRandom(lo, hi);
        }
    }
    return total;
}
int BattleUnitPassive::getSparkIncBraveBurstGage()
{
    int total = 0;
    auto l = getList(0x2f);
    for (unsigned int i = 0; i < l->count(); i++) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (GameUtils::judgeBattlePercent(p->getParam(2))) {
            int lo = (int)p->getParam(0);
            int hi = (int)p->getParam(1);
            total += GameUtils::getBattleRandom(lo, hi);
        }
    }
    return total;
}
int BattleUnitPassive::getUseBraveBurstGageDecPer()
{
    int total = 0;
    auto l = getList(0x31);
    for (unsigned int i = 0; i < l->count(); i++) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (GameUtils::judgeBattlePercent(p->getParam(2))) {
            int lo = (int)p->getParam(0);
            int hi = (int)p->getParam(1);
            total += GameUtils::getBattleRandom(lo, hi);
        }
    }
    return total;
}
float BattleUnitPassive::getDamageReflectPer()
{
    int total = 0;
    auto l = getList(0x1a);
    for (unsigned int i = 0; i < l->count(); i++) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (GameUtils::judgeBattlePercent(p->getParam(2))) {
            int lo = (int)p->getParam(0);
            int hi = (int)p->getParam(1);
            total += GameUtils::getBattleRandom(lo, hi);
        }
    }
    return (float)total;
}
float BattleUnitPassive::getTargetdChangePer()
{
    float sum = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(27);
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(0);
    }
    cocos2d::CCMutableArray<BattlePassiveParam*>* list2 = getList(28);
    for (unsigned int i = 0; i < list2->count(); i++) {
        BattlePassiveParam* p = list2->getObjectAtIndex(i);
        float maxHp = (float)m_28->getMaxHp();
        float hp = (float)m_28->getHp();
        float pct = CommonUtils::getPercent(maxHp, hp);
        int kind = p->getIntParam(2);
        float limit = p->getParam(1);
        if (kind == 1) {
            if (pct >= limit) {
                sum += p->getParam(0);
            }
        } else {
            if (pct < limit) {
                sum += p->getParam(0);
            }
        }
    }
    return sum;
}
bool BattleUnitPassive::isIgnoreDefReserve() {
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(29);
    float sum = 0;
    for (unsigned i = 0; i < list->count(); i++) sum += list->getObjectAtIndex(i)->getParam(0);
    return sum >= 100.0f;
}
bool BattleUnitPassive::isIgnoreDef()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(29);
    float sum = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(0);
    }
    return GameUtils::judgeBattlePercent(sum);
}
float BattleUnitPassive::getSparkDamageUpPer()
{
    float total = 0;
    auto l = getList(0x1f);
    for (unsigned int i = 0; i < l->count(); i++) {
        total += l->getObjectAtIndex(i)->getParam(0);
    }
    auto l2 = getList(0x2afc);
    for (unsigned int i = 0; i < l2->count(); i++) {
        total += l2->getObjectAtIndex(i)->getParam(1);
    }
    return total;
}
float BattleUnitPassive::getSparkCritiCalUpPer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(100);
    float sum = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (GameUtils::judgeBattlePercent(p->getParam(0))) {
            sum += p->getParam(1);
        }
    }
    return sum;
}
float BattleUnitPassive::getSkillGageUpPer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(32);
    float sum = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(0);
    }
    return sum;
}
int BattleUnitPassive::getTurnRecoverHp()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(33);
    int total = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int lo = (int)p->getParam(0);
        int r = GameUtils::getBattleRandom(lo, (int)p->getParam(1));
        float pct = p->getParam(2);
        total += m_28->calcBuffRecover(m_28, pct, r);
    }
    return total;
}
float BattleUnitPassive::getCriticalDamageRate()
{
    float total = 0;
    auto l = getList(0x22);
    for (unsigned int i = 0; i < l->count(); i++) {
        total += l->getObjectAtIndex(i)->getParam(0);
    }
    auto l2 = getList(0x2afd);
    for (unsigned int i = 0; i < l2->count(); i++) {
        total += l2->getObjectAtIndex(i)->getParam(1);
    }
    return total;
}
int BattleUnitPassive::getAttackBBInc()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(35);
    int sum = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (CommonUtils::judgePercent(p->getParam(2))) {
            void* seed = UserState::shared()->getFixRandomSeed();
            int lo = (int)p->getParam(0);
            int hi = (int)p->getParam(1);
            int r;
            if (seed == 0) {
                r = CommonUtils::getRandom(lo, hi);
            } else {
                r = GameUtils::getBattleRandom(lo, hi);
            }
            sum += r;
        }
    }
    return sum;
}
int BattleUnitPassive::getActionCount()
{
    float total = 0;
    auto l = getList(0x24);
    for (unsigned int i = 0; i < l->count(); i++) {
        total += l->getObjectAtIndex(i)->getParam(0);
    }
    return (int)total;
}
int BattleUnitPassive::getReActionCount()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x3e7);
    if (list->count() == 0)
        return 0;
    int n = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int cnt = (int)p->getParam(0);
        float pct = p->getParam(1);
        if (cnt >= 1) {
            do {
                n += CommonUtils::judgePercent(pct);
                cnt--;
            } while (cnt != 0);
        }
    }
    return n;
}
int BattleUnitPassive::getHitInc()
{
    float total = 0;
    auto l = getList(0x25);
    for (unsigned int i = 0; i < l->count(); i++) {
        total += l->getObjectAtIndex(i)->getParam(0);
    }
    return (int)total;
}
int BattleUnitPassive::getConvertAtk() { return getConvertStatus(1); }
int BattleUnitPassive::getConvertStatus(int status)
{
    int total = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattlePassiveParam* p = m_20->getObjectAtIndex(i);
        if (p->getProcID() == 0x28) {
            float pct = p->getParam(status);
            long long base = 0;
            int kind = (int)p->getParam(0) - 1;
            switch (kind) {
            case 0:
                base = m_28->getTotalAtk(true, true, false);
                break;
            default:
                break;
            case 1:
                base = m_28->getTotalDef(true, true, false);
                break;
            case 2:
                base = m_28->getTotalHeal(true, true, false);
                break;
            case 3:
                base = m_28->getTotalMaxHp(true, true);
                break;
            }
            total = (int)(CommonUtils::calcPercent((double)base, (double)pct) + (double)total);
        }
    }
    return total;
}
int BattleUnitPassive::getConvertDef() { return getConvertStatus(2); }
int BattleUnitPassive::getConvertHeal() { return getConvertStatus(3); }
long long BattleUnitPassive::getConvertBaseStatus(int t) {
    switch (t) {
    case 1: return m_28->getTotalAtk(true, true, false);
    case 2: return m_28->getTotalDef(true, true, false);
    case 3: return m_28->getTotalHeal(true, true, false);
    case 4: return m_28->getTotalMaxHp(true, true);
    }
    return 0;
}
float BattleUnitPassive::getBaseCriticalDamageResist()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(52);
    float a = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        a += list->getObjectAtIndex(i)->getParam(0);
    }
    cocos2d::CCMutableArray<BattlePassiveParam*>* list2 = getList(53);
    a += 0.0f;
    float b = 0;
    for (unsigned int i = 0; i < list2->count(); i++) {
        b += list2->getObjectAtIndex(i)->getParam(0);
    }
    return a + b;
}
float BattleUnitPassive::getPassiveCriticalDamageResist()
{
    float first = 0.0f;
    float second = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x34);
    if (list->count() != 0) {
        first = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            first += list->getObjectAtIndex(i)->getParam(1);
        }
        float zero = 0.0f;
        first += zero;
    }
    list = getList(0x35);
    if (list->count() != 0) {
        for (unsigned int i = 0; i < list->count(); i++) {
            second += list->getObjectAtIndex(i)->getParam(1);
        }
    }
    return first + second;
}
float BattleUnitPassive::getBaseStrongElementDamageResistPer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x35);
    if (list->count() == 0)
        return 0.0f;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(2);
    }
    float ret = 0.0f;
    ret += sum;
    return ret;
}
float BattleUnitPassive::getPassiveStrongElementDamageResistPer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x35);
    if (list->count() == 0)
        return 0.0f;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(3);
    }
    float ret = 0.0f;
    ret += sum;
    return ret;
}
float BattleUnitPassive::getBaseCriticalResistPer()
{
    float first = 0.0f;
    float second = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x2d);
    if (list->count() != 0) {
        first = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            first += list->getObjectAtIndex(i)->getParam(0);
        }
        float zero = 0.0f;
        first += zero;
    }
    list = getList(0x35);
    if (list->count() != 0) {
        for (unsigned int i = 0; i < list->count(); i++) {
            second += list->getObjectAtIndex(i)->getParam(4);
        }
    }
    return first + second;
}
float BattleUnitPassive::getPassiveCriticalResistPer()
{
    float a = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x2d);
    for (unsigned int i = 0; i < list->count(); i++) {
        a += list->getObjectAtIndex(i)->getParam(1);
    }
    float b = 0.0f;
    list = getList(0x35);
    for (unsigned int i = 0; i < list->count(); i++) {
        b += list->getObjectAtIndex(i)->getParam(5);
    }
    return a + b;
}
float BattleUnitPassive::getBaseBattleCrystalDropResistPer()
{
    float first = 0.0f;
    float second = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x33);
    if (list->count() != 0) {
        first = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            first += list->getObjectAtIndex(i)->getParam(0);
        }
        float zero = 0.0f;
        first += zero;
    }
    list = getList(0x35);
    if (list->count() != 0) {
        for (unsigned int i = 0; i < list->count(); i++) {
            second += list->getObjectAtIndex(i)->getParam(6);
        }
    }
    return first + second;
}
float BattleUnitPassive::getPassiveBattleCrystalDropResistPer()
{
    float first = 0.0f;
    float second = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x33);
    if (list->count() != 0) {
        first = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            first += list->getObjectAtIndex(i)->getParam(1);
        }
        float zero = 0.0f;
        first += zero;
    }
    list = getList(0x35);
    if (list->count() != 0) {
        for (unsigned int i = 0; i < list->count(); i++) {
            second += list->getObjectAtIndex(i)->getParam(7);
        }
    }
    return first + second;
}
float BattleUnitPassive::getBaseHeartCrystalDropResistPer()
{
    float first = 0.0f;
    float second = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x33);
    if (list->count() != 0) {
        first = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            first += list->getObjectAtIndex(i)->getParam(2);
        }
        float zero = 0.0f;
        first += zero;
    }
    list = getList(0x35);
    if (list->count() != 0) {
        for (unsigned int i = 0; i < list->count(); i++) {
            second += list->getObjectAtIndex(i)->getParam(8);
        }
    }
    return first + second;
}
float BattleUnitPassive::getPassiveHeartCrystalDropResistPer()
{
    float first = 0.0f;
    float second = 0.0f;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x33);
    if (list->count() != 0) {
        first = 0.0f;
        for (unsigned int i = 0; i < list->count(); i++) {
            first += list->getObjectAtIndex(i)->getParam(3);
        }
        float zero = 0.0f;
        first += zero;
    }
    list = getList(0x35);
    if (list->count() != 0) {
        for (unsigned int i = 0; i < list->count(); i++) {
            second += list->getObjectAtIndex(i)->getParam(9);
        }
    }
    return first + second;
}
float BattleUnitPassive::getGuardUpPer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x3a);
    if (list->count() == 0)
        return 0.0f;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(0);
    }
    float ret = 0.0f;
    ret += sum;
    return ret;
}
int BattleUnitPassive::getGuardDmgRecoverSkillGagePer()
{
    float total = 0;
    auto list = getList(0x3b);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        total += p->getParam(0);
    }
    float r = 0;
    r += total;
    return (int)r;
}
int BattleUnitPassive::getGuardDmgRecoverSkillGage()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x3b);
    if (list->count() == 0)
        return 0;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(1);
    }
    float ret = 0.0f;
    ret += sum;
    return (int)ret;
}
int BattleUnitPassive::getGuardRecoverSkillGagePer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x3d);
    if (list->count() == 0)
        return 0;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(0);
    }
    float ret = 0.0f;
    ret += sum;
    return (int)ret;
}
int BattleUnitPassive::getGuardRecoverSkillGage()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x3d);
    if (list->count() == 0)
        return 0;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(1);
    }
    float ret = 0.0f;
    ret += sum;
    return (int)ret;
}
float BattleUnitPassive::getStrongElementDamageUp()
{
    float total = 0;
    for (int i = 0; i < 6; i++) {
        int elem = m_28->getElement();
        auto l = getList(0x32);
        float sum = 0;
        float ef = (float)elem;
        for (unsigned int j = 0; j < l->count(); j++) {
            BattlePassiveParam* p = l->getObjectAtIndex(j);
            if (p->getParam(i) == ef) {
                sum += p->getParam(6);
            }
        }
        total += sum;
    }
    return total;
}
float BattleUnitPassive::getGuardAtkUpPer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(60);
    for (unsigned int i = 0; i < list->count(); i++) {
        list->getObjectAtIndex(i)->getParam(0);
    }
    return 0.0f;
}
float BattleUnitPassive::getGuardDefUpPer()
{
    auto l = getList(0x3c);
    for (unsigned int i = 0; i < l->count(); i++) {
        l->getObjectAtIndex(i)->getParam(1);
    }
    return 0;
}
float BattleUnitPassive::getGuardHealUpPer()
{
    auto l = getList(0x3c);
    for (unsigned int i = 0; i < l->count(); i++) {
        l->getObjectAtIndex(i)->getParam(2);
    }
    return 0;
}
float BattleUnitPassive::getGuardCriticalUpPer()
{
    auto l = getList(0x3c);
    for (unsigned int i = 0; i < l->count(); i++) {
        l->getObjectAtIndex(i)->getParam(3);
    }
    return 0;
}
int BattleUnitPassive::getDropMaterialDefaultResist(int arg)
{
    int idx = arg != 0 ? 2 : 0;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x44);
    if (list->count() == 0)
        return 0;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(idx);
    }
    float ret = 0.0f;
    ret += sum;
    return (int)ret;
}
int BattleUnitPassive::getDropMaterialUpResist(int arg)
{
    int idx = arg != 0 ? 3 : 1;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x44);
    if (list->count() == 0)
        return 0;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(idx);
    }
    float ret = 0.0f;
    ret += sum;
    return (int)ret;
}
int BattleUnitPassive::getDropZelDefaultResist()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x44);
    if (list->count() == 0)
        return 0;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(4);
    }
    float ret = 0.0f;
    ret += sum;
    return (int)ret;
}
int BattleUnitPassive::getDropZelUpResist()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x44);
    if (list->count() == 0)
        return 0;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(5);
    }
    float ret = 0.0f;
    ret += sum;
    return (int)ret;
}
int BattleUnitPassive::getDropKarmaDefaultResist()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x44);
    if (list->count() == 0)
        return 0;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(6);
    }
    float ret = 0.0f;
    ret += sum;
    return (int)ret;
}
int BattleUnitPassive::getDropKarmaUpResist()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x44);
    if (list->count() == 0)
        return 0;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(7);
    }
    float ret = 0.0f;
    ret += sum;
    return (int)ret;
}
int BattleUnitPassive::getCounterBadStatePer(int arg)
{
    int idx = arg - 1;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x47);
    if (list->count() == 0)
        return 0;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(idx);
    }
    return (int)sum;
}
int BattleUnitPassive::getIncNormalDamCatPer()
{
    int total = 0;
    auto l = getList(0x80);
    for (unsigned int i = 0; i < l->count(); i++) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (!p) continue;
        int a = p->getIntParam(0);
        int b = p->getIntParam(1);
        if (GameUtils::judgeBattlePercent((float)a)) {
            int t = b + total;
            total = t < 100 ? t : 100;
        }
    }
    return total;
}
int BattleUnitPassive::getIncNormalDamCatHitAddPer(int n)
{
    if (n >= 1) {
        auto l = getList(0x80);
        for (unsigned int i = 0; i < l->count(); i++) {
            BattlePassiveParam* p = l->getObjectAtIndex(i);
            if (!p) continue;
            int a = p->getIntParam(2);
            int b = p->getIntParam(3);
            bool hit = GameUtils::judgeBattlePercent((float)a);
            if (n != 0 && hit) {
                double r = CommonUtils::calcPercent((double)n, (double)b);
                int v = (int)((double)n - r);
                n = v < 0 ? 0 : v;
            }
        }
    }
    return n;
}
bool BattleUnitPassive::judgeCounterBadState(int level)
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x47);
    if (list->count() == 0)
        return false;
    int lv = level - 1;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = (i < m_20->count()) ? m_20->getObjectAtIndex(i) : nullptr;
        if (GameUtils::judgeBattlePercent((float)(int)p->getParam(lv)))
            return true;
    }
    return false;
}
BattlePassiveParam* BattleUnitPassive::get(int id) {
    cocos2d::CCMutableArray<BattlePassiveParam*>* l = getList(id);
    if (l->count() == 0) return nullptr;
    return l->getObjectAtIndex(0);
}
void* BattleUnitPassive::getList() { return m_20; }
cocos2d::CCMutableArray<BattlePassiveParam*>* BattleUnitPassive::getListType(int id)
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* ret = new cocos2d::CCMutableArray<BattlePassiveParam*>();
    ret->autorelease();
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattlePassiveParam* p = m_20->getObjectAtIndex(i);
        if (p->getPassiveType() == id && isEnable(p)) {
            ret->addObject(p);
        }
    }
    return ret;
}
cocos2d::CCMutableArray<BattlePassiveParam*>* BattleUnitPassive::getListSpExs() {
    cocos2d::CCMutableArray<BattlePassiveParam*>* ret = new cocos2d::CCMutableArray<BattlePassiveParam*>();
    ret->autorelease();
    for (unsigned i = 0; i < m_20->count(); i++) {
        BattlePassiveParam* p = m_20->getObjectAtIndex(i);
        bool keep = true;
        if (p) {
            int t = p->getPassiveType();
            if ((unsigned)t <= 13) {
                if ((1u << t) & 0x3208) {
                    keep = !m_28->existUnitBuff(0x93);
                } else if ((1u << t) & 0x104) {
                    if (m_28->existUnitBuff(0x92)) keep = false;
                    else if (!m_28->getIsPVPSphereEnabled()) keep = false;
                    else if (t == 3) keep = !m_28->existUnitBuff(0x93);
                }
            }
        }
        if (keep) ret->addObject(p);
    }
    return ret;
}
float BattleUnitPassive::getTotalParam(cocos2d::CCMutableArray<BattlePassiveParam*>* list, int idx)
{
    float total = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        total += p->getParam(idx);
    }
    return total;
}
int BattleUnitPassive::getTurnBattleCrystal() { return m_18; }
void BattleUnitPassive::setTurnBattleCrystal(int a0) { m_18 = a0; }
void BattleUnitPassive::incTurnBattleCrystal(int a0) { m_18 += a0; }
void* BattleUnitPassive::getBattleUnitWithGroupOrder(int order) {
    BattleUnit* u = m_28->getBattleUnitWithGroupOrder(order);
    if (u != nullptr) return u;
    return m_28;
}
int BattleUnitPassive::getParamMaxOver(int arg)
{
    int ret = 0;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x8f);
    if (list->count() == 0)
        return 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (p == nullptr)
            continue;
        if (p->getParamSize() <= arg)
            continue;
        int v = (int)p->getParam(arg);
        if (v > 0 && ret < v)
            ret = v;
    }
    return ret;
}
bool BattleUnitPassive::isSubElement(int element)
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x66);
    if (list->count() == 0)
        return false;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if ((int)p->getParam(0) == element)
            return true;
        if ((int)p->getParam(1) == element)
            return true;
        if ((int)p->getParam(2) == element)
            return true;
        if ((int)p->getParam(3) == element)
            return true;
        if ((int)p->getParam(4) == element)
            return true;
        if ((int)p->getParam(5) == element)
            return true;
    }
    return false;
}
bool BattleUnitPassive::isMultiPassiveInvalid(BattlePassiveParam* p) {
    if (p != nullptr) p->getProcID();
    return true;
}
std::string BattleUnitPassive::getMultiBuffPassiveInvalidList(bool a, bool b) {
    return "";
}
float BattleUnitPassive::getBraveBurstRagePer()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = getList(0x11172);
    if (list->count() == 0)
        return 0.0f;
    float sum = 0.0f;
    for (unsigned int i = 0; i < list->count(); i++) {
        sum += list->getObjectAtIndex(i)->getParam(0);
    }
    float ret = 0.0f;
    ret += sum;
    return ret;
}
