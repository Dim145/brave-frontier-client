// BattleLog: functions in the order of the library
#include "BattleLog.hpp"
#include "CommonUtils.hpp"
#include "CountData.hpp"
#include <math.h>
#include <string.h>
#include <utility>
using namespace cocos2d;

extern BattleLog* BattleLogInstance;
BattleLog* BattleLog::shared() {
    if (!BattleLogInstance) BattleLogInstance = new BattleLog();
    return BattleLogInstance;
}
BattleLog::BattleLog() {
    m_130 = new cocos2d::CCMutableArray<CountData*>();
    m_138 = new cocos2d::CCMutableArray<CountData*>();
    m_140 = new cocos2d::CCMutableArray<CountData*>();
    m_148 = new cocos2d::CCMutableArray<CountData*>();
    m_150 = new cocos2d::CCMutableArray<CountData*>();
    m_158 = new cocos2d::CCMutableArray<CountData*>();
    m_160 = new cocos2d::CCMutableArray<CountData*>();
    m_168 = new cocos2d::CCMutableArray<CountData*>();
    m_170 = new cocos2d::CCMutableArray<CountData*>();
    m_178 = new cocos2d::CCMutableArray<CountData*>();
    clear();
}
void BattleLog::clear() {
    m_18 = 0;
    m_1c = 0;
    m_20 = 0;
    m_28 = 0;
    m_2c = 0;
    m_30 = 0;
    m_34 = 0;
    m_38 = 0;
    m_3c = 0;
    m_40 = 0;
    m_44 = 0;
    m_48 = 0;
    m_50 = "";
    m_68 = 0;
    m_6c = 0;
    m_70 = 0;
    m_74 = 0;
    m_78 = 0;
    m_80 = 0;
    m_88 = 0;
    m_90 = 0;
    m_98 = 0;
    m_a0 = 0;
    m_a4 = 0;
    m_a8 = 0;
    m_ac = 0;
    m_b0 = 0;
    m_b4 = 0;
    m_b8 = 0;
    m_c0 = 0;
    m_c8 = 0;
    m_d0 = 0;
    m_d4 = 0;
    m_d8 = "";
    m_f0 = "";
    m_180 = 0;
    memset(&m_108, 0, 0x24);
    m_f0 = "";
    m_130->removeAllObjects();
    m_138->removeAllObjects();
    m_140->removeAllObjects();
    m_148->removeAllObjects();
    m_150->removeAllObjects();
    m_158->removeAllObjects();
    m_160->removeAllObjects();
    m_168->removeAllObjects();
    m_170->removeAllObjects();
    m_178->removeAllObjects();
    memset(&m_184, 0, 0x10);
}
BattleLog::~BattleLog() {
}
int BattleLog::getBattleCrystalNum() { return m_18; }
void BattleLog::setBattleCrystalNum(int a0) { m_18 = a0; }
void BattleLog::incBattleCrystalNum(int a0) { m_18 += a0; }
int BattleLog::getHeartCrystalNum() { return m_1c; }
void BattleLog::setHeartCrystalNum(int a0) { m_1c = a0; }
void BattleLog::incHeartCrystalNum(int a0) { m_1c += a0; }
int BattleLog::getMaxTurnDamage() { return m_20 < 999999999LL ? m_20 : 999999999LL; }
long long BattleLog::getMaxTurnDamageLong() { return m_20; }
void BattleLog::setMaxTurnDamage(long long v) {
    if (m_20 <= v) m_20 = v < 999999999999LL ? v : 999999999999LL;
}
void BattleLog::resetMaxTurnDamage() { m_20 = 0; }
int BattleLog::getMaxTurnSparkCnt() { return m_28; }
void BattleLog::setMaxTurnSparkCnt(int v) {
    if (m_28 <= v) m_28 = v;
}
void BattleLog::resetMaxTurnSparkCnt() { m_28 = 0; }
int BattleLog::getTurnSparkCnt() { return m_2c; }
void BattleLog::setTurnSparkCnt(int a0) { m_2c = a0; }
int BattleLog::getSparkCnt() { return m_30; }
void BattleLog::setSparkCnt(int a0) { m_30 = a0; }
void BattleLog::incSparkCnt(int a0) { m_30 += a0; }
int BattleLog::getSkillUseCnt() { return m_34; }
void BattleLog::setSkillUseCnt(int a0) { m_34 = a0; }
void BattleLog::incSkillUseCnt(int a0) { m_34 += a0; }
int BattleLog::getBBUseCnt() { return m_38; }
void BattleLog::incBBUseCnt(int a0) { m_38 += a0; }
int BattleLog::getSBBUseCnt() { return m_3c; }
void BattleLog::incSBBUseCnt(int a0) { m_3c += a0; }
int BattleLog::getUBBUseCnt() { return m_40; }
void BattleLog::incUBBUseCnt(int a0) { m_40 += a0; }
int BattleLog::getMimicCnt() { return m_44; }
void BattleLog::setMimicCnt(int a0) { m_44 = a0; }
void BattleLog::incMimicCnt(int a0) { m_44 += a0; }
int BattleLog::getDefeatUnitCnt() { return m_48; }
void BattleLog::setDefeatUnitCnt(int a0) { m_48 = a0; }
void BattleLog::incDefeatUnitCnt(int a0) { m_48 += a0; }
std::string BattleLog::getDefeatUnitsInfo() { return m_50; }
void BattleLog::setDefeatUnitsInfo(std::string a0) { m_50 = a0; }
int BattleLog::getAllKnockDown() { return m_68; }
void BattleLog::setAllKnockDown(int a0) { m_68 = a0; }
int BattleLog::getTimeOut() { return m_6c; }
void BattleLog::setTimeOut(int a0) { m_6c = a0; }
int BattleLog::getPerfect() { return m_70; }
void BattleLog::setPerfect(int a0) { m_70 = a0; }
int BattleLog::getBbKnockDownCnt() { return m_74; }
void BattleLog::setBbKnockDownCnt(int a0) { m_74 = a0; }
void BattleLog::incBbKnockDownCnt(int a0) { m_74 += a0; }
long long BattleLog::getSumDamage() { return m_78; }
void BattleLog::setSumDamage(long long a0) { m_78 = a0; }
void BattleLog::incSumDamage(long long a0) { m_78 += a0; }
long long BattleLog::getTurnDamage() { return m_80 < 999999999999LL ? m_80 : 999999999999LL; }
void BattleLog::setTurnDamage(long long a0) { m_80 = a0; }
void BattleLog::incTurnDamage(long long a0) { m_80 += a0; }
long long BattleLog::getOneAttackDamage() { return m_88; }
void BattleLog::setOneAttackDamage(long long a0) { if (m_88 < a0) m_88 = a0; }
long long BattleLog::getSummonerOneAttackDamage() { return m_90; }
void BattleLog::setSummonerOneAttackDamage(long long a0) { if (m_90 < a0) m_90 = a0; }
long long BattleLog::getSumHeal() { return m_98; }
void BattleLog::setSumHeal(long long a0) { m_98 = a0; }
void BattleLog::incSumHeal(long long a0) { m_98 += a0; }
int BattleLog::getOverKillAttackCnt() { return m_a0; }
void BattleLog::setOverKillAttackCnt(int a0) { m_a0 = a0; }
void BattleLog::incOverKillAttackCnt(int a0) { m_a0 += a0; }
int BattleLog::getEscapeCnt() { return m_a4; }
void BattleLog::setEscapeCnt(int a0) { m_a4 = a0; }
void BattleLog::incEscapeCnt(int a0) { m_a4 += a0; }
void BattleLog::setMaxTurnBattleCrystalNum(int a0) { if (m_a8 < a0) m_a8 = a0; }
int BattleLog::getMaxTurnBattleCrystalNum() { return m_a8; }
void BattleLog::resetMaxTurnBattleCrystalNum() { m_a8 = 0; }
void BattleLog::setMaxTurnHeartCrystalNum(int a0) { if (m_ac < a0) m_ac = a0; }
int BattleLog::getMaxTurnHeartCrystalNum() { return m_ac; }
void BattleLog::resetMaxTurnHeartCrystalNum() { m_ac = 0; }
void BattleLog::setMaxTurnOverKill(int a0) { if (m_b0 < a0) m_b0 = a0; }
int BattleLog::getMaxTurnOverKill() { return m_b0; }
int BattleLog::getMaxTurnCriticalCnt() { return m_114; }
void BattleLog::setMaxTurnCriticalCnt(int a0) { if (m_114 < a0) m_114 = a0; }
void BattleLog::incMaxTurnCriticalCnt(int a0) { m_114 += a0; }
int BattleLog::getTurnStrongElemDamage() { return m_b4; }
void BattleLog::incTurnStrongElemDamage(int v) {
    m_b4 += v;
    if (m_b8 < m_b4) m_b8 = m_b4;
}
void BattleLog::setMaxTurnStrongElemDamage(int a0) { if (m_b8 < a0) m_b8 = a0; }
void BattleLog::setTurnStrongElemDamage(int a0) { m_b4 = a0; }
int BattleLog::getMaxTurnStrongElemDamage() { return m_b8; }
void BattleLog::resetMaxTurnStrongElemDamage() { m_b8 = 0; }
long long BattleLog::getTurnSparkUpDamage() { return m_c0; }
void BattleLog::incTurnSparkUpDamage(long long v) {
    m_c0 += v;
    if (m_c8 < m_c0) m_c8 = m_c0;
}
void BattleLog::setMaxTurnSparkUpDamage(long long a0) { if (m_c8 < a0) m_c8 = a0; }
void BattleLog::setTurnSparkUpDamage(long long a0) { m_c0 = a0; }
long long BattleLog::getMaxTurnSparkUpDamage() { return m_c8; }
void BattleLog::resetMaxTurnSparkUpDamage() { m_c8 = 0; }
int BattleLog::getBBKoCnt() { return m_d0; }
void BattleLog::setBBKoCnt(int a0) { m_d0 = a0; }
void BattleLog::incBBKoCnt(int a0) { m_d0 += a0; }
int BattleLog::getSBBKoCnt() { return m_d4; }
void BattleLog::setSBBKoCnt(int a0) { m_d4 = a0; }
void BattleLog::incSBBKoCnt(int a0) { m_d4 += a0; }
void BattleLog::incUBBKoCnt(int a0) { m_180 += a0; }
std::string BattleLog::getKoMonsterInfo() { return m_d8; }
void BattleLog::setKoMonsterInfo(std::string a0) { m_d8 = a0; }
std::string BattleLog::getClearTurnInfo() { return m_f0; }
void BattleLog::setClearTurnInfo(int turn, bool flag)
{
    {
        std::string s = CommonUtils::IntToString(turn);
        m_f0.append(s);
    }
    if (!flag)
        m_f0.append(",");
}
int BattleLog::getMultiKillCnt() { return m_108; }
void BattleLog::setMultiKillCnt(int a0) { m_108 = a0; }
void BattleLog::incMultiKillCnt(int a0) { m_108 += a0; }
void BattleLog::setKoMonster(std::string s)
{
    for (unsigned int i = 0; i < m_130->count(); i++) {
        CountData* e = m_130->getObjectAtIndex(i);
        if (e->getName() == s) {
            e->m_30++;
            return;
        }
    }
    CountData* c = new CountData();
    c->autorelease();
    c->setName(s);
    c->m_30++;
    m_130->addObject(c);
}
std::string BattleLog::getKoMonsterCsv()
{
    std::string result = "";
    for (unsigned int i = 0; i < m_130->count(); i++) {
        CountData* e = m_130->getObjectAtIndex(i);
        {
            std::string name = e->m_18;
            result += name;
        }
        result += ":";
        result += CommonUtils::IntToString(e->m_30);
        if (i < m_130->count() - 1)
            result += ",";
    }
    return result;
}
void BattleLog::parseKoMonster(std::string s)
{
    m_130->removeAllObjects();
    if (s.find(",") == std::string::npos)
        return;
    std::vector<std::string> list = CommonUtils::parseList(s, ",");
    for (size_t i = 0; list.size() > i; i++) {
        std::vector<std::string> kv = CommonUtils::parseList(list[i], ":");
        CountData* c = new CountData();
        c->autorelease();
        c->setName(kv[0]);
        c->m_30 = CommonUtils::StrToInt(kv[1]);
        m_130->addObject(c);
    }
}
#define KO_BODY(ARR) \
    for (unsigned int i = 0; i < ARR->count(); i++) { \
        CountData* e = ARR->getObjectAtIndex(i); \
        if (e->getName() == s) { \
            e->m_30++; \
            return; \
        } \
    } \
    CountData* c = new CountData(); \
    c->autorelease(); \
    c->setName(s); \
    c->m_30++; \
    ARR->addObject(c);
void BattleLog::setKoUnit(std::string s)
{
    KO_BODY(m_138)
}
std::string BattleLog::getKoUnitCsv()
{
    std::string result = "";
    for (unsigned int i = 0; i < m_138->count(); i++) {
        CountData* e = m_138->getObjectAtIndex(i);
        {
            std::string name = e->m_18;
            result += name;
        }
        result += ":";
        result += CommonUtils::IntToString(e->m_30);
        if (i < m_138->count() - 1)
            result += ",";
    }
    return result;
}
void BattleLog::parseKoUnit(std::string s)
{
    m_138->removeAllObjects();
    if (s.find(",") == std::string::npos)
        return;
    std::vector<std::string> list = CommonUtils::parseList(s, ",");
    for (size_t i = 0; list.size() > i; i++) {
        std::vector<std::string> kv = CommonUtils::parseList(list[i], ":");
        CountData* c = new CountData();
        c->autorelease();
        c->setName(kv[0]);
        c->m_30 = CommonUtils::StrToInt(kv[1]);
        m_138->addObject(c);
    }
}
void BattleLog::setKoElemMonster(int elem)
{
    std::string key = CommonUtils::IntToString(elem);
    for (unsigned int i = 0; i < m_140->count(); i++) {
        CountData* d = m_140->getObjectAtIndex(i);
        if (d->getName() == key) {
            d->m_30++;
            return;
        }
    }
    CountData* d = new CountData;
    d->autorelease();
    d->setName(key);
    d->m_30++;
    m_140->addObject(d);
}
std::string BattleLog::getKoElemMonsterCsv()
{
    std::string result = "";
    for (unsigned int i = 0; i < m_140->count(); i++) {
        CountData* e = m_140->getObjectAtIndex(i);
        {
            std::string name = e->m_18;
            result += name;
        }
        result += ":";
        result += CommonUtils::IntToString(e->m_30);
        if (i < m_140->count() - 1)
            result += ",";
    }
    return result;
}
void BattleLog::parseKoElemMonster(std::string s)
{
    m_140->removeAllObjects();
    if (s.find(",") == std::string::npos)
        return;
    std::vector<std::string> list = CommonUtils::parseList(s, ",");
    for (size_t i = 0; list.size() > i; i++) {
        std::vector<std::string> kv = CommonUtils::parseList(list[i], ":");
        CountData* c = new CountData();
        c->autorelease();
        c->setName(kv[0]);
        c->m_30 = CommonUtils::StrToInt(kv[1]);
        m_140->addObject(c);
    }
}
void BattleLog::setUnitKoMonsterCnt(std::string s)
{
    KO_BODY(m_148)
}
std::string BattleLog::getUnitKoMonsterCntCsv()
{
    std::string result = "";
    for (unsigned int i = 0; i < m_148->count(); i++) {
        CountData* e = m_148->getObjectAtIndex(i);
        {
            std::string name = e->m_18;
            result += name;
        }
        result += ":";
        result += CommonUtils::IntToString(e->m_30);
        if (i < m_148->count() - 1)
            result += ",";
    }
    return result;
}
void BattleLog::parseUnitKoMonsterCnt(std::string s)
{
    m_148->removeAllObjects();
    if (s.find(",") == std::string::npos)
        return;
    std::vector<std::string> list = CommonUtils::parseList(s, ",");
    for (size_t i = 0; list.size() > i; i++) {
        std::vector<std::string> kv = CommonUtils::parseList(list[i], ":");
        CountData* c = new CountData();
        c->autorelease();
        c->setName(kv[0]);
        c->m_30 = CommonUtils::StrToInt(kv[1]);
        m_148->addObject(c);
    }
}
void BattleLog::setUnitBBKoMonsterCnt(std::string s)
{
    KO_BODY(m_150)
}
std::string BattleLog::getUnitBBKoMonsterCntCsv()
{
    std::string result = "";
    for (unsigned int i = 0; i < m_150->count(); i++) {
        CountData* e = m_150->getObjectAtIndex(i);
        {
            std::string name = e->m_18;
            result += name;
        }
        result += ":";
        result += CommonUtils::IntToString(e->m_30);
        if (i < m_150->count() - 1)
            result += ",";
    }
    return result;
}
void BattleLog::parseUnitBBKoMonsterCnt(std::string s)
{
    m_150->removeAllObjects();
    if (s.find(",") == std::string::npos)
        return;
    std::vector<std::string> list = CommonUtils::parseList(s, ",");
    for (size_t i = 0; list.size() > i; i++) {
        std::vector<std::string> kv = CommonUtils::parseList(list[i], ":");
        CountData* c = new CountData();
        c->autorelease();
        c->setName(kv[0]);
        c->m_30 = CommonUtils::StrToInt(kv[1]);
        m_150->addObject(c);
    }
}
void BattleLog::setUnitSBBKoMonsterCnt(std::string s)
{
    KO_BODY(m_158)
}
std::string BattleLog::getUnitSBBKoMonsterCntCsv()
{
    std::string result = "";
    for (unsigned int i = 0; i < m_158->count(); i++) {
        CountData* e = m_158->getObjectAtIndex(i);
        {
            std::string name = e->m_18;
            result += name;
        }
        result += ":";
        result += CommonUtils::IntToString(e->m_30);
        if (i < m_158->count() - 1)
            result += ",";
    }
    return result;
}
void BattleLog::parseUnitSBBKoMonsterCnt(std::string s)
{
    m_158->removeAllObjects();
    if (s.find(",") == std::string::npos)
        return;
    std::vector<std::string> list = CommonUtils::parseList(s, ",");
    for (size_t i = 0; list.size() > i; i++) {
        std::vector<std::string> kv = CommonUtils::parseList(list[i], ":");
        CountData* c = new CountData();
        c->autorelease();
        c->setName(kv[0]);
        c->m_30 = CommonUtils::StrToInt(kv[1]);
        m_158->addObject(c);
    }
}
void BattleLog::setUnitUBBKoMonsterCnt(std::string s)
{
    KO_BODY(m_160)
}
std::string BattleLog::getUnitUBBKoMonsterCntCsv()
{
    std::string result = "";
    for (unsigned int i = 0; i < m_160->count(); i++) {
        CountData* e = m_160->getObjectAtIndex(i);
        {
            std::string name = e->m_18;
            result += name;
        }
        result += ":";
        result += CommonUtils::IntToString(e->m_30);
        if (i < m_160->count() - 1)
            result += ",";
    }
    return result;
}
void BattleLog::parseUnitUBBKoMonsterCnt(std::string s)
{
    m_160->removeAllObjects();
    if (s.find(",") == std::string::npos)
        return;
    std::vector<std::string> list = CommonUtils::parseList(s, ",");
    for (size_t i = 0; list.size() > i; i++) {
        std::vector<std::string> kv = CommonUtils::parseList(list[i], ":");
        CountData* c = new CountData();
        c->autorelease();
        c->setName(kv[0]);
        c->m_30 = CommonUtils::StrToInt(kv[1]);
        m_160->addObject(c);
    }
}
int BattleLog::getCriticalCnt() { return m_10c; }
void BattleLog::setCriticalCnt(int a0) { m_10c = a0; }
void BattleLog::incCriticalCnt(int a0) { m_10c += a0; }
int BattleLog::getBadStateCnt() { return m_110; }
void BattleLog::setBadStateCnt(int a0) { m_110 = a0; }
void BattleLog::incBadStateCnt(int a0) { m_110 += a0; }
long long BattleLog::getStrongElemDamage() { return m_118; }
void BattleLog::setStrongElemDamage(long long a0) { m_118 = a0; }
void BattleLog::incStrongElemDamage(long long a0) { m_118 += a0; }
long long BattleLog::getWeakElemDamage() { return m_120; }
void BattleLog::setWeakElemDamage(long long a0) { m_120 = a0; }
void BattleLog::incWeakElemDamage(long long a0) { m_120 += a0; }
int BattleLog::getGuardCnt() { return m_128; }
void BattleLog::setGuardCnt(int a0) { m_128 = a0; }
void BattleLog::incGuardCnt(int a0) { m_128 += a0; }
void BattleLog::setUBBDefeatMonsterElem(int elem)
{
    std::string key = CommonUtils::IntToString(elem);
    for (unsigned int i = 0; i < m_168->count(); i++) {
        CountData* d = m_168->getObjectAtIndex(i);
        if (d->getName() == key) {
            d->setCount(d->getCount() + 1);
            return;
        }
    }
    CountData* d = new CountData;
    d->autorelease();
    d->setName(key);
    d->setCount(d->getCount() + 1);
    m_168->addObject(d);
}
std::string BattleLog::getUBBDefeatMonsterElemCsv()
{
    std::string result = "";
    for (unsigned int i = 0; i < m_168->count(); i++) {
        CountData* e = m_168->getObjectAtIndex(i);
        {
            std::string name = e->m_18;
            result += name;
        }
        result += ":";
        result += CommonUtils::IntToString(e->m_30);
        if (i < m_168->count() - 1)
            result += ",";
    }
    return result;
}
void BattleLog::parseUBBDefeatMonsterElem(std::string s)
{
    m_168->removeAllObjects();
    if (s == "none")
        return;
    std::vector<std::string> pairs = CommonUtils::parseList(s, ",");
    for (size_t i = 0; pairs.size() > i; i++) {
        std::vector<std::string> kv = CommonUtils::parseList(pairs[i], ":");
        CountData* d = new CountData;
        d->autorelease();
        d->setName(kv[0]);
        d->setCount(kv.size() > 1 ? CommonUtils::StrToInt(kv[1]) : 0);
        m_168->addObject(d);
    }
}
void BattleLog::setSBBDefeatMonsterElem(int elem)
{
    std::string key = CommonUtils::IntToString(elem);
    for (unsigned int i = 0; i < m_170->count(); i++) {
        CountData* d = m_170->getObjectAtIndex(i);
        if (d->getName() == key) {
            d->m_30++;
            return;
        }
    }
    CountData* d = new CountData;
    d->autorelease();
    d->setName(key);
    d->m_30++;
    m_170->addObject(d);
}
std::string BattleLog::getSBBDefeatMonsterElemCsv()
{
    std::string result = "";
    for (unsigned int i = 0; i < m_170->count(); i++) {
        CountData* e = m_170->getObjectAtIndex(i);
        {
            std::string name = e->m_18;
            result += name;
        }
        result += ":";
        result += CommonUtils::IntToString(e->m_30);
        if (i < m_170->count() - 1)
            result += ",";
    }
    return result;
}
void BattleLog::parseSBBDefeatMonsterElem(std::string s)
{
    m_170->removeAllObjects();
    if (s == "none")
        return;
    std::vector<std::string> pairs = CommonUtils::parseList(s, ",");
    for (size_t i = 0; pairs.size() > i; i++) {
        std::vector<std::string> kv = CommonUtils::parseList(pairs[i], ":");
        CountData* d = new CountData;
        d->autorelease();
        d->setName(kv[0]);
        d->setCount(kv.size() > 1 ? CommonUtils::StrToInt(kv[1]) : 0);
        m_170->addObject(d);
    }
}
void BattleLog::setBBDefeatMonsterElem(int elem)
{
    std::string key = CommonUtils::IntToString(elem);
    for (unsigned int i = 0; i < m_178->count(); i++) {
        CountData* d = m_178->getObjectAtIndex(i);
        if (d->getName() == key) {
            d->m_30++;
            return;
        }
    }
    CountData* d = new CountData;
    d->autorelease();
    d->setName(key);
    d->m_30++;
    m_178->addObject(d);
}
std::string BattleLog::getBBDefeatMonsterElemCsv()
{
    std::string result = "";
    for (unsigned int i = 0; i < m_178->count(); i++) {
        CountData* e = m_178->getObjectAtIndex(i);
        {
            std::string name = e->m_18;
            result += name;
        }
        result += ":";
        result += CommonUtils::IntToString(e->m_30);
        if (i < m_178->count() - 1)
            result += ",";
    }
    return result;
}
void BattleLog::parseBBDefeatMonsterElem(std::string s)
{
    m_178->removeAllObjects();
    if (s == "none")
        return;
    std::vector<std::string> pairs = CommonUtils::parseList(s, ",");
    for (size_t i = 0; pairs.size() > i; i++) {
        std::vector<std::string> kv = CommonUtils::parseList(pairs[i], ":");
        CountData* d = new CountData;
        d->autorelease();
        d->setName(kv[0]);
        d->setCount(CommonUtils::StrToInt(kv[1]));
        m_178->addObject(d);
    }
}
std::string BattleLog::createSuspendData(std::string key)
{
    std::string res = "";
    res += CommonUtils::IntToString(m_18) + key;
    res += CommonUtils::IntToString(m_1c) + key;
    res += CommonUtils::LongLongToString((long long)m_20) + key;
    res += CommonUtils::IntToString(m_28) + key;
    res += CommonUtils::IntToString(m_30) + key;
    res += CommonUtils::IntToString(m_34) + key;
    res += CommonUtils::IntToString(m_44) + key;
    res += CommonUtils::IntToString(m_a8) + key;
    res += CommonUtils::IntToString(m_ac) + key;
    res += CommonUtils::IntToString(m_b0) + key;
    res += CommonUtils::IntToString(m_d0) + key;
    res += CommonUtils::IntToString(m_d4) + key;
    res += getSuspendStr(m_f0, key);
    res += CommonUtils::IntToString(m_108) + key;
    res += CommonUtils::IntToString(m_10c) + key;
    res += CommonUtils::IntToString(m_110) + key;
    res += CommonUtils::IntToString(m_114) + key;
    res += CommonUtils::LongLongToString(m_118) + key;
    res += CommonUtils::LongLongToString(m_120) + key;
    res += getSuspendStr(getKoMonsterCsv(), key);
    res += getSuspendStr(getKoUnitCsv(), key);
    res += getSuspendStr(getKoElemMonsterCsv(), key);
    res += getSuspendStr(getUnitKoMonsterCntCsv(), key);
    res += getSuspendStr(getUnitBBKoMonsterCntCsv(), key);
    res += getSuspendStr(getUnitSBBKoMonsterCntCsv(), key);
    res += getSuspendStr(getUnitUBBKoMonsterCntCsv(), key);
    res += CommonUtils::IntToCString(m_38) + key;
    res += CommonUtils::IntToCString(m_3c) + key;
    res += CommonUtils::IntToCString(m_40) + key;
    res += CommonUtils::IntToCString(m_128) + key;
    res += getSuspendStr(getUBBDefeatMonsterElemCsv(), key);
    res += getSuspendStr(getSBBDefeatMonsterElemCsv(), key);
    res += getSuspendStr(getBBDefeatMonsterElemCsv(), key);
    res += CommonUtils::LongLongToString((long long)m_88) + key;
    res += CommonUtils::LongLongToString((long long)m_90) + key;
    return res;
}
std::string BattleLog::getSuspendStr(std::string s, std::string suffix) {
    std::string t = s;
    if (t.empty()) {
        t = "none";
    }
    return t + suffix;
}
static inline std::string noneToEmpty(std::string s)
{
    if (s == "none") return "";
    return s;
}
void BattleLog::loadSuspendData(std::string a, std::string b)
{
    std::vector<std::string> l = CommonUtils::parseList(a, b);
    m_18 = CommonUtils::StrToInt(l[0]);
    m_1c = CommonUtils::StrToInt(l[1]);
    m_20 = CommonUtils::StrToLongLong(l[2]);
    m_28 = CommonUtils::StrToInt(l[3]);
    m_30 = CommonUtils::StrToInt(l[4]);
    m_34 = CommonUtils::StrToInt(l[5]);
    m_44 = CommonUtils::StrToInt(l[6]);
    unsigned int i = 7;
    if (l.size() > i) {
        m_a8 = CommonUtils::StrToInt(l[7]);
        m_ac = CommonUtils::StrToInt(l[8]);
        m_b0 = CommonUtils::StrToInt(l[9]);
        m_d0 = CommonUtils::StrToInt(l[10]);
        m_d4 = CommonUtils::StrToInt(l[11]);
        m_f0 = noneToEmpty(l[12]);
        m_108 = CommonUtils::StrToInt(l[13]);
        m_10c = CommonUtils::StrToInt(l[14]);
        m_110 = CommonUtils::StrToInt(l[15]);
        m_114 = CommonUtils::StrToInt(l[16]);
        m_118 = CommonUtils::StrToInt(l[17]);
        m_120 = CommonUtils::StrToInt(l[18]);
        parseKoMonster(l[19]);
        parseKoUnit(l[20]);
        parseKoElemMonster(l[21]);
        parseUnitKoMonsterCnt(l[22]);
        parseUnitBBKoMonsterCnt(l[23]);
        parseUnitSBBKoMonsterCnt(l[24]);
        parseUnitUBBKoMonsterCnt(l[25]);
        m_38 = CommonUtils::StrToInt(l[26]);
        m_3c = CommonUtils::StrToInt(l[27]);
        m_40 = CommonUtils::StrToInt(l[28]);
        m_128 = CommonUtils::StrToInt(l[29]);
        parseUBBDefeatMonsterElem(l[30]);
        i = 31;
        if (l.size() > i)
            parseSBBDefeatMonsterElem(l[i++]);
        if (l.size() > i)
            parseBBDefeatMonsterElem(l[i++]);
    }
    if (l.size() > i)
        m_88 = CommonUtils::StrToLongLong(l[i++]);
    if (l.size() > i)
        m_90 = CommonUtils::StrToLongLong(l[i]);
}
std::string BattleLog::checkSuspendStr(std::string s) {
    if (s == "none") {
        return "";
    }
    return s;
}
int BattleLog::getUBBKoCnt() const { return m_180; }
void BattleLog::setUBBKoCnt(int a0) { m_180 = a0; }
int BattleLog::getDefeatedWaveCount() const { return m_184; }
void BattleLog::setDefeatedWaveCount(int a0) { m_184 = a0; }
const long long BattleLog::getReceivedDamage() const { return m_188; }
void BattleLog::setReceivedDamage(long long a0) { m_188 = a0; }
int BattleLog::getWeakElementalAttackCount() const { return m_190; }
void BattleLog::setWeakElementalAttackCount(int a0) { m_190 = a0; }
