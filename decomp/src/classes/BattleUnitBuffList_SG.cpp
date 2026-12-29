// BattleUnitBuffList: functions added later, a file of their own in the library
#include "BattleUnitBuffList.hpp"
#include "BattleManager.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitBuff.hpp"
#include "CommonUtils.hpp"
#include "PvpFixedSettingMst.hpp"
#include "PvpFixedSettingMstList.hpp"
using namespace cocos2d;

float BattleUnitBuffList::getAtkUpPer() {
    float sum = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 1 || b->getBuffID() == 0xd || b->getBuffID() == 0x3e8 || b->getBuffID() == 0x7c || b->getBuffID() == 0x27e0)
            sum += b->getParam(0);
        if (b->getBuffID() == 2 || b->getBuffID() == 0x3d || b->getBuffID() == 0x11 || b->getBuffID() == 0x80)
            sum += b->getParam(0);
        if (b->getBuffID() == 0x74)
            sum += b->getParam(1);
        if (b->getBuffID() == 0x2710)
            sum += b->getParam(0);
        if (b->getBuffID() == 0x2711)
            sum += b->getParam(0);
    }
    return sum;
}
float BattleUnitBuffList::getDefUpPer() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 3 || b->getBuffID() == 0xe || b->getBuffID() == 0x3e9 || b->getBuffID() == 0x7d)
            s += b->getParamSg(0);
        if (b->getBuffID() == 4 || b->getBuffID() == 0x3e || b->getBuffID() == 0x12 || b->getBuffID() == 0x81)
            s += b->getParamSg(0);
        if (b->getBuffID() == 0x75)
            s += b->getParam(1);
        if (b->getBuffID() == 0x2710)
            s += b->getParamSg(1);
        if (b->getBuffID() == 0x2711)
            s += b->getParamSg(1);
        if (b->getBuffID() == 0x27e1)
            s += b->getParamSg(0);
    }
    return s;
}
float BattleUnitBuffList::getHealUpPer() {
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 5 || b->getBuffID() == 0xf || b->getBuffID() == 0x3ea || b->getBuffID() == 0x7e)
            s += b->getParam(0);
        if (b->getBuffID() == 6 || b->getBuffID() == 0x3f || b->getBuffID() == 0x13 || b->getBuffID() == 0x82)
            s += b->getParam(0);
        if (b->getBuffID() == 0x76)
            s += b->getParam(1);
        if (b->getBuffID() == 0x2711)
            s += b->getParam(3);
        if (b->getBuffID() == 0x27e2)
            s += b->getParam(0);
    }
    return s;
}
float BattleUnitBuffList::getHealReduction(int id)
{
    float v = 0.0f;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b && b->getBuffID() == id) v += b->getParam(0);
    }
    return v;
}
float BattleUnitBuffList::getCriticalUpPer()
{
    float s = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 7 || p->getBuffID() == 0x10 || p->getBuffID() == 0x3eb || p->getBuffID() == 0x7f) s += p->getParam(0);
        if (p->getBuffID() == 0x77) s += p->getParam(1);
        if (p->getBuffID() == 0x2710) s += p->getParam(2);
        if (p->getBuffID() == 0x2711) s += p->getParam(2);
        if (p->getBuffID() == 0x27e3) s += p->getParam(0);
    }
    return s;
}
void BattleUnitBuffList::decTurn()
{
    cocos2d::CCMutableArray<BattleUnitBuff*>* removed = new cocos2d::CCMutableArray<BattleUnitBuff*>();
    removed->autorelease();
    bool flag = false;
    if (exist(0x2716)) {
        for (unsigned int i = 0; i < m_20->count(); i++) {
            BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
            if (buff->getBuffID() == 0x2716) buff->decRestTurn(1);
            if (buff->getRestTurn() == 0) {
                removed->addObject(buff);
                if (buff->getBuffID() == 0x27e0 || buff->getBuffID() == 0x27e1 ||
                    buff->getBuffID() == 0x27e2 || buff->getBuffID() == 0x27e3)
                    m_18->removeActiveSkillLimitData(0x2719);
            }
        }
    } else {
        for (unsigned int i = 0; i < m_20->count(); i++) {
            BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
            buff->decRestTurn(1);
            if (buff->getRestTurn() == 0) {
                if (buff->getBuffID() != 0x290f) { removed->addObject(buff); }
                if (buff->getBuffID() == 0x2712 || buff->getBuffID() == 0x2904) flag = true;
                if (buff->getBuffID() == 0x27e0 || buff->getBuffID() == 0x27e1 ||
                    buff->getBuffID() == 0x27e2 || buff->getBuffID() == 0x27e3)
                    m_18->removeActiveSkillLimitData(0x2719);
            }
        }
    }
    m_20->removeObjectsInArray(removed);
    if (flag) {
        if (m_18->isPlayerUnit()) m_18->updateHp();
        else {
            BattleManager* bm = BattleState::shared()->getBattleManager();
            if (bm) bm->updateEnemyStatus();
        }
    }
    m_18->updateUnitStatus();
}
bool BattleUnitBuffList::isTaunting()
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 10000) return true;
    }
    return false;
}
bool BattleUnitBuffList::isStealth()
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 10001) return true;
    }
    return false;
}
bool BattleUnitBuffList::isShielded()
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 10002) return true;
    }
    return false;
}
bool BattleUnitBuffList::isScreened()
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 10500) return true;
    }
    return false;
}
int BattleUnitBuffList::getShieldDefense()
{
    int v = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x2712) v = (int)b->getParamSg(0);
    }
    return v;
}
int BattleUnitBuffList::getShieldHP()
{
    int v = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x2712) v = (int)b->getParamSg(1);
    }
    return v;
}
int BattleUnitBuffList::getShieldElement()
{
    int v = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x2712) v = (int)b->getParamSg(2);
    }
    return v;
}
static int shieldMaxHPFrom(BattleUnitBuff* found)
{
    std::vector<std::string> parts = CommonUtils::parseList(found->getParams(), ",");
    int result = 0;
    if (parts.size() == 3) {
        std::string first = parts[1];
        {
            std::string joined = found->getParams();
            found->setParams(joined += first + ",");
        }
        result = CommonUtils::StrToInt(first);
    } else {
        result = CommonUtils::StrToInt(parts[3]);
    }
    return result;
}
int BattleUnitBuffList::getShieldMaxHP()
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x2712) {
            return shieldMaxHPFrom(b);
        }
    }
    return 0;
}
void BattleUnitBuffList::decShield(int dmg, long long amt)
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
        if (buff->getBuffID() == 0x2712) {
            std::string old = buff->getParams();
            std::vector<std::string> list = CommonUtils::parseList(buff->getParams(), ",");
            int n = CommonUtils::StrToInt(list[1]);
            if (n >= 1) {
                long long rest = n - amt;
                long long left = rest < 1 ? 0 : rest;
                long long over = rest < 1 ? -rest : 0;
                list[1] = CommonUtils::LongLongToString(left);
                std::string joined;
                for (size_t k = 0; list.size() > k; k++) joined += list[k] + ",";
                buff->setParams(joined);
                if (rest < 1) {
                    if (buff) m_20->removeObject(buff);
                    if (over >= 1) m_18->decHp(dmg, over);
                }
                m_18->updateHp();
                break;
            }
        }
    }
}
int BattleUnitBuffList::getScreenElement()
{
    int v = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x2904) v = (int)b->getParamSg(0);
    }
    return v;
}
long long BattleUnitBuffList::getScreenHP()
{
    long long v = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* p = m_20->getObjectAtIndex(i);
        if (p->getBuffID() == 0x2904) v = (long long)p->getParamSg(1);
    }
    return v;
}
int BattleUnitBuffList::getScreenDefense()
{
    int v = 0;
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x2904) v = (int)b->getParamSg(2);
    }
    return v;
}
static int screenMaxHPFrom(BattleUnitBuff* found)
{
    std::vector<std::string> parts = CommonUtils::parseList(found->getParams(), ",");
    int result = 0;
    if (parts.size() == 3) {
        std::string first = parts[1];
        {
            std::string joined = found->getParams();
            found->setParams(joined += first + ",");
        }
        result = CommonUtils::StrToInt(first);
    } else {
        result = CommonUtils::StrToInt(parts[3]);
    }
    return result;
}
int BattleUnitBuffList::getScreenMaxHP()
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* b = m_20->getObjectAtIndex(i);
        if (b->getBuffID() == 0x2904) {
            return screenMaxHPFrom(b);
        }
    }
    return 1;
}
void BattleUnitBuffList::decScreen(int hp, long long n)
{
    for (unsigned int i = 0; i < m_20->count(); i++) {
        BattleUnitBuff* buff = m_20->getObjectAtIndex(i);
        if (buff->getBuffID() != 0x2904) {
            continue;
        }
        std::vector<std::string> parts = CommonUtils::parseList(buff->getParams(), ",");
        int count = CommonUtils::StrToInt(parts[1]);
        if (count > 0) {
            long long rest = count - n;
            long long left = rest < 1 ? 0 : rest;
            long long dmg = rest < 1 ? -rest : 0;
            parts[1] = CommonUtils::LongLongToString(left);
            std::string params;
            for (size_t j = 0; parts.size() > j; j++) {
                params += parts[j] + ",";
            }
            buff->setParams(params);
            if (rest < 1) {
                if (buff) {
                    m_20->removeObject(buff);
                }
                if (dmg >= 1) {
                    m_18->decHp(hp, dmg);
                }
            }
            m_18->updateHp();
            break;
        }
    }
}
float BattleUnitBuffList::getDecDamagePer()
{
    float decDamage = 0.0f;
    float decOther = 0.0f;
    for (unsigned int i = 0; i < ((cocos2d::CCMutableArray<BattleUnitBuff*>*)m_20)->count(); i++) {
        BattleUnitBuff* buff = ((cocos2d::CCMutableArray<BattleUnitBuff*>*)m_20)->getObjectAtIndex(i);
        if (buff->getBuffID() != 0x24) continue;
        if (buff->getType() == 2) {
            decOther += buff->getParam(0);
        } else {
            PvpFixedSettingMst* pvp = static_cast<PvpFixedSettingMst*>(PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey()));
            float v;
            if (pvp) {
                v = pvp->getDamageDecreaseCap(m_18->getOmniLevel());
                if (buff->getParam(0) < v) v = buff->getParam(0);
            } else {
                v = buff->getParam(0);
            }
            decDamage += v;
        }
    }
    float a = (100.0f - decDamage) / 100.0f;
    float b = (100.0f - decOther) / 100.0f;
    if (a < 0.0f) a = 0.0f;
    if (b < 0.0f) b = 0.0f;
    float r = 1.0f - a * b;
    if (r < 0.0f) r = 0.0f;
    return r * 100.0f;
}
