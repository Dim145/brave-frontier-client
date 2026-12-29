// BattleUnitLeaderSkill: functions in the order of the library
#include "BattleUnitLeaderSkill.hpp"
using namespace cocos2d;

BattleUnitLeaderSkill::BattleUnitLeaderSkill() {
  m_18 = "";
  m_30 = "";
  m_48 = "";
}
BattleUnitLeaderSkill::~BattleUnitLeaderSkill() {
}
std::string BattleUnitLeaderSkill::getSkillName() { return m_18; }
void BattleUnitLeaderSkill::setSkillName(std::string a0) { m_18 = a0; }
std::string BattleUnitLeaderSkill::getDesc() { return m_30; }
void BattleUnitLeaderSkill::setDesc(std::string a0) { m_30 = a0; }
std::string BattleUnitLeaderSkill::getUserDisID() { return m_48; }
void BattleUnitLeaderSkill::setUserDisID(std::string a0) { m_48 = a0; }
