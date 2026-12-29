// BattleUnitSkill: functions in the order of the library
#include "BattleUnitSkill.hpp"
#include "CommonUtils.hpp"
#include "SafeInt.hpp"
using namespace cocos2d;

BattleUnitSkill::BattleUnitSkill() {
    m_18 = "";
    m_80 = "";
    m_68 = "";
    m_130 = "0";
    m_a0 = "";
    m_150 = 0;
    m_151 = 0;
    m_48 = SafeInt(1);
    autorelease();
    m_152 = 0;
}
BattleUnitSkill::~BattleUnitSkill()
{
}
bool BattleUnitSkill::isEnable()
{
    if (m_18.empty())
        return false;
    return m_18 != "0";
}
std::string BattleUnitSkill::getSkillID() { return m_18; }
void BattleUnitSkill::setSkillID(std::string v)
{
    if (v.empty())
        return;
    m_18 = v;
}
std::string BattleUnitSkill::getSkillName() { return m_30; }
void BattleUnitSkill::setSkillName(std::string v)
{
    if (v.empty())
        return;
    m_30 = v;
}
int BattleUnitSkill::getRange() { return m_54.get(); }
void BattleUnitSkill::setRange(int a0) {
    if (a0) {
        m_54 = SafeInt(a0);
    }
}
int BattleUnitSkill::getTarget() { return m_60; }
void BattleUnitSkill::setTarget(int a0) { if (a0 != 0) m_60 = a0; }
std::string BattleUnitSkill::getEffectFrame() { return m_68; }
void BattleUnitSkill::setEffectFrame(std::string v)
{
    if (v.empty())
        return;
    m_68 = v;
}
std::string BattleUnitSkill::getDamageFrame() { return m_80; }
void BattleUnitSkill::setDamageFrame(std::string v)
{
    if (v.empty())
        return;
    m_80 = v;
}
int BattleUnitSkill::getWait() { return m_98; }
void BattleUnitSkill::setWait(int a0) { if (a0 != 0) m_98 = a0; }
int BattleUnitSkill::getActiveTurn() { return m_9c; }
void BattleUnitSkill::setActiveTurn(int a0) { if (a0 != 0) m_9c = a0; }
std::string BattleUnitSkill::getProcessID() { return m_a0; }
void BattleUnitSkill::setProcessID(std::string a0) { m_a0 = a0; }
std::string BattleUnitSkill::getProcessParam() { return m_b8; }
void BattleUnitSkill::setProcessParam(std::string v)
{
    if (v.empty())
        return;
    m_b8 = v;
}
std::string BattleUnitSkill::getDescription() { return m_d0; }
void BattleUnitSkill::setDescription(std::string v)
{
    if (v.empty())
        return;
    m_d0 = v;
}
std::string BattleUnitSkill::getTargetType() { return m_e8; }
void BattleUnitSkill::setTargetType(std::string a0) { m_e8 = a0; }
std::string BattleUnitSkill::getTargetArea() { return m_100; }
void BattleUnitSkill::setTargetArea(std::string a0) { m_100 = a0; }
int BattleUnitSkill::getBraveBurstCost() { return m_118.get(); }
void BattleUnitSkill::setBraveBurstCost(int v)
{
    m_118 = SafeInt(v);
}
int BattleUnitSkill::getDropCheckCnt() { return m_124.get(); }
void BattleUnitSkill::setDropCheckCnt(int v)
{
    m_124 = SafeInt(v);
}
void BattleUnitSkill::setStartFrame(std::string a0) { m_130 = a0; }
std::string BattleUnitSkill::getStartFrame() { return m_130; }
int BattleUnitSkill::getProcessIDCnt()
{
    std::vector<std::string> ids = CommonUtils::parseList(m_a0, "@");
    return ids.size();
}
int BattleUnitSkill::getProcessID(int i)
{
    std::vector<std::string> ids = CommonUtils::parseList(m_a0, "@");
    return CommonUtils::StrToInt(ids[i]);
}
std::string BattleUnitSkill::getParams(int i)
{
    std::vector<std::string> frames = CommonUtils::parseList(m_b8, "@");
    if (frames.size() > (size_t)i)
        return frames[i];
    return "";
}
std::string BattleUnitSkill::getEffectFrame(int i)
{
    std::vector<std::string> frames = CommonUtils::parseList(m_68, "@");
    if (frames.size() > (size_t)i)
        return frames[i];
    return "";
}
std::string BattleUnitSkill::getDamageFrame(int i)
{
    std::vector<std::string> frames = CommonUtils::parseList(m_80, "@");
    if (frames.size() > (size_t)i)
        return frames[i];
    return "";
}
int BattleUnitSkill::getTargetType(int i)
{
    std::vector<std::string> types = CommonUtils::parseList(m_e8, "@");
    return CommonUtils::StrToInt(types[i]);
}
int BattleUnitSkill::getTargetArea(int i)
{
    std::vector<std::string> areas = CommonUtils::parseList(m_100, "@");
    return CommonUtils::StrToInt(areas[i]);
}
int BattleUnitSkill::getStartFrame(int index)
{
    std::vector<std::string> parts = CommonUtils::parseList(m_130, "@");
    int frame = 0;
    if (index < parts.size())
        frame = CommonUtils::StrToInt(parts[index]);
    return frame;
}
int BattleUnitSkill::getMainTargetType() { return getTargetType(0); }
int BattleUnitSkill::getMainTargetArea() { return getTargetArea(0); }
void BattleUnitSkill::setElement(int a0) { m_148 = a0; }
int BattleUnitSkill::getElement() { return m_148; }
void BattleUnitSkill::setSkillLevel(int v)
{
    m_48 = SafeInt(v);
}
int BattleUnitSkill::getSkillLevel() { return m_48.get(); }
void BattleUnitSkill::setSkillNameDispFlg(bool v) {
    m_14c = v;
}
bool BattleUnitSkill::getSkillNameDispFlg() { return m_14c != 0; }
void BattleUnitSkill::setExtraFlg(bool a0) { m_150 = a0; }
bool BattleUnitSkill::isExtra() { return m_150; }
void BattleUnitSkill::setUltimateFlg(bool a0) { m_151 = a0; }
bool BattleUnitSkill::isUltimate() { return m_151; }
bool BattleUnitSkill::isNormal() {
    if (m_150) return false;
    if (m_151) return false;
    return !m_152;
}
bool BattleUnitSkill::isDbb() { return m_152; }
void BattleUnitSkill::setDbbFlg(bool a0) { m_152 = a0; }
