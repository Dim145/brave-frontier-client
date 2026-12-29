// BattleUnitBadState: functions in the order of the library
#include "BattleUnitBadState.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitState.hpp"
#include "GameLayer.hpp"
#include "GameUtils.hpp"
using namespace cocos2d;

BattleUnitBadState::BattleUnitBadState(BattleUnit* unit)
{
    autorelease();
    m_20 = unit;
    m_28 = nullptr;
    m_3c = 0;
    m_40 = 0;
    m_48 = nullptr;
    m_50 = 0.0;
}
BattleUnitBadState::~BattleUnitBadState()
{
    GameLayer::shared()->removeChild(m_28);
}
void BattleUnitBadState::update()
{
    if (m_28)
        GameLayer::shared()->reorderChid(m_18, 0x640, m_28);
}
void BattleUnitBadState::clearIcon()
{
    if (m_28)
        m_28->setVisible(false);
    m_28 = nullptr;
}
GameSprite* BattleUnitBadState::getIcon() {
  if (m_28 == nullptr) {
    m_28 = createIcon();
    m_3c = m_34 - 1;
    update();
  }
  return (GameSprite*)m_28;
}
cocos2d::CCNode* BattleUnitBadState::createIcon()
{
    cocos2d::CCNode* icon = GameUtils::getBadStateIcon(m_34);
    icon->setVisible(false);
    return icon;
}
int BattleUnitBadState::getBadStateID() { return m_34; }
void BattleUnitBadState::setBadStateID(int a0) { m_34 = a0; }
int BattleUnitBadState::getRestTurn() { return m_38; }
void BattleUnitBadState::setRestTurn(int a0) { m_38 = a0; }
void BattleUnitBadState::decRestTurn(int)
{
    if (isDecTurnEnable()) {
        int n = m_38 - 1;
        if (n >= 0)
            m_38 = n;
    }
}
int BattleUnitBadState::getIconIndex() { return m_3c; }
int BattleUnitBadState::getIconType() { return 0; }
class BadStateDescList {
public:
    static BadStateDescList* shared();
    std::string getShortDesc(int);
    std::string getDesc(int);
};
std::string BattleUnitBadState::getDesc()
{
    int idx = getIconIndex();
    return BadStateDescList::shared()->getDesc(idx);
}
std::string BattleUnitBadState::getShortDesc()
{
    int idx = getIconIndex();
    return BadStateDescList::shared()->getShortDesc(idx);
}
bool BattleUnitBadState::isDispIcon() {
    if (!BattleUnitState::isDispIcon()) return false;
    if (m_20->isMyTurn()) return true;
    if (m_38 != 1) return true;
    if (!isDecTurnEnable()) return true;
    return (unsigned)(m_34 - 5) > 1;
}
void BattleUnitBadState::upDateMultiEnemyTime(double t)
{
    if (m_40 >= 1 && m_50 < t)
        m_50 = t;
}
void BattleUnitBadState::setMultiEnemyTime(int a0) {  }
int BattleUnitBadState::getMultiEnemyLastTime()
{
    if (m_40 == -1)
        return 1;
    return m_40;
}
