// BattlePartyPassive: functions in the order of the library
#include "BattlePartyPassive.hpp"
using namespace cocos2d;

BattlePartyPassive::BattlePartyPassive()
{
    m_20 = 0;
    m_18 = 0;
    m_1c = 0;
    m_40 = false;
    m_41 = false;
    m_48 = "";
}
BattlePartyPassive::~BattlePartyPassive()
{
}
int BattlePartyPassive::getParentID() const { return m_18; }
void BattlePartyPassive::setParentID(int a0) { m_18 = a0; }
int BattlePartyPassive::getGroupID() const { return m_1c; }
void BattlePartyPassive::setGroupID(int a0) { m_1c = a0; }
int BattlePartyPassive::getPriority() const { return m_20; }
void BattlePartyPassive::setPriority(int a0) { m_20 = a0; }
int BattlePartyPassive::getProcessID() const { return m_24; }
void BattlePartyPassive::setProcessID(int a0) { m_24 = a0; }
std::string BattlePartyPassive::getProcessParam() const { return m_28; }
void BattlePartyPassive::setProcessParam(std::string a0) { m_28 = a0; }
bool BattlePartyPassive::getFrogateFlg() const { return m_40; }
void BattlePartyPassive::setFrogateFlg(bool a0) { m_40 = a0; }
bool BattlePartyPassive::getLeaderSkillFlg() const { return m_41; }
void BattlePartyPassive::setLeaderSkillFlg(bool a0) { m_41 = a0; }
int BattlePartyPassive::getPassiveType() const { return m_44; }
void BattlePartyPassive::setPassiveType(int a0) { m_44 = a0; }
std::string BattlePartyPassive::getUseUserDisID() const { return m_48; }
void BattlePartyPassive::setUseUserDisID(std::string a0) { m_48 = a0; }
