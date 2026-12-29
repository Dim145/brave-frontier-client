// PlayerUnit: functions added later, a file of their own in the library
#include "PlayerUnit.hpp"
#include "BattleManager.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "GameSprite.hpp"
#include "UserUnitDbbInfo.hpp"
#include "UserUnitDbbInfoList.hpp"
using namespace cocos2d;

void PlayerUnit::setGlowElemIcon(SuperAnimEx* a0) { m_e20[1] = (GameSprite*)a0; }
SuperAnimEx* PlayerUnit::getGlowElemIcon() { return (SuperAnimEx*)m_e20[1]; }
void PlayerUnit::setGlowElemIconVisible(bool a0) { if (m_e20[1]) m_e20[1]->setVisible(a0); }
void PlayerUnit::setEnableGlowElemIcon(bool a0) { m_e5e = a0; }
bool PlayerUnit::getEnableGlowElemIcon() { return m_e5e; }
void PlayerUnit::activateUnitDbb() {
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm->isStartBattle()) {
        if (isMyTurn()) {
            bm->clearAutoBattlePlayerUnitQueued();
            m_1bc = 1001;
            cancelReserveSkill();
        }
        bm->offFlickNavi();
        m_d78 = true;
    }
}
std::string PlayerUnit::getDbbBondedUserUnitId()
{
    UserUnitDbbInfo* info = UserUnitDbbInfoList::shared()->objectForKey(getUserUnitID());
    if (info)
        return info->getDbbBondedUserUnitId();
    return "";
}
