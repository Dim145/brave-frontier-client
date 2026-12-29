// BattleUnitState: functions in the order of the library
#include "BattleUnitState.hpp"
#include "BattleManager.hpp"
#include "BattleState.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
using namespace cocos2d;

BattleUnitState::BattleUnitState() {
  m_30 = 0;
  m_1c = false;
  m_20 = nullptr;
  m_18 = 2;
}
BattleUnitState::~BattleUnitState() {
}
void BattleUnitState::setDispIconTimer(int a0) { m_30 = a0; }
int BattleUnitState::getDispIconTimer() { return m_30; }
void BattleUnitState::decDispIconTimer() {
    m_30 = (m_30 - 1 < 0) ? 0 : m_30 - 1;
}
bool BattleUnitState::isDispIcon() {
    if (getIcon() == nullptr) return false;
    return m_30 == 0;
}
bool BattleUnitState::isDecTurnEnable() { return m_1c; }
void BattleUnitState::setLayerID(int id) {
    m_18 = id;
    update();
}
int BattleUnitState::getLayerID() { return m_18; }
void BattleUnitState::exitTurn() { m_1c = 1; }
GameScene* BattleUnitState::getGameScene() {
    return BattleState::shared()->getBattleManager()->getBattleScene();
}
bool BattleUnitState::isUltimateSkill() { return 0; }
void BattleUnitState::changeLayer(int a0) {
    if (m_28 && m_18 != a0) {
        GameLayer::shared()->removeChild(m_18, m_28);
        m_18 = a0;
        m_28 = nullptr;
    }
}
int BattleUnitState::isDBBSkill() { return 0; }
