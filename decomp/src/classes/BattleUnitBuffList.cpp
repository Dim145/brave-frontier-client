// BattleUnitBuffList: functions in the order of the library
#include "BattleUnitBuffList.hpp"
#include "BattleParty.hpp"
#include "BattlePassiveParam.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitBadState.hpp"
#include "BattleUnitBadStateList.hpp"
#include "BattleUnitBuff.hpp"
#include "BattleUnitPassive.hpp"
#include "BattleUnitState.hpp"
#include "ChallengeArenaSettingInfo.hpp"
#include "CommonUtils.hpp"
#include "EnemyParty.hpp"
#include "GameUtils.hpp"
#include "PvpFixedSettingMst.hpp"
#include "PvpFixedSettingMstList.hpp"
#include <algorithm>
using namespace cocos2d;

BattleUnitBuffList::BattleUnitBuffList(BattleUnit* u) {
    m_20 = new cocos2d::CCMutableArray<BattleUnitBuff*>();
    m_18 = u;
    m_28 = false;
}
BattleUnitBuffList::~BattleUnitBuffList() {
    m_20->release();
}
void BattleUnitBuffList::update()
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (!b->isDispIcon()) b->decDispIconTimer();
    }
}
void BattleUnitBuffList::removeAllObjects() {
    m_20->removeAllObjects();
}
void BattleUnitBuffList::removeObject(int id, int type)
{
    cocos2d::CCMutableArray<BattleUnitBuff*>* removed = new cocos2d::CCMutableArray<BattleUnitBuff*>();
    removed->autorelease();
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        int bid = p->getBuffID();
        if (type == 0) {
            if (bid == id) removed->addObject(p);
        } else {
            int t = p->getType();
            if (bid == id && t == type) removed->addObject(p);
        }
    }
    m_20->removeObjectsInArray(removed);
}
void BattleUnitBuffList::removeObject(BattleUnitBuff* b) {
    if (b) m_20->removeObject(b);
}
void BattleUnitBuffList::removePassiveObjects() {
    cocos2d::CCMutableArray<BattleUnitBuff*>* arr = new cocos2d::CCMutableArray<BattleUnitBuff*>();
    arr->autorelease();
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getType() == 3) arr->addObject(b);
    }
    m_20->removeObjectsInArray(arr);
}
void BattleUnitBuffList::removeDispObjects()
{
    cocos2d::CCMutableArray<BattleUnitBuff*>* arr = new cocos2d::CCMutableArray<BattleUnitBuff*>();
    arr->autorelease();
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getType() == 4) arr->addObject(b);
    }
    m_20->removeObjectsInArray(arr);
}
int BattleUnitBuffList::getCount() { return m_20->count(); }
void BattleUnitBuffList::load(int a0, int a1, int a2, std::string a3, int a4, bool a5) {
    BattleUnitBuff* b = new BattleUnitBuff(m_18);
    b->setBuffID(a0);
    b->setType(a1);
    b->setElement(a2);
    b->setParams(a3);
    b->setRestTurn(a4);
    b->setDispIconTimer(0);
    b->setUltimateSkillFlg(a5);
    m_20->addObject(b);
}
void BattleUnitBuffList::setUpData(int a, int b, int c, std::string s, int d, bool e)
{
    BattleUnitBuff* buff = static_cast<BattleUnitBuff*>(getObject(a, b, c, e, false));
    bool isNew = false;
    if (!buff) {
        buff = new BattleUnitBuff(m_18);
        isNew = true;
    }
    buff->setBuffID(a);
    buff->setType(b);
    buff->setElement(c);
    buff->setParams(s);
    buff->setRestTurn(d);
    buff->setDispIconTimer(0);
    buff->setUltimateSkillFlg(e);
    if (isNew) {
        m_20->addObject(buff);
    }
}
void* BattleUnitBuffList::getObject(int a1, int a2, int a3, bool a4, bool a5)
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == a1 && b->getType() == a2 && b->getElement() == a3) {
            if (b->getUltimateSkillFlg() == a4 && b->getDbbSkillFlg() == a5) return b;
        }
    }
    return nullptr;
}
void* BattleUnitBuffList::set(int a, int b, int c, float d, int e, bool f, bool g) {
    return set(a, b, c, CommonUtils::FloatToString(d, -1), e, 0, f, g);
}
BattleUnitBuff* BattleUnitBuffList::set(int a, int b, int c, std::string s, int d, int e, bool f, bool g)
{
    return (BattleUnitBuff*)setMain(a, b, c, s, d, e, f, false, 0, true, false, g);
}
BattleUnitBuff* BattleUnitBuffList::set(int a0, int a1, int a2, int a3, int a4, bool a5, bool a6) {
    return set(a0, a1, a2, CommonUtils::IntToString(a3), a4, 0, a5, a6);
}
void* BattleUnitBuffList::set(int a, int b, int c, std::string s, int d, bool e, bool f) {
    return set(a, b, c, s, d, 0, e, f);
}
void* BattleUnitBuffList::set(int a0, int a1, int a2, float a3, int a4, int a5, bool a6, bool a7)
{
    return set(a0, a1, a2, CommonUtils::FloatToString(a3, -1), a4, a5, a6, a7);
}
BattleUnitBuff* BattleUnitBuffList::set(int a0, int a1, int a2, int a3, int a4, int a5, bool a6, bool a7) {
    return set(a0, a1, a2, CommonUtils::IntToString(a3), a4, a5, a6, a7);
}
BattleUnitBuff* BattleUnitBuffList::setMain(int a1, int a2, int a3, std::string a4, int a5, int a6, bool a7, bool a8, int a9, bool a10, bool a11, bool a12)
{
    BattleUnitBuff* buff = nullptr;
    BattleUnitBuff* found = nullptr;
    if (a5 >= 0 && m_18->isPlayerUnit()) {
        int i = 0;
        int sum = 0;
        EnemyParty* enemy = (EnemyParty*)BattleState::shared()->getEnemyParty();
        BattleParty* player = BattleState::shared()->getPlayerParty();
        if (enemy->getCount() >= 1) {
            i = 0;
            do {
                BattleUnit* unit = enemy->getEnemyUnit(i);
                if (unit->m_180) {
                    std::map<int, int>* mp = unit->getBuffManipMap();
                    std::map<int, int>::iterator it = mp->begin();
                    if (it->first == 0) {
                        sum += it->second;
                    } else {
                        it = mp->find(a1);
                        if (it != mp->end()) sum += it->second;
                    }
                }
                i++;
            } while (i < enemy->getCount());
        }
        BattleUnit* owner = m_18;
        std::map<int, int>* om = owner->getBuffManipMap();
        if (om->size() != 0 && owner->m_180) {
            std::map<int, int>::iterator it = om->begin();
            if (it->first == 0) sum += it->second;
            std::map<int, int>::iterator it2 = om->find(a1);
            if (it2 != om->end()) sum += it2->second;
        }
        std::map<int, int>& pm = player->m_18;
        if (pm.size() != 0) {
            std::map<int, int>::iterator it = pm.begin();
            if (it->first == 0) sum += it->second;
            std::map<int, int>::iterator it2 = pm.find(a1);
            if (it2 != pm.end()) sum += it2->second;
        }
        a5 = sum + a5;
        if ((unsigned int)(a1 - 0x9d) >= 2u && a5 < 1) return nullptr;
    }
    if (a3 != 0 && m_18->getElement() != a3) return nullptr;
    if (a8) {
        BattleUnitBuff* b = getSameBuff(a1);
        if (b && b->getEvaluateValud() > a9) return nullptr;
    }
    if (a2 == 4 && exist(a1)) return nullptr;
    if (exist(0x290e) && (a2 == 0xc || a2 == 0x5b)) return nullptr;
    found = (BattleUnitBuff*)getObject(a1, a2, a3, a7, a12);
    if (!found && (a7 || a12)) {
        if (a7) {
            found = (BattleUnitBuff*)getObject(a1, a2, a3, false, true);
        } else {
            found = (BattleUnitBuff*)getObject(a1, a2, a3, true, false);
        }
    }
    if (found) {
        m_20->removeObject(found, true);
        if ((a1 & ~3) == 0x74) a4 = found->getParams();
        a6 = 0;
    }
    buff = new BattleUnitBuff(m_18);
    buff->setBuffID(a1);
    buff->setType(a2);
    buff->setElement(a3);
    buff->setParams(a4);
    buff->setRestTurn(a5);
    buff->setDispIconTimer(a6);
    buff->setUltimateSkillFlg(a7);
    buff->setDbbSkillFlg(a12);
    m_20->addObject(buff);
    effectPlay(a10, a1, a6);
    if (!a8 && m_18 && m_18->isRaidBoss()) raidSharingBuffListAdd(buff);
    if (exist(0x290e)) {
        removeObject(0xc, 0);
        removeObject(0x5b, 0);
    }
    return buff;
}
BattleUnitBuff* BattleUnitBuffList::getSameBuff(int id) {
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* u = m_20->getObjectAtIndex(i);
        if (u->getBuffID() == id) return u;
    }
    return nullptr;
}
bool BattleUnitBuffList::exist(int id)
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == id) return true;
    }
    return false;
}
void BattleUnitBuffList::effectPlay(bool a1, int a2, int a3) {
    if (!a1) return;
    int id = 0;
    if (a2 == 2) id = 0x1ae;
    if (a2 == 4) id = 0x1b8;
    if (a2 == 6) id = 0x1c2;
    if (id == 0) return;
    cocos2d::CCSize sz = m_18->getAnimeSize();
    float x = m_18->getX() + sz.width * -0.5f;
    float y = m_18->getY() - sz.height;
    cocos2d::CCRect r(x, y, sz.width, sz.height);
    GameUtils::playEffectWithGroupID(2, CommonUtils::IntToString(id), r, a3, 2000);
}
void BattleUnitBuffList::raidSharingBuffListAdd(BattleUnitBuff* buff)
{
    std::string key = "";
    if (buff) {
        int id = buff->getBuffID();
        switch (id) {
        case 2: case 4: case 6: case 17: case 18: case 19: case 20: case 61: case 62: case 63: {
            std::string boss = m_18->getRaidBossID();
            std::string monster = m_18->getRaidBossMonsterID();
            std::string eval = CommonUtils::IntToString(buff->getEvaluateValud());
            std::string type = CommonUtils::IntToString(buff->getType());
            std::string elem = CommonUtils::IntToString(buff->getElement());
            std::string params = buff->getParams();
            std::string rest = CommonUtils::IntToString(buff->getRestTurn());
            std::string disp = CommonUtils::IntToString(buff->getDispIconTimer());
            std::string ult = CommonUtils::IntToString(buff->getUltimateSkillFlg());
            std::string dbb = CommonUtils::IntToString(buff->getDbbSkillFlg());
            std::string s1 = type + "%" + elem + "%" + params + "%" + rest + "%" + disp;
            key = boss + ":" + monster + ":" + CommonUtils::IntToString(id) + ":" + eval + ":" + s1 + ":" + ult + ":" + dbb;
            break;
        }
        default:
            break;
        }
    }
    if (key != "") {
        m_18->raidSharingBuffListAdd(std::string("buff"), key);
    }
}
void BattleUnitBuffList::setRecvEnemyBuff(int id, int type, int element, int p4, bool p5, std::string params, int timer) {
    BattleUnitBuff* old = (BattleUnitBuff*)getObject(id, type, element, p5, false);
    if (old) {
        m_20->removeObject(old);
        timer = 0;
        if ((id & 0xfffffffc) == 0x74) {
            params = old->getParams();
        }
    }
    BattleUnitBuff* nb = new BattleUnitBuff(m_18);
    nb->setBuffID(id);
    nb->setType(type);
    nb->setElement(element);
    nb->setParams(params);
    nb->setRestTurn(1);
    nb->setDispIconTimer(timer);
    nb->setUltimateSkillFlg(p5);
    nb->setMultiEnemyTime(p4);
    m_20->addObject(nb);
}
void BattleUnitBuffList::setMultiSendBuffPool(int a0, int a1, int a2, int a3, std::string a4, int a5, bool a6, int a7) {  }
void BattleUnitBuffList::multiSendClearBuffPoolAll() {  }
bool BattleUnitBuffList::isMultiParent() { return 0; }
void BattleUnitBuffList::multiSendClearBuffPool(cocos2d::CCMutableArray<BattleUnitBuff*>* a) {
}
void BattleUnitBuffList::multiSendClearBuffPool(int a0) {  }
void BattleUnitBuffList::multiSendClearBuffPoolDeBuff() {  }
void BattleUnitBuffList::multiBuffPoolDel(int a0) {  }
bool BattleUnitBuffList::exist(int a1, int a2, int a3)
{
    BattleUnitBuff* found = nullptr;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == a1 && b->getType() == a2 && b->getElement() == a3) {
            found = b;
            break;
        }
    }
    return found != nullptr;
}
BattleUnitBuff* BattleUnitBuffList::getObject(int buffId, int type, int element) {
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == buffId && b->getType() == type && b->getElement() == element) return b;
    }
    return nullptr;
}
bool BattleUnitBuffList::exist(int a, int b, int c, bool d, bool e) {
    return getObject(a, b, c, d, e) != nullptr;
}
void BattleUnitBuffList::addObject(BattleUnitBuff* o) {
    m_20->addObject(o);
}
BattleUnitBuff* BattleUnitBuffList::getObject(int a0) { return m_20->getObjectAtIndex(a0); }
BattleUnitBuff* BattleUnitBuffList::getObjectWithBuffID(int id) {
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* u = m_20->getObjectAtIndex(i);
        if (u->getBuffID() == id) return u;
    }
    return nullptr;
}
static inline BattleUnitBuff* findPassive(BattleUnitBuffList* self, int id, int type, int index)
{
    for (unsigned int i = 0; i < self->m_20->count(); i++) {
        BattleUnitBuff* p = self->m_20->getObjectAtIndex(i);
        if (p->getBuffID() != id) continue;
        if (p->getType() != type) continue;
        if (p->getPassiveIndex() == index) return p;
    }
    return nullptr;
}
void* BattleUnitBuffList::getObjectFromPassive(int id, int type, int index)
{
    return findPassive(this, id, type, index);
}
float BattleUnitBuffList::getTurnRecoverHp() {
    float sum = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 8) {
            int lo = (int)p->getParam(0);
            int hi = (int)p->getParam(1);
            int v = GameUtils::getBattleRandom(lo, hi);
            float q = p->getParam(2);
            sum += (float)m_18->calcBuffRecover(m_18, q, v);
        }
        if (p->getBuffID() == 0x8d) {
            int lo = (int)p->getParam(0);
            int hi = (int)p->getParam(1);
            int v = GameUtils::getBattleRandom(lo, hi);
            float q = p->getParam(2);
            sum += (float)m_18->calcBuffRecover(m_18, q, v);
        }
    }
    return sum;
}
float BattleUnitBuffList::getTurnSlipDamage() {
    float total = 0;
    if (m_20->count() != 0) {
        int dmg = 0;
        bool found = false;
        for (unsigned int i = 0; i < m_20->count(); i++) {
            BattleUnitBuff* p = m_20->getObjectAtIndex(i);
            if (p->getBuffID() != 0x47) continue;
            int x = (int)p->getParam(0);
            int y = (int)p->getParam(1);
            int z = (int)p->getParam(2);
            bool f = p->getParam(3) != 0.0f;
            int e = (int)p->getParam(4);
            bool isPlayer = m_18->isPlayerUnit();
            BattleState* st = BattleState::shared();
            BattleParty* party = isPlayer ? st->getEnemyParty() : st->getPlayerParty();
            BattleUnit* t = party->getBattleUnit(e);
            if (t) total += (float)t->calcSlipDamage(t, m_18, f, y, x, z);
            PvpFixedSettingMstList* list = PvpFixedSettingMstList::shared();
            PvpFixedSettingMst* pvp = list->getObject(BattleState::shared()->getArenaFixedSettingKey());
            dmg = 0;
            BattleUnitPassive* bp = m_18->getBattleUnitPassive();
            if (bp) {
                cocos2d::CCMutableArray<BattlePassiveParam*>* ps = bp->getList(0x2718);
                for (unsigned int j = 0; j < ps->count(); j++) {
                    BattlePassiveParam* q = ps->getObjectAtIndex(j);
                    if (GameUtils::judgeBattlePercent(q->getParam(7))) dmg = (int)(q->getParam(6) + (float)dmg);
                }
            }
            BattleUnitBuffList* bl = m_18->getUnitBuffList();
            if (bl) dmg = bl->resistDamagePassiveModifierByBuff(dmg, 0x291d);
            if (pvp) {
                float cap = pvp->getPassiveDamageOverTimeCap(m_18->getOmniLevel());
                if (cap < (float)dmg) dmg = (int)cap;
            }
            int per = -dmg;
            total = (float)(CommonUtils::calcPercent(total, per) + total);
            found = true;
        }
        if (found) {
            if (m_18) total = m_18->atkSlipDamageCat((int)total, m_18);
            if (total <= 0.0f) total = 1.0f;
        }
    }
    return total;
}
int BattleUnitBuffList::resistDamagePassiveModifierByBuff(int a1, int a2) {
    cocos2d::CCMutableArray<BattleUnitBuff*>* list = getList(a2);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnitBuff* b = list->getObjectAtIndex(i);
        if (!b) continue;
        std::vector<std::string> parts = CommonUtils::split(b->getParams(), ",");
        if (parts.size() >= 2) {
            float x = CommonUtils::StrToFloat(parts[0]);
            float y = CommonUtils::StrToFloat(parts[1]);
            float r = x <= 0 ? 0 : x;
            float v = y + r * (float)a1;
            int w = (int)v;
            a1 = w < 100 ? w : 100;
        }
    }
    return a1;
}
bool BattleUnitBuffList::isReraise()
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0xc) return true;
    }
    return false;
}
float BattleUnitBuffList::getReraiseRecoverPer()
{
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0xc) s += b->getParam(0);
    }
    return s;
}
bool BattleUnitBuffList::isReraisePer()
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 91) return true;
    }
    return false;
}
int BattleUnitBuffList::getReraisePerRecoverPer() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x5b) s += p->getParam(1);
    }
    return (int)s;
}
float BattleUnitBuffList::getTotalParam(int buffId, int paramIdx) {
    float sum = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == buffId) sum += b->getParam(paramIdx);
    }
    return sum;
}
int BattleUnitBuffList::getReraisePerSuccessPer() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x5b) s += p->getParam(0);
    }
    return (int)s;
}
static inline bool hasBuffId(BattleUnitBuffList* self, int id)
{
    for (unsigned int i = 0; i < self->m_20->count(); i++) {
        BattleUnitBuff* b = self->m_20->getObjectAtIndex(i);
        if (b->getBuffID() == id) return true;
    }
    return false;
}
void BattleUnitBuffList::elemBarrierRemove()
{
    for (int id = 0x5f; id != 0x65; id++) {
        if (hasBuffId(this, id)) removeObject(id, 0);
    }
}
static inline bool existBuff(cocos2d::CCMutableArray<BattleUnitBuff*>* const& list, int id) {
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnitBuff* b = list->getObjectAtIndex(i);
        if (b->getBuffID() == id) return true;
    }
    return false;
}
static inline BattleUnitBuff* findBuff(cocos2d::CCMutableArray<BattleUnitBuff*>* const& list, int id) {
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnitBuff* b = list->getObjectAtIndex(i);
        if (b->getBuffID() == id) return b;
    }
    return nullptr;
}
BattleUnitBuff* BattleUnitBuffList::getElemBarrier()
{
    for (int id = 0x5f; id != 0x65; id++) {
        if (existBuff(m_20, id)) {
            BattleUnitBuff* b = findBuff(m_20, id);
            if (b) return b;
        }
    }
    return nullptr;
}
bool BattleUnitBuffList::isElemBarrier() {
    return getElemBarrier() != nullptr;
}
bool BattleUnitBuffList::isElemBarrierBreak() {
    BattleUnitBuff* b = getElemBarrier();
    if (b != nullptr) {
        if (b->getParam(2) < 1.0f) return true;
    }
    return false;
}
int BattleUnitBuffList::getElemBarrierElem() {
    BattleUnitBuff* b = getElemBarrier();
    if (b == nullptr) return 0;
    return (int)b->getParam(0);
}
float BattleUnitBuffList::elemBarrierDamage(float dmg, bool flag)
{
    float r = 0.0f;
    BattleUnitBuff* eb = getElemBarrier();
    if (eb) {
        float p = eb->getParam(2);
        float q = eb->getParam(4);
        float s = (float)CommonUtils::calcPercent(dmg, q);
        if (s < 1.0f) s = 1.0f;
        if (p >= s) {
            if (!flag) elemBarrierHpSet(eb, (int)(p - s));
            r = q;
        } else {
            if (p != 0.0f) {
                if (!flag) elemBarrierHpSet(eb, 0);
                r = p * q / s;
            }
        }
    }
    return r;
}
void BattleUnitBuffList::elemBarrierHpSet(BattleUnitBuff* b, int a2)
{
    if (b == nullptr) return;
    if ((unsigned int)(b->getBuffID() - 0x5f) > 5u) return;
    int p0 = (int)b->getParam(0);
    int p1 = (int)b->getParam(1);
    float p3 = b->getParam(3);
    float p4 = b->getParam(4);
    std::string s = "";
    s += CommonUtils::IntToString(p0) + ",";
    s += CommonUtils::IntToString(p1) + ",";
    int i3 = (int)p3;
    s += CommonUtils::IntToString(a2) + ",";
    int i4 = (int)p4;
    s += CommonUtils::IntToString(i3) + ",";
    s += CommonUtils::IntToString(i4);
    b->setParams(s);
    b->buffParamsClean();
}
float BattleUnitBuffList::elemBarrierDamage(float a, float b, float c, float d, float e, bool flag)
{
    float result = 0.0f;
    BattleUnitBuff* buff = getElemBarrier();
    if (buff) {
        float p2 = buff->getParam(2);
        float p3 = buff->getParam(3);
        float p4 = buff->getParam(4);
        float x = (a - (p3 / 3.0f + b)) * e;
        x = x * c + d;
        float limit = (float)CommonUtils::calcPercent((double)x, (double)p4);
        if (limit < 1.0f) limit = 1.0f;
        if (p2 >= limit) {
            if (!flag) elemBarrierHpSet(buff, (int)(p2 - limit));
            result = p4;
        } else if (p2 != 0.0f) {
            if (!flag) elemBarrierHpSet(buff, 0);
            result = p2 * p4 / limit;
        }
    }
    return result;
}
float BattleUnitBuffList::getDecDamagePer(bool a0) {
    float s10 = 0;
    float s11 = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        bool r = b->getUltimateSkillFlg();
        if (a0) {
            if (!r) continue;
        } else {
            if (r) continue;
        }
        if (b->getBuffID() == 0x24) {
            if (b->getType() == 2) {
                s11 += b->getParam(0);
            } else {
                PvpFixedSettingMst* obj = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
                if (!obj) {
                    float s8 = b->getParam(0);
                    s10 += s8;
                } else {
                    int lvl = m_18->getOmniLevel();
                    float cap = obj->getDamageDecreaseCap(lvl);
                    float p = b->getParam(0);
                    float s8;
                    if (p < cap) s8 = b->getParam(0);
                    else s8 = cap;
                    s10 += s8;
                }
            }
        }
    }
    float c = std::max((100.0f - s10) / 100.0f, 0.0f);
    float a = std::max((100.0f - s11) / 100.0f, 0.0f);
    float d = 1.0f - a * c;
    d = std::max(d, 0.0f);
    return d * 100.0f;
}
float BattleUnitBuffList::getDecElemDamagePer(int t) {
    float total = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() < 0x15) continue;
        if (b->getBuffID() > 0x1a) continue;
        if (b->getBuffID() - 0x14 != t) continue;
        PvpFixedSettingMst* mst = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
        if (mst) {
            float cap = mst->getElemDamageDecreaseCap(m_18->getOmniLevel());
            if (b->getParam(0) < cap) total += b->getParam(0);
            else total += cap;
        } else {
            total += b->getParam(0);
        }
    }
    return total;
}
float BattleUnitBuffList::getIncElemDamagePer(int a0) {
    float sum = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() < 0x2910) continue;
        if (p->getBuffID() > 0x2915) continue;
        if (p->getBuffID() - 0x290f != a0) continue;
        sum += p->getParam(0);
    }
    return sum;
}
bool BattleUnitBuffList::multiElemBarrierRemoveSend() { return 0; }
void BattleUnitBuffList::multiElemBarrierRemoveSend(int a0) {  }
float BattleUnitBuffList::getRaidDecDamagePer()
{
    float sum = 0.0f;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
        if (buff->getBuffID() == 0x3ec) sum += buff->getParam(0);
    }
    if (sum > 60.0f) sum = 60.0f;
    return sum;
}
static inline BattleUnitBuff* findBuffById(BattleUnitBuffList* self, int id)
{
    for (unsigned int i = 0; i < self->m_20->count(); i++) {
        BattleUnitBuff* p = self->m_20->getObjectAtIndex(i);
        if (p->getBuffID() == id) return p;
    }
    return nullptr;
}
float BattleUnitBuffList::getResistBadState(int id)
{
    BattleUnitBuff* p = findBuffById(this, id + 0x1d);
    if (p) return p->getParam(0);
    return 0;
}
int BattleUnitBuffList::getTurnRecoverSkillGage()
{
    int v = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x25) v = (int)(p->getParam(0) + (float)v);
    }
    return v;
}
int BattleUnitBuffList::getTurnDownSkillGage(int a1)
{
    int r = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b && b->getBuffID() == 0x95) {
            r = (int)(CommonUtils::calcPercent((double)a1, (double)b->getParam(1)) + (double)r);
            r = (int)(b->getParam(0) + (float)r);
        }
    }
    return r;
}
int BattleUnitBuffList::getDamageRecoverSkillGage() {
    int sum = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x26 && GameUtils::judgeBattlePercent(b->getParam(2))) {
            int lo = (int)b->getParam(0);
            int hi = (int)b->getParam(1);
            sum += GameUtils::getBattleRandom(lo, hi);
        }
    }
    return sum;
}
float BattleUnitBuffList::getDamageRecoverHpPer()
{
    int total = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x85 && GameUtils::judgeBattlePercent(b->getParam(2))) {
            int lo = (int)b->getParam(0);
            int hi = (int)b->getParam(1);
            total += GameUtils::getBattleRandom(lo, hi);
        }
    }
    return (float)total;
}
bool BattleUnitBuffList::isIgnoreDefReserve() {
    float a = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x27) a += b->getParam(0);
    }
    float c = 0;
    a += c;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x2918) c += b->getParam(4);
    }
    return a + c >= 100.0f;
}
bool BattleUnitBuffList::isIgnoreDef()
{
    float b = 0.0f;
    float a = 0.0f;
    if (m_20->count()) {
        for (unsigned int i = 0; i < m_20->count(); i++) {
            BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
            if (buff->getBuffID() == 0x27) a += buff->getParam(0);
        }
        a += b;
        for (unsigned int i = 0; i < m_20->count(); i++) {
            BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
            if (buff->getBuffID() == 0x2918) b += buff->getParam(4);
        }
    }
    return GameUtils::judgeBattlePercent(a + b);
}
float BattleUnitBuffList::getBattleCrystalDropUpPer(bool flag)
{
    float total = 0.0f;
    float sum = 0.0f;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0xa) sum += b->getParam(0);
    }
    total += sum;
    if (flag) {
        sum = 0.0f;
        for (unsigned int i = 0; i < m_20->count(); i++) {
            BattleUnitBuff* b = m_20->getObjectAtIndex(i);
            if (b->getBuffID() == 0x2a) sum += b->getParam(0);
        }
        total += sum;
    }
    if (m_18->getActionCount() >= 1) {
        sum = 0.0f;
        for (unsigned int i = 0; i < m_20->count(); i++) {
            BattleUnitBuff* b = m_20->getObjectAtIndex(i);
            if (b->getBuffID() == 0x31) sum += b->getParam(2);
        }
        total += sum;
    }
    return total;
}
float BattleUnitBuffList::getHeartCrystalDropUpPer(bool flag)
{
    float total = 0.0f;
    float sum = 0.0f;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x9) sum += b->getParam(0);
    }
    total += sum;
    if (flag) {
        sum = 0.0f;
        for (unsigned int i = 0; i < m_20->count(); i++) {
            BattleUnitBuff* b = m_20->getObjectAtIndex(i);
            if (b->getBuffID() == 0x29) sum += b->getParam(0);
        }
        total += sum;
    }
    if (m_18->getActionCount() >= 1) {
        sum = 0.0f;
        for (unsigned int i = 0; i < m_20->count(); i++) {
            BattleUnitBuff* b = m_20->getObjectAtIndex(i);
            if (b->getBuffID() == 0x31) sum += b->getParam(3);
        }
        total += sum;
    }
    return total;
}
float BattleUnitBuffList::getMaterialDropUpPer(bool flag)
{
    float total = 0.0f;
    float sum = 0.0f;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0xb) sum += b->getParam(0);
    }
    total += sum;
    if (flag) {
        sum = 0.0f;
        for (unsigned int i = 0; i < m_20->count(); i++) {
            BattleUnitBuff* b = m_20->getObjectAtIndex(i);
            if (b->getBuffID() == 0x2b) sum += b->getParam(0);
        }
        total += sum;
    }
    if (m_18->getActionCount() >= 1) {
        sum = 0.0f;
        for (unsigned int i = 0; i < m_20->count(); i++) {
            BattleUnitBuff* b = m_20->getObjectAtIndex(i);
            if (b->getBuffID() == 0x31) sum += b->getParam(4);
        }
        total += sum;
    }
    return total;
}
float BattleUnitBuffList::getZelDropUpPer(bool flag)
{
    float r = 0.0f;
    float s = 0.0f;
    if (flag) {
        if (m_20->count()) {
            s = 0.0f;
            for (unsigned int i = 0; i < m_20->count(); i++) {
                BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
                if (buff->getBuffID() == 0x2c) s += buff->getParam(0);
            }
        }
        r = s + r;
    }
    if (m_18->getActionCount() >= 1) {
        if (m_20->count()) {
            s = 0.0f;
            for (unsigned int i = 0; i < m_20->count(); i++) {
                BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
                if (buff->getBuffID() == 0x31) s += buff->getParam(5);
            }
        } else {
            s = 0.0f;
        }
        r += s;
    }
    return r;
}
float BattleUnitBuffList::getKarmaDropUpPer(bool a0) {
    if (!a0) return 0;
    float a = 0;
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x2d) s += b->getParam(0);
    }
    return s + a;
}
float BattleUnitBuffList::getDamageUpPer() {
    if (m_18->getActionCount() < 1) return 0;
    float a = 0;
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x31) s += b->getParam(1);
    }
    return s + a;
}
float BattleUnitBuffList::getSparkDamageUpPer() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x28) s += p->getParam(0);
    }
    float t = 0;
    s += t;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x88) t += p->getParam(0);
    }
    s += t;
    int id = m_18->getElement() + 0x283c;
    float u = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == id) u += p->getParam(0);
    }
    s += u;
    float v = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x2918) v += p->getParam(1);
    }
    return s + v;
}
float BattleUnitBuffList::getSparkCritiDamageUpPer()
{
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x83) {
            if (GameUtils::judgeBattlePercent(p->getParam(0))) s += p->getParam(1);
        }
    }
    return s;
}
float BattleUnitBuffList::getBadStateAddPer(int t) {
    float s = 0;
    float a = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == t + 0x3f) s += b->getParam(0);
    }
    a = s + a;
    if (BattleState::shared()->isPlayChallengeArena()) {
        float cap = (float)ChallengeArenaSettingInfo::shared()->m_30 / 10.0f;
        float r = (float)ChallengeArenaSettingInfo::shared()->m_28 / 1000.0f;
        r = a * r;
        a = r > cap ? cap : r;
    }
    return a;
}
int BattleUnitBuffList::getConvertAtk() {
    int a = getConvertStatus(0x2e);
    int v = getConvertStatus(0x89) + a;
    bool hit = false;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        if (m_20->getObjectAtIndex(i)->getBuffID() == 0x2918) { hit = true; break; }
    }
    if (!hit) return v;
    cocos2d::CCMutableArray<BattleUnitBuff*>* arr = getList(0x2918);
    float s = 0;
    for (unsigned int j = 0; j < arr->count(); j++) {
        s += arr->getObjectAtIndex(j)->getParam(0);
    }
    double p = CommonUtils::calcPercent((double)m_18->getTotalMaxHp(), (double)s);
    return (int)(p + (double)v);
}
int BattleUnitBuffList::getConvertStatus(int a1)
{
    int r = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == a1) {
            float p1 = b->getParam(1);
            int t = (int)b->getParam(0) - 1;
            long long v = 0;
            switch (t) {
                case 0: v = (long long)m_18->getTotalAtk(true, true, false); break;
                case 1: v = (long long)m_18->getTotalDef(true, true, false); break;
                case 2: v = m_18->getTotalHeal(true, true, false); break;
                case 3: v = m_18->getTotalMaxHp(true, true); break;
                default: break;
            }
            r = (int)(CommonUtils::calcPercent((double)v, (double)p1) + (double)r);
        }
    }
    return r;
}
float BattleUnitBuffList::getParams(int id, int idx)
{
    float total = 0;
    auto list = getList(id);
    for (unsigned int i = 0; i < list->count(); i++) {
        total += list->getObjectAtIndex(i)->getParam(idx);
    }
    return total;
}
int BattleUnitBuffList::getConvertDef() {
    int a = getConvertStatus(0x2f);
    return a + getConvertStatus(0x8a);
}
int BattleUnitBuffList::getConvertHeal() {
    int a = getConvertStatus(0x30);
    return a + getConvertStatus(0x8b);
}
int BattleUnitBuffList::getReActionCount()
{
    int result = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
        if (buff->getBuffID() == 0x7b) {
            int n = (int)buff->getParam(0);
            if (n >= 1) {
                do {
                    result += (int)CommonUtils::judgePercent(buff->getParam(1));
                } while (--n != 0);
            }
        }
    }
    return result;
}
int BattleUnitBuffList::getActionCount() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x31) s += p->getParam(0);
    }
    return (int)s;
}
int BattleUnitBuffList::getHitInc() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x32) s += p->getParam(0);
    }
    return (int)s;
}
float BattleUnitBuffList::getHitIncDropParam(int a0) {
    float sum = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x32) sum += p->getParam(a0);
    }
    return sum;
}
int BattleUnitBuffList::getDamageReflectPer() {
    int sum = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x49) {
            if (GameUtils::judgeBattlePercent((float)(int)p->getParam(2))) {
                int lo = (int)p->getParam(0);
                sum += GameUtils::getBattleRandom(lo, (int)p->getParam(1));
            }
        }
    }
    return sum;
}
int BattleUnitBuffList::getAtkDebuffAddPer() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x4a) s += p->getParam(1);
    }
    return (int)s;
}
int BattleUnitBuffList::getDefDebuffAddPer() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x4b) s += p->getParam(1);
    }
    return (int)s;
}
int BattleUnitBuffList::getHelDebuffAddPer() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x4c) s += p->getParam(1);
    }
    return (int)s;
}
long long BattleUnitBuffList::getConvertBaseStatus(int t) {
    switch (t) {
    case 1: return m_18->getTotalAtk(true, true, false);
    case 2: return m_18->getTotalDef(true, true, false);
    case 3: return m_18->getTotalHeal(true, true, false);
    case 4: return m_18->getTotalMaxHp(true, true);
    }
    return 0;
}
int BattleUnitBuffList::getSkillGageUpPer() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x4d) s += p->getParam(0);
    }
    int a = (int)s;
    s = 0;
    for (unsigned int j = 0; j < m_20->count(); j++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(j);
        if (p->getBuffID() == 0x8c) s += p->getParam(0);
    }
    return (int)(s + (float)a);
}
float BattleUnitBuffList::getCriticalDamageRate()
{
    float a = 0.0f;
    float b = 0.0f;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
        if (buff->getBuffID() == 0x54) a += buff->getParam(0);
    }
    int target = m_18->getElement() + 0x28a0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
        if (buff->getBuffID() == target) b += buff->getParam(0);
    }
    return a + b;
}
float BattleUnitBuffList::getStrongElementDamageUp()
{
    float sum = 0;
    int id = m_18->getElement() + 0x54;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == id) sum += p->getParam(0);
    }
    return sum;
}
int BattleUnitBuffList::getCounterBadStatePer(int id)
{
    float sum = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == id + 0x4d) sum += p->getParam(0);
    }
    return (int)sum;
}
bool BattleUnitBuffList::judgeCounterBadState(int id)
{
    cocos2d::CCMutableArray<BattleUnitBuff*>* list = (cocos2d::CCMutableArray<BattleUnitBuff*>*)getList(id + 0x4d);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnitBuff* b = list->getObjectAtIndex(i);
        if (GameUtils::judgeBattlePercent((float)(int)b->getParam(0))) return true;
    }
    return false;
}
cocos2d::CCMutableArray<BattleUnitBuff*>* BattleUnitBuffList::getList(int id) {
    cocos2d::CCMutableArray<BattleUnitBuff*>* r = new cocos2d::CCMutableArray<BattleUnitBuff*>();
    r->autorelease();
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == id) r->addObject(b);
    }
    return r;
}
float BattleUnitBuffList::getBaseBattleCrystalDropResistPer()
{
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x5c) s += b->getParam(0);
    }
    return s;
}
float BattleUnitBuffList::getPassiveBattleCrystalDropResistPer()
{
    float v = 0.0f;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x5c) v += b->getParam(1);
    }
    return v;
}
float BattleUnitBuffList::getBaseHeartCrystalDropResistPer() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x5d) s += b->getParam(0);
    }
    return s;
}
float BattleUnitBuffList::getPassiveHeartCrystalDropResistPer()
{
    float v = 0.0f;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x5d) v += b->getParam(1);
    }
    return v;
}
float BattleUnitBuffList::getSparkBreakPer() {
    float a = 0;
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x5e) s += b->getParam(0);
    }
    return (float)(int)(s + a);
}
int BattleUnitBuffList::getSparkRecoverHp()
{
    float sum = 0.0f;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x87) {
            if (GameUtils::judgeBattlePercent((float)(int)b->getParam(2))) {
                int lo = (int)b->getParam(0);
                int hi = (int)b->getParam(1);
                sum += (float)GameUtils::getBattleRandom(lo, hi);
            }
        }
    }
    return (int)sum;
}
float BattleUnitBuffList::getDorainHp(int a) {
    float total = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() != 0x86) continue;
        if (!GameUtils::judgeBattlePercent((float)(int)b->getParam(2))) continue;
        int r = GameUtils::getBattleRandom((int)b->getParam(0), (int)b->getParam(1));
        total = (float)(CommonUtils::calcPercent((double)a, (double)r) + (double)total);
    }
    return total;
}
cocos2d::CCMutableArray<BattleUnitBuff*>* BattleUnitBuffList::getList() { return m_20; }
void* BattleUnitBuffList::getDispList(int category)
{
    cocos2d::CCMutableArray<BattleUnitBuff*>* arr = new cocos2d::CCMutableArray<BattleUnitBuff*>();
    arr->autorelease();
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (!b->isDispIcon()) continue;
        bool dup = false;
        for (unsigned int j = 0; j < arr->count(); j++) {
            BattleUnitBuff* c = arr->getObjectAtIndex(j);
            if (c->getBuffID() == b->getBuffID() && c->getUltimateSkillFlg() == b->getUltimateSkillFlg() && c->getDbbSkillFlg() == b->getDbbSkillFlg()) {
                dup = true;
                break;
            }
        }
        if (dup) continue;
        if (b->getBuffCategory() == category) arr->addObject(b);
    }
    return arr;
}
void BattleUnitBuffList::clear() {
    m_20->removeAllObjects();
}
void BattleUnitBuffList::clear(cocos2d::CCMutableArray<BattleUnitBuff*>* a) {
    m_20->removeObjectsInArray(a);
}
void BattleUnitBuffList::clear(BattleUnitBuff* b) {
    if (b) m_20->removeObject(b);
}
bool BattleUnitBuffList::isSubElement(int id)
{
    return findBuffById(this, id + 0x32) != nullptr;
}
void BattleUnitBuffList::exitTurn()
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitState* s = (BattleUnitState*)m_20->getObjectAtIndex(i);
        s->exitTurn();
    }
}
bool BattleUnitBuffList::getMultiFieldBuffParamTotal(int a0, int a1) { return 0; }
void BattleUnitBuffList::updateMultiEnemy(bool a0, double a1) {  }
float BattleUnitBuffList::getBraveBurstRagePer() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x2718) s += b->getParam(0);
    }
    return s;
}
void BattleUnitBuffList::purgeBuffs(std::vector<int> ids) {
    cocos2d::CCMutableArray<BattleUnitBuff*>* found = new cocos2d::CCMutableArray<BattleUnitBuff*>();
    found->autorelease();
    for (size_t i = 0; i < ids.size(); i++) {
        for (unsigned int j = 0; j < m_20->count(); j++) {
            BattleUnitBuff* b = m_20->getObjectAtIndex(j);
            if (b->getBuffID() == ids[i]) found->addObject(b);
        }
    }
    m_20->removeObjectsInArray(found);
}
