// BattleUnitStatusCheck: functions in the order of the library
#include "BattleUnitStatusCheck.hpp"
#include "BattleUnit.hpp"
#include "CommonUtils.hpp"
#include "MonsterUnit.hpp"
using namespace cocos2d;

BattleUnitStatusCheck::BattleUnitStatusCheck() {
  m_170 = false;
  m_171 = false;
  m_20 = "";
  m_38 = "";
  m_18 = CommonUtils::getRandom(1000000, 9000000);
}
BattleUnitStatusCheck::~BattleUnitStatusCheck()
{
}
void BattleUnitStatusCheck::reset(BattleUnit* u)
{
    m_170 = false;
    copy(u);
}
void BattleUnitStatusCheck::copy(BattleUnit* a0) {
    if (m_170) return;
    m_50 = a0->getBaseHp() + m_18;
    m_58 = a0->getAddHp() + m_18;
    m_60 = a0->getExtHp() + m_18;
    m_68 = a0->getBaseAtk() + m_18;
    m_70 = a0->getAddAtk() + m_18;
    m_78 = a0->getExtAtk() + m_18;
    m_80 = a0->getBaseDef() + m_18;
    m_88 = a0->getAddDef() + m_18;
    m_90 = a0->getExtDef() + m_18;
    m_98 = a0->getBaseHeal() + m_18;
    m_a0 = a0->getAddHeal() + m_18;
    long long eh = a0->getExtHeal();
    m_168 = eh;
    long long o = m_18;
    m_a8 = eh + o;
    m_b0 = m_50 - o; m_b8 = m_58 - o; m_c0 = m_60 - o; m_c8 = m_68 - o;
    m_d0 = m_70 - o; m_d8 = m_78 - o; m_e0 = m_80 - o; m_e8 = m_88 - o;
    m_f0 = m_90 - o; m_f8 = m_98 - o; m_100 = m_a0 - o;
    m_108 = eh;
    m_110 = m_50 - o; m_118 = m_58 - o; m_120 = m_60 - o; m_128 = m_68 - o;
    m_130 = m_70 - o; m_138 = m_78 - o; m_140 = m_80 - o; m_148 = m_88 - o;
    m_150 = m_90 - o; m_158 = m_98 - o; m_160 = m_a0 - o;
    m_170 = true;
}
void BattleUnitStatusCheck::setBaseHp(long long a0) { m_50 = a0 + m_18; }
void BattleUnitStatusCheck::setAddHp(long long a0) { m_58 = a0 + m_18; }
void BattleUnitStatusCheck::setExtHp(long long a0) { m_60 = a0 + m_18; }
void BattleUnitStatusCheck::setBaseAtk(long long a0) { m_68 = a0 + m_18; }
void BattleUnitStatusCheck::setAddAtk(long long a0) { m_70 = a0 + m_18; }
void BattleUnitStatusCheck::setExtAtk(long long a0) { m_78 = a0 + m_18; }
void BattleUnitStatusCheck::setBaseDef(long long a0) { m_80 = a0 + m_18; }
void BattleUnitStatusCheck::setAddDef(long long a0) { m_88 = a0 + m_18; }
void BattleUnitStatusCheck::setExtDef(long long a0) { m_90 = a0 + m_18; }
void BattleUnitStatusCheck::setBaseHeal(long long a0) { m_98 = a0 + m_18; }
void BattleUnitStatusCheck::setAddHeal(long long a0) { m_a0 = a0 + m_18; }
void BattleUnitStatusCheck::setExtHeal(long long a0) { m_a8 = a0 + m_18; }
long long BattleUnitStatusCheck::getBaseHp() { return m_50 - m_18; }
long long BattleUnitStatusCheck::getAddHp() { return m_58 - m_18; }
long long BattleUnitStatusCheck::getExtHp() { return m_60 - m_18; }
long long BattleUnitStatusCheck::getBaseAtk() { return m_68 - m_18; }
long long BattleUnitStatusCheck::getAddAtk() { return m_70 - m_18; }
long long BattleUnitStatusCheck::getExtAtk() { return m_78 - m_18; }
long long BattleUnitStatusCheck::getBaseDef() { return m_80 - m_18; }
long long BattleUnitStatusCheck::getAddDef() { return m_88 - m_18; }
long long BattleUnitStatusCheck::getExtDef() { return m_90 - m_18; }
long long BattleUnitStatusCheck::getBaseHeal() { return m_98 - m_18; }
long long BattleUnitStatusCheck::getAddHeal() { return m_a0 - m_18; }
long long BattleUnitStatusCheck::getExtHeal() { return m_a8 - m_18; }
void BattleUnitStatusCheck::check(BattleUnit* u)
{
    if (m_170) {
        if (u->getBaseHp() != m_50 - m_18) {
            if (m_b0 < u->getBaseHp()) m_b0 = u->getBaseHp();
            if (m_110 > u->getBaseHp()) m_110 = u->getBaseHp();
            u->setBaseHp(m_50 - m_18);
            m_171 = true;
        }
        if (u->getAddHp() != m_58 - m_18) {
            if (m_b8 < u->getAddHp()) m_b8 = u->getAddHp();
            if (m_118 > u->getAddHp()) m_118 = u->getAddHp();
            u->setAddHp(m_58 - m_18);
            m_171 = true;
        }
        if (u->getExtHp() != m_60 - m_18) {
            if (m_c0 < u->getExtHp()) m_c0 = u->getExtHp();
            if (m_120 > u->getExtHp()) m_120 = u->getExtHp();
            u->setExtHp(m_60 - m_18);
            m_171 = true;
        }
        if (u->getBaseAtk() != m_68 - m_18) {
            if (m_c8 < u->getBaseAtk()) m_c8 = u->getBaseAtk();
            if (m_128 > u->getBaseAtk()) m_128 = u->getBaseAtk();
            u->setBaseAtk(m_68 - m_18);
            m_171 = true;
        }
        if (u->getAddAtk() != m_70 - m_18) {
            if (m_d0 < u->getAddAtk()) m_d0 = u->getAddAtk();
            if (m_130 > u->getAddAtk()) m_130 = u->getAddAtk();
            u->setAddAtk(m_70 - m_18);
            m_171 = true;
        }
        if (u->getExtAtk() != m_78 - m_18) {
            if (m_d8 < u->getExtAtk()) m_d8 = u->getExtAtk();
            if (m_138 > u->getExtAtk()) m_138 = u->getExtAtk();
            u->setExtAtk(m_78 - m_18);
            m_171 = true;
        }
        if (u->getBaseDef() != m_80 - m_18) {
            if (m_e0 < u->getBaseDef()) m_e0 = u->getBaseDef();
            if (m_140 > u->getBaseDef()) m_140 = u->getBaseDef();
            u->setBaseDef(m_80 - m_18);
            m_171 = true;
        }
        if (u->getAddDef() != m_88 - m_18) {
            if (m_e8 < u->getAddDef()) m_e8 = u->getAddDef();
            if (m_148 > u->getAddDef()) m_148 = u->getAddDef();
            u->setAddDef(m_88 - m_18);
            m_171 = true;
        }
        if (u->getExtDef() != m_90 - m_18) {
            if (m_f0 < u->getExtDef()) m_f0 = u->getExtDef();
            if (m_150 > u->getExtDef()) m_150 = u->getExtDef();
            u->setExtDef(m_90 - m_18);
            m_171 = true;
        }
        if (u->getBaseHeal() != m_98 - m_18) {
            if (m_f8 < u->getBaseHeal()) m_f8 = u->getBaseHeal();
            if (m_158 > u->getBaseHeal()) m_158 = u->getBaseHeal();
            u->setBaseHeal(m_98 - m_18);
            m_171 = true;
        }
        if (u->getAddHeal() != m_a0 - m_18) {
            if (m_100 < u->getAddHeal()) m_100 = u->getAddHeal();
            if (m_160 > u->getAddHeal()) m_160 = u->getAddHeal();
            u->setAddHeal(m_a0 - m_18);
            m_171 = true;
        }
        if (u->getExtHeal() != m_a8 - m_18) {
            if (m_108 < u->getExtHeal()) m_108 = u->getExtHeal();
            if (m_168 > u->getExtHeal()) m_168 = u->getExtHeal();
            u->setExtHeal(m_a8 - m_18);
            m_171 = true;
        }
    }
}
void* BattleUnitStatusCheck::decode(long long x)
{
    return (void*)(x - m_18);
}
void* BattleUnitStatusCheck::encode(long long x)
{
    return (void*)(m_18 + x);
}
bool BattleUnitStatusCheck::isCheat() { return m_171; }
std::string BattleUnitStatusCheck::getCheatLog()
{
    std::string s = "";
    if (m_b0 != m_50 - m_18 || m_110 != m_b0)
    {
        s.append(" [base_hp]");
        s.append(" start=" + CommonUtils::LongLongToString(m_50 - m_18));
        if (m_b0 != m_50 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_b0));
        if (m_110 != m_50 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_110));
    }
    if (m_b8 != m_58 - m_18 || m_118 != m_b8)
    {
        s.append(" [add_hp]");
        s.append(" start=" + CommonUtils::LongLongToString(m_58 - m_18));
        if (m_b8 != m_58 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_b8));
        if (m_118 != m_58 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_118));
    }
    if (m_c0 != m_60 - m_18 || m_120 != m_c0)
    {
        s.append(" [ext_hp]");
        s.append(" start=" + CommonUtils::LongLongToString(m_60 - m_18));
        if (m_c0 != m_60 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_c0));
        if (m_120 != m_60 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_120));
    }
    if (m_c8 != m_68 - m_18 || m_128 != m_c8)
    {
        s.append(" [base_atk]");
        s.append(" start=" + CommonUtils::LongLongToString(m_68 - m_18));
        if (m_c8 != m_68 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_c8));
        if (m_128 != m_68 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_128));
    }
    if (m_d0 != m_70 - m_18 || m_130 != m_d0)
    {
        s.append(" [add_atk]");
        s.append(" start=" + CommonUtils::LongLongToString(m_70 - m_18));
        if (m_d0 != m_70 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_d0));
        if (m_130 != m_70 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_130));
    }
    if (m_d8 != m_78 - m_18 || m_138 != m_d8)
    {
        s.append(" [ext_atk]");
        s.append(" start=" + CommonUtils::LongLongToString(m_78 - m_18));
        if (m_d8 != m_78 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_d8));
        if (m_138 != m_78 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_138));
    }
    if (m_e0 != m_80 - m_18 || m_140 != m_e0)
    {
        s.append(" [base_def]");
        s.append(" start=" + CommonUtils::LongLongToString(m_80 - m_18));
        if (m_e0 != m_80 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_e0));
        if (m_140 != m_80 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_140));
    }
    if (m_e8 != m_88 - m_18 || m_148 != m_e8)
    {
        s.append(" [add_def]");
        s.append(" start=" + CommonUtils::LongLongToString(m_88 - m_18));
        if (m_e8 != m_88 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_e8));
        if (m_148 != m_88 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_148));
    }
    if (m_f0 != m_90 - m_18 || m_150 != m_f0)
    {
        s.append(" [ext_def]");
        s.append(" start=" + CommonUtils::LongLongToString(m_90 - m_18));
        if (m_f0 != m_90 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_f0));
        if (m_150 != m_90 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_150));
    }
    if (m_f8 != m_98 - m_18 || m_158 != m_f8)
    {
        s.append(" [base_heal]");
        s.append(" start=" + CommonUtils::LongLongToString(m_98 - m_18));
        if (m_f8 != m_98 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_f8));
        if (m_158 != m_98 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_158));
    }
    if (m_100 != m_a0 - m_18 || m_160 != m_100)
    {
        s.append(" [add_heal]");
        s.append(" start=" + CommonUtils::LongLongToString(m_a0 - m_18));
        if (m_100 != m_a0 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_100));
        if (m_160 != m_a0 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_160));
    }
    if (m_108 != m_a8 - m_18 || m_168 != m_108)
    {
        s.append(" [ext_heal]");
        s.append(" start=" + CommonUtils::LongLongToString(m_a8 - m_18));
        if (m_108 != m_a8 - m_18)
            s.append(" max=" + CommonUtils::LongLongToString(m_108));
        if (m_168 != m_a8 - m_18)
            s.append(" min=" + CommonUtils::LongLongToString(m_168));
    }
    return s;
}
