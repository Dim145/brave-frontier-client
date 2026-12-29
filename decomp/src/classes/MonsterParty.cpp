// MonsterParty: functions in the order of the library
#include "MonsterParty.hpp"
#include "BattleDropUnit.hpp"
#include "BattleGroupMst.hpp"
#include "BattleGroupMstList.hpp"
#include "BattleManager.hpp"
#include "BattleMimicInfo.hpp"
#include "BattleMonsterGroupMst.hpp"
#include "BattleMonsterGroupMstList.hpp"
#include "BattleParty.hpp"
#include "BattleState.hpp"
#include "BattleTreasure.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitDropMaterial.hpp"
#include "BossMonsterInfo.hpp"
#include "CampaignBattleGroupMst.hpp"
#include "CampaignBattleGroupMstList.hpp"
#include "CommonUtils.hpp"
#include "CrashlyticsUtil.hpp"
#include "EdgeAnime.hpp"
#include "FieldUnit.hpp"
#include "MissionDropInfo.hpp"
#include "MissionDropInfoList.hpp"
#include "MissionInfo.hpp"
#include "MissionUnitDropInfo.hpp"
#include "MonsterMst.hpp"
#include "MonsterMstList.hpp"
#include "MonsterUnit.hpp"
#include "SandbagConfigInfo.hpp"
#include "TouchObject.hpp"
#include "UserInfo.hpp"
#include "UserState.hpp"
#include <sstream>
using namespace cocos2d;

MonsterParty::MonsterParty() {
    m_160 = "";
}
MonsterParty::~MonsterParty() {}
void MonsterParty::entry()
{
    if (BattleState::shared()->isPlayRaidMission()) {
        BossMonsterInfo::shared()->clear();
        MissionDropInfoList::shared()->removeAllObjects();
    } else {
        bool guild = BattleState::shared()->isPlayGuildRaidMission();
        BossMonsterInfo::shared()->clear();
        if (guild) {
            MissionDropInfoList::shared()->removeAllObjects();
        }
    }

    if (BattleState::shared()->isPlayCampaignMission()) {
        entryCampaign();
        return;
    }

    if (BattleState::shared()->isSandbag()) {
        BattleGroupMst* m = BattleGroupMstList::shared()->getObjectWithMissionID(UserState::shared()->getLastMissionID(), BattleState::shared()->getBattleOrder());
        entryMonstersSandbag(m->getBattleMonsterGroupID(), true, false);
        return;
    }

    std::stringstream ss;
    ss << ("LastMissionId: " + UserState::shared()->getLastMissionID());
    ss << (", getBattleOrder: " + CommonUtils::IntToString(BattleState::shared()->getBattleOrder()));
    CrashlyticsUtil::crashlyticsCustomLog("MonsterParty Entry: ", ss.str());

    BattleGroupMst* m = BattleGroupMstList::shared()->getObjectWithMissionID(UserState::shared()->getLastMissionID(), BattleState::shared()->getBattleOrder());
    entryMonsters(m->getBattleMonsterGroupID(), true, true);

    m_158 = m->getFirstAttackRate();
    if (CommonUtils::judgePercent(m_158)) {
        m_15c = true;
    }
    m_15d = m->getFirstAttackMsgFlg();
}
void MonsterParty::entryCampaign() {
    CampaignBattleGroupMst* g = reinterpret_cast<CampaignBattleGroupMst*>(CampaignBattleGroupMstList::shared()->getObjectGroupID(BattleState::shared()->getCampaignGroupID(), BattleState::shared()->getBattleOrder()));
    if (g->getBossFlg()) setBossFlg(true);
    m_160 = g->getBossBgm();
    entryMonsters(g->getMonsterGroupID(), true, false);
}
void MonsterParty::entryMonstersSandbag(std::string id, bool a, bool b)
{
    cocos2d::CCMutableArray<BattleMonsterGroupMst*>* list = BattleMonsterGroupMstList::shared()->getList(id);
    for (unsigned int i = 0; i < list->count(); ++i) {
        if (SandbagConfigInfo::shared()->checkEnemyExist() && !SandbagConfigInfo::shared()->getEnemyExist(i)) continue;
        BattleMonsterGroupMst* grp = list->getObjectAtIndex(i);
        std::string name = "1000000" + CommonUtils::IntToString(SandbagConfigInfo::shared()->getEnemyElement(i) - 1);
        MonsterMst* mon = MonsterMstList::shared()->getObject(grp->getMonsterID());
        MonsterUnit* u = new MonsterUnit();
        u->setMonsterID(mon->getMonsterID());
        {
            std::vector<std::string> parts = CommonUtils::parseList(grp->getPosition(), ":");
            UserInfo::shared()->isTutoPlaying();
            float fx = CommonUtils::StrToFloat(parts[0]) * 0.5f + 0.0f;
            float fy = CommonUtils::StrToFloat(parts[1]) * 0.5f + 0.0f;
            u->setX(fx);
            u->setY(fy);
            u->setDefaultX(fx);
            u->setDefaultY(fy);
            u->setPartyPosition(i);
        }
        u->setGroupOrder(grp->getGroupOrder());
        if (a) {
            u->initialize(true, name);
            u->moveBattlePosition();
        }
        SandbagConfigInfo::shared()->setEnemyMonsterID(i, u->getMonsterID());
        u->setElement(SandbagConfigInfo::shared()->getEnemyElement(i));
        u->setBaseHp(SandbagConfigInfo::shared()->getEnemyHp(i));
        int def = SandbagConfigInfo::shared()->getEnemyDef(i);
        const long long baseDef[3] = {0, 3000, 99999};
        u->setBaseDef((def >= 0 && def <= 2) ? baseDef[def] : 0);
        u->setDropCrystalState(SandbagConfigInfo::shared()->getEnemyBcHcDrop(i));
        u->setCriticalResistState(SandbagConfigInfo::shared()->getEnemyCriDmgResist(i));
        u->setWeakResistState(SandbagConfigInfo::shared()->getEnemyWeakDmgResist(i));
        addBattleUnit(u);
    }
}
void MonsterParty::entryMonsters(std::string name, bool initFlag, bool dropFlag)
{
    auto* groups = BattleMonsterGroupMstList::shared()->getList(name);
    (new cocos2d::CCMutableArray<BattleDropUnit*>())->autorelease();

    for (unsigned int i = 0; i < groups->count(); i++) {
        BattleMonsterGroupMst* group = groups->getObjectAtIndex(i);
        MonsterMst* mst = MonsterMstList::shared()->getObject(group->getMonsterID());
        MonsterUnit* unit = new MonsterUnit();
        unit->setMonsterID(mst->getMonsterID());
        unit->setMonsterDisID(mst->getMonsterID());
        {
            std::vector<std::string> pos = CommonUtils::parseList(group->getPosition(), ":");
            UserInfo::shared()->isTutoPlaying();
            float x = CommonUtils::StrToFloat(pos[0]) * 0.5f + 0.0f;
            float y = CommonUtils::StrToFloat(pos[1]) * 0.5f + 0.0f;
            unit->setX(x);
            unit->setY(y);
            unit->setDefaultX(x);
            unit->setDefaultY(y);
            unit->setPartyPosition(i);
            CrashlyticsUtil::crashlyticsCustomLog("MonsterParty::entryMonsters ID", mst->getMonsterID().c_str());
        }
        setMaterialDrop(unit, group->getItemDrop());

        int karma = mst->getMaxKarmaDrop();
        if (MissionInfo::shared()->isBonusKarma())
            karma = (int)(MissionInfo::shared()->getBonusRate() * (float)karma);
        int karmaCnt = mst->getKarmaDropCnt();
        if (karmaCnt >= 1)
            unit->setKarmaDropValue(karma / karmaCnt);
        unit->setKarmaDropRest(karma);
        unit->setKarmaDropCnt(karmaCnt);

        int zel = mst->getMaxZelDrop();
        if (MissionInfo::shared()->isBonusZel())
            zel = (int)(MissionInfo::shared()->getBonusRate() * (float)zel);
        int zelCnt = mst->getZelDropCnt();
        if (zelCnt >= 1)
            unit->setZelDropValue(zel / zelCnt);
        unit->setZelDropRest(zel);
        unit->setZelDropCnt(zelCnt);

        MissionDropInfo* dropInfo = MissionDropInfoList::shared()->getObject(BattleState::shared()->getBattleOrder());
        if (dropFlag) {
            int isNormal = 1;
            if (BattleState::shared()->isPlayChallengeMission() || BattleState::shared()->isPlayRaidMission())
                isNormal = 0;
            int isGuild = BattleState::shared()->isPlayGuildRaidMission() ? 1 : 0;
            if (dropInfo && isNormal && isGuild == 0) {
                MissionUnitDropInfo* du = dropInfo->getDropUnit(group->getGroupOrder());
                if (du) {
                    BattleDropUnit* drop = new BattleDropUnit();
                    drop->setUnitID(du->getUnitID());
                    drop->setLevel(du->getUnitLevel());
                    drop->setUnitType(du->getUnitType());
                    drop->setExtraSkill(du->getExtraSkill());
                    unit->addDropUnit(drop);
                }
            }
            if (dropInfo) {
                auto* box = dropInfo->getDropTreasureBox(group->getGroupOrder());
                if (box) {
                    BattleTreasure* treasure = new BattleTreasure();
                    treasure->create(box);
                    unit->setBattleTreasure(treasure);
                    BattleState::shared()->getBattleManager()->addTreasureInfo(treasure);
                }
            }
        }

        unit->setGroupOrder(group->getGroupOrder());
        if (initFlag) {
            unit->initialize();
            unit->moveBattlePosition();
        }
        this->addBattleUnit(unit);
    }
}
void MonsterParty::entryMimic(BattleTreasure* treasure)
{
    BattleMimicInfo* mimic = treasure->getMimicInfo();
    entryMonsters(mimic->getMonsterGroupID(), false, false);
    BattleUnit* unit = getBattleUnit(0);
    unit->setMimicFlg(true);
    float ax = treasure->getTreasureAnime()->getAnimeX();
    float ay = treasure->getTreasureAnime()->getAnimeY();
    unit->setX(ax);
    unit->setY(ay);
    unit->setDefaultX(ax);
    unit->setDefaultY(ay);
    if (!mimic->getDropUnitID().empty()) {
        BattleDropUnit* drop = new BattleDropUnit();
        drop->setUnitID(mimic->getDropUnitID());
        drop->setLevel(mimic->getDropUnitLevel());
        drop->setUnitType(mimic->getDropUnitType());
        drop->setExtraSkill(mimic->getDropExtraSkill());
        unit->addDropUnit(drop);
    }
    static_cast<MonsterUnit*>(unit)->initialize();
    static_cast<MonsterUnit*>(unit)->moveBattlePosition();
}
void MonsterParty::setMaterialDrop(MonsterUnit* unit, std::string s) {
    std::vector<std::string> items = CommonUtils::parseList(s, ",");
    for (size_t i = 0; items.size() > i; i++) {
        std::vector<std::string> vec2 = CommonUtils::parseList(items[i], ":");
        BattleUnitDropMaterial* m = new BattleUnitDropMaterial();
        m->setDropPer(CommonUtils::StrToFloat(vec2[0]));
        m->setItemID(vec2[1]);
        m->setDropRest(CommonUtils::StrToInt(vec2[2]));
        unit->addDropMaterial(m);
    }
}
void MonsterParty::setKarmaDrop(MonsterUnit* u, int total, int cnt) {
    if (cnt >= 1) {
        u->setKarmaDropValue(total / cnt);
    }
    u->setKarmaDropRest(total);
    u->setKarmaDropCnt(cnt);
}
void MonsterParty::setZelDrop(MonsterUnit* u, int total, int cnt) {
    if (cnt >= 1) {
        u->setZelDropValue(total / cnt);
    }
    u->setZelDropRest(total);
    u->setZelDropCnt(cnt);
}
MonsterUnit* MonsterParty::entryReinforcement(std::string id, int idx, float px, float py, bool f) {
    cocos2d::CCMutableArray<BattleMonsterGroupMst*>* arr = reinterpret_cast<cocos2d::CCMutableArray<BattleMonsterGroupMst*>*>(BattleMonsterGroupMstList::shared()->getList(id));
    unsigned int n = arr->count();
    if (n == 0) return nullptr;
    BattleMonsterGroupMst* g = nullptr;
    if ((unsigned int)idx < n) g = arr->getObjectAtIndex(idx);
    MonsterMstList::shared()->getObject(g->getMonsterID());
    return static_cast<MonsterUnit*>(entryReinforcementWithMonsterID(g->getMonsterID(), getCount(), px, py, f));
}
void* MonsterParty::entryReinforcementWithMonsterID(std::string id, int partyPos, float px, float py, bool flag)
{
    MonsterUnit* unit = new MonsterUnit();
    unit->setMonsterID(id);
    unit->setX(px);
    unit->setY(py);
    unit->setDefaultX(px);
    unit->setDefaultY(py);
    unit->setPartyPosition(partyPos);
    unit->initialize();
    unit->moveBattlePosition();
    unit->initBattle();
    unit->initTurn();
    int order = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        MonsterUnit* m = reinterpret_cast<MonsterUnit*>(m_30->getObjectAtIndex(i));
        if (order < m->getGroupOrder()) {
            order = m->getGroupOrder();
        }
    }
    unit->setGroupOrder(order + 1);
    if (!flag) {
        unit->forcedEndAction();
    }
    {
    cocos2d::CCRect rect = unit->getTargetTouchRect();
    TouchObject::setTouchPoint(2, rect.origin.x, rect.origin.y, rect.size.width, rect.size.height, unit->getPartyPosition() + 0x28a);
    }
    if (!BattleState::shared()->isPlayRaidMission() && !BattleState::shared()->isPlayGuildRaidMission()) {
        unit->setPartsEnemy();
    }
    unit->setReinforcementFlg(true);
    addBattleUnit(unit);
    setMonsterName();
    return unit;
}
int MonsterParty::getMaxGroupOrder() {
    int max = 0;
    for (unsigned int i = 0; i < m_30->count(); i++) {
        MonsterUnit* u = (MonsterUnit*)m_30->getObjectAtIndex(i);
        if (max < u->getGroupOrder()) max = u->getGroupOrder();
    }
    return max;
}
void MonsterParty::setMonsterName()
{
    std::string letters[26] = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M",
                               "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z"};
    for (int i = 0; i < getCount(); i++) {
        MonsterUnit* unit = static_cast<MonsterUnit*>(getBattleUnit(i));
        if (!unit->getNameFlg()) {
            unit->setMonsterName(unit->getMonsterMst()->getMonsterName());
        }
    }
    for (int i = 0; i < getCount(); i++) {
        MonsterUnit* unit = static_cast<MonsterUnit*>(getBattleUnit(i));
        cocos2d::CCMutableArray<MonsterUnit*>* list = (cocos2d::CCMutableArray<MonsterUnit*>*)getMonsterList(unit->getMonsterName());
        unsigned int n = list->count();
        if (n >= 2) {
            for (unsigned int j = 0; j < list->count(); j++) {
                MonsterUnit* m = list->getObjectAtIndex(j);
                if (!m->getNameFlg()) {
                    int index = j % 156;
                    std::string s = m->getMonsterName();
                    s += " ";
                    s += letters[j % 156UL];
                    m->setMonsterName(s);
                    m->setMonsterIndex(index);
                }
            }
        }
        unit->setNameFlg(true);
    }
}
void MonsterParty::changeMonster(MonsterUnit* unit, std::string monsterId, bool flag) {
    MonsterMst* mst = static_cast<MonsterMst*>(MonsterMstList::shared()->getObject(monsterId));
    unit->setMonsterID(monsterId);
    unit->initialize(flag);
    unit->setPassiveList();
    unit->resetCheckStatus();
    unit->setMonsterName(mst->getMonsterName());
}
void MonsterParty::setUnitDrop(MonsterUnit* unit, BattleDropUnit* drop, std::string str)
{
    std::vector<std::string> units = CommonUtils::parseList(str, ",");
    drop->setBattleUnit(unit);
    for (size_t i = 0; units.size() > i; i++) {
        if (i == 0) {
            std::vector<std::string> parts = CommonUtils::parseList(units[0], ":");
            drop->setPer(CommonUtils::StrToFloat(parts[0]));
            drop->setUnitID(parts[1]);
            drop->setLevel(CommonUtils::StrToInt(parts[2]));
            if (parts.size() >= 4)
                drop->setUnitType(CommonUtils::StrToInt(parts[3]));
        } else {
            std::vector<std::string> parts = CommonUtils::parseList(units[i], ":");
            drop->setBonusPer(CommonUtils::StrToFloat(parts[0]));
            drop->setBonusUnitID(parts[1]);
            drop->setBonusLevel(CommonUtils::StrToInt(parts[2]));
            if (parts.size() >= 4)
                drop->setBonusUnitType(CommonUtils::StrToInt(parts[3]));
        }
    }
}
void MonsterParty::initBattleChild() { setMonsterName(); }
bool MonsterParty::isReady() {
    if (getCount() >= 1) {
        int i = 0;
        do {
            BattleUnit* u = getBattleUnit(i);
            if (!static_cast<MonsterUnit*>(u)->isMoveBattlePosition() && !static_cast<MonsterUnit*>(u)->getReinforcementFlg()) return false;
            ++i;
        } while (i < getCount());
    }
    return true;
}
void* MonsterParty::getMonsterList(std::string name) {
    cocos2d::CCMutableArray<MonsterUnit*>* list = new cocos2d::CCMutableArray<MonsterUnit*>();
    list->autorelease();
    for (int i = 0; i < getCount(); i++) {
        MonsterUnit* unit = static_cast<MonsterUnit*>(getBattleUnit(i));
        if (unit->getMonsterMst()->getMonsterName() == name) {
            list->addObject(unit);
        }
    }
    return list;
}
void* MonsterParty::getMonsterUnitList() {
    cocos2d::CCMutableArray<MonsterUnit*>* list = new cocos2d::CCMutableArray<MonsterUnit*>();
    list->autorelease();
    for (int i = 0; i < getCount(); i++) {
        MonsterUnit* u = reinterpret_cast<MonsterUnit*>(getBattleUnit(i));
        if (u) {
            list->addObject(u);
        }
    }
    return list;
}
void* MonsterParty::getMonsterUnit(std::string id)
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = m_30->getObjectAtIndex(i);
        if (((MonsterUnit*)u)->getMonsterID() == id)
            return u;
    }
    return nullptr;
}
void MonsterParty::nonUserTargetDel(BattleUnit* a0) {
    if (!a0) return;
    int n = getCount();
    if (n >= 1) {
        int i = 0;
        do {
            BattleUnit* u = getBattleUnit(i);
            if (u) u->nonUserTargetDel(a0);
            ++i;
        } while (i != n);
    }
}
std::string MonsterParty::getMissionBgm() { return m_160; }
void MonsterParty::moveBattlePosition()
{
    for (unsigned int i = 0; i < m_30->count(); i++) {
        MonsterUnit* u = (MonsterUnit*)m_30->getObjectAtIndex(i);
        u->moveBattlePosition();
    }
}
bool MonsterParty::isBodyMainAlive() {
    for (unsigned int i = 0; i < m_30->count(); i++) {
        BattleUnit* u = reinterpret_cast<BattleUnit*>(m_30->getObjectAtIndex(i));
        if (u) {
            if (u->getHp() >= 1) {
                if (!u->isPartsEnemy() || u->isBodyMain()) return true;
            }
        }
    }
    return false;
}
void MonsterParty::monsterBreakInitPassiveParty(std::string a0, int a1) {  }
void MonsterParty::multiWaitTimeClear(std::string s) {
    if (s != "") {
        std::vector<std::string> groups = CommonUtils::split(s, "#");
        int n = groups.size();
        if (n >= 1) {
            size_t i = 0;
            do {
                {
                    std::vector<std::string> parts = CommonUtils::split(groups[i], ":");
                    int m = parts.size();
                    if (m >= 2) {
                        for (unsigned int k = 0; k < m_30->count(); k++) {
                            MonsterUnit* u = reinterpret_cast<MonsterUnit*>(m_30->getObjectAtIndex(k));
                            if (u) {
                                std::string mid = u->getMonsterID();
                            }
                        }
                    }
                }
                i++;
            } while (i != (unsigned int)n);
        }
    }
}
