// BattleUnitBadStateList: functions in the order of the library
#include "BattleUnitBadStateList.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitBadState.hpp"
#include "BattleUnitBuff.hpp"
#include "BattleUnitBuffList.hpp"
#include "BattleUnitState.hpp"
#include "ChallengeArenaSettingInfo.hpp"
#include "CommonUtils.hpp"
#include "GameUtils.hpp"
#include <utility>
using namespace cocos2d;

BattleUnitBadStateList::BattleUnitBadStateList(BattleUnit* a0)
    : m_18(new cocos2d::CCMutableArray<BattleUnitBadState*>()), m_20(a0) {}
BattleUnitBadStateList::~BattleUnitBadStateList()
{
    m_18->release();
}
void BattleUnitBadStateList::update()
{
    for (unsigned int i = 0; i < m_18->count(); i++) {
        BattleUnitBadState* b = m_18->getObjectAtIndex(i);
        if (!b->isDispIcon()) b->decDispIconTimer();
    }
}
void BattleUnitBadStateList::load(int id, int restTurn) {
  BattleUnitBadState* s = new BattleUnitBadState(m_20);
  s->setBadStateID(id);
  s->setRestTurn(restTurn);
  m_18->addObject(s);
}
bool BattleUnitBadStateList::set(int a)
{
    return set(a, 0, 3, false);
}
bool BattleUnitBadStateList::set(int a, int b)
{
    return set(a, b, 3, false);
}
bool BattleUnitBadStateList::set(int a, int b, int c)
{
    return set(a, b, c, false);
}
static inline BattleUnitBadState* findBadState(BattleUnitBadStateList* l, int id) {
    for (unsigned int i = 0; i < l->m_18->count(); i++) {
        BattleUnitBadState* q = l->m_18->getObjectAtIndex(i);
        if (q->getBadStateID() == id) return q;
    }
    return nullptr;
}
bool BattleUnitBadStateList::set(int a0, int a1, int a2, bool a3) {
    if (m_20->getHp() < 1) return false;
    BattleUnitBadState* p = findBadState(this, a0);
    if (p && a3 && p->getRestTurn() > a2) return false;
    if (p) m_18->removeObject(p);
    BattleUnitBadState* nb = new BattleUnitBadState(m_20);
    if (BattleState::shared()->isPlayChallengeArena()) {
        if (ChallengeArenaSettingInfo::shared()->m_20 != 0) a2 = ChallengeArenaSettingInfo::shared()->m_20;
    } else if (!BattleState::shared()->isPlayAreana()) {
        if (m_20->getType() == 2) {
            a2 = (a0 < 1 || a0 > 2) ? a2 : 2;
            a2 = (a0 < 3 || a0 > 4) ? a2 : 2;
            a2 = (a0 < 5 || a0 > 6) ? a2 : 1;
        }
    }
    nb->setBadStateID(a0);
    nb->setRestTurn(a2);
    nb->setDispIconTimer(a1);
    int eff = 0;
    if (a0 == 1) eff = 0x227;
    if (a0 == 2) eff = 0x230;
    if (a0 == 3) eff = 0x23a;
    if (a0 == 4) eff = 0x244;
    if (a0 == 5) eff = 0x24e;
    if (a0 == 6) eff = 0x258;
    cocos2d::CCSize sz = m_20->getAnimeSize();
    float fx = m_20->getX() + sz.width * -0.5f;
    float fy = m_20->getY() - sz.height;
    cocos2d::CCRect rc(fx, fy, sz.width, sz.height);
    GameUtils::playEffectWithGroupID(2, CommonUtils::IntToString(eff), rc, a1, 2000);
    m_18->addObject(nb);
    if (!a3 && m_20 && m_20->isRaidBoss()) raidSharingStatusListAdd(nb);
    return true;
}
BattleUnitBadState* BattleUnitBadStateList::get(int id) {
    for (unsigned int i = 0; i < m_18->count(); i++) {
        BattleUnitBadState* u = m_18->getObjectAtIndex(i);
        if (u->getBadStateID() == id) return u;
    }
    return nullptr;
}
void BattleUnitBadStateList::raidSharingStatusListAdd(BattleUnitBadState* st)
{
    std::string r("");
    if (st) {
        std::string bossID = m_20->getRaidBossID();
        std::string monsterID = m_20->getRaidBossMonsterID();
        std::string badStateID = CommonUtils::IntToString(st->getBadStateID());
        std::string restTurn = CommonUtils::IntToString(st->getRestTurn());
        std::string dispTimer = CommonUtils::IntToString(st->getDispIconTimer());
        r = bossID + ":" + monsterID + ":" + badStateID + ":" + restTurn + ":" + dispTimer + ":";
    }
    if (r != "") {
        m_20->raidSharingBuffListAdd("status", r);
    }
}
void BattleUnitBadStateList::setEffectAnim(int type, int b) {
  if (m_20 == nullptr) return;
  if (m_20->getHp() < 1) return;
  int effect = 0;
  if (type == 1) effect = 0x227;
  if (type == 2) effect = 0x230;
  if (type == 3) effect = 0x23a;
  if (type == 4) effect = 0x244;
  if (type == 5) effect = 0x24e;
  if (type == 6) effect = 0x258;
  cocos2d::CCSize size = m_20->getAnimeSize();
  float x = m_20->getX() + size.width * -0.5f;
  float y = m_20->getY() - size.height;
  cocos2d::CCRect rect(x, y, size.width, size.height);
  GameUtils::playEffectWithGroupID(2, CommonUtils::IntToString(effect), rect, b, 2000);
}
static inline BattleUnitBadState* findBadState_ee2e(BattleUnitBadStateList* l, int id) {
  for (unsigned int i = 0; i < l->m_18->count(); i++) {
    BattleUnitBadState* s = l->m_18->getObjectAtIndex(i);
    if (s->getBadStateID() == id) return s;
  }
  return nullptr;
}
bool BattleUnitBadStateList::exist(int id) {
  return findBadState_ee2e(this, id) != nullptr;
}
void BattleUnitBadStateList::decTurn()
{
    cocos2d::CCMutableArray<BattleUnitBadState*>* expired = new cocos2d::CCMutableArray<BattleUnitBadState*>();
    expired->autorelease();
    for (unsigned int i = 0; i < m_18->count(); i++) {
        BattleUnitBadState* s = m_18->getObjectAtIndex(i);
        s->decRestTurn(1);
        if (s->getRestTurn() == 0)
            expired->addObject(s);
    }
    m_18->removeObjectsInArray(expired);
}
int BattleUnitBadStateList::getTurnDecHp()
{
    float dec = 0.0f;
    for (unsigned int i = 0; i < m_18->count(); i++) {
        BattleUnitBadState* s = m_18->getObjectAtIndex(i);
        if (s->getBadStateID() == 1)
            dec = CommonUtils::calcPercent((double)m_20->getTotalMaxHp(), 10.0) + dec;
    }
    return (int)dec;
}
void BattleUnitBadStateList::clear() {
    m_18->removeAllObjects();
}
static inline BattleUnitBadState* findBadState_c8c3(BattleUnitBadStateList* l, int id) {
  for (unsigned int i = 0; i < l->m_18->count(); i++) {
    BattleUnitBadState* s = l->m_18->getObjectAtIndex(i);
    if (s->getBadStateID() == id) return s;
  }
  return nullptr;
}
void BattleUnitBadStateList::clear(int id) {
  if (id == 7) {
    m_18->removeAllObjects();
  } else {
    BattleUnitBadState* s = findBadState_c8c3(this, id);
    if (s != nullptr) m_18->removeObject(s);
  }
}
cocos2d::CCMutableArray<BattleUnitBadState*>* BattleUnitBadStateList::getDispList() {
    cocos2d::CCMutableArray<BattleUnitBadState*>* r = new cocos2d::CCMutableArray<BattleUnitBadState*>();
    r->autorelease();
    for (unsigned int i = 0; i < m_18->count(); i++) {
        BattleUnitBadState* s = m_18->getObjectAtIndex(i);
        if (s->isDispIcon()) r->addObject(s);
    }
    return r;
}
unsigned int BattleUnitBadStateList::getCount() { return m_18->count(); }
cocos2d::CCMutableArray<BattleUnitBadState*>* BattleUnitBadStateList::getList() { return m_18; }
bool BattleUnitBadStateList::isBadState()
{
    return m_18->count() != 0;
}
bool BattleUnitBadStateList::isBadState(int id)
{
    for (unsigned int i = 0; i < m_18->count(); i++) {
        BattleUnitBadState* b = m_18->getObjectAtIndex(i);
        if (b->getBadStateID() == id) return true;
    }
    return false;
}
void BattleUnitBadStateList::exitTurn()
{
    for (unsigned int i = 0; i < m_18->count(); i++) {
        BattleUnitState* s = (BattleUnitState*)m_18->getObjectAtIndex(i);
        s->exitTurn();
    }
}
bool BattleUnitBadStateList::updateMultiEnemy(bool a0, double a1) {
    bool changed = false;
    unsigned i = 0;
    while (i < m_18->count()) {
        BattleUnitBadState* p = m_18->getObjectAtIndex(i);
        if (p) {
            if (a0) p->upDateMultiEnemyTime(a1);
            if (p->getMultiEnemyLastTime() <= 0) {
                m_18->removeObject(p);
                --i;
                changed = true;
            }
        }
        ++i;
    }
    return changed;
}
bool BattleUnitBadStateList::isMultiParent() { return 0; }
