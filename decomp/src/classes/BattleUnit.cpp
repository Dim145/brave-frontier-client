// BattleUnit: functions in the order of the library
#include "BattleUnit.hpp"
#include "AIMst.hpp"
#include "AIMstList.hpp"
#include "AITerm.hpp"
#include "ActiveLimitData.hpp"
#include "BattleActionStatus.hpp"
#include "BattleBarrierEffect.hpp"
#include "BattleCommandSkill.hpp"
#include "BattleCriticalEffect.hpp"
#include "BattleDropUnit.hpp"
#include "BattleEffectList.hpp"
#include "BattleEvadeEffect.hpp"
#include "BattleItemList.hpp"
#include "BattleLog.hpp"
#include "BattleManager.hpp"
#include "BattleParty.hpp"
#include "BattlePartyPassive.hpp"
#include "BattlePassiveParam.hpp"
#include "BattlePierceEffect.hpp"
#include "BattleState.hpp"
#include "BattleTreasure.hpp"
#include "BattleUnitBadState.hpp"
#include "BattleUnitBadStateList.hpp"
#include "BattleUnitBuff.hpp"
#include "BattleUnitBuffList.hpp"
#include "BattleUnitDropMaterial.hpp"
#include "BattleUnitPassive.hpp"
#include "BattleUnitRaidBuffList.hpp"
#include "BattleUnitSkill.hpp"
#include "BattleUnitState.hpp"
#include "BattleUnitStatusCheck.hpp"
#include "BossMonsterInfo.hpp"
#include "ChallengeArenaBattleInfo.hpp"
#include "ChallengeArenaBattleManager.hpp"
#include "ChallengeArenaSettingInfo.hpp"
#include "ChallengeBattleResultList.hpp"
#include "ChallengeBattleSetting.hpp"
#include "ColosseumCommonInfo.hpp"
#include "CommonUtils.hpp"
#include "DamageData.hpp"
#include "DamageList.hpp"
#include "DamageLogList.hpp"
#include "DamageParam.hpp"
#include "DbbMst.hpp"
#include "DbbMstList.hpp"
#include "DefineMst.hpp"
#include "EdgeAnime.hpp"
#include "EnemyUnit.hpp"
#include "ExtraPassiveSkillMst.hpp"
#include "ExtraPassiveSkillMstList.hpp"
#include "FESkillMstList.hpp"
#include "GameDirector.hpp"
#include "GameLayer.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "GuardianAICastedToAIMstList.hpp"
#include "GuestUnitMstList.hpp"
#include "GuildExtraSkillMst.hpp"
#include "GuildGuardianSkillGroupMst.hpp"
#include "GuildGuardianSkillGroupMstList.hpp"
#include "GuildGuardianSkillLevelMst.hpp"
#include "GuildGuardianSkillLevelMstList.hpp"
#include "GuildGuardianSkillMst.hpp"
#include "GuildGuardianSkillMstList.hpp"
#include "ItemMst.hpp"
#include "ItemMstList.hpp"
#include "MissionBattleManager.hpp"
#include "MissionInfo.hpp"
#include "MonsterMst.hpp"
#include "MonsterParty.hpp"
#include "MonsterUnit.hpp"
#include "PlayerParty.hpp"
#include "PlayerUnit.hpp"
#include "PvpFixedSettingMst.hpp"
#include "PvpFixedSettingMstList.hpp"
#include "RaidMissionUesrInfo.hpp"
#include "RaidMissionUesrInfoList.hpp"
#include "SafeInt.hpp"
#include "SandbagBattleManager.hpp"
#include "SandbagConfigInfo.hpp"
#include "SoundPlayer.hpp"
#include "StringLabelList.hpp"
#include "SummonerAbilityLevelMstList.hpp"
#include "SummonerAbilityUpMstList.hpp"
#include "SummonerArmElementMst.hpp"
#include "SummonerArmElementMstList.hpp"
#include "SummonerArmLevelMst.hpp"
#include "SummonerArmLevelMstList.hpp"
#include "SummonerArmPassiveMstList.hpp"
#include "SummonerExSkillMst.hpp"
#include "SummonerExSkillMstList.hpp"
#include "SummonerImageMst.hpp"
#include "SummonerImageMstList.hpp"
#include "SummonerReinforcementInfo.hpp"
#include "SummonerUnitUtils.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitSkillLevelMst.hpp"
#include "UnitSkillLevelMstList.hpp"
#include "UnitSkillMst.hpp"
#include "UnitSkillMstList.hpp"
#include "UnitTypeBonusSkillMstList.hpp"
#include "UserArenaRuleInfo.hpp"
#include "UserConfigInfo.hpp"
#include "UserDebugInfo.hpp"
#include "UserInfo.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
#include "UserUnitDbbInfo.hpp"
#include "UserUnitDbbInfoList.hpp"
#include "UserUnitInfoList.hpp"
#include "Utils.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <math.h>
#include <string.h>
#include <utility>
using namespace cocos2d;

bool BattleUnit::getReraiseJudgeFlg() const { return m_5d4; }
void BattleUnit::setReraiseJudgeFlg(bool a0) { m_5d4 = a0; }
int BattleUnit::getReraiseRecoverPer() const { return m_5d8; }
void BattleUnit::setReraiseRecoverPer(int a0) { m_5d8 = a0; }
void* BattleUnit::getExtraPassiveSkillList() const { return m_a40; }
void BattleUnit::setExtraPassiveSkillList(cocos2d::CCMutableArray<ExtraPassiveSkillMst*>* list) {
    m_a40 = list;
}
void* BattleUnit::getSphereList() const { return m_a48; }
void BattleUnit::setSphereList(cocos2d::CCMutableArray<ItemMst*>* list) { m_a48 = list; }
void* BattleUnit::getSummonerExSkillList() const { return m_a50; }
void BattleUnit::setSummonerExSkillList(cocos2d::CCMutableArray<SummonerExSkillMst*>* list) {
    m_a50 = list;
}
int BattleUnit::getDeckNum() const { return m_a88; }
void BattleUnit::setDeckNum(int a0) { m_a88 = a0; }
int BattleUnit::getLevel() const { return m_a8c; }
int BattleUnit::getAmnesiaTriggerTotal() const { return m_b94; }
void BattleUnit::setAmnesiaTriggerTotal(int a0) { m_b94 = a0; }
bool BattleUnit::getDeathByMartyr() const { return m_b98; }
void BattleUnit::setDeathByMartyr(bool a0) { m_b98 = a0; }
bool BattleUnit::getDeathByFinalCharge() const { return m_b99; }
void BattleUnit::setDeathByFinalCharge(bool a0) { m_b99 = a0; }
bool BattleUnit::getIsPVPSkillLeaderEnabled() const { return m_b9a; }
void BattleUnit::setIsPVPSkillLeaderEnabled(bool a0) { m_b9a = a0; }
bool BattleUnit::getIsPVPSkillExNormalEnabled() const { return m_b9b; }
void BattleUnit::setIsPVPSkillExNormalEnabled(bool a0) { m_b9b = a0; }
bool BattleUnit::getIsPVPSkillExAddEnabled() const { return m_b9c; }
void BattleUnit::setIsPVPSkillExAddEnabled(bool a0) { m_b9c = a0; }
bool BattleUnit::getIsPVPSphereEnabled() const { return m_b9d; }
void BattleUnit::setIsPVPSphereEnabled(bool a0) { m_b9d = a0; }
bool BattleUnit::getIsPVPBBEnabled() const { return m_b9e; }
void BattleUnit::setIsPVPBBEnabled(bool a0) { m_b9e = a0; }
bool BattleUnit::getIsPVPSBBEnabled() const { return m_b9f; }
void BattleUnit::setIsPVPSBBEnabled(bool a0) { m_b9f = a0; }
int BattleUnit::getItemRefreshTriggerTotal() const { return m_ba0; }
void BattleUnit::setItemRefreshTriggerTotal(int a0) { m_ba0 = a0; }
std::string BattleUnit::getExtraPassiveSkillID3() const { return m_ba8; }
void BattleUnit::setExtraPassiveSkillID3(std::string a0) { m_ba8 = a0; }
void BattleUnit::setLevel(int a0) { m_a8c = a0; }
BattleUnit::BattleUnit()
{
    m_1c8 = new cocos2d::CCMutableArray<BattleUnit*>();
    m_1e8 = new BattleUnitBuffList(this);
    m_1f0 = new BattleUnitRaidBuffList(this);
    m_1f8 = new BattleUnitBadStateList(this);
    m_4e8 = new BattleActionStatus();
    m_4f8 = new BattleUnitPassive(this);
    m_560 = new cocos2d::CCMutableArray<BattleDropUnit*>();
    m_568 = new cocos2d::CCMutableArray<BattleCommandSkill*>();
    m_570 = new cocos2d::CCMutableArray<BattleUnitDropMaterial*>();
    m_578 = new cocos2d::CCMutableArray<BattleUnitSkill*>();
    m_580 = new cocos2d::CCMutableArray<GameSprite*>();
    m_588 = new cocos2d::CCMutableArray<cocos2d::CCInteger*>();
    m_590 = new cocos2d::CCMutableArray<BattleUnit::AIExecute*>();
    m_7a8 = new BattleUnitStatusCheck();
    m_980 = new cocos2d::CCMutableArray<BattleUnit::BattleEventData*>();
    m_988 = new cocos2d::CCMutableArray<BattleUnit::PassiveLimitData*>();
    m_a58 = new cocos2d::CCMutableArray<BattleUnit::AIDamageLog*>();
    m_a60 = new cocos2d::CCMutableArray<BattleUnit::AIFlgChange*>();

    m_518 = 0;
    m_524 = 0;
    m_53c = 0;
    m_548 = 0;
    m_188 = nullptr;
    m_598 = nullptr;
    m_5a0 = nullptr;
    m_260 = "";
    m_278 = "";
    m_290 = "";
    m_2a8 = "";
    m_2c0 = "";
    m_2d8 = "";
    m_2f8 = "";
    m_310 = "";
    m_2f0 = false;
    m_2f1 = false;
    m_618 = false;
    m_654 = false;
    m_4f0 = false;
    m_35c = false;
    m_6b4 = false;
    m_5a8 = 0;
    m_7a0 = 0;
    m_470 = 0;
    m_488 = 0;
    m_490 = 0;
    m_498 = 0;
    m_4a0 = 0;
    m_660 = 0;
    m_668 = 0;
    m_670 = 0;
    m_678 = 0;
    m_680 = 0;
    m_688 = 0;
    m_690 = 0;
    m_698 = 0;
    m_5b4 = 0;
    m_5c0 = 0;
    m_5cc = false;
    m_5d4 = false;
    m_5d0 = 0;
    m_5e0 = 0;
    m_5d8 = 0;
    m_5dc = 0;
    m_61c = 0;
    m_200 = 0;
    m_20c = 0;
    m_218 = 0;
    m_630 = 0;
    m_638 = 0;
    m_358 = 0;
    m_640 = 0;
    m_350 = 0;
    m_8f8 = 0;
    m_878 = nullptr;
    m_220 = nullptr;
    m_228 = nullptr;
    m_230 = nullptr;
    m_238 = nullptr;
    m_5e8 = nullptr;
    m_5f0 = nullptr;
    m_198 = -1;
    m_1d4 = 1;
    m_1d8 = 0;
    m_1dc = 0;
    m_1e0 = 0;
    m_63e = false;
    m_554 = 0;
    m_530 = 0;
    m_8b8 = 0;
    m_8c4 = 0;
    m_658 = CommonUtils::getRandom(1000000, 9000000);
    m_392 = false;
    m_393 = false;
    m_360 = "";
    m_378 = "";
    m_5f8 = nullptr;
    m_600 = nullptr;
    m_6b5 = false;
    m_334 = false;
    m_335 = false;
    m_336 = false;
    m_390 = false;
    m_391 = false;
    m_398 = nullptr;
    m_880 = nullptr;
    m_240 = nullptr;
    m_8bc = false;
    m_3a0 = -1;
    m_1bc = -1;
    m_8c8 = "";
    m_8e0 = "";
    m_8fc = false;
    m_930 = 0;
    m_900 = "";
    m_918 = "";
    m_938 = "";
    m_950 = "";
    m_968 = "";
    m_b60 = false;
    autorelease();
    m_990 = nullptr;
    m_998 = false;
    m_999 = false;
    m_9a4 = true;
    m_9a8 = 0;
    m_9ac = 0;
    m_a88 = 0;
    m_400 = BattleState::shared()->getBattleManager();
    m_a48 = new cocos2d::CCMutableArray<ItemMst*>();
    m_a40 = new cocos2d::CCMutableArray<ExtraPassiveSkillMst*>();
    m_a50 = new cocos2d::CCMutableArray<SummonerExSkillMst*>();
    m_408 = false;
    m_a68 = new BattleUnit::DamageLog();
    m_a70 = new BattleUnit::CrystalLog();
    m_a78 = new BattleUnit::SparkLog();
    m_9e0.clear();
    m_9f8.clear();
    m_a10.clear();
    m_a28.clear();
    m_9dc = 0;
    m_a8c = 1;
    m_a90 = "";
    m_aa8 = "";
    m_480 = 0; m_178 = 0; m_a84 = 0; m_ac0 = false;m_15c = 0; m_160 = 0; m_164 = 0; m_168 = 0; m_16c = 0; m_170 = 0;m_ac4 = 0; m_ac8 = 0;for (int i = 0; i < 10; i++) m_ad0[i] = 0;m_acc = false;
    updateFeBonusAnim();
    m_a80 = false;
    m_424 = false;
    m_b40 = false;
    m_af8 = true;
    m_af9 = true;
    m_410 = nullptr;
    m_418 = nullptr;
    m_440 = "";
    m_458 = "";
    m_b18 = 0;
    m_b28 = 0;
    m_b2c = 0;
    m_b30 = 0;
    m_b34 = 0;
    m_b38 = 0;
    m_afc = 0;
    m_b41 = false;
    m_888 = nullptr;
    m_890 = nullptr;
    m_898 = nullptr;
    m_8a0 = nullptr;
    m_8a8 = nullptr;
    m_8b0 = nullptr;
    m_b44 = 0;
    m_b48 = 0;
    m_b4c = 0;
    m_b50 = 0;
    m_b54 = 0;
    m_b58 = 0;
    m_b5c = false;
    m_b5d = false;
    m_19c = -1;
    m_b5e = false;
    m_b68 = new cocos2d::CCMutableArray<ActiveLimitData*>();
    m_b70 = false;
    m_180 = false;
    m_608 = nullptr;
    m_248 = nullptr;
    m_258 = nullptr;
    m_250 = nullptr;
    m_b74 = 0;
    m_b78[0] = 0;
    
    m_b78[1] = 0;
    
    m_b88 = 0;
    m_b8c = 0;
    m_b90 = false;
    m_b91 = false;
    m_b92 = false;
    m_b93 = false;
    m_b94 = 0;
    m_b98 = false;
    m_b9a = true;
    m_b9b = true;
    m_b9c = true;
    m_b9d = true;
    m_b9e = true;
    m_b9f = true;
    m_b99 = false;
    m_ba0 = 0;
    m_ba8 = "";
}
void BattleUnit::turnSkillUsedListClear() {
    m_9e0.clear();
    m_9f8.clear();
}
void BattleUnit::raidSharingBuffListClear() {
    m_a10.clear();
}
void BattleUnit::passiveCounTerBuffKeyClear() {
    m_a28.clear();
}
void BattleUnit::setFeBonusClean() {
    m_ad0[8] = 0; m_ad0[9] = 0;
    m_ad0[4] = 0; m_ad0[5] = 0; m_ad0[6] = 0; m_ad0[7] = 0;
    m_ad0[0] = 0; m_ad0[1] = 0; m_ad0[2] = 0; m_ad0[3] = 0;
    updateFeBonusAnim();
}
std::map<int, int>* BattleUnit::getBuffManipMap() { return &m_428; }
template <class T>
static inline void rel(T* p) { reinterpret_cast<cocos2d::CCObject*>(p)->release(); }
BattleUnit::~BattleUnit() {
    rel(m_1c8);
    rel(m_1e8);
    rel(m_1f0);
    rel(m_1f8);
    rel(m_4e8);
    rel(m_4f8);
    rel(m_560);
    rel(m_568);
    rel(m_570);
    rel(m_578);
    rel(m_580);
    rel(m_588);
    rel(m_590);
    rel(m_7a8);
    rel(m_980);
    rel(m_988);
    rel(m_a48);
    rel(m_a40);
    rel(m_a50);
    rel(m_a58);
    rel(m_a60);
    rel(m_a68);
    rel(m_a70);
    rel(m_a78);
    if (m_228) rel(m_228);
    if (m_230) rel(m_230);
    if (m_248) { rel(m_248); m_248 = nullptr; }
    if (m_250) { rel(m_250); m_250 = nullptr; }
    if (m_258) { rel(m_258); m_258 = nullptr; }
    m_9b0.clear();
    if (m_5e8) rel(m_5e8);
    if (m_5f8) rel(m_5f8);
    rel(m_b68);
    if (m_5f0) rel(m_5f0);
    if (m_608) rel(m_608);
}
extern bool FUNC_VA_SP_SKILL;
extern bool FUNC_UNIT_VIRTUALLY;
static inline void setStr(std::string v, std::string& m) { m = v; }
void BattleUnit::initializeBaseStatus(UserUnitInfoBase* u, bool a, bool b, bool c, int d) {
    clearSkill();
    m_aa8 = u->getUnitID();
    m_b74 = u->getOmniLevel();
    m_410 = UnitMstList::shared()->getObject(u->getUnitID());
    setStr(m_410->getBadStateResists(), m_500);
    setStr(m_410->getHpDispPos(), m_338);
    setUnitSkill(m_410, u->getSkillID(), u->getSkillLv());
    if (a && u->isHaveExtraSkill()) setUnitExtraSkill(m_410, u->getExtraSkillID(), u->getExtraSkillLv());
    if (b) {
        if (u->isHaveUltimateSkill(u->getUnitID(), u->getExtraSkillID(), u->getExtraSkillLv()))
            setUnitUltimateSkill(m_410, u->getUltimateSkillID(u->getUnitID()), true);
    }
    UserUnitDbbInfo* dbb = UserUnitDbbInfoList::shared()->objectForKey(u->getUserUnitID());
    if (dbb) {
        UserUnitInfoBase* bonded = (UserUnitInfoBase*)UserUnitInfoList::sharedOriginal()->getObjectWithUserUnitID(dbb->getDbbBondedUserUnitId());
        std::string sb = bonded ? bonded->getUnitID() : std::string();
        DbbMst* dm = DbbMstList::shared()->getDbbMstByUnitIdsCombo(u->getUnitID(), sb);
        if (dm) setUnitDbbSkill(m_410, dm->getSkillId(), dbb->getBondLevel());
        if (!dbb->getDbbBondedUserUnitId().empty()) {
            UserUnitInfoBase* b2 = (UserUnitInfoBase*)UserUnitInfoList::sharedOriginal()->getObjectWithUserUnitID(dbb->getDbbBondedUserUnitId());
            if (b2) {
                UnitMst* mm = UnitMstList::shared()->getObject(b2->getUnitID());
                if (mm) {
                    std::string s24 = b2->getSkillID();
                    std::string s26 = b2->getExtraSkillID();
                    if (!s24.empty()) setUnitBondedSkillForDbb(mm, s24, b2->getSkillLv());
                    if (!s26.empty()) setUnitBondedExtraSkillForDbb(mm, s26, b2->getExtraSkillLv());
                }
            }
        }
    }
    m_a90 = u->getUserUnitID();
    m_420 = u->getUnitTypeID();
    int k = u->getUnitLv();
    m_328 = SafeInt(k);
    m_488 = u->getBaseHp() + m_658;
    m_490 = u->getBaseAtk() + m_658;
    m_498 = u->getBaseDef() + m_658;
    m_4a0 = u->getBaseHeal() + m_658;
    m_660 = u->getAddHp();
    m_670 = u->getAddAtk();
    m_680 = u->getAddDef();
    m_690 = u->getAddHeal();
    m_668 = u->getExtHp();
    m_678 = u->getExtAtk();
    m_688 = u->getExtDef();
    m_698 = u->getExtHeal();
    setStr(u->getEquipItemID(), m_260);
    setStr(u->getEquipItemID2(), m_278);
    m_7a0 = getTotalMaxHp(false, true) + m_658;
    BattleManager* mgr = BattleState::shared()->getBattleManager();
    if (mgr && !mgr->isExitBattle()) updateHp();
    setLevel(u->getUnitLv());
    m_470 = d;
    if (c) {
        setStr(u->getExtraPassiveSkillID(), m_938);
        setStr(u->getExtraPassiveSkillID2(), m_950);
        setExtraPassiveSkillID3(UnitTypeBonusSkillMstList::shared()->getSkillID(m_420, m_b74));
    }
    if (FUNC_UNIT_VIRTUALLY) {
        bool ok = true;
        if (m_400) {
            ok = !m_400->isArena() || ColosseumCommonInfo::shared()->isColosseumBattle() || getType() == 1;
            if (FUNC_VA_SP_SKILL) ok |= m_400->isVortexArena();
        }
        if (ok) setStr(u->getFeEffectiveSkillInfo(), m_2f8);
    }
    m_35c = false;
    PvpFixedSettingMst* p = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
    if (p) {
        m_b9a = p->isUnitPartEnabled(m_b74, PvpFixedSettingMst::P0);
        m_b9b = p->isUnitPartEnabled(m_b74, PvpFixedSettingMst::P1);
        m_b9c = p->isUnitPartEnabled(m_b74, PvpFixedSettingMst::P2);
        m_b9d = p->isUnitPartEnabled(m_b74, PvpFixedSettingMst::P3);
        m_b9e = p->isUnitPartEnabled(m_b74, PvpFixedSettingMst::P4);
        m_b9f = p->isUnitPartEnabled(m_b74, PvpFixedSettingMst::P5);
    }
}
void BattleUnit::clearSkill() {
    m_578->removeAllObjects();
    m_220 = nullptr;
    if (m_228) m_228->release();
    memset(&m_238, 0, 16);
    m_220 = nullptr;
    m_228 = nullptr;
    cocos2d::CCObject* p230 = m_230;
    if (p230) p230->release();
    m_230 = nullptr;
    m_200 = SafeInt(0);
    m_20c = SafeInt(0);
    cocos2d::CCObject* p248 = m_248;
    m_218 = 0;
    m_999 = false;
    if (p248) p248->release();
    m_248 = nullptr;
    if (m_250) m_250->release();
    m_250 = nullptr;
    if (m_258) m_258->release();
    m_258 = nullptr;
}
void BattleUnit::setBadStateResists(std::string a0) { m_500 = a0; }
void BattleUnit::setStateIconPoint(std::string a0) { m_338 = a0; }
void BattleUnit::setUnitSkill(UnitMst* a0, std::string a1, int a2) {
    BattleUnitSkill* s = new BattleUnitSkill();
    setSkillParam(s, a1, a2);
    if (s->getDamageFrame().empty()) s->setDamageFrame(a0->getDamageFrame());
    if (s->getEffectFrame().empty()) s->setEffectFrame(a0->getEffectFrame());
    addSkill(s);
    if (m_578->count() > 0) m_220 = m_578->getObjectAtIndex(0);
    if (!m_220->getSkillID().empty()) {
        m_4f1 = false;
        updateSkillGage();
    }
}
void BattleUnit::setUnitExtraSkill(UnitMst* a0, std::string a1, int a2) {
    if (a1.empty() || a1 == "0") return;
    BattleUnitSkill* s = new BattleUnitSkill();
    m_228 = s;
    setSkillParam(s, a1, a2);
    if (m_228->getDamageFrame().empty()) m_228->setDamageFrame(a0->getDamageFrame());
    if (m_228->getEffectFrame().empty()) m_228->setEffectFrame(a0->getEffectFrame());
    m_228->retain();
    m_228->setExtraFlg(true);
}
void BattleUnit::setUnitUltimateSkill(UnitMst* a0, std::string a1, int a2) {
    if (!UnitSkillMstList::shared()->getObject(a1)) return;
    BattleUnitSkill* s = new BattleUnitSkill();
    m_230 = s;
    setSkillParam(s, a1, a2);
    if (m_230->getDamageFrame().empty()) m_230->setDamageFrame(a0->getDamageFrame());
    if (m_230->getEffectFrame().empty()) m_230->setEffectFrame(a0->getEffectFrame());
    m_230->retain();
    m_230->setUltimateFlg(true);
}
void BattleUnit::setBaseHp(long long a0) { m_488 = a0 + m_658; }
void BattleUnit::setBaseAtk(long long a0) { m_490 = a0 + m_658; }
void BattleUnit::setBaseDef(long long a0) { m_498 = a0 + m_658; }
void BattleUnit::setBaseHeal(long long a0) { m_4a0 = a0 + m_658; }
void BattleUnit::setAddHp(long long a0) { m_660 = a0; }
void BattleUnit::setAddAtk(long long a0) { m_670 = a0; }
void BattleUnit::setAddDef(long long a0) { m_680 = a0; }
void BattleUnit::setAddHeal(long long a0) { m_690 = a0; }
void BattleUnit::setExtHp(long long a0) { m_668 = a0; }
void BattleUnit::setExtAtk(long long a0) { m_678 = a0; }
void BattleUnit::setExtDef(long long a0) { m_688 = a0; }
void BattleUnit::setExtHeal(long long a0) { m_698 = a0; }
void BattleUnit::setEquipItemID(std::string a0) { m_260 = a0; }
void BattleUnit::setEquipItemID2(std::string a0) { m_278 = a0; }
void BattleUnit::setHp(long long hp) {
    m_7a0 = m_658 + hp;
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm && !bm->isExitBattle()) updateHp();
}
long long BattleUnit::getTotalMaxHp() { return getTotalMaxHp(false, true); }
void BattleUnit::setUnitImgType(int a0) { m_470 = a0; }
void BattleUnit::setExtraPassiveSkillID(std::string a0) { m_938 = a0; }
void BattleUnit::setExtraPassiveSkillID2(std::string a0) { m_950 = a0; }
bool BattleUnit::isPlayerUnit() { return getType() == 1; }
void BattleUnit::setFeSkillParams(std::string a0) { m_2f8 = a0; }
void BattleUnit::initializeBaseStatusLimit(UserUnitInfoBase* u, bool a, bool b, bool c, int d) {
    clearSkill();
    m_aa8 = u->getUnitID();
    m_410 = UnitMstList::shared()->getObject(u->getUnitID());
    setStr(m_410->getBadStateResists(), m_500);
    setStr(m_410->getHpDispPos(), m_338);
    int bb = u->getSkillLv();
    if (SummonerUnitUtils::getMaxBBLevel(m_410->getElement(), m_410->getRare()) < bb)
        bb = SummonerUnitUtils::getMaxBBLevel(m_410->getElement(), m_410->getRare());
    if (bb >= 1) setUnitSkill(m_410, u->getSkillID(), bb);
    if (a && u->isHaveExtraSkill()) {
        int sb = u->getExtraSkillLv();
        if (SummonerUnitUtils::getMaxSBBLevel(m_410->getElement(), m_410->getRare()) < sb)
            sb = SummonerUnitUtils::getMaxSBBLevel(m_410->getElement(), m_410->getRare());
        if (sb >= 1) setUnitExtraSkill(m_410, u->getExtraSkillID(), sb);
    }
    if (b) {
        if (u->isHaveUltimateSkill(u->getUnitID(), u->getExtraSkillID(), u->getExtraSkillLv())) {
            if (SummonerUnitUtils::getUBBFlg(m_410->getElement(), m_410->getRare()))
                setUnitUltimateSkill(m_410, u->getUltimateSkillID(u->getUnitID()), true);
        }
    }
    UserUnitDbbInfo* dbb = UserUnitDbbInfoList::shared()->objectForKey(u->getUserUnitID());
    if (dbb) {
        UserUnitInfoBase* bonded = (UserUnitInfoBase*)UserUnitInfoList::sharedOriginal()->getObjectWithUserUnitID(dbb->getDbbBondedUserUnitId());
        std::string bs = bonded ? bonded->getUnitID() : std::string();
        DbbMst* dm = DbbMstList::shared()->getDbbMstByUnitIdsCombo(u->getUnitID(), bs);
        if (dm) setUnitDbbSkill(m_410, dm->getSkillId(), true);
    }
    m_a90 = u->getUserUnitID();
    m_420 = u->getUnitTypeID();
    int k = u->getUnitLv();
    m_328 = SafeInt(k);
    u->getBaseHp();
    { int base = SummonerUnitUtils::getUnitLimitBaseHP(u); m_488 = (long long)m_658 + base; }
    u->getAddHp();
    m_660 = SummonerUnitUtils::getUnitLimitAddHP(u);
    u->getExtHp();
    m_668 = SummonerUnitUtils::getUnitLimitExtHP(u);
    u->getBaseAtk();
    { int base = SummonerUnitUtils::getUnitLimitBaseAtk(u); m_490 = (long long)m_658 + base; }
    u->getAddAtk();
    m_670 = SummonerUnitUtils::getUnitLimitAddAtk(u);
    u->getExtAtk();
    m_678 = SummonerUnitUtils::getUnitLimitExtAtk(u);
    u->getBaseDef();
    { int base = SummonerUnitUtils::getUnitLimitBaseDef(u); m_498 = (long long)m_658 + base; }
    u->getAddDef();
    m_680 = SummonerUnitUtils::getUnitLimitAddDef(u);
    u->getExtDef();
    m_688 = SummonerUnitUtils::getUnitLimitExtDef(u);
    u->getBaseHeal();
    { int base = SummonerUnitUtils::getUnitLimitBaseHel(u); m_4a0 = (long long)m_658 + base; }
    u->getAddHeal();
    m_690 = SummonerUnitUtils::getUnitLimitAddHel(u);
    u->getExtHeal();
    m_698 = SummonerUnitUtils::getUnitLimitExtHel(u);
    setStr(u->getEquipItemID(), m_260);
    setStr(u->getEquipItemID2(), m_278);
    m_7a0 = getTotalMaxHp(false, true) + m_658;
    BattleManager* mgr = BattleState::shared()->getBattleManager();
    if (mgr && !mgr->isExitBattle()) updateHp();
    setLevel(u->getUnitLv());
    m_470 = d;
    if (c) {
        if (SummonerUnitUtils::getUBBFlg(m_410->getElement(), m_410->getRare())) setStr(u->getExtraPassiveSkillID(), m_938);
        if (SummonerUnitUtils::getExSkillFlg(m_410->getElement(), m_410->getRare())) setStr(u->getExtraPassiveSkillID2(), m_950);
    }
    if (FUNC_UNIT_VIRTUALLY) {
        bool ok = true;
        if (m_400 && m_400->isArena()) {
            if (ColosseumCommonInfo::shared()->isColosseumBattle()) ok = true; else ok = (getType() == 1);
        }
        int fe = SummonerUnitUtils::getFEFlg(m_410->getElement(), m_410->getRare());
        if (ok && fe) setStr(u->getFeEffectiveSkillInfo(), m_2f8);
    }
    m_35c = false;
}
void BattleUnit::initializeSummonerStatus(SummonerReinforcementInfo* info, bool, bool, bool)
{
    m_418 = SummonerImageMstList::shared()->getObject(info->getSex(), info->getElement(), info->getHairID(), info->getArmID());
    clearSkill();
    setS500("0:0:0:0:0:0");
    setS338(m_418->getHpDispPos());
    std::string armID = info->getArmID();
    SummonerArmElementMst* elem = SummonerArmElementMstList::shared()->getObjectAtArmID(armID, info->getElement(), info->getSex());
    if (elem != nullptr) {
        SummonerArmLevelMst* lvl = SummonerArmLevelMstList::shared()->getObjectAtArmID(armID, info->getArmLevel());
        if (lvl != nullptr) {
            {
                std::string skillID = elem->getSkillID();
                setUnitSkill(nullptr, skillID, lvl->getBbLv());
            }
            if (lvl->getSbbLv() >= 1) {
                std::string extra = elem->getExtraSkillID();
                setUnitExtraSkill(nullptr, extra, lvl->getSbbLv());
            }
            if (lvl->getUbbLv() >= 1) {
                std::string ult = elem->getUltimateSkillID();
                setUnitUltimateSkill(nullptr, ult, 1);
            }
            setS2a8(lvl->getPassiveID());
        }
    }
    if (m_2f1) {
        m_aa8 = "F" + m_418->getSummonerImgID();
    } else {
        m_aa8 = m_418->getSummonerImgID();
    }
    m_a90 = info->getUserUnitID();
    m_420 = info->getUnitTypeID();
    int lv = info->getUnitLv();
    m_328 = SafeInt(lv);
    m_488 = info->getBaseHp() + m_658;
    m_490 = info->getBaseAtk() + m_658;
    m_498 = info->getBaseDef() + m_658;
    m_4a0 = info->getBaseHeal() + m_658;
    m_660 = info->getAddHp();
    m_670 = info->getAddAtk();
    m_680 = info->getAddDef();
    m_690 = info->getAddHeal();
    m_668 = info->getExtHp();
    m_678 = info->getExtAtk();
    m_688 = info->getExtDef();
    m_698 = info->getExtHeal();
    setS290(info->getEquipItemID());
    setS260("");
    setS278("");
    m_7a0 = getTotalMaxHp(false, true) + m_658;
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm != nullptr && !bm->isExitBattle()) {
        updateHp();
    }
    setLevel(info->getUnitLv());
    m_470 = 0;
    setS310(info->getAbilityInfo());
    setS2c0(info->getEqpExSkillID1());
    setS2d8(info->getEqpExSkillID2());
    m_35c = false;
}
void BattleUnit::setSummonerArmPassiveID(std::string a0) { m_2a8 = a0; }
void BattleUnit::setLsSphereID(std::string a0) { m_290 = a0; }
void BattleUnit::setSummonerAbilitySkillParams(std::string a0) { m_310 = a0; }
void BattleUnit::setSummonerExSkillID1(std::string a0) { m_2c0 = a0; }
void BattleUnit::setSummonerExSkillID2(std::string a0) { m_2d8 = a0; }
void BattleUnit::removeSkillList()
{
    m_578->removeAllObjects();
    BattleUnitSkill* s = m_228;
    m_220 = nullptr;
    if (s)
        s->release();
    m_228 = nullptr;
    m_238 = nullptr;
    m_240 = nullptr;
}
void BattleUnit::setOverDriveFlg(bool a0) { m_999 = a0; }
void BattleUnit::initParam() {
    m_1b8 = false;
    m_4cc = 0;
    m_4c9 = false;
    m_4ca = false;
    m_354 = false;
    m_4e4 = 0;
    m_644 = 0.0f;
    m_648 = 0.0f;
    m_650 = 0;
    m_350 = 0;
    m_1e0 = 0;
    memset(&m_1d8, 0, 8);
    m_35c = false;
    m_240 = nullptr;
    m_1bc = -1;
    m_1c0 = -1;
    m_4f1 = false;
    m_4f2 = false;
    m_b5f = false;
    m_1c8->removeAllObjects();
    long long prev = m_7a0;
    int off = m_658;
    m_198 = 1;
    long long hp = getTotalMaxHp(false, true);
    long long r;
    if (m_1e8->exist(0x2919)) {
        r = hp;
    } else {
        r = prev - off;
        if (r > hp) {
            m_7a0 = hp + m_658;
            BattleManager* mgr = BattleState::shared()->getBattleManager();
            if (mgr && !mgr->isExitBattle()) updateHp();
            r = hp;
        }
    }
    if (r <= 0) m_198 = 9;
    m_9dc = 0;
    m_b8c = 0;
    m_b98 = false;
    m_b99 = false;
}
long long BattleUnit::getHp() {
    long long cur = m_7a0;
    long long off = m_658;
    long long maxHp = getTotalMaxHp(false, true);
    if (m_1e8->exist(0x2919)) return maxHp;
    long long hp = cur - off;
    if (hp > maxHp) {
        m_7a0 = maxHp + m_658;
        BattleManager* mgr = BattleState::shared()->getBattleManager();
        if (mgr && !mgr->isExitBattle()) updateHp();
        return maxHp;
    }
    return hp;
}
void BattleUnit::setReadyReAction() {
    m_1b8 = false;
    m_4c9 = false;
    m_1d8 = 0;
    m_4e4 = 0;
    m_644 = 0.0f;
    m_648 = 0.0f;
    m_650 = 0;
    m_350 = 0;
    m_1bc = -1;
    m_4f1 = false;
    m_1c8->removeAllObjects();
    long long cur = m_7a0;
    int base = m_658;
    m_198 = 1;
    m_63e = true;
    long long maxhp = getTotalMaxHp(false, true);
    long long x8;
    if (m_1e8->exist(0x2919)) {
        x8 = maxhp;
    } else {
        x8 = cur - base;
        if (x8 > maxhp) {
            m_7a0 = maxhp + m_658;
            BattleManager* bm = BattleState::shared()->getBattleManager();
            if (bm && !bm->isExitBattle()) {
                updateHp();
            }
            x8 = maxhp;
        }
    }
    if (x8 <= 0) {
        m_198 = 9;
    }
}
void BattleUnit::restartMission()
{
    long long now = m_7a0;
    int turn = m_658;
    long long total = getTotalMaxHp(false, true);
    bool show;
    if (m_1e8->exist(0x2919)) {
        show = total > 0;
    } else {
        long long rem = now - turn;
        if (rem > total) {
            m_7a0 = total + m_658;
            auto* mgr = BattleState::shared()->getBattleManager();
            if (mgr && !mgr->isExitBattle()) updateHp();
            show = total > 0;
        } else {
            show = rem > 0;
        }
    }
    if (!show) {
        m_198 = 9;
        m_6b4 = true;
        m_188->setIsVisible(false);
    }
    if (m_188) m_188->setOpacity(255);
    float px = m_1a8;
    float py = m_1ac;
    m_1a0 = px;
    m_1a4 = py;
    if (m_188) m_188->setPosition(px, py);
    updateHp();
    m_654 = true;
}
void BattleUnit::setDefaultPosition() {
    float x = m_1a8;
    float y = m_1ac;
    m_1a0 = x;
    m_1a4 = y;
    if (m_188) m_188->setPosition(x, y);
}
extern bool FUNC_FIELD_AI;
void BattleUnit::initBattle()
{
    m_7a8->copy(this);
    initParam();
    memset(&m_ad0, 0, 0x28);
    updateFeBonusAnim();
    setPassiveList();
    bool passiveEnable = getMyParty()->getStartPassiveEnable();

    if (passiveEnable) {
        cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getList(0x15);
        for (unsigned int i = 0; i < list->count(); i++) {
            BattlePassiveParam* param = list->getObjectAtIndex(i);
            int turn = param->getParam(4);
            for (int k = 0, downId = 2; k < 4; k++, downId += 2) {
                float value = param->getParam(k);
                if (value != 0) {
                    if (value > 0) {
                        m_1e8->set(downId - 1, 3, 0, value, turn, 0, false, false);
                    } else {
                        int id = k + 61;
                        if (k == 0 || id == 62 || id == 63) id = downId;
                        m_1e8->set(id, 3, 0, value, turn, 0, false, false);
                    }
                }
            }
        }

        list = m_4f8->getList(0x5d);
        for (unsigned int i = 0; i < list->count(); i++) {
            BattlePassiveParam* param = list->getObjectAtIndex(i);
            int turn = param->getParam(6);
            for (int k = 0; k < 6; k++) {
                int type = param->getParam(k);
                if (type != 0) {
                    m_1e8->set(type + 0x32, 3, 0, std::string(), turn, false, false);
                }
            }
        }

        list = m_4f8->getList(0x3f);
        for (unsigned int i = 0; i < list->count(); i++) {
            BattlePassiveParam* param = list->getObjectAtIndex(i);
            int value = param->getParam(7);
            int turn = param->getParam(6);
            for (int k = 0; k < 6; k++) {
                int type = param->getParam(k);
                if (type != 0) {
                    m_1e8->set(type + 0x14, 3, 0, turn, value, 0, false, false);
                }
            }
        }
    }

    cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getList(0x2710);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* param = list->getObjectAtIndex(i);
        if (param == NULL) continue;
        std::string str;
        str += CommonUtils::FloatToString(param->getParam(0), -1);
        str += ",";
        str += CommonUtils::FloatToString(param->getParam(1), -1);
        str += ",";
        str += CommonUtils::FloatToString(param->getParam(2), -1);
        str += ",";
        float v1 = param->getParam(3);
        float v2 = param->getParam(4);
        m_1e8->set(0x2710, 3, 0, str, v1, v2, false, false);
    }

    list = m_4f8->getList(0x2711);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* param = list->getObjectAtIndex(i);
        if (param == NULL) continue;
        std::string str;
        str += CommonUtils::FloatToString(param->getParam(0), -1);
        str += ",";
        str += CommonUtils::FloatToString(param->getParam(1), -1);
        str += ",";
        str += CommonUtils::FloatToString(param->getParam(2), -1);
        str += ",";
        str += CommonUtils::FloatToString(param->getParam(3), -1);
        str += ",";
        float v1 = param->getParam(4);
        float v2 = param->getParam(5);
        m_1e8->set(0x2711, 3, 0, str, v1, v2, false, false);
    }

    list = m_4f8->getList(0x2712);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* param = list->getObjectAtIndex(i);
        if (param == NULL) continue;
        std::string str;
        str += CommonUtils::FloatToString(param->getParam(0), -1);
        str += ",";
        str += CommonUtils::FloatToString(param->getParam(1), -1);
        str += ",";
        str += CommonUtils::FloatToString(param->getParam(2), -1);
        str += ",";
        float v1 = param->getParam(3);
        float v2 = param->getParam(4);
        m_1e8->set(0x2712, 3, 0, str, v1, v2, false, false);
    }

    m_610 = 0;
    m_614 = 0;
    m_4e8->clear(true, true);

    if (!m_654) {
        m_7a0 = getTotalMaxHp(false, true) + m_658;
        BattleManager* manager = BattleState::shared()->getBattleManager();
        if (manager != NULL && !manager->isExitBattle()) updateHp();
    }
    if (UserDebugInfo::shared()->isDebugMode(0) && getType() == 1 && m_198 != 9 && !m_408) {
        m_7a0 = m_658 + 1;
        BattleManager* manager = BattleState::shared()->getBattleManager();
        if (manager != NULL && !manager->isExitBattle()) updateHp();
    }

    long long hp = m_7a0 - m_658;
    m_654 = true;
    m_35c = false;
    long long maxHp = getTotalMaxHp(false, true);
    if (m_1e8->exist(0x2919)) {
        hp = maxHp;
    } else if (hp > maxHp) {
        m_7a0 = maxHp + m_658;
        BattleManager* manager = BattleState::shared()->getBattleManager();
        if (manager != NULL && !manager->isExitBattle()) updateHp();
        hp = maxHp;
    }
    m_9d0 = hp;

    bool reset = true;
    if (FUNC_FIELD_AI && getType() == 3) {
        if (m_af9) m_af9 = false;
        else reset = false;
    }
    if (reset) {
        memset(m_7b0, 0, sizeof m_7b0);
        memset(&m_7b0[40], -1, 40);
    }

    if (UserDebugInfo::shared()->isDebugMode(0)) {
        getType();
        getType();
    }

    if (passiveEnable) {
        cocos2d::CCMutableArray<BattlePassiveParam*>* strList = m_4f8->getList(0x5b);
        for (unsigned int i = 0; i < strList->count(); i++) {
            BattlePassiveParam* param = strList->getObjectAtIndex(i);
            std::string s0 = param->getStrParam(0);
            std::string s1 = param->getStrParam(1);
            std::string s2 = param->getStrParam(2);
            setBuffFromPassive(3, s0, s1, s2, 0, -1);
        }
    }

    if (m_5f0 == NULL) {
        m_5f0 = (StringLabelList*)GraphicUtils::drawString(2, std::string(), 0, 0, cocos2d::ccc3(255, 255, 255), 1, 10);
        m_5f0->changeZOrder(0x641);
        m_5f0->setIsVisible(false);
        m_5f0->retain();
    }
}
__attribute__((noinline)) // the game keeps the calls; without it ours are inlined into procCommand
void BattleUnit::setStatusChangeBuff(BattleUnit* u, int a, int b, int c, float f, int d, int e, bool g, bool h) {
    if (f == 0.0f) {
        return;
    }
    if (f > 0.0f) {
        if (c != 0) {
            u->m_1e8->set(a + 13, b, c, f, d, e, g, h);
        } else {
            u->m_1e8->set((a << 1) | 1, b, 0, f, d, e, g, h);
        }
        return;
    }
    int key;
    if (u != this) {
        if (c != 0) {
            key = a + 0x11;
        } else {
            key = (a << 1) + 2;
        }
    } else if (a != 0 && (((a + 0x3d) | 1) != 0x3f)) {
        key = a + 0x3d;
    } else if (c != 0) {
        key = a + 0x11;
    } else {
        key = (a << 1) + 2;
    }
    u->m_1e8->set(key, b, c, f, d, e, g, h);
}
bool BattleUnit::isDead() {
    if (m_198 == 9) return true;
    return m_408 != 0;
}
bool BattleUnit::isFieldAI() {
    if (FUNC_FIELD_AI && ((EnemyUnit*)this)->getType() == 3) return true;
    return false;
}
void BattleUnit::setBuffFromPassive(int a, std::string s1, std::string s2, std::string s3, int b, int c)
{
    std::vector<std::string> v1 = CommonUtils::parseList(s1, ":");
    std::vector<std::string> v2 = CommonUtils::parseList(s2, ":");
    std::vector<std::string> v3 = CommonUtils::parseList(s3, ":");
    size_t i = 0;
    int lv = 0;
    for (; v1.size() > i; i++) {
        int id = CommonUtils::StrToInt(v1[i]);
        std::string t2 = v2[i];
        int lv3 = CommonUtils::StrToInt(v3[i]);
        std::string t = "";
        std::vector<std::string> v4 = CommonUtils::parseList(t2, "&");
        for (size_t j = 0; v4.size() > j; j++) {
            if ((unsigned int)(id - 13) <= 7u && j == 0) {
                lv = CommonUtils::StrToInt(v4[j]);
            } else {
                t += v4[j];
                if (v4.size() - 1 > j)
                    t += ",";
            }
        }
        if (id != 0) {
            BattleUnitBuffList* list = m_1e8;
            BattleUnitBuff* nb = static_cast<BattleUnitBuff*>(list->set(id, a, lv, t, lv3, b, false, false));
            if (c >= 0 && nb)
                nb->setPassiveIndex(c);
        }
    }
}
void BattleUnit::startBuffSet() {
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getList(21);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int x23 = (int)p->getParam(4);
#pragma clang loop unroll(disable)
        for (int j = 0; j < 4; j++) {
            float v = p->getParam(j);
            if (v == 0.0f) continue;
            if (v > 0.0f) {
                m_1e8->set(2 * j + 1, 3, 0, v, x23, 0, false, false);
            } else {
                int k = j + 0x3d;
                int id = (j == 0 || k == 0x3e || k == 0x3f) ? 2 * j + 2 : k;
                m_1e8->set(id, 3, 0, v, x23, 0, false, false);
            }
        }
    }
    list = m_4f8->getList(0x5d);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int x23 = (int)p->getParam(6);
        for (int j = 0; j < 6; j++) {
            int w = (int)p->getParam(j);
            if (w == 0) continue;
            m_1e8->set(w + 0x32, 3, 0, std::string(), x23, false, false);
        }
    }
    list = m_4f8->getList(0x3f);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int w21 = (int)p->getParam(7);
        int w22 = (int)p->getParam(6);
        for (int j = 0; j < 6; j++) {
            int w = (int)p->getParam(j);
            if (w == 0) continue;
            m_1e8->set(w + 0x14, 3, 0, w22, w21, 0, false, false);
        }
    }
}
void BattleUnit::exitBattle() {
    initParam();
    if (!getMyParty()->isEscape()) {
        long long cur = m_7a0;
        long long base = m_658;
        long long total = getTotalMaxHp(false, true);
        long long v;
        if (m_1e8->exist(0x2919)) {
            v = total;
        } else {
            v = cur - base;
            if (v > total) {
                m_7a0 = total + m_658;
                BattleManager* mgr = BattleState::shared()->getBattleManager();
                if (mgr && !mgr->isExitBattle()) updateHp();
                v = total;
            }
        }
        if (v >= 1) {
            float per = m_4f8->getBattleEndRecoverHpPer();
            int recoverHp = (int)CommonUtils::calcPercent((double)getTotalMaxHp(false, true), (double)per);
            float top = m_1a0;
            EdgeAnime* anime = m_188;
            float y = m_1a4;
            float off;
            if (anime) {
                float h = anime->getSize(1).height;
                off = h * 0.5f;
            } else {
                off = 0.0f;
            }
            float py = y - off;
            DamageList::shared()->setRecover(7, this, this, top, py, DamageParam::create(recoverHp), 0);
            incSkillGage(m_4f8->getBattleEndRecoverSkillGage(), false, false);
        }
    }
    if (m_999) endOverDrive();
    m_590->removeAllObjects();
    m_988->removeAllObjects();
    m_980->removeAllObjects();
    m_a68->m_18 = 0;
    m_a68->m_20 = 0;
    m_a70->m_18 = 0;
    m_a70->m_1c = 0;
    m_a78->m_18 = 0;
    cocos2d::CCObject* o = m_5f0;
    m_5e8 = nullptr;
    if (o) o->release();
    m_5f0 = nullptr;
    m_5a0 = nullptr;
    m_b68->removeAllObjects();
}
float BattleUnit::getX() { return m_1a0; }
float BattleUnit::getY() { return m_1a4; }
float BattleUnit::getAnimeHeight() {
    if (m_188) return m_188->getSize(1).height;
    return 0;
}
void BattleUnit::incSkillGage(int v) { incSkillGage(v, false, false); }
bool BattleUnit::isStartOverDrive() { return m_999; }
void BattleUnit::endOverDrive()
{
    m_999 = false;
    m_200 = SafeInt(0);
    m_20c = SafeInt(0);
    m_218 = 0;
    getMyParty()->endOverDrive();
    m_1e8->removeObject(2000, 0);
    if (BattleState::shared()->isSandbag()) {
        if (SandbagConfigInfo::shared()->getSandbagBbGauge() == 2) {
            int cost = getSkillCost(m_220, false);
            if (isHaveExtraSkill()) cost += getSkillCost(m_228, false);
            if (m_230 && m_999) cost = getSkillCost(m_230, false);
            incSkillGage((int)CommonUtils::calcPercent(cost, 100.0), false, false);
        }
    }
}
static inline void resetAIExecute(cocos2d::CCMutableArray<BattleUnit::AIExecute*>* arr)
{
    for (unsigned int i = 0; i < arr->count(); i++) {
        BattleUnit::AIExecute* e = arr->getObjectAtIndex(i);
        e->m_28 = 0;
    }
}
void BattleUnit::initTurn()
{
    m_35c = false;
    m_1d4 = 1;
    m_1d8 = 0;
    m_1dc = 0;
    m_1e0 = 0;
    m_63e = false;
    m_350 = 0;
    m_880 = nullptr;
    m_8bc = false;
    m_a80 = false;
    m_af8 = true;

    if (m_5cc) {
        int w20 = CommonUtils::calcPercent((double)getTotalMaxHp(false, true), (double)m_5d8);
        if (w20 >= 1) {
            float s8 = m_1a0;
            float s9 = m_1a4;
            float s10 = 0.0f;
            if (m_188 != nullptr) {
                s10 = m_188->getSize(1).height;
            }
            s9 = s9 + s10 * -0.5f;
            DamageList* list = DamageList::shared();
            DamageParam* p = DamageParam::create(w20);
            list->setRecover(6, this, this, s8, s9, p, 0);
            m_5d0 = w20;
        }
        m_1e8->removeObject(12, 0);
        m_1e8->removeObject(91, 0);
        m_5cc = false;
    }

    m_5d4 = false;
    bool keep = true; if (m_400->isArena() && (m_400->getTurnCnt() == 1 || m_400->getTurnCnt() == 2)) keep = false; if (m_1e8->exist(0x2716)) keep = false; if (keep) {
        int restart = BattleState::shared()->getRestartTurnCnt();
        if (restart == -1 || m_400->getTurnCnt() != restart) {
            auto* list = m_4f8->getList(0x48);
            for (unsigned int i = 0; i < list->count(); i++) {
                BattlePassiveParam* p = list->getObjectAtIndex(i);
                if (p == nullptr) continue;
                if (p->getIntParam(0) != 0) { turnRecoverHp(0); break; }
            }
            list = m_4f8->getList(0x48);
            for (unsigned int i = 0; i < list->count(); i++) {
                BattlePassiveParam* p = list->getObjectAtIndex(i);
                if (p == nullptr) continue;
                if (p->getIntParam(1) != 0) { turnRecoverSkillGage(); break; }
            }
        }
    }

    m_358 = getMyParty()->getActiveIndex(this) * 30;
    if (BattleState::shared()->isPlayMission()) {
        int w20;
        int i;
        for (i = 0; i < 10; i++) {
            w20 = (UserState::shared()->getFixRandomSeed() != nullptr)
                ? GameUtils::getBattleRandom(0, 30)
                : CommonUtils::getRandom(0, 30);
            if (!getMyParty()->isUseActionCount(w20)) break;
        }
        if (i == 10) {
            for (int j = 0; j < 31; j++) {
                if (!getMyParty()->isUseActionCount(j)) {
                    w20 = j;
                    break;
                }
            }
        }
        m_358 = w20;
    }

    initTurnChild();
    setPassiveStateIcon();
    for (int i = 10; i < 20; i++) m_7b0[i] = 0;
    for (int i = 30; i < 35; i++) m_7b0[i] = 0;
    for (int i = 20; i < 25; i++) {
        if (m_7b0[i] > 0) m_7b0[i]++;
    }

    if (m_999) {
        if (m_99c == 0) {
            endOverDrive();
        } else {
            int n = m_99c - 1;
            if (n >= 0) m_99c = n;
        }
    }

    if (BattleState::shared()->isSandbag()) {
        BattleParty* party = BattleState::shared()->getPlayerParty();
        for (int i = 0; i < 6; i++) {
            BattleUnit* u = party->getBattleUnit(i);
            if (u == nullptr) continue;
            if (u->getDeathByMartyr()) continue;
            bool same;
            {
                std::string s = u->m_a90;
                same = (m_a90 == s);
            }
            if (!same) continue;
            float maxHp = getTotalMaxHp(false, true);
            float hp = (float)SandbagConfigInfo::shared()->getUnitHp(i) / 100.0f * maxHp;
            int v = (int)std::ceil(hp);
            if (v <= 1) v = 1;
            long long add = v;
            m_7a0 = add + m_658;
            BattleManager* bm = BattleState::shared()->getBattleManager();
            if (bm != nullptr && !bm->isExitBattle()) {
                updateHp();
            }
            updateSkillGage();
            setPassiveStateIcon();
        }
    }

    resetAIExecute(m_590);

    long long m7a0 = m_7a0;
    long long m658 = m_658;
    m_990 = nullptr;
    m_998 = false;
    m_9a4 = true;
    m_9a8 = 0;
    m_9ac = 0;

    long total = getTotalMaxHp(false, true);
    long long v;
    if (m_1e8->exist(0x2919)) {
        v = total;
    } else if (m7a0 - m658 > total) {
        m_7a0 = total + m_658;
        BattleManager* bm = BattleState::shared()->getBattleManager();
        if (bm != nullptr && !bm->isExitBattle()) {
            updateHp();
        }
        v = total;
    } else {
        v = m7a0 - m658;
    }
    m_9d0 = v;
    initTurn_SG();
}
void BattleUnit::setReraiseHpRecover(int a0) { m_5d0 = a0; }
bool BattleUnit::isTurnRecoverHpOnStart() {
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getList(0x48);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (p && p->getIntParam(0)) {
            return true;
        }
    }
    return false;
}
void BattleUnit::turnRecoverHp(int amount)
{
    int hp = m_1e8->getTurnRecoverHp();
    hp += m_4f8->getTurnRecoverHp();
    if (hp >= 1 && m_198 != 9 && !m_408) {
        float x = m_1a0;
        float y = m_1a4;
        float off = 0.0f;
        if (m_188) {
            float h = m_188->getSize(1).height;
            off = h * 0.5f;
        }
        y = y - off;
        DamageList::shared()->setRecover(6, this, this, x, y, DamageParam::create(hp), amount);
    }
}
int BattleUnit::isTurnRecoverSkillGageOnStart() {
    int r = 0;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getList(0x48);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (p != nullptr && p->getIntParam(1)) { r = 1; break; }
    }
    return r;
}
void BattleUnit::turnRecoverSkillGage() {
    incSkillGage(m_4f8->getTurnRecoverSkillGage() + m_1e8->getTurnRecoverSkillGage(), false, false);
    if (BattleState::shared()->isSandbag()) {
        if (SandbagConfigInfo::shared()->getSandbagBbGauge() == 1) {
            int cost = getSkillCost(m_220, false);
            if (isHaveExtraSkill()) cost = getSkillCost(m_228, false) + cost;
            if (m_230 != nullptr && m_999) cost = getSkillCost(m_230, false);
            incSkillGage((int)CommonUtils::calcPercent((double)cost, 100.0), false, false);
        }
    }
}
void BattleUnit::setPassiveStateIcon() {
    std::vector<bool> flags;
    for (int i = 1; i < 7; i++) {
        if (m_1e8->exist(i)) flags.push_back(false);
        else flags.push_back(true);
    }
    m_1e8->removeDispObjects();
    BattleUnitPassive* p = m_4f8;
    if (p->getStUpPerByHpCondition(0) > 0 || p->getStUpPerBySkillGageCondition(0) > 0 || p->getStUpPerByTurnNum(1) > 0)
        m_1e8->set(1, 4, 0, 0, -1, 0, false, false);
    if (p->getStUpPerByHpCondition(1) > 0 || p->getStUpPerBySkillGageCondition(1) > 0 || p->getStUpPerByTurnNum(2) > 0)
        m_1e8->set(3, 4, 0, 0, -1, 0, false, false);
    if (p->getStUpPerByHpCondition(2) > 0 || p->getStUpPerBySkillGageCondition(2) > 0 || p->getStUpPerByTurnNum(3) > 0)
        m_1e8->set(5, 4, 0, 0, -1, 0, false, false);
    if (p->getStUpPerByHpCondition(3) > 0 || p->getStUpPerBySkillGageCondition(3) > 0)
        m_1e8->set(7, 4, 0, 0, -1, 0, false, false);
    if (p->getAttackSkillUpPerByHpCondition(0) > 0 || p->getAttackSkillUpPerByHpCondition(1) > 0 || p->getAttackSkillUpPerByHpCondition(2) > 0)
        m_1e8->set(0x48, 4, 0, 0, -1, 0, false, false);
    if (p->getSparkUpPerByHpCondition(0) != 0)
        m_1e8->set(0x28, 4, 0, 0, -1, 0, false, false);

    cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getList(0x71);
    for (int i = 0; i < list->count(); i++) {
        BattlePassiveParam* bp = list->getObjectAtIndex(i);
        int a = (int)bp->getParam(0);
        std::string s = bp->getStrParam(1);
        int b = (int)bp->getParam(2);
        int c = (int)bp->getParam(3);
        float tot = (float)getTotalMaxHp(false, true);
        long long cur = m_7a0;
        long long base = m_658;
        long long total = getTotalMaxHp(false, true);
        long long v;
        if (m_1e8->exist(0x2919)) {
            v = total;
        } else {
            v = cur - base;
            if (v > total) {
                m_7a0 = total + m_658;
                BattleManager* mgr = BattleState::shared()->getBattleManager();
                if (mgr && !mgr->isExitBattle()) updateHp();
                v = total;
            }
        }
        float pct = CommonUtils::getPercent(tot, (float)v);
        if (c == 1 ? !(pct < (float)b) : !(pct >= (float)b)) {
            if (!m_1e8->getObjectFromPassive(a, 6, i)) {
                setBuffFromPassive(6, a, s, -1, 0, i);
            }
        } else {
            BattleUnitBuff* o = (BattleUnitBuff*)m_1e8->getObjectFromPassive(a, 6, i);
            if (o) m_1e8->removeObject(o);
        }
    }

    if (m_198 != 9 && !m_408) {
        float r = p->getRealtimeAtkUpPerByHpCondition();
        if (r > 0) {
            m_1e8->setMain(1, 4, 0, CommonUtils::IntToString(0), -1, 0, false, false, 0, flags[0], true, false);
        }
        if (r < 0) {
            m_1e8->setMain(2, 4, 0, CommonUtils::IntToString(0), -1, 0, false, false, 0, flags[1], true, false);
        }
        float d = p->getRealtimeDefUpPerByHpCondition();
        if (d > 0) {
            m_1e8->setMain(3, 4, 0, CommonUtils::IntToString(0), -1, 0, false, false, 0, flags[2], true, false);
        }
        if (d < 0) {
            m_1e8->setMain(4, 4, 0, CommonUtils::IntToString(0), -1, 0, false, false, 0, flags[3], true, false);
        }
        float h = p->getRealtimeHealUpPerByHpCondition();
        if (h > 0) {
            m_1e8->setMain(5, 4, 0, CommonUtils::IntToString(0), -1, 0, false, false, 0, flags[4], true, false);
        }
        if (h < 0) {
            m_1e8->setMain(6, 4, 0, CommonUtils::IntToString(0), -1, 0, false, false, 0, flags[5], true, false);
        }
    }

    float r0 = p->getStUpPerByAliveCnt(0);
    if (r0 > 0) m_1e8->set(1, 4, 0, 0, -1, 0, false, false);
    if (r0 < 0) m_1e8->set(2, 4, 0, 0, -1, 0, false, false);
    float r1 = p->getStUpPerByAliveCnt(1);
    if (r1 > 0) m_1e8->set(3, 4, 0, 0, -1, 0, false, false);
    if (r1 < 0) m_1e8->set(4, 4, 0, 0, -1, 0, false, false);
    float r2 = p->getStUpPerByAliveCnt(2);
    if (r2 > 0) m_1e8->set(5, 4, 0, 0, -1, 0, false, false);
    if (r2 < 0) m_1e8->set(6, 4, 0, 0, -1, 0, false, false);
}
std::string BattleUnit::getUserUnitID() { return m_a90; }
void BattleUnit::resetAIExecuteTurnCount()
{
    for (unsigned int i = 0; i < m_590->count(); i++) {
        AIExecute* e = m_590->getObjectAtIndex(i);
        e->m_28 = 0;
    }
}
void BattleUnit::resetCheckStatus() {
    m_7a8->reset(this);
}
void BattleUnit::checkCheat() {
    m_7a8->check(this);
}
BattleUnitPassive* BattleUnit::getBattleUnitPassive() { return m_4f8; }
void BattleUnit::setBuffFromPassive(int a, int b, std::string c, int d, int e, int f) {
    setBuffFromPassive(a, CommonUtils::IntToString(b), c, CommonUtils::IntToString(d), e, f);
}
void BattleUnit::setMultiFieldBuffIcon() {  }
BattleUnit* BattleUnit::getBattleUnitWithGroupOrder(int n) {
    return (BattleUnit*)getMyParty()->getBattleUnitWithGroupOrder(n);
}
static inline void setTurnDmg(BattleManager* m, BattleParty* p) { m->m_430 = true; m->m_438 = p; }
static inline void setTurnDoom(BattleManager* m, BattleParty* p) { m->m_440 = true; m->m_448 = p; }
static inline float animeHeight(BattleUnit* u)
{
    if (u->m_188)
        return u->m_188->getSize(1).height;
    return 0.0f;
}
static inline void selfCommand(BattleUnit* u)
{
    u->procCommand(0, 0x31, std::string("100,0,0"), u, u, false, 0, std::string("0"));
}
void BattleUnit::exitTurn()
{
    m_8b8 = 0;
    if (m_16c >= 1) {
        cocos2d::CCMutableArray<BattlePassiveParam*>* passives = m_4f8->getList(0x59);
        for (unsigned int i = 0; i < passives->count(); i++) {
            BattlePassiveParam* p = passives->getObjectAtIndex(i);
            int kind = p->getPassiveIndex();
            std::string s0 = p->getStrParam(0);
            std::string s1 = p->getStrParam(1);
            float v8 = p->getParam(2);
            float v9 = p->getParam(3);
            std::string s2 = p->getStrParam(4);
            setPassiveLimitBuff(0x59, kind, (int)v8, (int)v9, s0, s1, s2);
        }
    }

    int raidEscape = 0;
    if (BattleState::shared()->isPlayRaidMission() && m_400->getPlayerParty()->isEscape()) {
        if (!BattleState::shared()->isRaidBossBattle())
            raidEscape = getType() != 1;
    }

    bool hasX = m_1e8->exist(0x2716);
    int decHp = m_1f8->getTurnDecHp();
    int kind = hasX ? 0 : decHp;
    if (kind >= 1) {
        float s8 = m_1a0;
        float s9 = m_1a4;
        s9 += animeHeight(this) * -0.5f;
        DamageData* d = DamageList::shared()->setDamageDec(4, this, this, s8, s9, DamageParam::create(kind), 0);
        if (d)
            d->setDropEnable(false);
        setTurnDmg(m_400, getMyParty());
        kind = 8;
    } else {
        kind = 0;
    }

    float slipF = m_1e8->getTurnSlipDamage();
    int dmg2 = hasX ? 0 : (int)slipF;
    if (dmg2 >= 1) {
        float s8 = m_1a0;
        float s9 = m_1a4;
        s9 += animeHeight(this) * -0.5f;
        DamageData* d2 = DamageList::shared()->setDamageDec(6, this, this, s8, s9, DamageParam::create(dmg2), kind);
        d2->setDropEnable(false);
        kind += 8;
        setTurnDmg(m_400, getMyParty());
    }

    int turnDoom = getTurnCountFromDoom() - 1;
    if (turnDoom >= 0)
        setTurnCountFromDoom(turnDoom);

    BattleUnitBuff* b1 = m_1e8->getObjectWithBuffID(0x290f);
    if (b1 && b1->getRestTurn() == 0 && !m_1e8->exist(0x2919)) {
        setTurnCountFromDoom((int)b1->getParam(2));
        selfCommand(this);
        setTurnDoom(m_400, getMyParty());
    }

    cocos2d::CCMutableArray<BattleUnitBuff*>* buffs = m_1e8->getList(0x2af9);
    int total = 0;
    BattleUnitBuff* last = nullptr;
    for (unsigned int i = 0; i < buffs->count(); i++) {
        last = buffs->getObjectAtIndex(i);
        float r = CommonUtils::getRandomForFloat(last->getParam(0), last->getParam(1));
        double pct = CommonUtils::calcPercent((double)getTotalMaxHp(false, true), (double)(r * 100.0f));
        total = (int)(pct + (double)total);
    }
    if (total > 0) {
        float s8 = m_1a0;
        float s9 = m_1a4;
        s9 += animeHeight(this) * -0.5f;
        DamageData* d3 = DamageList::shared()->setDamageDec(6, this, this, s8, s9, DamageParam::create(total), kind);
        d3->setBuff(last);
        d3->setDropEnable(false);
        kind += 8;
        setTurnDmg(m_400, getMyParty());
    }

    if (!raidEscape) {
        bool w22 = false;
        if (m_400->isArena()) {
            if (m_400->getTurnCnt() == 1 || m_400->getTurnCnt() == 2)
                w22 = true;
        }
        if (!hasX) {
            cocos2d::CCMutableArray<BattlePassiveParam*>* p48 = m_4f8->getList(0x48);
            bool found = false;
            for (unsigned int i = 0; i < p48->count(); i++) {
                BattlePassiveParam* p = p48->getObjectAtIndex(i);
                if (p && p->getIntParam(0)) {
                    found = true;
                    break;
                }
            }
            if (!found || w22)
                turnRecoverHp(kind);

            int gage;
            if (m_230 && m_999) {
                gage = m_218;
            } else {
                gage = m_200.get();
                if (isHaveExtraSkill())
                    gage += m_20c.get();
            }
            incSkillGage(-m_1e8->getTurnDownSkillGage(gage), false, false);

            cocos2d::CCMutableArray<BattlePassiveParam*>* p48b = m_4f8->getList(0x48);
            bool found2 = false;
            for (unsigned int i = 0; i < p48b->count(); i++) {
                BattlePassiveParam* p = p48b->getObjectAtIndex(i);
                if (p && p->getIntParam(1)) {
                    found2 = true;
                    break;
                }
            }
            if (!found2 || w22)
                turnRecoverSkillGage();
        }
    }

    BattleUnitBuff* b2 = m_1e8->getObjectWithBuffID(0x2917);
    if (b2) {
        int p6 = (int)b2->getParam(6);
        int p7 = (int)b2->getParam(7);
        float p8 = b2->getParam(8);
        if (p6 >= 1)
            b2->incParam(6, -1);
        int n8 = (int)p8;
        if (p7 >= 1)
            b2->incParam(7, -1);
        if (n8 >= 1)
            b2->incParam(8, -1);
    }

    BattleUnitBuff* b3 = m_1e8->getObjectWithBuffID(0x2919);
    if (b3 && b3->getRestTurn() == 1) {
        setDeathByFinalCharge(true);
        selfCommand(this);
    }

    m_4f2 = false;
    m_990 = nullptr;
    m_1f8->exitTurn();
    m_1e8->exitTurn();
    m_4e8->clear(true, true);
    exitTurnChild();
}
int BattleUnit::getCriCnt() { return m_16c; }
static inline cocos2d::CCObject* findLimitObject(cocos2d::CCMutableArray<BattleUnit::PassiveLimitData*>* const& list, int a1, int a2)
{
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnit::PassiveLimitData* p = list->getObjectAtIndex(i);
        if (p->getPassiveID() == a1 && p->getPassiveIndex() == a2) return p;
    }
    return nullptr;
}
bool BattleUnit::setPassiveLimitBuff(int a1, int a2, int a3, int a4, std::string s1, std::string s2, std::string s3)
{
    cocos2d::CCObject* found = findLimitObject(m_988, a1, a2); BattleUnit::PassiveLimitData* data = (BattleUnit::PassiveLimitData*)found;
    if (!CommonUtils::judgePercent(a4)) return false;
    if (found) { if (a3 > 0 && data->getCount() >= a3) return false; } else { data = new BattleUnit::PassiveLimitData; memset(&data->m_1c, 0, 24); data->m_18 = a1; data->m_34 = a2; m_988->addObject(data); }
    setBuffFromPassive(3, s1, s2, s3, 0, -1); data->setCount(data->getCount() + 1); return true;
}
BattleUnitBuffList* BattleUnit::getUnitBuffList() { return m_1e8; }
void BattleUnit::forceDeath()
{
    procCommand(0, 49, "100,0,0", this, this, false, 0, "0");
}
void BattleUnit::turnDownSkillGage()
{
    int n;
    if (m_230 && m_999) {
        n = m_218;
    } else {
        n = m_200.get();
        if (isHaveExtraSkill())
            n += m_20c.get();
    }
    incSkillGage(-m_1e8->getTurnDownSkillGage(n), false, false);
}
bool BattleUnit::multiFieldRecoverHp() { return 0; }
bool BattleUnit::getMultiFieldBuffParamTotal(int a0, int a1) { return 0; }
int BattleUnit::getSkillCost(bool b) { return getSkillCost(m_220, b); }
bool BattleUnit::isHaveExtraSkill()
{
    if (!m_228)
        return false;
    if (m_900.empty() && !m_424) {
        std::string uid = getUnitID();
        UnitMst* mst = UnitMstList::shared()->getObject(uid);
        if (!mst)
            return false;
        if (!(mst->getExtraSkillID() == m_228->getSkillID()))
            return false;
    }
    return true;
}
int BattleUnit::getExtraSkillCost(bool b) {
    return getSkillCost(m_228, b);
}
bool BattleUnit::isEnableUltimateSkill() {
    if (m_230) return m_999 != 0;
    return false;
}
int BattleUnit::getUltimateSkillCost(bool b) { return getSkillCost(m_230, b); }
int BattleUnit::getSkillTotalNowCost() {
    int total;
    if (m_230 && m_999) {
        total = m_218;
    } else {
        total = m_200.get();
        if (isHaveExtraSkill())
            total += m_20c.get();
    }
    return total;
}
int BattleUnit::getStatusDebuffResist(int id)
{
    int base = getDefaultDebuffResist(id);
    float v = m_4f8->getTotalParam(0x49, id + 5) + base;
    int w = v;
    float r = m_1e8->getTotalParam(id + 0x77, 0) + w;
    return r;
}
float BattleUnit::getDefaultDebuffResist(int idx) {
    float r = 0.0f;
    if (!m_8c8.empty()) {
        long long i = idx - 1;
        std::vector<std::string> v = CommonUtils::parseList(m_8c8, ",");
        if ((size_t)i < v.size()) r = CommonUtils::StrToFloat(v[i].c_str());
    }
    return r;
}
bool BattleUnit::judgeStatusDebuff(int a, int b)
{
    int resist = (int)getDefaultDebuffResist(a);
    int passive = (int)(m_4f8->getTotalParam(0x49, a + 5) + (float)resist);
    int total = (int)(m_1e8->getTotalParam(0x77 + a, 0) + (float)passive);
    double p = CommonUtils::calcPercent((double)b, (double)total);
    int r = (int)((double)b - p);
    if (r < 0) r = 0;
    return GameUtils::judgeBattlePercent((float)r);
}
void BattleUnit::clearSkillGage() {
  m_200 = 0;
  m_20c = 0;
  m_218 = 0;
}
void BattleUnit::decStateTurn() {
    m_1e8->decTurn();
    m_1f8->decTurn();
}
void BattleUnit::changeTurn()
{
    m_1b8 = false;
    m_4cc = 0;
    m_4c9 = false;
    m_4ca = false;
    auto* list = m_1c8;
    m_4f1 = false;
    m_354 = false;
    m_630 = 0;
    list->removeAllObjects();
    isMyTurn();
    if (FUNC_FIELD_AI) getType();
    changeState(1);
}
void BattleUnit::setFieldHpBarVisible(bool b) {
    if (FUNC_FIELD_AI) getType();
}
void BattleUnit::changeState(int s) {
    if (m_198 == s || m_198 == 9) return;
    if (m_408) return;
    m_198 = s;
    if (s == 3) initMove();
    if (m_198 == 4) initAction();
    if (m_198 == 5) initBack();
    if (m_198 == 1) {
        EdgeAnime* e = m_188;
        if (!e) return;
        e->setActiveCgs(1);
    }
    if (m_198 == 7) {
        EdgeAnime* e = m_188;
        if (!e) return;
        e->setActiveCgs(1);
    }
    if (m_198 == 8) initErase();
    if (m_198 == 9) initDead();
}
void BattleUnit::setUserDisID(std::string a0) { m_440 = a0; }
std::string BattleUnit::getUserDisID() { return m_440; }
std::string BattleUnit::getUserUnitDisID() {
    std::string a = m_440;
    std::string b = m_a90;
    return std::move(a.append(b));
}
void BattleUnit::setMonsterDisID(std::string a0) { m_458 = a0; }
std::string BattleUnit::getMonsterDisID() { return m_458; }
void BattleUnit::setX(float a0) { m_1a0 = a0; }
void BattleUnit::setY(float a0) { m_1a4 = a0; }
EdgeAnime* BattleUnit::getAnime() { return m_188; }
void BattleUnit::setAnime(EdgeAnime* a0) { m_188 = a0; }
float BattleUnit::getAnimeWidth() {
    if (m_188) return m_188->getSize(1).width;
    return 0;
}
cocos2d::CCSize BattleUnit::getAnimeSize() {
    if (m_188) return m_188->getSize(1);
    return cocos2d::CCSize(0, 0);
}
EdgeAnime* BattleUnit::getDeadAnime() { return m_398; }
float BattleUnit::getDefaultX() { return m_1a8; }
void BattleUnit::setDefaultX(float a0) { m_1a8 = a0; }
float BattleUnit::getDefaultY() { return m_1ac; }
void BattleUnit::setDefaultY(float a0) { m_1ac = a0; }
void BattleUnit::setPosition(float x, float y) {
    m_1a0 = x;
    m_1a4 = y;
    if (m_188) m_188->setPosition(x, y);
}
void BattleUnit::movePosition(float dx, float dy) {
    m_1a0 = m_1a0 + dx;
    m_1a4 = m_1a4 + dy;
    if (m_188) m_188->setPosition(m_1a0, m_1a4);
}
void BattleUnit::setDestPositon(float x, float y) {
    float time = m_194 * 60.0f;
    m_4b4 = x;
    m_4b8 = y;
    m_4b0 = (int)time;
    m_4bc = (x - m_1a0) / time;
    m_1b8 = true;
    m_4c0 = ((y - m_1a4) - 0.5 * time * time * 4.9f * m_190) / time;
}
void BattleUnit::setMoveTime(float a0) { m_194 = a0; }
float BattleUnit::getStockX() { return m_1b0; }
void BattleUnit::setStockX(float a0) { m_1b0 = a0; }
float BattleUnit::getStockY() { return m_1b4; }
void BattleUnit::setStockY(float a0) { m_1b4 = a0; }
void BattleUnit::setOpacity(float f) {
    if (m_188) m_188->setOpacity((int)f);
}
class MinigameSmashMonsterUnit : public BattleUnit { public: virtual ~MinigameSmashMonsterUnit(); };
__attribute__((always_inline)) static inline void updateMyTurnState(BattleUnit* self)
{
    if (self->m_198 == 1)
        self->loopWait();
    if (self->m_198 == 2) {
        int n = self->m_9a8 - 1;
        if (n >= 0) {
            self->m_9a8 = n;
            return;
        }
        self->changeState(3);
    }
    if (self->m_198 == 3)
        self->loopMove();
    if (self->m_198 == 4)
        self->loopAction();
    if (self->m_198 == 5)
        self->loopBack();
    if (self->m_198 == 6)
        self->loopEndWait();
    if (self->m_198 == 0xb) {
        if (!self->m_400->getOverDriveCutinRequestFlg()) {
            self->startOverDrive();
            self->updateSkillGage();
            self->initParam();
        }
    }
    if (self->m_198 >= 4)
        self->procSkill(false);
}
void BattleUnit::update()
{
    if (isMyTurn()) {
        updateMyTurnState(this);
    }

    if (m_1b8) {
        m_4c0 += m_190 * 4.9f;
        m_1a0 = m_4bc + m_1a0;
        m_1a4 = m_4c0 + m_1a4;
        if (m_188)
            m_188->setPosition(m_1a0, m_1a4);
        int n = m_4b0 - 1;
        m_4b0 = n;
        if (n <= 0) {
            setPosition(m_4b4, m_4b8);
            m_1b8 = false;
        }
    }

    if (m_4ca) {
        int cc = m_4cc;
        if (!(cc & 1))
            m_4dc = (int)(-m_4d4);
        if (cc % 2 == 1)
            m_4dc = (int)m_4d4;
        if (cc == 0)
            m_4dc /= 2;
        setPosition(m_1a0 + (float)m_4dc, m_1a4);
        if (++m_4cc >= m_4d0) {
            bool hold = m_8fc;
            m_4ca = false;
            if (!hold) {
                setPosition(m_1a8, m_1ac);
            }
        }
    }

    float f648 = m_648;
    float f644 = m_644;
    if (f644 > 0.0f) {
        if (f648 > 12.0f) {
            m_644 = 0.0f;
        } else {
            float dy = 3.0f;
            if (getType() != 1) {
                if (m_392 || m_393 || m_391 || m_390)
                    dy = 1.0f;
            }
            setPosition(m_1a0, m_1a4 - dy);
            m_644 -= 1.0f;
            m_648 += dy;
        }
        m_64c = 0.1f;
    } else if (f648 > 0.0f) {
        setPosition(m_1a0, m_1a4 + m_64c);
        m_648 -= m_64c;
        if (m_648 < 0.0f) {
            m_648 = 0.0f;
            if (!m_8fc) {
                setPosition(m_1a8, m_1ac);
            }
            m_650 = 0;
        } else {
            m_64c += 0.1f;
        }
    }

    long long heal = getTotalHeal(true, true, true);
    m_4a8 = heal;
    if (m_198 != 9 && !m_408) {
        long long cur = m_7a0;
        long long dt = m_658;
        long long maxHp = getTotalMaxHp(false, true);
        long long c;
        if (m_1e8->exist(0x2919)) {
            c = maxHp;
        } else if (cur - dt > maxHp) {
            m_7a0 = maxHp + m_658;
            BattleManager* bm = BattleState::shared()->getBattleManager();
            if (bm && !bm->isExitBattle())
                updateHp();
            c = maxHp;
        } else {
            c = cur - dt;
        }
        if (c == 0 && !m_4c9 && !isTargeted()) {
            if (BattleState::shared()->isRaidBossBattle()) {
                if (m_391 && DamageList::shared()->getCount() > 0)
                    return;
            } else if (m_392 && DamageList::shared()->getCount() > 0) {
                return;
            }
            getOtherParty()->incTurnKoCnt(1);
            m_4c9 = true;
            BattleUnitBuff* buff = m_1e8->getObjectWithBuffID(0x290f);
            if (buff)
                setTurnCountFromDoom((int)buff->getParam(2));
            if ((m_198 & ~1) != 8 && !m_408) {
                m_198 = 8;
                initErase();
                if (m_198 == 9)
                    initDead();
            }
        }
    }

    if (m_ac0) {
        if (getType() != 1 && (!FUNC_FIELD_AI || getType() != 3) && static_cast<MonsterUnit*>(this)->getEnemyType() == 1) {
            int n = m_ac4 - 1;
            m_ac4 = n;
            if (n <= 0) {
                bool was392 = m_392;
                m_ac0 = false;
                if (was392)
                    revive(m_ac8, false);
                else if (m_393)
                    revive(m_ac8, false);
                else
                    revive(m_ac8, true);
            }
        }
    }

    m_1f8->update();
    m_1e8->update();
    updateStateIcon();
    updateBattleEvent();
    updateChild();
    checkPassiveBuff();
    if (dynamic_cast<MinigameSmashMonsterUnit*>(this))
        return;
    if (m_198 > 7)
        return;
    if (isStealth() && m_188 && m_188->getOpacity() != 100) {
        m_188->setOpacity(100);
        return;
    }
    if (!isStealth() && m_188 && m_188->getOpacity() != 255)
        m_188->setOpacity(255);
}
void BattleUnit::changeZorder() {  }
void BattleUnit::loopWait() {
    if (m_1f8->exist(6) || getMyParty()->isEscape()) {
        if (m_198 == 7 || m_198 == 9 || m_408) return;
        m_198 = 7;
        if (m_188) {
            m_188->setActiveCgs(1);
            if (m_198 == 8) initErase();
            if (m_198 == 9) initDead();
        }
        return;
    }
    if (m_400->m_430 && m_400->m_438 != getMyParty()) return;
    if (!m_400->m_440 || m_400->m_448 == getMyParty()) ((EnemyUnit*)this)->checkCmdInput();
}
void BattleUnit::loopMoveWait() {
    int n = m_9a8 - 1;
    if (n >= 0) m_9a8 = n;
    else changeState(3);
}
void BattleUnit::loopMove()
{
    switch (m_1bc) {
    case 2:
    case 3:
    case 4:
    case 6:
        m_1b8 = false;
        m_4e4 = 0;
        break;
    default:
    if (getActionMoveType() == 2) {
        if (!m_188->getIsVisible()) {
        } else if (!m_188->isEnd()) {
            return;
        } else {
            m_4e4 = (int)getAttackMoveSpeed();
            m_188->setIsVisible(false);
            float px = m_4b4;
            float py = m_4b8;
            m_1a0 = px;
            m_1a4 = py;
            if (m_188) m_188->setPosition(px, py);
        }
    } else {
        if (getActionMoveType() == 0x65) return;
    }
        break;
    }
    if (m_1b8) return;
    int n = m_4e4 - 1;
    if (n >= 0) {
        m_4e4 = n;
        return;
    }
    m_188->setIsVisible(true);
    changeState(4);
}
void BattleUnit::loopAction() {
    bool finished = true;
    if (m_1bc == 1) finished = m_568->count() == 0;
    bool animeEnd = m_188->isEnd();
    if (m_1bc == 0x3e9) {
        finished = false;
        PlayerParty* party = dynamic_cast<PlayerParty*>(getMyParty());
        if (party) {
            party->chargingDbbActivation(this);
            if (party->isDbbAnimationEnd()) {
                party->deactivateDbbAnimationStart();
                m_188->resumeAnime();
                m_1e8->set(0x2906, 1, 0, std::string(), 1, 0, false, true);
                finished = true;
            }
        }
        if (m_568->count() != 0) finished = false;
    } else {
        finished &= animeEnd;
        if (m_9a0 > 500) finished = true;
    }
    if (finished) {
        exitAttack();
        changeState(5);
        m_9a0 = 0;
    }
    m_9a0++;
}
void BattleUnit::loopBack() {
    if (m_1b8) {
        return;
    }
    if (DamageList::shared()->isUnsetDamage(this)) {
        return;
    }
    if (m_1c8) {
        for (unsigned int i = 0; i < m_1c8->count(); i++) {
            BattleUnit* u = m_1c8->getObjectAtIndex(i);
            if (u) {
                if (u->m_1e8->isElemBarrier() && u->m_1e8->isElemBarrierBreak()) {
                    BattleBarrierEffect::createBreak(3, u, 2000, 0);
                    u->m_1e8->elemBarrierRemove();
                }
            }
        }
    }
    if (m_b70 && m_400->getEnemyParty()->isTargetSelect()) {
        m_1bc = 1;
        changeState(3);
        return;
    }
    if (m_198 != 6 && m_198 != 9 && !m_408) {
        m_198 = 6;
    }
    m_b70 = false;
    exitAction();
    m_4e8->clear(true, true);
}
void BattleUnit::loopEndWait()
{
    if (m_1dc == 0) {
        int a = m_1e8->getReActionCount();
        m_1dc = m_1dc + a;
        BattleUnitPassive* p = m_4f8;
        int b = p->getReActionCount();
        m_1dc = m_1dc + b;
    }
    int n = m_9ac - 1;
    if (n >= 0) {
        m_9ac = n;
        return;
    }
    if (m_9a4)
        m_1d8 = m_1d8 + 1;
    m_9a4 = true;
    if (m_1bc == 4) {
        m_1d8 = m_1d4;
        m_1e0 = m_1dc;
    }
    int type;
    if (m_1d4 > m_1d8) {
        changeState(1);
        type = (m_1bc == 2) ? 1 : 5;
    } else if (m_1dc > m_1e0 && !m_35c) {
        m_1e0 = m_1e0 + 1;
        setReadyReAction();
        changeState(1);
        if (m_198 != 9 && !m_408 && m_188 != nullptr)
            m_188->setActiveCgs(1);
        initTurnChild();
        if (m_1bc != 2)
            return;
        type = 1;
    } else {
        if (m_1dc <= m_1e0 && DamageList::shared()->isUnsetDamage(this))
            return;
        if (m_198 == 7 || m_198 == 9 || m_408)
            return;
        EdgeAnime* anime = m_188;
        m_198 = 7;
        if (anime == nullptr)
            return;
        anime->setActiveCgs(1);
        if (m_198 == 8)
            initErase();
        if (m_198 == 9)
            initDead();

        return;
    }
    m_358 = type;
}
void BattleUnit::loopOverDriveWait() {
    if (m_400->getOverDriveCutinRequestFlg()) return;
    startOverDrive();
    updateSkillGage();
    initParam();
}
__attribute__((always_inline)) static inline bool procHit(BattleUnit* self, BattleCommandSkill* skill)
{
    if (skill->getProcessID() == 10009) skill->shiftTargetToFront(self);
    bool done = true;
    for (long j = 0; j < skill->getTargetCnt(); j++) {
        BattleUnit* target = (BattleUnit*)skill->getTarget(j);
        if (skill->getProcessID() == 13) {
            if ((unsigned long)j < self->m_588->count())
                self->setRandomTargetWait(j, self->m_588->getObjectAtIndex(j)->getValue() - 1);
            int wait = ((unsigned long)j < self->m_588->count() ? self->m_588->getObjectAtIndex(j)->getValue() : 0);
            if (wait < 0) continue;
            if (wait) { done = false; continue; }
            GameUtils::initBattleRandom(skill->getRandomSeed(j));
        }
        self->procCommand(1, skill->getProcessID(), skill->getProcessParam(), self, target, false, j, skill->getDamageFrame());
        self->playBattleEffect(self, target, skill->getEffectFrame());
    }
    return done;
}
void BattleUnit::procSkill(bool flag)
{
    if (m_568->count() == 0) return;
    for (unsigned int i = 0; i < m_568->count(); i++) {
        BattleCommandSkill* skill = m_568->getObjectAtIndex(i);
        m_990 = skill;
        if (flag) {
            for (int j = 0; j < skill->getTargetCnt(); j++) {
                BattleUnit* target = (BattleUnit*)skill->getTarget(j);
                if (skill->getProcessID() == 13) {
                    int seed = GameUtils::getBattleRandom(1, 1000000);
                    skill->addRandomSeed(seed);
                    GameUtils::initBattleRandom(seed);
                }
                procCommand(1, skill->getProcessID(), skill->getProcessParam(), this, target, true, j, skill->getDamageFrame());
            }
        } else if (skill->getStartFrame() >= 1) {
            skill->decStartFrame(1);
        } else if (procHit(this, skill)) {
            m_568->removeObject(skill);
            i--;
        }
    }
    if (BattleState::shared()->isSandbag() && SandbagConfigInfo::shared()->getSandbagBbGauge() == 2) {
        int cost = getSkillCost(m_220, false);
        if (isHaveExtraSkill()) cost += getSkillCost(m_228, false);
        if (m_230 && m_999) cost = getSkillCost(m_230, false);
        incSkillGage((int)CommonUtils::calcPercent(cost, 100.0), false, false);
    }
}
void BattleUnit::loopErase() {  }
bool BattleUnit::isPartsEnemy() {
    if (m_392) return true;
    return m_393;
}
bool BattleUnit::isRaidBoss() {
    if (m_391) return true;
    return m_390;
}
void BattleUnit::updateTotalHeal() { m_4a8 = getTotalHeal(true, true, true); }
bool BattleUnit::isTargeted() {
    BattleParty* p = getOtherParty();
    for (int i = 0; i < p->getCount(); i++) {
        BattleUnit* u = p->getBattleUnit(i);
        if (u->m_198 >= 2 && u->m_198 <= 4) {
            if (u->m_1c8->containsObject(this)) return true;
        }
    }
    return DamageList::shared()->isDamageUnit(this);
}
bool BattleUnit::isBodyMain() { return m_392; }
bool BattleUnit::isMonsterUnit() {
    if (getType() == 1) return false;
    if (FUNC_FIELD_AI && getType() == 3) return false;
    return ((EnemyUnit*)this)->getEnemyType() == 1;
}
static std::string g_kSep;
static long long battleEventDamage(BattleUnit* u) {
    long long cur = u->m_7a0;
    long long base = u->m_658;
    long long maxHp = u->getTotalMaxHp(false, true);
    if (u->m_1e8->exist(0x2919)) {
        return maxHp;
    }
    if (cur - base > maxHp) {
        u->m_7a0 = u->m_658 + maxHp;
        BattleManager* bm = BattleState::shared()->getBattleManager();
        if (bm && !bm->isExitBattle()) {
            u->updateHp();
        }
        return maxHp;
    }
    return cur - base;
}
void BattleUnit::updateBattleEvent() {
    for (unsigned int i = 0; i < m_980->count(); i++) {
        BattleEventData* ev = m_980->getObjectAtIndex(i);
        int wait = ev->getWaitFrame() - 1;
        if (wait >= 0) {
            ev->setWaitFrame(wait);
            continue;
        }
        BattleUnit* target = (BattleUnit*)ev->getTargetUnit();
        int kind = ev->getEventID();
        std::vector<std::string> pl = CommonUtils::parseList(ev->getParams(), g_kSep);
        if (kind == 1) {
            target->incSkillGage(CommonUtils::StrToInt(pl[0]), false, false);
        } else if (kind == 2) {
            int v = CommonUtils::StrToInt(pl[0]);
            std::string s1 = pl[1];
            if (v != 0) {
                setDamage(2, this, this, s1, DamageParam::create(battleEventDamage(this)), 1, false, -1, false, false, true, false, true, 0.0f, 0, false);
            } else {
                m_7a0 = m_658;
                BattleManager* bm = BattleState::shared()->getBattleManager();
                if (bm && !bm->isExitBattle()) {
                    updateHp();
                }
            }
        }
        m_980->removeObject(ev);
        i--;
    }
}
static inline long long remainHp(BattleUnit* u)
{
    long long cur = u->m_7a0;
    int base = u->m_658;
    long long limit = u->getTotalMaxHp(false, true);
    long long v;
    if (u->m_1e8->exist(0x2919)) {
        v = limit;
    } else {
        v = cur - base;
        if (v > limit) {
            u->m_7a0 = limit + u->m_658;
            BattleManager* bm = BattleState::shared()->getBattleManager();
            if (bm && !bm->isExitBattle()) u->updateHp();
            v = limit;
        }
    }
    return v;
}
void BattleUnit::checkPassiveBuff()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getListSpExs();
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int procId = p->getProcID();
        int idx = p->getPassiveIndex();
        std::string sA;
        std::string sC;
        std::string sB;
        if (procId != 0x37) continue;
        float maxHp = (float)getTotalMaxHp(false, true);
        long long v1 = remainHp(this);
        float percent = CommonUtils::getPercent(maxHp, (float)v1);
        { std::string tmp = p->getStrParam(0); std::string* src = &tmp; for (int k = 0; k < 1; k++) sA.swap(src[k]); }
        { std::string tmp = p->getStrParam(1); std::string* src = &tmp; for (int k = 0; k < 1; k++) sB.swap(src[k]); }
        float need = p->getParam(2);
        float pb = p->getParam(3);
        int kind = (int)p->getParam(4);
        { std::string tmp = p->getStrParam(5); std::string* src = &tmp; for (int k = 0; k < 1; k++) sC.swap(src[k]); }
        PassiveLimitData* d = (PassiveLimitData*)getPassiveLimitData(0x37, idx);
        bool c1 = false;
        if (kind == 1 && percent >= pb) c1 = true;
        if (kind == 2 && percent < pb) c1 = true;
        long long v2 = remainHp(this);
        if (c1 && v2 >= 1) {
            bool go = true;
            if (d == nullptr) {
                d = new BattleUnit::PassiveLimitData(0x37, idx);
                m_988->addObject(d);
            } else if (!d->getEnable()) {
                go = false;
            } else if ((int)need >= 1 && d->getCount() >= (int)need) {
                go = false;
            }
            if (go && d->getNextTurn() <= m_400->getTurnCnt()) {
                d->setLastParam(0);
                d->setNextTurn(0);
                d->setCount(d->getCount() + 1);
                d->setEnable(0);
                setBuffFromPassive(3, sA, sB, sC, 10, -1);
            }
        } else if (d != nullptr) {
            d->setEnable(1);
        }
    }
}
void BattleUnit::updateMultiMyTurn()
{
    switch (m_198) {
    case 12:
    case 13:
    case 14:
        return;
    case 7:
        if (!m_408) m_198 = 13;
        return;
    }
    if (getType() != 1 || m_198 != 1 || !m_b00) return;
    if (m_b04 <= 0) return;
    m_b04 = m_b04 - 1;
    if (m_b04 != 0) return;
    m_b00 = false;
    if (getType() != 1) return;
    BattleParty* p = BattleState::shared()->getPlayerParty();
    if (!p) return;
    static_cast<PlayerParty*>(p)->updateUnitFrame();
}
void BattleUnit::loopMultiMyUnitEndCheck() {  }
void BattleUnit::loopMultiWait() {  }
void BattleUnit::loopMultiInputEnemy() {  }
bool BattleUnit::isMultiUnitInput() { return m_b00; }
int BattleUnit::getMultiInputOutTime() { return m_b04; }
void BattleUnit::setMultiInputOutTime(int a0) { m_b04 = a0; }
void BattleUnit::setMultiUnitInput(bool a0) { m_b00 = a0; }
void BattleUnit::playerUpdateUnitFrame() {
    if (getType() == 1) {
        PlayerParty* p = static_cast<PlayerParty*>(BattleState::shared()->getPlayerParty());
        if (p) p->updateUnitFrame();
    }
}
void BattleUnit::updateFieldAI()
{
    if (isMyTurn())
    {
        if (m_198 == 1) checkCmdInput();
        if (m_198 == 3) changeState(4);
        if (m_198 == 4) {
loopFieldAIAction();
        }
        if (m_198 == 5) loopFieldAIBack();
        if (m_198 == 6) loopFieldAIEndWait();
        if (m_198 >= 4) procSkill(false);
    }
    m_1b8 = false;
    m_1f8->update();
    m_1e8->update();
    updateBattleEvent();
    updateChild();
    checkPassiveBuff();
}
void BattleUnit::loopFieldAIWait() { checkCmdInput(); }
void BattleUnit::loopFieldAIMove() { changeState(4); }
void BattleUnit::loopFieldAIAction() { bool end = true; if (m_1bc == 1) end = m_568->count() == 0; if (m_9a0 > 500) end = true; if (end) { exitAttack(); changeState(5); m_9a0 = 0; } m_9a0++; }
void BattleUnit::loopFieldAIBack()
{
    if (DamageList::shared()->isUnsetDamage(this))
        return;
    if (m_1c8 != nullptr) {
        for (unsigned int i = 0; i < m_1c8->count(); i++) {
            BattleUnit* u = m_1c8->getObjectAtIndex(i);
            if (u == nullptr)
                continue;
            if (u->m_1e8->isElemBarrier() && u->m_1e8->isElemBarrierBreak()) {
                BattleBarrierEffect::createBreak(3, u, 2000, 0);
                u->m_1e8->elemBarrierRemove();
            }
        }
    }
    exitAction();
    m_4e8->clear(true, true);
    if (m_198 != 6 && m_198 != 9 && !m_408)
        m_198 = 6;
}
void BattleUnit::loopFieldAIEndWait() {
    if (m_1dc == 0) {
        m_1dc += m_1e8->getReActionCount();
        m_1dc += m_4f8->getReActionCount();
    }
    int t = m_9ac - 1;
    if (t >= 0) { m_9ac = t; return; }
    if (m_9a4) m_1d8++;
    m_9a4 = 1;
    if (m_1bc == 4) { m_1d8 = m_1d4; m_1e0 = m_1dc; }
    if (m_1d4 > m_1d8) { changeState(1); m_358 = (m_1bc == 2) ? 1 : 5; return; }
    if (m_1dc > m_1e0) {
        if (!m_35c) {
            m_1e0 = m_1e0 + 1;
            setReadyReAction();
            changeState(1);
            initTurnChild();
            if (m_1bc == 2) m_358 = 1;
            return;
        }
    } else {
        if (DamageList::shared()->isUnsetDamage(this)) return;
    }
    if (m_198 == 7 || m_198 == 9 || m_408) return;
    m_198 = 7;
    EdgeAnime* e = m_188;
    if (!e) return;
    e->setActiveCgs(1);
    if (m_198 == 8) initErase();
    if (m_198 == 9) initDead();
}
void BattleUnit::multiUpdateMonster() {  }
static inline void movePos(BattleUnit* u, float x, float y) {
    u->m_1a0 = x;
    u->m_1a4 = y;
    if (u->m_188) u->m_188->setPosition(u->m_1a0, u->m_1a4);
}
bool BattleUnit::updateMove() {
    if (!m_1b8) return false;
    float s = m_190 * 4.9f;
        float y = m_4c0 + s;
    m_4c0 = y;
    float x = m_4bc + m_1a0;
    m_1a0 = x;
    m_1a4 = y + m_1a4;
    if (m_188) m_188->setPosition(m_1a0, m_1a4);
    if (m_4b0-- <= 1) {
        movePos(this, m_4b4, m_4b8);
        m_1b8 = false;
    }
    return m_1b8;
}
void BattleUnit::setZorder(int z)
{
    m_188->setZorder(z);
    if (m_398)
        m_398->setZorder(z);
}
int BattleUnit::getZorder() { return m_188->getZorder(); }
void BattleUnit::changeAnime(int a0) { if (m_188) m_188->setActiveCgs(a0); }
namespace cocos2d {
}
static inline void addSkillLog(std::vector<std::string>& v, std::string sid) {
    if (!sid.empty()) v.push_back(sid);
}
static inline BattleUnitSkill* useSkill(BattleUnit* u) {
    BattleUnitSkill*& cur = u->m_238;
    if (!cur) cur = u->m_220;
    return cur;
}
void BattleUnit::initMove() {
    switch (m_1bc) {
    case 1:
        if (m_1c0 == 1 && m_240 &&
            m_240->getSkillID() == m_238->getSkillID()) {
            m_9dc++;
        } else if (m_1c0 == 0x3e9 && m_240 &&
                   m_240->getSkillID() == m_238->getSkillID()) {
            m_9dc++;
        } else {
            m_9dc = 0;
        }
        break;
    default:
        m_9dc = 0;
        break;
    }

    switch (m_1bc) {
    case 1:
    case 0x3e9: {
        if (m_220) {
            if (((!useSkill(this)->isUltimate() && !m_999 && m_1bc != 0x3e9) ||
                 (m_999 && useSkill(this)->isUltimate())) &&
                !m_1e8->exist(0x188c9)) {
                m_200 = SafeInt(0);
                m_20c = SafeInt(0);
                m_218 = 0;
            }

            if (m_4f8 && m_4f8->exist(0x31)) {
                int d = m_4f8->getUseBraveBurstGageDecPer();
                if (d >= 1) {
                    int w20 = 100;
                    int w21 = 100;
                    if (d <= 199) {
                        w21 = (d > 99) ? d % 100 : 0;
                        w20 = (d > 99) ? 100 : d % 100;
                    }
                    int cost = (int)CommonUtils::calcPercent((double)getSkillCost(m_220, false), (double)w20);
                    if (w21 >= 1) {
                        cost = (int)(CommonUtils::calcPercent((double)getSkillCost(m_228, false), (double)w21) + (double)cost);
                    }
                    incSkillGage(cost, false, false);
                }
            }

            if (m_1bc == 0x3e9) BattleState::shared()->getBattleManager()->requestDbbCutin();
            else BattleState::shared()->getBattleManager()->requestSkillCutin(this);
            readySkill();
            if (m_568->count() != 0) {
                BattleCommandSkill* cs = m_568->getObjectAtIndex(0);
                m_1c8->removeAllObjects();
                m_1c8->addObjectsFromArray(cs->getTargetList());
            }

            if (m_999 && useSkill(this) && useSkill(this)->isUltimate()) {
                endOverDrive();
                if (DefineMst::shared()->getDBBCrystalValueUBBCrystal() > 0) {
                    if (DefineMst::shared()->getDBBCrystalValueMaxUBBActivationPerTurn() > getMyParty()->getUBBActivationCountPerTurn() && getType() == 1) {
                        BattleParty* p2 = getMyParty();
                        p2->incDbbGauge(DefineMst::shared()->getDBBCrystalValueUBBCrystal());
                    }
                }
                getMyParty()->incrementUBBActivationCountPerTurn();
            }

            if (m_220) {
                addSkillLog(m_9e0, m_220->getSkillID());
            }
        } else {
            m_1bc = 0;
            m_1c8->removeAllObjects();
            m_1c8->addObject(getOtherParty()->getActiveUnitForRandom());
        }
        break;
    }
    case 0: {
        cocos2d::CCMutableArray<BattlePassiveParam*>* pl = m_4f8->getList(0x60);
        bool found = false;
        int best = 0;
        for (unsigned int i = 0; i < pl->count(); i++) {
            BattlePassiveParam* q = pl->getObjectAtIndex(i);
            int a = q->getIntParam(0);
            if (GameUtils::judgeBattlePercent((float)q->getIntParam(1))) {
                int t = found ? best : a;
                best = (t < a) ? a : t;
                found = true;
            }
        }
        cocos2d::CCMutableArray<BattleUnitBuff*>* bl2 = m_1e8->getList(0x8e);
        for (unsigned int i = 0; i < bl2->count(); i++) {
            BattleUnitBuff* bf = bl2->getObjectAtIndex(i);
            float p0 = bf->getParam(0);
            float p1 = bf->getParam(1);
            if (GameUtils::judgeBattlePercent((float)(int)p1)) {
                int v = (int)p0;
                int t = found ? best : v;
                best = (t < v) ? v : t;
                found = true;
            }
        }
        if (found) {
            m_4e8->incReserveAtkPer(best);
            m_1c8->removeAllObjects();
            BattleParty* party = getOtherParty();
            m_1c8->addObjectsFromArray(party->getTargetUnitList());
        }
        if (m_1d4 == 1) {
            m_1d4 += m_1e8->getActionCount();
            m_1d4 += m_4f8->getActionCount();
        }
        GameUtils::playVoice(getAtkStartVoiceFile());
        break;
    }
    }

    float fv;
    if (FUNC_FIELD_AI && getType() == 3) {
        fv = 0.0f;
    } else {
        int mt = getActionMoveType();
        if (m_1bc == 1) mt = getSkillMoveType();
        float rate = (mt == 1) ? 0.001f : 0.01f;
        float s8 = (mt == 2 || mt == 3 || mt == 0x65) ? 0.0f : rate;
        fv = s8 / (float)m_188->getAnimeSlow();
    }
    m_190 = fv;

    cocos2d::CCPoint p = getAttackMovePosition();
    int dist = CommonUtils::getDistance((int)m_1a0, (int)m_1a4, (int)p.x, (int)p.y);
    int mt2 = getActionMoveType();
    if (dist > 0) {
        if (mt2 == 2) {
            *reinterpret_cast<unsigned long long*>(&m_4b4) = *reinterpret_cast<unsigned long long*>(&p.x);
            m_1b8 = false;
        } else {
            float vel = getAttackMoveSpeed() * (float)dist;
            m_194 = vel;
            float t = vel * 60.0f;
            float dx = p.x - m_1a0;
            float dy = p.y - m_1a4;
            m_4b0 = (int)t;
            m_4b4 = p.x;
            m_4b8 = p.y;
            m_4bc = dx / t;
            m_4c0 = (dy - 0.5 * t * t * 4.9f * m_190) / t;
            m_1b8 = true;
        }
        if (m_188) m_188->setActiveCgs(2);
    } else if (dist == 0) {
        m_1b8 = false;
        m_4e4 = (int)getAttackMoveSpeed();
        if (mt2 == 0x65) changeState(4);
    }

    int saved = m_9c8;
    if (m_1bc == 0) calcAttackReserveDamage();
    if (m_1bc == 1) {
        m_4e8->clear(false, true);
        m_8c0 = GameUtils::getBattleRandom(1, 10000000);
        GameUtils::initBattleRandom(m_8c0);
        procSkill(true);
    }
    m_9c8 = saved;
}
void BattleUnit::initAction()
{
    m_168 = 0;
    m_16c = 0;
    m_178 = 0;
    m_170 = 0;
    m_8b8 = 0;
    m_7a8->check(this);
    m_4e8->clear(false, false);
    if (m_1c8->count() == 0) {
        BattleParty* enemy = BattleState::shared()->getEnemyParty();
        int stealth = enemy->getStealthUnitCount();
        if (stealth != enemy->getAliveCnt()) {
            changeState(6);
            return;
        }
    }
    m_1c0 = m_1bc;
    switch (m_1bc) {
    case 0: {
        GameUtils::initBattleRandom(m_8c0);
        for (unsigned int i = 0; i < m_1c8->count(); i++) {
            BattleUnit* u = m_1c8->getObjectAtIndex(i);
            if (u)
                procAttack(this, u, false);
        }
        if (m_188)
            m_188->setActiveCgs(3);
        break;
    }
    case 1: {
        m_4f2 = true;
        m_b5f = true;
        bool hasSkill = false;
        {
            std::string id = m_220->getSkillID();
            hasSkill = !id.empty();
        }
        if (hasSkill) {
            m_4f1 = false;
            updateSkillGage();
        }
        GameUtils::initBattleRandom(m_8c0);
        BattleUnitSkill* skill = m_238;
        if (!skill) {
            skill = m_220;
            m_238 = skill;
        }
        if (BattleState::shared()->isPlayGuildRaidMission() && BattleState::shared()->isGuildRaidBossBattle()) {
            if (skill) {
                GuildGuardianSkillMst* g = (GuildGuardianSkillMst*)GuildGuardianSkillMstList::shared()->getObject(CommonUtils::StrToInt(skill->getSkillID()));
                if (g) {
                    if (g->getAtkMotion()) {
                        if (m_188)
                            m_188->setActiveCgs(4);
                    } else {
                        if (m_188)
                            m_188->setActiveCgs(1);
                    }
                }
            }
        } else {
            UnitSkillMst* m = (UnitSkillMst*)UnitSkillMstList::shared()->getObject(skill->getSkillID());
            if (m->getAtkMotionFLg()) {
                if (m_188)
                    m_188->setActiveCgs(4);
            } else {
                if (m_188)
                    m_188->setActiveCgs(1);
            }
        }
        break;
    }
    case 2:
    case 4:
        changeState(6);
        break;
    case 3: {
        onGuard();
        m_35c = true;
        cocos2d::CCRect rect = getEffectDispRect();
        GameUtils::playEffectWithGroupID(3, "600130", rect, 0, 2000);
        changeState(6);
        break;
    }
    case 5:
        BattleState::shared()->getBattleManager()->requestOverDriveCutin(this);
        changeState(11);
        break;
    case 6:
        m_400->checkBattleScript(this);
        changeState(6);
        break;
    default:
        if (m_1bc == 1001) {
            m_4f2 = true;
            bool hasSkill = false;
            {
                std::string id = m_220->getSkillID();
                hasSkill = !id.empty();
            }
            if (hasSkill) {
                m_4f1 = false;
                updateSkillGage();
            }
            GameUtils::initBattleRandom(m_8c0);
        }
        break;
    }
    m_9a0 = 0;
}
void BattleUnit::initBack()
{
    getBackMoveType();
    m_190 = 0.08f;
    int n = CommonUtils::getDistance((int)m_1a0, (int)m_1a4, (int)m_1a8, (int)m_1ac);
    if (n > 0) {
        getBackMoveType();
        float speed = gameDirector()->getSpeedFactor();
        m_194 = (0.002f / speed) * (float)n;
        setDestPositon(m_1a8, m_1ac);
        if (m_188)
            m_188->setActiveCgs(1);
    } else {
        m_1b8 = false;
    }
}
void BattleUnit::initWait() {
    if (m_188) m_188->setActiveCgs(1);
}
static inline float getEraseScale(EdgeAnime* const& anime)
{
    float scale = 2.0f;
    if (anime) {
        if (anime->getSize(1).height > 100.0f) {
            scale = 1.5f;
        } else if (anime && anime->getSize(1).height > 48.0f) {
            scale = 1.8f;
        }
    }
    return scale;
}
void BattleUnit::initErase()
{
    BattleManager* bm = BattleState::shared()->isSandbag()
        ? BattleState::shared()->getSandbagBattleManager()
        : BattleState::shared()->getBattleManager();
    if (FUNC_FIELD_AI) {
        getType();
    }
    updateStateIcon();
    m_1f8->clear();
    m_1e8->clear();
    m_188->pauseAnime();

    if (BattleState::shared()->isRaidBossBattle()) {
        if (getType() == 2) {
            int n = BossMonsterInfo::shared()->getChildMonsterCount();
            if (m_391) {
                for (int i = 0; i < n; i++) {
                    BattleUnit* c = BossMonsterInfo::shared()->getChildMonster(i);
                    c->m_7a0 = c->m_658;
                    BattleManager* cm = BattleState::shared()->getBattleManager();
                    if (cm && !cm->isExitBattle()) c->updateHp();
                    if (c->m_398) {
                        c->m_188->setIsVisible(false);
                        c->m_398->setIsVisible(true);
                        c->m_398->setZorder(c->m_188->getZorder());
                        c->m_398->pauseAnime();
                    }
                    c->deadFadeOut(3.2f);
                }
                SoundPlayer::shared()->playLocalSe("bf245_se_death_boss.mp3");
                static_cast<MissionBattleManager*>(bm)->fadeOutBattleBgm(0.8f);
                return;
            }
            if (m_398) {
                m_188->setIsVisible(false);
                m_398->setIsVisible(true);
                m_398->setZorder(m_188->getZorder());
            }
            changeState(9);
            bm->changeEnemyFocus();
            BattleUnit* main = static_cast<BattleUnit*>(BossMonsterInfo::shared()->getMainMonster());
            if (main) {
                if (BattleState::shared()->isRaidBossBattle() || main->m_392 || main->m_393) {
                    main->m_8f8 += 100.0f;
                }
            }
            return;
        }
    } else if (m_392 || m_393) {
        if (getType() == 2) {
            int n = BossMonsterInfo::shared()->getChildMonsterCount();
            if (m_392) {
                for (int i = 0; i < n; i++) {
                    BattleUnit* c = BossMonsterInfo::shared()->getChildMonster(i);
                    long long cur = c->m_7a0;
                    long long base = c->m_658;
                    long long maxhp = c->getTotalMaxHp(false, true);
                    long long v;
                    if (c->m_1e8->exist(0x2919)) {
                        v = maxhp;
                    } else {
                        v = cur - base;
                        if (v > maxhp) {
                            c->m_7a0 = c->m_658 + maxhp;
                            BattleManager* cm = BattleState::shared()->getBattleManager();
                            if (cm && !cm->isExitBattle()) c->updateHp();
                            v = maxhp;
                        }
                    }
                    if (v) {
                        c->m_7a0 = c->m_658;
                        BattleManager* cm = BattleState::shared()->getBattleManager();
                        if (cm && !cm->isExitBattle()) c->updateHp();
                    }
                    if (c->m_398) {
                        c->m_188->setIsVisible(false);
                        c->m_398->setIsVisible(true);
                        c->m_398->setZorder(c->m_188->getZorder());
                        c->m_398->pauseAnime();
                    }
                    c->deadFadeOut(3.2f);
                }
                SoundPlayer::shared()->playLocalSe("bf245_se_death_boss.mp3");
                static_cast<MissionBattleManager*>(bm)->fadeOutBattleBgm(0.8f);
                return;
            }
            BattleUnit* main = static_cast<BattleUnit*>(BossMonsterInfo::shared()->getMainMonster());
            if (main) {
                if (BattleState::shared()->isRaidBossBattle() || main->m_392 || main->m_393) {
                    main->m_8f8 += 100.0f;
                }
            }
            if (m_398) {
                m_188->setIsVisible(false);
                m_398->setIsVisible(true);
                m_398->setZorder(m_188->getZorder());
            }
            changeState(9);
            bm->changeEnemyFocus();
            return;
        }
    }

    if (getType() == 2) {
        bm->changeEnemyFocus();
    }
    bool last = isMissionLastEnemy();
    float f;
    int boss = BattleState::shared()->isPlayRaidMission() ? 2 : (BattleState::shared()->isPlayCampaignMission() ? (isMissionLastEnemy() && (last & getMyParty()->getBossFlg()) ? 1 : 2) : (last ? 1 : 2));
    if (boss == 1) {
        if (!m_acc) {
            SoundPlayer::shared()->playLocalSe("bf245_se_death_boss.mp3");
        }
        f = 3.2f;
        if (!BattleState::shared()->isSandbag()) {
            static_cast<MissionBattleManager*>(bm)->fadeOutBattleBgm(f);
        }
    } else {
        if (!m_acc) {
            SoundPlayer::shared()->playLocalSe("bf234_se_death.mp3");
        }
        f = 0.8f;
    }
    if (!m_acc) {
        int frame = (int)(f * 60.0f + 10.0f);
        m_4d4 = 4.0f;
        m_4d8 = 0.0f;
        m_4d0 = frame;
        m_4ca = true;
        m_4cc = 0;
    }

    cocos2d::CCFadeOut* fo = cocos2d::CCFadeOut::create(f);
    cocos2d::CCFiniteTimeAction* seq;
    if (m_acc) {
        cocos2d::CCCallFunc* cf = cocos2d::CCCallFunc::create(this, (void (cocos2d::CCObject::*)())&BattleUnit::exitErase);
        seq = cocos2d::CCSequence::create(cocos2d::CCSpawn::create(fo, NULL), cf, NULL);
    } else {
        cocos2d::CCScaleBy* s1 = cocos2d::CCScaleBy::create(f, -UserState::shared()->getUnitScale(), 0.0f);
        cocos2d::CCScaleBy* s2 = cocos2d::CCScaleBy::create(f, 0.0f, getEraseScale(m_188));
        cocos2d::CCCallFunc* cf = cocos2d::CCCallFunc::create(this, (void (cocos2d::CCObject::*)())&BattleUnit::exitErase);
        seq = cocos2d::CCSequence::create(cocos2d::CCSpawn::create(fo, s1, s2, NULL), cf, NULL);
    }
    m_188->runEdgeAction(seq, false);
}
static inline float getHalfHeight(EdgeAnime* ea)
{
    float off = 0.0f;
    if (ea) {
        float h = ea->getSize(1).height;
        off = h * 0.5f;
    }
    return off;
}
void BattleUnit::initDead()
{
    if (m_6b4)
        return;
    onDead();
    for (unsigned int i = 0; i < m_560->count(); i++) {
        BattleDropUnit* drop = m_560->getObjectAtIndex(i);
        std::string unitID = drop->getUnitID();
        int level = drop->getLevel();
        int unitType = drop->getUnitType();
        std::string extraSkill = drop->getExtraSkill();
        BattleItemList::shared()->setUnit(2, this, unitID, level, unitType, extraSkill);
    }
    if (m_598 && !m_618 && m_598->isDrop())
        m_598->dropTreasureBox(m_1a0, m_1a4 - 16.0f);
    if (m_5a0) {
        if (!FUNC_FIELD_AI || m_5a0->getType() != 3) {
            int gage = m_5a0->m_4f8->getDefeatRecoverSkillGage();
            m_5a0->incSkillGage(gage, false, false);
            float pct = m_5a0->m_4f8->getDefeatRecoverHpPer();
            int hp = (int)CommonUtils::calcPercent((double)m_5a0->getTotalMaxHp(false, true), (double)pct);
            float ax = m_5a0->m_1a0;
            EdgeAnime* ea = m_5a0->m_188;
            float y = m_5a0->m_1a4;
            float off = getHalfHeight(ea);
            float ry = y - off;
            DamageList::shared()->setRecover(7, m_5a0, m_5a0, ax, ry, DamageParam::create(hp), 0);
        }
    }
    updateStateIcon();
    initDeadChild();
    if (m_999)
        endOverDrive();
    BattleManager* mgr = m_400;
    m_6b4 = true;
    m_4f2 = false;
    m_8bc = false;
    m_240 = nullptr;
    m_1c0 = -1;
    mgr->updateOverDriveBar();
}
void BattleUnit::multiInitWait() {
  if (getType() != 1) {
    if (!FUNC_FIELD_AI || getType() != 3) {
      static_cast<MonsterUnit*>(this)->getEnemyType();
    }
  }
  if (m_188) m_188->setActiveCgs(1);
}
bool BattleUnit::isMonsterActiveBreak() { return 0; }
void BattleUnit::recoverParalysis() { changeState(1); }
void BattleUnit::autoCmdInput()
{
    if (isActionEnable()) {
        bool act = true;
        m_350 = m_350 + 1;
        if (m_350 <= 0xb3) {
            int n = m_358 - 1;
            if (n >= 0) {
                m_358 = n;
                act = false;
            }
        }
        if (act) {
            m_1bc = 0;
            setAiTargetList();
            if (m_198 != 2 && m_198 != 9 && !m_408)
                m_198 = 2;
        }
    }
}
bool BattleUnit::isActionEnable()
{
    long long cur = m_7a0;
    int base = m_658;
    long long maxHp = getTotalMaxHp(false, true);
    long long hp;
    if (m_1e8->exist(0x2919)) {
        hp = maxHp;
    } else {
        hp = cur - base;
        if (hp > maxHp) {
            m_7a0 = maxHp + m_658;
            BattleManager* bm = BattleState::shared()->getBattleManager();
            if (bm && !bm->isExitBattle()) updateHp();
            hp = maxHp;
        }
    }
    if (hp < 1) return false;
    if (m_1f8->exist(6)) return false;
    if (m_1e8->exist(0x2715)) return false;
    if (m_1e8->exist(0x2716)) return false;
    return m_408 == 0;
}
void BattleUnit::setActionType(int a0) { m_1bc = a0; }
bool BattleUnit::setAiTargetList()
{
    m_1c8->removeAllObjects();
    std::string aiId = getAiId();
    cocos2d::CCMutableArray<AIMst*>* list = AIMstList::shared()->getObjectList(aiId);
    if (BattleState::shared()->isPlayGuildRaidMission() && BattleState::shared()->isGuildRaidBossBattle()) {
        list = GuardianAICastedToAIMstList::shared()->getObjectList(aiId);
    }
    if (list->count() != 0) {
        for (unsigned int i = 0; i < list->count(); i++) {
            AIMst* m = list->getObjectAtIndex(i);
            bool w22 = true;
            cocos2d::CCMutableArray<AITerm*>* pterms = m->getPartyActTermList();
            for (unsigned int j = 0; j < pterms->count(); j++) {
                AITerm* t = pterms->getObjectAtIndex(j);
                bool r = checkAiActionTerm(t->getTargetID(), t->getTargetParam(), t->getTermID(), t->getParam(), m);
                if (!r) {
                    w22 = false;
                    break;
                }
                w22 &= r;
            }
            if (UserArenaRuleInfo::shared()->checkEnable(3)) {
                bool noSkill = m->getActionID().find("skill") == std::string::npos;
                w22 &= noSkill;
            }
            if (!w22) {
                continue;
            }
            cocos2d::CCMutableArray<AITerm*>* aterms = m->getActTermList();
            bool actOk = true;
            for (unsigned int j = 0; j < aterms->count(); j++) {
                AITerm* t = aterms->getObjectAtIndex(j);
                bool r = checkAiActionTerm(0, std::string(), t->getTermID(), t->getParam(), m);
                actOk &= r;
            }
            if (!actOk) {
                continue;
            }
            {
                float pctF = m->getPercent();
                std::vector<std::string> parts = CommonUtils::parseList(m->getActionID(), "@");
                std::string key = parts[0];
                int pct = (int)pctF;
                if (m_400 && m_400->isArenaBattle() && key == "skill") {
                    pct = (int)(m_4f8->getTotalParam(0x6f, 0) + (float)pct);
                }
                if (!CommonUtils::judgePercent((float)pct)) {
                    continue;
                }
                {
                    int acttarget = m->getActTarget();
                    BattleUnit* target = searchAiTarget(acttarget, m->getSearchTerm(), key);
                    m_a60->removeAllObjects();
                    if (parts.size() >= 2) {
                        std::vector<std::string> sub = CommonUtils::parseList(parts[1], ",");
                        int half = sub.size() / 2;
                        for (int i = 0; i < half; i++) {
                            int a = CommonUtils::StrToInt(sub[2 * i]);
                            if (a < 0) {
                                continue;
                            }
                            int k = a - 1;
                            int type = CommonUtils::StrToInt(sub[2 * i + 1]);
                            int flag = 0;
                            switch (type) {
                            case 1:
                                flag = 1;
                                break;
                            case 2:
                                reserveAIFlgChange(k, false);
                                break;
                            case 3:
                                reserveAIFlgChange(k, true);
                                break;
                            }
                            if (a == 0) {
                                for (int j = 0; j < 50; j++) {
                                    m_7b0[j] = flag;
                                }
                            } else {
                                if (a <= 30 && k >= 25) {
                                    if (flag) {
                                        m_7b0[k]++;
                                    } else {
                                        m_7b0[k] = 0;
                                    }
                                } else if (a <= 35 && k >= 30) {
                                    if (flag) {
                                        m_7b0[k]++;
                                    } else {
                                        m_7b0[k] = 0;
                                    }
                                } else if (a <= 40 && k >= 35) {
                                    if (flag) {
                                        m_7b0[k] = 1;
                                    } else {
                                        m_7b0[k] = 0;
                                        for (unsigned int n = 0; n < m_a58->count(); n++) {
                                            BattleUnit::AIDamageLog* log = (BattleUnit::AIDamageLog*)m_a58->getObjectAtIndex(n);
                                            if (log->getFlgID() == k) {
                                                log->m_20 = 0;
                                                log->m_28 = 0;
                                                log->m_30 = 0;
                                                log->m_38 = 0;
                                                log->m_40 = 0;
                                                log->m_48 = 0;
                                                log->m_50 = 0;
                                                break;
                                            }
                                        }
                                    }
                                } else if (a <= 45 && k >= 40) {
                                    if (flag) {
                                        if (m_7b0[k] == -1) {
                                            m_7b0[k] = 0;
                                        }
                                    } else {
                                        m_7b0[k] = -1;
                                    }
                                } else if (a <= 50 && k >= 45) {
                                    if (flag) {
                                        if (m_7b0[k] == -1) {
                                            m_7b0[k] = 0;
                                        }
                                    } else {
                                        m_7b0[k] = -1;
                                    }
                                } else {
                                    m_7b0[k] = flag;
                                }
                            }
                        }
                    }
                    if (parts.size() >= 3) {
                        m_9a4 = CommonUtils::StrToInt(parts[2]) != 0;
                    }
                    if (parts.size() >= 4) {
                        m_9a8 = CommonUtils::StrToInt(parts[3]);
                    }
                    if (parts.size() >= 5) {
                        m_9ac = CommonUtils::StrToInt(parts[4]);
                    }
                    if (key == "wait") {
                        m_1c8->addObject(this);
                        m_1bc = 2;
                        addAIExecuteList(m);
                        break;
                    } else if (key == "script") {
                        m_1c8->addObject(this);
                        m_1bc = 6;
                        addAIExecuteList(m);
                        break;
                    } else if (key == "turn_end") {
                        m_1c8->addObject(this);
                        m_1bc = 4;
                        addAIExecuteList(m);
                        break;
                    } else if (target == nullptr) {
                        continue;
                    } else if (FUNC_FIELD_AI && getType() == 3 && target->getType() == 3) {
                        continue;
                    } else if (target != nullptr) {
                        if (key == "attack") {
                            m_1bc = 0;
                        }
                        if (key == "skill") {
                            if (isUseExtraSkill()) {
                                m_238 = m_228;
                            } else {
                                m_238 = m_220;
                            }
                            m_1bc = 1;
                        }
                        if (key == "guard") {
                            m_1bc = 3;
                        }
                        m_1c8->addObject(target);
                        addAIExecuteList(m);
                        break;
                    }
                }
            }
        }
    }
    if (m_1c8->count() == 0) {
        cocos2d::CCMutableArray<BattleUnit*>* tl = getOtherParty()->getTargetUnitList();
        if (tl->count() != 0) {
            int r = GameUtils::getBattleRandom(0, tl->count() - 1);
            m_1c8->addObject(tl->getObjectAtIndex(r));
        }
    }
    return true;
}
void BattleUnit::multiAutoCmdInput()
{
    if (!isActionEnable())
        return;
    if (getType() == 1)
        return;
    m_350 = m_350 + 1;
    if (m_350 <= 179) {
        int w = m_358 - 1;
        if (w >= 0) {
            m_358 = w;
            return;
        }
    }
    if (m_198 != 9 && m_198 != 12 && !m_408)
        m_198 = 12;
    m_b04 = 300;
}
void BattleUnit::autoCmdInputField() {
    if (++m_350 <= 0xb3) {
        int n = m_358 - 1;
        if (n >= 0) { m_358 = n; return; }
    }
    setAiTargetList();
    changeState(3);
}
BattleUnitSkill* BattleUnit::getSelectSkill() {
    if (m_238 == nullptr) m_238 = m_220;
    return m_238;
}
bool BattleUnit::existUnitBuff(int a0) { return m_1e8->exist(a0); }
bool BattleUnit::existUnitPassive(int a0) { if (m_4f8) return m_4f8->exist(a0); return 0; }
static inline size_t lenOf(const std::string& s) { return s.length(); }
void BattleUnit::turnSkillUsedListAdd(std::string id) {
    size_t n = lenOf(id);
    if (n > 0) m_9e0.push_back(id);
}
float BattleUnit::getAttackMoveDt() {
    if (FUNC_FIELD_AI && getType() == 3) return 0.0f;
    int t = getActionMoveType();
    if (m_1bc == 1) t = getSkillMoveType();
    float a = (t == 1) ? 0.001f : 0.01f;
    if (t == 2 || t == 3) a = 0.0f;
    if (t == 101) a = 0.0f;
    return a / (float)m_188->getAnimeSlow();
}
cocos2d::CCPoint BattleUnit::getAttackMovePosition() {
    int moveType = getActionMoveType();
    if (m_1bc == 1) moveType = getSkillMoveType();
    bool move = true;
    if (m_1bc == 2) move = false;
    if (m_1bc == 6) move = false;
    if (m_1bc == 3) move = false;
    if (m_1bc == 4) move = false;
    if (moveType == 3) move = false;
    if (moveType == 0x65) move = false;
    if (move && m_1c8->count() != 0) {
        cocos2d::CCPoint res;
        if (m_1c8->count() >= 2) {
            BattleManager* bm = BattleState::shared()->getBattleManager();
            cocos2d::CCRect fr = bm->getFieldRect();
            float x = fr.origin.x + fr.size.width * 0.5f;
            int bt = bm->getType();
            float y = fr.origin.y + fr.size.height * 0.5f + 48.0f;
            if (bt == 2) {
                y += 0.0f;
            }
            res = cocos2d::CCPoint(x, y);
        } else {
            BattleUnit* u = m_1c8->getObjectAtIndex(0);
            cocos2d::CCSize sa = m_188 ? m_188->getSize(1) : cocos2d::CCSize(0, 0);
            cocos2d::CCSize sb = u->m_188 ? u->m_188->getSize(1) : cocos2d::CCSize(0, 0);
            res = u->getTargetedMovePosition();
            int ty = u->getType();
            float dx = sa.width * 0.5f - 8.0f;
            if (ty != 2) {
                dx = -dx;
            }
            float dy = res.y + sb.height * -0.25f;
            float ny = res.y < dy ? dy : res.y;
            res.x = res.x + dx;
            res.y = (float)GameUtils::getBattleRandom((int)dy, (int)ny);
            cocos2d::CCPoint off = getMoveOffset();
            res.x += off.x;
            res.y += off.y;
            cocos2d::CCPoint off2 = u->getMoveOffset();
            res.x -= off2.x;
            if (BattleState::shared()->isRaidBossBattle() && u->getType() == 2 && u->m_188->getSAM() != nullptr) {
                res.y += off2.y;
            }
        }
        return res;
    }
    return cocos2d::CCPoint(m_1a0, m_1a4);
}
float BattleUnit::getAttackMoveSpeed() {
    if (FUNC_FIELD_AI && getType() == 3) return 0.0f;
    int speed = getMoveSpeed();
    float s = 0.0f;
    switch (getActionMoveType()) {
    case 1:
        s = 0.00200000009f;
        if (speed == 1) s = 0.00499999989f;
        if (speed == 2) s = 0.00410000002f;
        if (speed == 3) s = 0.00329999998f;
        if (speed == 4) s = 0.00240000011f;
        if (speed == 5) s = 0.00150000001f;
        break;
    case 2:
        if (speed == 1) s = 8.0f;
        if (speed == 2) s = 6.0f;
        if (speed == 3) s = 4.0f;
        if (speed == 4) s = 2.0f;
        if (speed == 5) s = 0.0f;
        break;
    case 3:
        if (speed == 1) s = 8.0f;
        if (speed == 2) s = 6.0f;
        if (speed == 3) s = 4.0f;
        if (speed == 4) s = 2.0f;
        if (speed == 5) s = 0.0f;
        break;
    }
    return s * m_188->getAnimeSlow() / gameDirector()->getSpeedFactor();
}
void BattleUnit::calcAttackReserveDamage() {
    m_4e8->clear(false, true);
    m_8c0 = GameUtils::getBattleRandom(1, 10000000);
    GameUtils::initBattleRandom(m_8c0);
    for (unsigned int i = 0; i < m_1c8->count(); i++) {
        BattleUnit* p = m_1c8->getObjectAtIndex(i);
        if (p) procAttack(this, p, true);
    }
}
void BattleUnit::calcSkillReserveDamage() {
    m_4e8->clear(false, true);
    m_8c0 = GameUtils::getBattleRandom(1, 10000000);
    GameUtils::initBattleRandom(m_8c0);
    procSkill(true);
}
void* BattleUnit::getTargetParty(int t) {
    switch (t) {
    case 1:
        return getMyParty();
    case 2:
        return getOtherParty();
    default:
        if (t == 100 || t == 101) {
            if (!BattleState::shared()->isArenaPVP()) return nullptr;
            if (t == 100) return getOtherParty();
            return getMyParty();
        }
        return getMyParty();
    }
}
void BattleUnit::startOverDrive() {
    m_999 = true;
    m_a80 = true;
    getMyParty()->startOverDrive();
    m_99c = DefineMst::shared()->getOverDriveContinueTurn();
    m_1e8->set(0x7d0, 5, 0, std::string(), -1, false, false);
    if (BattleState::shared()->isSandbag() && SandbagConfigInfo::shared()->getSandbagBbGauge() == 2) {
        int cost = getSkillCost(m_230, false);
        int pct = (int)CommonUtils::calcPercent((double)cost, 100.0);
        incSkillGage(pct, false, false);
    }
    if (m_4f8) {
        cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getList(0x6a);
        for (unsigned int i = 0; i < list->count(); ++i) {
            BattlePassiveParam* p = list->getObjectAtIndex(i);
            int t = p->getPassiveIndex();
            std::string a = p->getStrParam(0);
            std::string b = p->getStrParam(1);
            float f2 = p->getParam(2);
            float f3 = p->getParam(3);
            std::string c = p->getStrParam(4);
            setPassiveLimitBuff(0x6a, t, (int)f2, (int)f3, a, b, c);
        }
    }
}
void BattleUnit::changeDeadAnime(bool b) {
  if (m_398) {
    m_188->setIsVisible(false);
    m_398->setIsVisible(true);
    m_398->setZorder(m_188->getZorder());
    if (b) m_398->pauseAnime();
  }
}
void BattleUnit::deadFadeOut(float duration)
{
    CCFadeOut* fade = CCFadeOut::create(duration);
    CCCallFunc* call = CCCallFunc::create(this, callfunc_selector(BattleUnit::exitErase));
    CCFiniteTimeAction* spawn = CCSpawn::create(fade, NULL);
    CCFiniteTimeAction* seq = CCSequence::create(spawn, call, NULL);
    m_188->runEdgeAction(seq, false);
    if (m_398)
        m_398->runEdgeAction(seq, false);
}
void BattleUnit::incDropCntUpPer(float v) {
    if (BattleState::shared()->isRaidBossBattle() || m_392 || m_393)
        m_8f8 += v;
}
bool BattleUnit::isMissionLastEnemy()
{
    if (getType() == 1)
        return false;
    if (getMyParty()->getAliveCnt() > 0)
        return false;
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (!bm->isMission())
        return false;
    if (BattleState::shared()->isSandbag()) {
        if (!static_cast<SandbagBattleManager*>(bm)->isLastBattle())
            return false;
    } else if (!static_cast<MissionBattleManager*>(bm)->isLastBattle()) {
        return false;
    }
    return true;
}
bool BattleUnit::isCampaignBoss() {
    if (isMissionLastEnemy()) return getMyParty()->getBossFlg();
    return false;
}
void BattleUnit::setVibe(float a, float b, int c) {
    m_4d4 = a;
    m_4d8 = b;
    m_4d0 = c;
    m_4ca = true;
    m_4cc = 0;
}
void BattleUnit::exitErase() {
    m_188->stopEdgeActions();
    if (m_198 == 9 || m_408) return;
    m_198 = 9;
    initDead();
}
bool BattleUnit::isElemBarrier() { return m_1e8->isElemBarrier(); }
bool BattleUnit::isElemBarrierBreak() { return m_1e8->isElemBarrierBreak(); }
void BattleUnit::changeEdgeAnime()
{
    if (m_188 && m_398) {
        m_188->setIsVisible(true);
        m_398->setIsVisible(false);
        m_188->pauseAnime();
    }
}
void BattleUnit::BodyDeadPartsDead(int n) {
    if (!m_392) return;
    int count = BossMonsterInfo::shared()->getChildMonsterCount();
    if (count < 1) return;
    float f = n;
    for (int i = 0; i < count; i++) {
        BattleUnit* c = BossMonsterInfo::shared()->getChildMonster(i);
        if (!c) continue;
        auto a = c->m_7a0;
        auto b = c->m_658;
        auto maxHp = c->getTotalMaxHp(false, true);
        auto x = maxHp;
        if (!c->m_1e8->exist(0x2919)) {
            x = a - b;
            if (x > maxHp) {
                c->m_7a0 = maxHp + c->m_658;
                BattleManager* bm = BattleState::shared()->getBattleManager(); if (bm && !bm->isExitBattle()) c->updateHp();
                x = maxHp;
            }
        }
        if (x) {
            c->m_7a0 = c->m_658;
            BattleManager* bm = BattleState::shared()->getBattleManager(); if (bm && !bm->isExitBattle()) c->updateHp();
        }
        if (c->m_398) {
            c->m_188->setIsVisible(false);
            c->m_398->setIsVisible(true);
            c->m_398->setZorder(c->m_188->getZorder());
            c->m_398->pauseAnime();
        }
        c->deadFadeOut(f);
    }
}
void BattleUnit::onDead() {  }
void BattleUnit::initDeadChild() {  }
void BattleUnit::unitVisible() { m_188->setIsVisible(1); }
void BattleUnit::unitInvisible() { m_188->setIsVisible(0); }
void BattleUnit::setCriCnt(int a0) { m_16c = a0; }
void BattleUnit::setHitCnt(int a0) { m_168 = a0; }
void BattleUnit::setDamageCnt(long long a0) { m_178 = a0; }
void BattleUnit::setSparkCnt(int a0) { m_170 = a0; }
static inline float elementRate(int ea, int eb)
{
    float mult = 1.0f;
    switch (ea) {
        case 1: if (eb == 2) mult = 0.5f; if (eb == 3) mult = 1.5f; break;
        case 2: if (eb == 4) mult = 0.5f; if (eb == 1) mult = 1.5f; break;
        case 3: if (eb == 1) mult = 0.5f; if (eb == 4) mult = 1.5f; break;
        case 4: if (eb == 3) mult = 0.5f; if (eb == 2) mult = 1.5f; break;
    }
    bool s56 = (ea == 5) & (eb == 6);
    bool s65 = (ea == 6) & (eb == 5);
    bool special = s65 | s56;
    return special ? 1.5f : mult;
}
void BattleUnit::procAttack(BattleUnit* a, BattleUnit* b, bool flag)
{
    bool judged = GameUtils::judgeBattlePercent(getTotalCriticalPer(b));
    int crit = judged & !UserDebugInfo::shared()->isDebugMode(0);
    if (!(m_230 && m_999)) {
        cocos2d::CCMutableArray<BattlePassiveParam*>* list = (cocos2d::CCMutableArray<BattlePassiveParam*>*)a->m_4f8->getList(0x5f);
        int gage = a->getSkillGagePer();
        int sum = 0;
        for (unsigned int i = 0; i < list->count(); i++) {
            BattlePassiveParam* p = list->getObjectAtIndex(i);
            int v25 = p->getIntParam(0);
            int v26 = p->getIntParam(1);
            bool ok = GameUtils::judgeBattlePercent((float)p->getIntParam(2));
            if (gage >= v26 && ok) {
                sum += v26;
                a->m_4e8->incReviseAtkPer((float)v25);
                gage -= v26;
            }
        }
        if (sum >= 1 && !flag && list->count()) {
            int c1 = a->getSkillCost(a->m_220, false);
            int c2 = a->getSkillCost(a->m_228, false);
            a->decSkillGage((int)CommonUtils::calcPercent(c1 + c2, sum));
        }
    }
    int elem = a->getActiveElement(b);
    DamageParam* dmg = static_cast<DamageParam*>(this->calcAttack(a, b, elem, crit, flag));
    if (UserDebugInfo::shared()->isDebugMode(0)) {
        if (b->getType() == 2) {
            long long hp = b->m_7a0;
            long long mx = b->m_658;
            long long mhp = b->getTotalMaxHp(false, true);
            long long lim = mhp;
            if (!b->m_1e8->exist(0x2919)) {
                long long d = hp - mx;
                if (d > mhp) {
                    b->m_7a0 = mhp + b->m_658;
                    BattleManager* mgr = BattleState::shared()->getBattleManager();
                    if (mgr && !mgr->isExitBattle()) b->updateHp();
                    lim = mhp;
                } else {
                    lim = d;
                }
            }
            dmg->setDamage(lim);
        }
    }
    BattleUnit::setDamage(1, this, b, a->getDamageFrame(), dmg, 1, crit, m_640, flag, true, true, false, false, 0.0f, 0, false);
    if (!flag) {
        BattleUnit* unused = nullptr;
        a->playBattleEffect(unused, b, a->getEffectFrame());
    }
    if (BattleState::shared()->isPlayGuildRaidMission() && !flag) {
        PlayerUnit* pa = dynamic_cast<PlayerUnit*>(a);
        if (b && pa && dynamic_cast<MonsterUnit*>(b)) {
            int eb = b->getElement();
            int ea = a->getElement();
            float r = elementRate(ea, eb);
            if (r > 1.0f) {
                int n = BattleLog::shared()->getWeakElementalAttackCount();
                BattleLog::shared()->setWeakElementalAttackCount(n + 1);
            }
        }
    }
}
void BattleUnit::initSkill() {
    if (!m_220->getSkillID().empty()) {
        m_4f1 = false;
        ((EnemyUnit*)this)->updateSkillGage();
    }
}
void* BattleUnit::getPassiveLimitData(int passiveID, int passiveIndex)
{
    for (unsigned int i = 0; i < m_988->count(); i++) {
        BattleUnit::PassiveLimitData* p = m_988->getObjectAtIndex(i);
        if (p->getPassiveID() == passiveID && p->getPassiveIndex() == passiveIndex)
            return p;
    }
    return nullptr;
}
bool BattleUnit::setPassiveCondLimitBuff(BattleUnit::PassiveLimitData* data, int a, int b, int c, long long d, std::string e, std::string f, std::string g, int h, int k)
{
    bool ok = true;
    do {
        if (data) {
            if (!data->getEnable()) { ok = false; break; }
            if (c >= 1 && data->getCount() >= c) { ok = false; break; }
        } else {
            data = new BattleUnit::PassiveLimitData;
            memset(&data->m_1c, 0, 0x18);
            data->m_18 = a;
            data->m_34 = b;
            m_988->addObject(data);
        }
        if (data->getNextTurn() > m_400->getTurnCnt()) { ok = false; break; }
        data->setEnable(1);
        data->setLastParam(d);
        data->setNextTurn(k);
        data->setCount(data->getCount() + 1);
        setBuffFromPassive(3, e, f, g, 0, -1);
        if (h >= 1) incSkillGage(h, false, false);
    } while (0);
    return ok;
}
bool BattleUnit::setPassiveCounTerBuff(BattleUnit* target, std::string key, int a, int b, int c, std::string s6, std::string s7, std::string s8)
{
    if (!target) return false;
    if (lenOf(key) != 0 && passiveCounTerBuffKeyCheck(key)) return false;
    BattleUnit::PassiveLimitData* data = nullptr;
    for (unsigned int i = 0; i < m_988->count(); i++) {
        BattleUnit::PassiveLimitData* p = m_988->getObjectAtIndex(i);
        if (p->getPassiveID() == a && p->getPassiveIndex() == b) {
            if (c >= 1 && p->getCount() >= c) return false;
            data = p;
            break;
        }
    }
    if (!data) {
        data = new BattleUnit::PassiveLimitData;
        memset(&data->m_1c, 0, 0x18);
        data->m_18 = a;
        data->m_34 = b;
        m_988->addObject(data);
    }
    target->setBuffFromPassive(3, s6, s7, s8, 0, -1);
    data->setCount(data->getCount() + 1);
    std::string k = key;
    if (k.size() != 0) m_a28.push_back(k);
    return true;
}
bool BattleUnit::passiveCounTerBuffKeyCheck(std::string key)
{
    for (size_t i = 0; m_a28.size() > i; i++) {
        if (m_a28[i] == key)
            return true;
    }
    return false;
}
void BattleUnit::passiveCounTerBuffKeyAdd(std::string key) {
    size_t n = lenOf(key);
    if (n > 0) m_a28.push_back(key);
}
using namespace cocos2d;
void BattleUnit::exitAttack() {
    if (m_b5f) m_b5f = false;
    if (DamageLogList::shared()->getGiveDamage(this) >= 1) {
        CCMutableArray<BattleUnit*>* targets = new CCMutableArray<BattleUnit*>();
        targets->autorelease();
        for (unsigned int i = 0; i < m_1c8->count(); i++) {
            BattleUnit* u = m_1c8->getObjectAtIndex(i);
            if (targets->containsObject(u)) continue;
            targets->addObject(u);
            if (!u) continue;
            if (u->m_1e8->isElemBarrier()) {
                if (u->m_1e8->isElemBarrierBreak()) {
                    BattleBarrierEffect::createBreak(3, u, 2000, 0);
                    u->m_1e8->elemBarrierRemove();
                }
            }
        }
    }
    if (m_1bc == 1) {
        if (m_b70) {
            m_b70 = false;
        } else {
            float r = GameUtils::getBattleRandomForFloat(0.0f, 1.0f);
            float sum = m_4f8->getBraveBurstRagePer() + m_1e8->getBraveBurstRagePer();
            if (r < sum && sum > 0.0f && !m_400->getEnemyParty()->isDead()) m_b70 = true;
        }
    } else if (m_b70) {
        m_b70 = false;
    }
}
void BattleUnit::exitAction() {
    int give = DamageLogList::shared()->getGiveDamage(this);
    float s8 = m_4f8->getDorainHpPer() + 0.0f;
    float s1 = s8 + (float)m_4e8->getDorainHpPer();
    double pct = CommonUtils::calcPercent((double)give, (double)s1);
    float buffDorain = m_1e8->getDorainHp(give);
    if (give >= 1) {
        long long dorain = (long long)(buffDorain + (float)(long long)(pct + 0.0));
        if (dorain >= 1) {
            DamageList::shared()->setRecover(7, this, this, m_1a0, m_1a4, DamageParam::create(dorain), 0);
        }
    }
    if (m_1bc == 0) {
        int ab = m_4f8->getAttackBBInc();
        if (ab >= 1) {
            incSkillGage(ab, false, false);
        }
    }
    for (unsigned int i = 0; i < m_a60->count(); i++) {
        AIFlgChange* a = m_a60->getObjectAtIndex(i);
        for (unsigned int j = 0; j < m_1c8->count(); j++) {
            BattleUnit* b = (BattleUnit*)m_1c8->getObjectAtIndex(j);
            int f = a->getEnable() & 1;
            b->m_7b0[a->getFlgIndex()] = f;
        }
    }
    if (give >= 1) {
        for (unsigned int k = 0; k < m_1c8->count(); k++) {
            BattleUnit* u = (BattleUnit*)m_1c8->getObjectAtIndex(k);
            u->m_7a8->check(u);
            long long cur = u->m_7a0;
            long long base = u->m_658;
            long long maxHp = u->getTotalMaxHp(false, true);
            long long dmg;
            if (u->m_1e8->exist(0x2919)) {
                dmg = maxHp;
            } else if (cur - base > maxHp) {
                u->m_7a0 = u->m_658 + maxHp;
                BattleManager* bm = BattleState::shared()->getBattleManager();
                if (bm && !bm->isExitBattle()) {
                    u->updateHp();
                }
                dmg = maxHp;
            } else {
                dmg = cur - base;
            }
            if (dmg >= 1) {
                int g2 = DamageLogList::shared()->getGiveDamage(this, u);
                float rec = u->m_1e8->getDamageRecoverHpPer();
                double pg = (double)g2;
                if (g2 >= 1 && rec > 0.0f) {
                    double pc = CommonUtils::calcPercent(pg, (double)rec);
                    float s9v = u->m_1a0;
                    float s10v = u->m_1a4;
                    int w22 = (int)pc;
                    DamageList::shared()->setRecover(6, u, u, s9v, s10v, DamageParam::create(w22), 0);
                }
                float r2 = u->m_4f8->getDamageRecoverHpPer();
                if (g2 >= 1 && r2 > 0.0f) {
                    double pc = CommonUtils::calcPercent(pg, (double)r2);
                    float s9v = u->m_1a0;
                    float s10v = u->m_1a4;
                    int w22 = (int)pc;
                    DamageList::shared()->setRecover(7, u, u, s9v, s10v, DamageParam::create(w22), 0);
                }
                int sg1 = u->m_4f8->getDamageRecoverSkillGage();
                int sg2 = u->m_1e8->getDamageRecoverSkillGage();
                if (sg2 + sg1 >= 1) {
                    u->incSkillGage(sg2 + sg1, false, false);
                }
                float refl = u->m_4f8->getDamageReflectPer();
                int rb = u->m_1e8->getDamageReflectPer();
                if (g2 >= 1) {
                    int tot = rb + (int)refl;
                    if (tot >= 1) {
                        double pc = CommonUtils::calcPercent(pg, (double)tot);
                        float s8v = m_1a0;
                        float s9v = m_1a4;
                        int w21 = (int)pc;
                        float h = 0.0f;
                        if (m_188) {
                            h = m_188->getSize(1).height;
                        }
                        s9v = s9v + h * -0.5f;
                        DamageList::shared()->setDamageDec(10, u, this, s8v, s9v, DamageParam::create(w21), 0, -1)->setDeathFlg(false);
                    }
                }
                for (int st = 1; st != 7; st++) {
                    float p1 = (float)u->m_1e8->getCounterBadStatePer(st);
                    bool hit = u->judgeBadCondition(st, p1, this);
                    if (!hit) {
                        float p2 = (float)u->m_4f8->getCounterBadStatePer(st);
                        hit = u->judgeBadCondition(st, p2, this);
                    }
                    if (hit) {
                        if (u->getType() == 1) {
                            BattleLog::shared()->incBadStateCnt(1);
                        }
                        int junk;
                        setBadStateList(st, 3, junk);
                    }
                }
                u->setPassiveStateIcon();
            }
        }
    }
    int m = m_1bc;
    int w20;
    if (m_1bc == 0) {
        w20 = DefineMst::shared()->getIncOverDriveGageAttack();
    } else {
        w20 = 0;
    }
    if (m_1bc == 1) {
        bool ex = m_238->isExtra();
        DefineMst* d = DefineMst::shared();
        w20 = (ex ? d->getIncOverDriveGageExtraSkill() : d->getIncOverDriveGageSkill()) + w20;
    }
    if (m_998) {
        w20 = DefineMst::shared()->getIncOverDriveGageStrongAttack() + w20;
    }
    int t1 = (int)m_1e8->getTotalParam(0x84, 0);
    double d8 = (double)w20;
    w20 = (int)(CommonUtils::calcPercent(d8, (double)t1) + d8);
    int t2 = (int)m_4f8->getTotalParam(0x46, 0);
    w20 = (int)(CommonUtils::calcPercent(d8, (double)t2) + (double)w20);
    if (FUNC_UNIT_VIRTUALLY && (unsigned int)m_1bc <= 1u && m_ad0[3]) {
        w20 = (int)(CommonUtils::calcPercent(d8, (double)m_ad0[3]) + (double)w20);
    }
    getMyParty()->incOverDriveGage(w20);
    DamageLogList::shared()->removeObjects(this);
    m_1c8->removeAllObjects();
    m_240 = nullptr;
    m_8fc = false;
    if (m_1bc == 1) {
        m_4f2 = true;
        m_240 = m_238;
    }
    GameUtils::initBattleRandom();
    m_1bc = 2;
    setPassiveStateIcon();
    exitAction_SG();
}
bool BattleUnit::judgeBadCondition(int n, float p, BattleUnit* other)
{
    auto list = CommonUtils::parseList(std::string(other->m_500), ":");
    if (list.size() == 0) return false;
        float v = CommonUtils::StrToFloat(list[n - 1]);
        if (other->getType() != 1
            && !(FUNC_FIELD_AI && other->getType() == 3)
            && static_cast<EnemyUnit*>(other)->getEnemyType() == 1) {
            bool bad = other->m_1f8->isBadState(3);
            if (bad) {
                if (n != 3 && !(v >= 100.0f)) {
                    v = (float)((double)v - CommonUtils::calcPercent((double)v, 30.0));
                }
            }
        }
        v = v + other->m_4f8->getResistBadState(n);
        float total = v + other->m_1e8->getResistBadState(n);
        float pct = (float)((double)p - CommonUtils::calcPercent((double)p, (double)total));
        if (pct < 0.0f) pct = 0.0f;
        return GameUtils::judgeBattlePercent(pct);
}
void BattleUnit::setBadStateList(BattleUnit* e, BattleUnit* self, int n) {
    if (e && e->getType() == 1) {
        BattleLog::shared()->incBadStateCnt(1);
    }
    self->setBadStateList(n, 3, 0);
}
int BattleUnit::getFeBonusOD() { return m_ad0[3]; }
float BattleUnit::getBackMoveDt() {
    getBackMoveType();
    return 0.08f;
}
float BattleUnit::getBackMoveSpeed() {
    getBackMoveType();
    return 0.002f / gameDirector()->getSpeedFactor();
}
bool BattleUnit::initBackMultiBreak() { return 0; }
float BattleUnit::getTotalCriticalPer(BattleUnit* target)
{
    float ret = 0.0f;
    if (isCriticalEnable()) {
        float base = 10.0f;
        if (target)
            base = 10.0 - CommonUtils::calcPercent(10.0, target->m_4f8->getBaseCriticalResistPer());
        ret = m_4e8->getReviseCritical();
        ret += m_1e8->getCriticalUpPer();
        if (BattleState::shared()->isPlayRaidMission())
            ret += m_1f0->getCriticalUpPer();
        ret += m_4f8->getCriticalUpPer();
        float total = ret + m_4f8->getCriticalUp();
        if (target)
            total = total - CommonUtils::calcPercent(total, target->m_4f8->getPassiveCriticalResistPer());
        float sum = base + total;
        ret = sum > 100.0f ? 100.0f : sum;
        if (BattleState::shared()->isSandbag()) {
            if (SandbagConfigInfo::shared()->getSandbagCritical() == 1)
                ret = 100.0f;
            else if (SandbagConfigInfo::shared()->getSandbagCritical() == 2)
                ret = 0.0f;
        }
    }
    return ret;
}
int BattleUnit::getSkillGagePer()
{
    if (m_230 && m_999) {
        int cost = getSkillCost(m_230, false);
        return (int)CommonUtils::getPercent((float)cost, (float)m_218);
    } else if (isHaveExtraSkill()) {
        int cost = getSkillCost(m_220, false) + getSkillCost(m_228, false);
        return (int)CommonUtils::getPercent((float)cost, (float)(m_200.get() + m_20c.get()));
    } else {
        if (!m_220) return 0;
        size_t n = m_220->getSkillID().length();
        if (n == 0) return 0;
        int cost = getSkillCost(m_220, false);
        return (int)CommonUtils::getPercent((float)cost, (float)m_200.get());
    }
}
void BattleUnit::decSkillGage(int n)
{
    if (m_230 && m_999) {
        int s = m_218 - n;
        if (s < 0) s = 0;
        m_218 = s;
    } else {
        if (isHaveExtraSkill()) {
            int v = m_20c.get() - n;
            m_20c.set(v);
            n = 0;
            if (v < 0) {
                n = -v;
                m_20c = SafeInt(0);
            }
        }
        if (n > 0) {
            int u = m_200.get() - n;
            m_200.set(u);
            if (u < 0) {
                m_200 = SafeInt(0);
            }
        }
    }
    updateSkillGage();
    decSkillGageEffect();
}
void* BattleUnit::calcAttack(BattleUnit* a, BattleUnit* b, bool x, bool y)
{
    return calcAttack(a, b, a->getActiveElement(b), x, y);
}
void BattleUnit::setDamage(int type, BattleUnit* atk, BattleUnit* def, std::string dmgStr, DamageParam* param, int kind, bool critical, int elem,
                           bool noEvent, bool sparkUp, bool guard, bool noDecPer, bool noCap, float breakPer, int breakDamPer, bool pierce)
{
    if (!noEvent) {
        if (atk->onDamageEvent(def, dmgStr)) return;
    }
    long long dmg = param->getDamage();
    bool badFlg = false;
    int gage = 0;
    if (kind == 1) {
        if (!noCap && def->m_4f8->exist(0x2b) && !def->isShielded()) {
            float per = def->m_4f8->getTotalParam(0x2b, 0);
            PvpFixedSettingMst* mst = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
            if (per > 0.0f && mst) {
                float cap = mst->getPassiveNoDamageCap(def->getOmniLevel());
                if (per > cap) per = cap;
            }
            if (GameUtils::judgeBattlePercent(per)) dmg = 1;
        }
        badFlg = (type == 1 || type == 2) && !noEvent;
        if (guard && def->m_35c && !def->isShielded()) {
            float per = 50.0f - def->m_4f8->getGuardUpPer();
            per -= (int)def->m_1e8->getTotalParam(0x71, 0);
            if (per < 0.0f) per = 0.0f;
            if (!noEvent) {
                int p = def->m_4f8->getGuardDmgRecoverSkillGagePer();
                int g = 0;
                if (p > 0) g = def->getRecoverSkillGage(p);
                gage = g + def->m_4f8->getGuardDmgRecoverSkillGage();
            }
            dmg = CommonUtils::calcPercent((double)dmg, per);
        }
        float decPer = 0.0f;
        if (!noDecPer) {
            if (atk->m_4e8->getProcId() == 0x2724)
                decPer = def->m_1e8->getDecDamagePer();
            else
                decPer = def->m_1e8->getDecDamagePer(true);
        }
        decPer += def->m_1e8->getDecElemDamagePer(atk->getElement());
        float rate = decPer - atk->m_4e8->getMitigationPer(elem, true);
        if (rate < 0.0f) rate = 0.0f;
        long long v = (double)dmg - CommonUtils::calcPercent((double)dmg, rate);
        if (type == 1 && def && def->m_4f8) {
            int p = def->m_4f8->getIncNormalDamCatPer();
            if (p != 0) v = (double)v - CommonUtils::calcPercent((double)v, (double)p);
        }
        dmg = v > 1 ? v : 1;
    }

    if (type == 2) {
        cocos2d::CCMutableArray<BattlePassiveParam*>* list = def->m_4f8->getList(0x43);
        for (unsigned int i = 0; i < list->count(); i++) {
            BattlePassiveParam* p = list->getObjectAtIndex(i);
            std::string unitId = CommonUtils::IntToString((int)p->getParam(0));
            std::string guestId = CommonUtils::IntToString((int)p->getParam(1));
            std::string skillId = CommonUtils::IntToString((int)p->getParam(2));
            int per = p->getParam(3);
            BattleParty* party = def->getOtherParty();
            for (int j = 0; j < party->getCount(); j++) {
                BattleUnit* u = party->getBattleUnit(j);
                if (u->m_198 != 9 && !u->m_408) continue;
                if (GuestUnitMstList::shared()->getObjectID(guestId)) {
                    if (std::string(u->m_900) != guestId) continue;
                }
                if (UnitMstList::shared()->getObject(unitId)) {
                    if (u->getUnitID() != unitId) continue;
                }
                if (atk->m_238->getSkillID() != skillId) continue;
                long long hp = def->m_7a0 - def->m_658;
                long long maxHp = def->getTotalMaxHp(false, true);
                if (def->m_1e8->exist(0x2919)) {
                    hp = maxHp;
                } else if (hp > maxHp) {
                    def->m_7a0 = maxHp + def->m_658;
                    BattleManager* bm = BattleState::shared()->getBattleManager();
                    if (bm && !bm->isExitBattle()) def->updateHp();
                    hp = maxHp;
                }
                dmg = CommonUtils::calcPercent((double)hp, (double)per);
            }
        }
    }

    std::string s = dmgStr.c_str();
    if (s.length() == 0) {
        s += "10:";
        s += "100:";
        s += CommonUtils::IntToString(2) + ":";
        s += CommonUtils::IntToString(1);
    }
    cocos2d::CCArray* list = getDamageList(dmg, s);
    cocos2d::CCRect rect = def->getEffectDispRect();
    if (def->m_8fc) {
        rect.origin.x = def->m_1a0 - rect.size.width * 0.5f;
        rect.origin.y = def->m_1a4 - rect.size.height;
    }
    cocos2d::CCSize size = rect.size;

    float baseY = 0.0f;
    int cnt = 0;
    int prevFrame = 0;
    int shieldSum = 0;
    bool broken = false;
    long long over = 0;
    int minFrame = 0;
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnit::DamageDivData* div = (BattleUnit::DamageDivData*)list->objectAtIndex(i);
        int frame = div->getFrame();
        int pos = div->getPos();
        int shake = div->getType();
        int percentage = div->getPercentage();
        if (minFrame == 0 || frame < minFrame) minFrame = frame;
        long long total = div->getDamage();
        if (total < 1) total = 1;
        if (noEvent) {
            def->m_630 += total;
            continue;
        }
        float px = rect.origin.x + size.width * 0.5f;
        float py = 0.0f;
        switch (pos) {
        case 1:
            py = rect.origin.y;
            break;
        case 2:
            py = rect.origin.y + size.height * 0.5f;
            break;
        case 3:
            py = rect.origin.y + size.height;
            break;
        }
        if (shake != 4) cnt = 0;
        switch (shake) {
        case 1:
            px += GameUtils::getBattleRandom(-2, 2);
            py += GameUtils::getBattleRandom(-2, 2);
            break;
        case 2:
            px += GameUtils::getBattleRandom(-8, 8);
            py += GameUtils::getBattleRandom(-8, 8);
            break;
        case 3: {
            float h = size.height;
            float hw = size.width * 0.5f;
            float hh = h * 0.5f;
            px += GameUtils::getBattleRandom(-hw, hw);
            py += GameUtils::getBattleRandom(h * -0.5f, hh);
            break;
        }
        case 4:
            if (frame - prevFrame > 60) cnt = 0;
            if (cnt == 0) baseY = py;
            py = baseY - cnt * 12;
            cnt++;
            prevFrame = frame;
            break;
        }
        float ey = py - 8.0f;
        if (kind == 1) {
            if (def->m_1e8->exist(0x2717) && (type == 1 || type == 2)) {
                float per = (int)def->m_1e8->getTotalParam(0x2717, 0);
                if (GameUtils::judgeBattlePercent(per)) {
                    BattleEvadeEffect* e = BattleEvadeEffect::create(3, px, ey, DamageList::shared()->getCount() + 3000, frame);
                    BattleEffectList::shared()->addObject(e);
                    continue;
                }
            }
        }
        long long dmgAll = total;
        if (over > 0) {
            dmgAll += over;
            over = 0;
        }
        if (def->isShielded()) {
            if (broken) {
                broken = true;
            } else {
                shieldSum += dmgAll;
                if (shieldSum > def->getShieldHP()) {
                    long long shieldHp = def->getShieldHP();
                    BattleUnitBuff* buff = def->m_1e8->getObjectWithBuffID(0x2712);
                    if (buff) def->m_1e8->removeObject(0x2712, 0);
                    if (GameUtils::judgeBattlePercent(breakPer)) {
                        long long base = CommonUtils::calcPercent((double)def->getTotalMaxHp(false, true), (double)breakDamPer);
                        float dec = 0.0f - def->m_4f8->getDecDamagePer(atk, def->getElement(), true);
                        if (atk->m_4e8->getProcId() != 0x2724) dec -= def->m_1e8->getDecDamagePer(false);
                        total = CommonUtils::calcPercent((double)base, (double)dec) + (double)base;
                    } else {
                        total = atk->calcAttack(atk, def, elem, critical, false)->getDamage();
                    }
                    if (guard && def->m_35c) {
                        float per = 50.0f - def->m_4f8->getGuardUpPer();
                        if (per < 0.0f) per = 0.0f;
                        int p = def->m_4f8->getGuardDmgRecoverSkillGagePer();
                        if (p > 0) gage = def->getRecoverSkillGage(p);
                        gage += def->m_4f8->getGuardDmgRecoverSkillGage();
                        total = CommonUtils::calcPercent((double)total, per);
                    }
                    cocos2d::CCArray* list2 = getDamageList(total, s);
                    over = shieldSum - shieldHp;
                    dmgAll = over;
                    for (unsigned int k = i; k < list->count(); k++) {
                        BattleUnit::DamageDivData* a = (BattleUnit::DamageDivData*)list->objectAtIndex(k);
                        BattleUnit::DamageDivData* b = (BattleUnit::DamageDivData*)list2->objectAtIndex(k);
                        a->setFrame(b->getFrame());
                        a->setPos(b->getPos());
                        a->setType(b->getType());
                        a->setDamage(b->getDamage());
                    }
                    def->m_1e8->addObject(buff);
                    broken = true;
                } else {
                    broken = false;
                }
            }
        }
        if (kind == 1) {
            DamageParam* dp = DamageParam::create(dmgAll);
            dp->setStrongResistRate(param->getStrongResistRate());
            DamageData* dd = DamageList::shared()->setDamagePerDec(type, atk, def, px, py, dp, frame, elem, percentage);
            dd->setSparkDamageUpFlg(sparkUp);
            dd->setCriticalFlg(critical);
            if (type == 1) {
                float resist = param->getStrongResistRate();
                cocos2d::CCMutableArray<BattleUnitBuff*>* buffs = atk->m_1e8->getList(0x32);
                for (unsigned int j = 0; j < buffs->count(); j++) {
                    BattleUnitBuff* bf = buffs->getObjectAtIndex(j);
                    if (!bf) continue;
                    int num = bf->getParam(0);
                    int add = bf->getParam(2);
                    if (add != 0 && def->m_4f8) add = def->m_4f8->getIncNormalDamCatHitAddPer(add);
                    float interval = bf->getParam(1);
                    double d = CommonUtils::calcPercent((double)dmgAll, (double)add);
                    for (int k = 1; k <= num; k++) {
                        int hit = frame + (int)interval * k; DamageData* dd2 = DamageList::shared()->setDamagePerDec(6, atk, def, px, py, DamageParam::create((int)(d + (double)dmgAll)),
                                                                              hit, elem, add);
                        dd2->setBuff(bf);
                        dd2->setDropEnable(false);
                        dd2->setStrongResistRate(resist);
                        dd2->setBuffHitAddFlg(1);
                    }
                }
                cocos2d::CCMutableArray<BattlePassiveParam*>* passives = atk->m_4f8->getList(0x25);
                for (unsigned int j = 0; j < passives->count(); j++) {
                    BattlePassiveParam* pp = passives->getObjectAtIndex(j);
                    if (!GameUtils::judgeBattlePercent((int)pp->getParam(7))) continue;
                    int num = pp->getParam(0);
                    int add = pp->getParam(2);
                    if (add != 0 && def->m_4f8) add = def->m_4f8->getIncNormalDamCatHitAddPer(add);
                    float interval = pp->getParam(1);
                    double d = CommonUtils::calcPercent((double)dmgAll, (double)add);
                    DamageParam* dp2 = DamageParam::create((int)(d + (double)dmgAll));
                    dp2->setPassiveParam(pp);
                    for (int k = 1; k <= num; k++) {
                        DamageList::shared()->setDamagePerDec(0xb, atk, def, px, py, dp2, frame + (int)interval * k, elem, add);
                    }
                }
            }
            if (type == 2) {
                if (atk->m_990 && atk->m_990->getTargetArea() == 2) dd->setTargetAllAtkFlg(true);
            }
            if (i == 0) {
                if (def->m_35c && guard) {
                    SuperAnimEx* anime = SuperAnimList::shared()->addAnime(3, CommonUtils::getLocalPath("Guard.sam"), px, py - 16.0f, frame + 4, 4000,
                                                                          CommonUtils::getLocalPath("GuardAdd.sam"));
                    anime->setAutoRemoveFlg(true);
                }
                if (def->m_1e8->isElemBarrier()) BattleBarrierEffect::createGuard(3, def, 2000, frame);
                if (def->isShielded()) {
                    cocos2d::CCRect r = def->getEffectDispRect();
                    GameUtils::playEffectWithGroupID(3, "600130", r, frame + 4, 2000);
                }
            }
            if (BattleState::shared()->isPlayChallengeArena() && atk->getType() != 1) {
                long long opp = ((BattleUnit::DamageDivData*)list->objectAtIndex(i))->getDamage();
                ChallengeArenaBattleInfo::shared()->increaseTotalDmgDealtByOpponent(opp);
            }
        }
        if (kind == 2) {
            DamageList::shared()->setRecover(type, atk, def, px, py, DamageParam::create(dmgAll), frame);
        }
        bool first = (i == 0);
        if (critical && first) {
            atk->m_16c++;
            BattleCriticalEffect* e = BattleCriticalEffect::create(3, px, ey, 4000, frame);
            BattleEffectList::shared()->addObject(e);
            cocos2d::CCMutableArray<BattlePassiveParam*>* passives = atk->m_4f8->getList(0x41);
            for (unsigned int j = 0; j < passives->count(); j++) {
                BattlePassiveParam* pp = passives->getObjectAtIndex(j);
                float fl = pp->getParam(0);
                float fh = pp->getParam(1);
                if (!CommonUtils::judgePercent((int)pp->getParam(2))) continue;
                int lo = fl;
                int hi = fh;
                std::string v = "";
                if (UserState::shared()->getFixRandomSeed()) v = CommonUtils::IntToString(GameUtils::getBattleRandom(lo, hi)); else v = CommonUtils::IntToString(CommonUtils::getRandom(lo, hi));
                def->setBattleEvent(atk, 1, frame, v);
            }
            passives = atk->m_4f8->getList(0x5a);
            for (unsigned int j = 0; j < passives->count(); j++) {
                BattlePassiveParam* pp = passives->getObjectAtIndex(j);
                for (int k = 0; k < 6; k++) {
                    if (def->judgeBadCondition(k + 1, (int)pp->getParam(k), def)) {
                        if (atk && atk->getType() == 1) BattleLog::shared()->incBadStateCnt(1);
                        def->setBadStateList(k + 1, 3, 0);
                    }
                }
            }
        }
        if (type == 1 && i == 0) {
            GameUtils::playVoice(atk->getAtkVoiceFile(), frame - 20);
        }
        GameUtils::playVoice(def->getDamageVoiceFile(), frame - 10);
        if (pierce && first) {
            BattlePierceEffect* e = BattlePierceEffect::create(3, px, ey, 4000, frame);
            BattleEffectList::shared()->addObject(e);
        }
    }

    if (badFlg) {
        for (int k = 0; k < 6; k++) {
 int id = k + 1;
            if (def->judgeBadCondition(id, (int)atk->m_1e8->getBadStateAddPer(id), def)) {
                if (atk->getType() == 1) BattleLog::shared()->incBadStateCnt(1);
                def->setBadStateList(id, 3, 0);
            }
        }
        for (int k = 0; k < 6; k++) {
 int id = k + 1;
            float c = 0.0f;
            c += atk->m_4f8->getGiveBadStatePer(id);
            if (BattleState::shared()->isPlayChallengeArena()) {
                float cap = (float)ChallengeArenaSettingInfo::shared()->m_30 / 10.0f;
                c = c * ((float)ChallengeArenaSettingInfo::shared()->m_28 / 1000.0f);
                if (c > cap) c = cap;
            }
            if (def->judgeBadCondition(id, c, def)) {
                if (atk->getType() == 1) BattleLog::shared()->incBadStateCnt(1);
                def->setBadStateList(id, 3, 0);
            }
        }
        BattlePassiveParam* bp = atk->m_4f8->get(0x4b);
        if (bp && GameUtils::judgeBattlePercent(bp->getIntParam(1))) {
            int a = bp->getIntParam(2);
            int b = bp->getIntParam(3);
            int c = bp->getIntParam(0);
            def->m_1e8->set(0x5e, 1, 0, c, a, b, false, false);
        }
        cocos2d::CCMutableArray<BattleUnitBuff*>* buffs = atk->m_1e8->getList(0x4a);
        for (unsigned int j = 0; j < buffs->count(); j++) {
            BattleUnitBuff* bf = buffs->getObjectAtIndex(j);
            int per = bf->getParam(1);
            int res = def->getDefaultDebuffResist(1);
            res = def->m_4f8->getTotalParam(0x49, 6) + res;
            res = def->m_1e8->getTotalParam(0x78, 0) + res;
            int r = (double)per - CommonUtils::calcPercent((double)per, (double)res);
            if (r < 0) r = 0;
            if (GameUtils::judgeBattlePercent(r)) {
                def->m_1e8->set(2, 5, 0, bf->getParam(0), (int)bf->getParam(2), bf->getUltimateSkillFlg(), bf->getDbbSkillFlg());
            }
        }
        buffs = atk->m_1e8->getList(0x4b);
        for (unsigned int j = 0; j < buffs->count(); j++) {
            BattleUnitBuff* bf = buffs->getObjectAtIndex(j);
            int per = bf->getParam(1);
            int res = def->getDefaultDebuffResist(2);
            res = def->m_4f8->getTotalParam(0x49, 7) + res;
            res = def->m_1e8->getTotalParam(0x79, 0) + res;
            int r = (double)per - CommonUtils::calcPercent((double)per, (double)res);
            if (r < 0) r = 0;
            if (GameUtils::judgeBattlePercent(r)) {
                def->m_1e8->set(4, 5, 0, bf->getParam(0), (int)bf->getParam(2), bf->getUltimateSkillFlg(), bf->getDbbSkillFlg());
            }
        }
        buffs = atk->m_1e8->getList(0x4c);
        for (unsigned int j = 0; j < buffs->count(); j++) {
            BattleUnitBuff* bf = buffs->getObjectAtIndex(j);
            int per = bf->getParam(1);
            int res = def->getDefaultDebuffResist(3);
            res = def->m_4f8->getTotalParam(0x49, 8) + res;
            res = def->m_1e8->getTotalParam(0x7a, 0) + res;
            int r = (double)per - CommonUtils::calcPercent((double)per, (double)res);
            if (r < 0) r = 0;
            if (GameUtils::judgeBattlePercent(r)) {
                def->m_1e8->set(6, 5, 0, bf->getParam(0), (int)bf->getParam(2), bf->getUltimateSkillFlg(), bf->getDbbSkillFlg());
            }
        }
        if (def) def->onCounter(atk);

    if (def->m_400 && def->m_400->isArenaBattle()) {
        if (atk->m_4f8) {
            cocos2d::CCMutableArray<BattlePassiveParam*>* passives = atk->m_4f8->getList(0x6d);
            for (unsigned int j = 0; j < passives->count(); j++) {
                BattlePassiveParam* pp = passives->getObjectAtIndex(j);
                int a = pp->getIntParam(0);
                int b = pp->getIntParam(1);
                int c = pp->getIntParam(2);
                if (GameUtils::judgeBattlePercent(b)) def->m_1e8->set(0x70, 1, 0, a, c, minFrame, false, false);
            }
            passives = atk->m_4f8->getList(0x6e);
            for (unsigned int j = 0; j < passives->count(); j++) {
                BattlePassiveParam* pp = passives->getObjectAtIndex(j);
                int a = pp->getIntParam(0);
                int b = pp->getIntParam(1);
                int c = pp->getIntParam(2);
                int d = pp->getIntParam(3);
                if (GameUtils::judgeBattlePercent(pp->getIntParam(4))) {
                    int dec = CommonUtils::getRandom(a, b);
                    int pct = CommonUtils::getRandom(c, d);
                    if (pct > 0) {
                        int v = def->m_200.get();
                        if (def->isHaveExtraSkill()) v += def->m_20c.get();
                        double cut = CommonUtils::calcPercent((double)v, (double)pct);
                        gage = (double)gage - cut;
                    }
                    gage -= dec;
                }
            }
        }
    }
    }

    if (gage != 0) {
        std::string msg = CommonUtils::IntToString(gage);
        def->setBattleEvent(def, 1, minFrame + 8, msg);
    }
}
void BattleUnit::playBattleEffect(BattleUnit* attacker, BattleUnit* target, std::string effect)
{
    if (!UserConfigInfo::shared()->getDispBattleEffect())
        return;
    Utils::FpsTracker::shared();
    if (Utils::FpsTracker::isFrameRateBelowThreshold())
        return;
    if (effect.size() > 0 && effect != "0") {
        {
            std::string str = effect.c_str();
            std::vector<std::string> parts = CommonUtils::parseList(str, ",");
            cocos2d::CCSize size = target->m_188 ? target->m_188->getSize(1) : cocos2d::CCSize(0.0f, 0.0f);
            cocos2d::CCRect eff = target->getEffectDispRect();
            cocos2d::CCRect rect;
            BattleManager* bm = BattleState::shared()->getBattleManager();
            cocos2d::CCRect field = bm->getFieldRect();
            bool flip;
            if (target->getType() == 1) {
                rect = cocos2d::CCRect(field.origin.x + 0.5f * field.size.width, field.origin.y, 0.5f * field.size.width, field.size.height);
                flip = true;
            } else {
                rect = cocos2d::CCRect(field.origin.x, field.origin.y, 0.5f * field.size.width, field.size.height);
                flip = false;
            }
            for (size_t i = 0; parts.size() > i; i++) {
                std::vector<std::string> sub = CommonUtils::parseList(parts[i], ":");
                int id = CommonUtils::StrToInt(sub[0]);
                std::string name = sub[1];
                int delay = 2000;
                int kind = 3;
                if (sub.size() >= 3) {
                    int v = CommonUtils::StrToInt(sub[2]);
                    kind = (v == 2) ? 2 : 3;
                    delay = (v == 2) ? 50 : 2000;
                    if (v == -1) {
                        bm->setBgEffectOffTimer(id);
                        continue;
                    }
                    if (v == -2) {
                        bm->setBgEffectOnTimer(id);
                        continue;
                    }
                }
                GameUtils::playEffectWithGroupID(kind, name, eff, rect, id, delay, flip);
            }
        }
    }
}
bool BattleUnit::isStrongElement(int elem) {
    int e = getElement();
    float rate = 1.0f;
    switch (e) {
    case 1:
        rate = (elem == 2) ? 0.5f : 1.0f;
        rate = (elem == 3) ? 1.5f : rate;
        break;
    case 2:
        rate = (elem == 4) ? 0.5f : 1.0f;
        rate = (elem == 1) ? 1.5f : rate;
        break;
    case 3:
        rate = (elem == 1) ? 0.5f : 1.0f;
        rate = (elem == 4) ? 1.5f : rate;
        break;
    case 4:
        rate = (elem == 3) ? 0.5f : 1.0f;
        rate = (elem == 2) ? 1.5f : rate;
        break;
    }
    bool a = (e == 5) & (elem == 6);
    bool b = (e == 6) & (elem == 5);
    bool c = b | a;
    rate = c ? 1.5f : rate;
    return rate > 1.0f;
}
void BattleUnit::readySkill()
{
    m_568->removeAllObjects();
    if (!m_238) m_238 = m_220;
    int n = m_238->getProcessIDCnt();
    m_588->removeAllObjects();
    for (int i = 0; i < n; i++) {
        BattleCommandSkill* cs = new BattleCommandSkill();
        cs->autorelease();
        cs->setSkillID(m_238->getSkillID());
        cs->setProcessID(m_238->getProcessID(i));
        cs->setProcessParam(m_238->getParams(i));
        cs->setStartFrame(m_238->getStartFrame(i));
        cs->setDamageFrame(m_238->getDamageFrame(i));
        cs->setEffectFrame(m_238->getEffectFrame(i));
        cs->setTargetArea(m_238->getTargetArea(i));
        if (FUNC_UNIT_VIRTUALLY) feSkillCommandParamAdd(m_238, cs);
        if (m_424) summonerSkillCommandParamAdd(m_238, cs);
        int t = m_238->getTargetType(i);
        int ta = m_238->getTargetArea(i);
        BattleParty* party;
        switch (t) { case 1: party = getMyParty(); break; case 2: party = getOtherParty(); break; default: if (t == 0x64 || t == 0x65) { if (!BattleState::shared()->isArenaPVP()) continue; party = (t == 0x64) ? getOtherParty() : getMyParty(); } else party = getMyParty(); break; }
        if (!party) continue;
        if (cs->getProcessID() == 13) {
            std::vector<std::string> ps = getCommandParams(m_238->getParams(i));
            int a = CommonUtils::StrToInt(ps[5]);
            int b = CommonUtils::StrToInt(ps[6]);
            int c = CommonUtils::StrToInt(ps[7]);
            for (int k = 0; k < a; k++) {
                cs->addTarget(party->getActiveUnitForRandom());
                setRandomTargetWait(k, b);
                b += c;
            }
        } else if (cs->getProcessID() == 0x271c) {
            cs->addTarget(party->getBattleUnit(0));
        } else {
            switch (ta) {
            case 0x64:
            {
                cs->addTarget(getOtherParty()->getTargetUnitList());
                party = getMyParty();
                for (int k = 0; k < party->getCount(); k++) {
                    BattleUnit* u = party->getBattleUnit(k);
                    if (u && u != this) cs->addTarget(u);
                }
                break;
            }
            default:
                if (t == 3) {
                    cs->addTarget(this);
                } else if (m_1c8->count() == 1) {
                    BattleUnit* u = m_1c8->getObjectAtIndex(0);
                    switch (t) {
                    case 1:
                        if (getType() == u->getType()) cs->addTarget(u);
                        break;
                    case 2:
                        if (getType() != u->getType()) cs->addTarget(u);
                        break;
                    }
                }
                if (cs->getTargetCnt() == 0) cs->addTarget(party->getActiveUnitForRandom());
                break;
            case 2:
                if (cs->getProcessID() == 0x42 || cs->getProcessID() == 7)
                    cs->addTarget(party->getBattleUnitList());
                else
                    cs->addTarget(party->getTargetUnitList());
                break;
            }
        }
        m_568->addObject(cs);
    }
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getList(0x42);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        BattleCommandSkill* cs = new BattleCommandSkill();
        cs->autorelease();
        bool p5 = p->getIntParam(5) != 0;
        bool p6 = p->getIntParam(6) != 0;
        bool p7 = p->getIntParam(7) != 0;
        bool ok = true;
        if (m_238->isNormal() && !p5) ok = false;
        if (m_238->isExtra() && !p6) ok = false;
        if (m_238->isUltimate() && !p7) ok = false;
        if (m_238->isDbb()) ok = false;
        if (!ok) continue;
        cs->setSkillID(m_238->getSkillID());
        cs->setProcessID(p->getIntParam(0));
        cs->setProcessParam(p->getStrParam(1));
        cs->setStartFrame(p->getIntParam(4));
        cs->setDamageFrame(std::string());
        cs->setEffectFrame(std::string());
        cs->setTargetArea(p->getIntParam(3));
        int t2 = p->getIntParam(2);
        BattleParty* pp;
        switch (t2) { case 1: pp = getMyParty(); break; case 2: pp = getOtherParty(); break; default: if (t2 == 0x64 || t2 == 0x65) { if (!BattleState::shared()->isArenaPVP()) continue; pp = (t2 == 0x64) ? getOtherParty() : getMyParty(); } else pp = getMyParty(); break; }
        if (!pp) continue;
        if (cs->getTargetArea() == 2) {
            cs->addTarget(pp->getTargetUnitList());
        } else if (t2 == 3) {
            cs->addTarget(this);
        } else {
            cs->addTarget(pp->getActiveUnitForRandom());
        }
        m_568->addObject(cs);
    }
}
void BattleUnit::setSelectSkill(BattleUnitSkill* a0) { m_238 = a0; }
void BattleUnit::feSkillCommandParamAdd(BattleUnitSkill* skill, BattleCommandSkill* cmd)
{
    if (FUNC_UNIT_VIRTUALLY) {
        std::string param = m_2f8;
        if (!param.empty()) if (skill && cmd) {
            int processID = cmd->getProcessID();
            int type = 0;
            if (skill->isNormal())
                type = 2;
            if (skill->isExtra())
                type = 3;
            if (skill->isUltimate())
                type = 4;
            FESkillMstList* mst = FESkillMstList::shared();
            std::vector<std::string> params = mst->getFeSkillParams(param, type);
            for (size_t i = 0; params.size() > i; i++) {
                std::vector<std::string> sub = CommonUtils::parseList(params[i], ":");
                if (sub.size() >= 2 && processID == CommonUtils::StrToInt(sub[0])) {
                    std::string res = "";
                    std::string pp = cmd->getProcessParam();
                    if (!pp.empty()) {
                        std::vector<std::string> ps = CommonUtils::split(pp, ",");
                        std::vector<std::string> ss = CommonUtils::split(sub[1], ",");
                        if (ps.size() <= ss.size()) {
                            for (size_t j = 0; ps.size() > j; j++) {
                                if (res != "")
                                    res += ",";
                                float a = CommonUtils::StrToFloat(ps[j]);
                                float b = CommonUtils::StrToFloat(ss[j]);
                                res += CommonUtils::FloatToString(a + b, -1);
                            }
                            if (res != "")
                                cmd->setProcessParam(res);
                        }
                    }
                }
            }
        }
    }
}
bool BattleUnit::isSummonerFlg() { return m_424; }
extern bool FUNC_SUMMONER_UNIT;
void BattleUnit::summonerSkillCommandParamAdd(BattleUnitSkill* skill, BattleCommandSkill* cmd)
{
    if (!FUNC_SUMMONER_UNIT)
        return;
    int lv = 0;
    if (skill->isNormal())
        lv = 2;
    if (skill->isExtra())
        lv = 3;
    if (skill->isUltimate())
        lv = 4;
    if (!skill || !cmd)
        return;
    {
        std::vector<std::string> ups = SummonerAbilityLevelMstList::shared()->getAbilityUpMstList(m_310);
        for (size_t i = 0; ups.size() > i; i++) {
            std::vector<std::string> p = SummonerAbilityUpMstList::shared()->getSummonerSkillParams(ups[i], lv);
            commonSkillCommandParamAdd(skill, cmd, p);
        }
    }
    {
        std::vector<std::string> arms = SummonerArmPassiveMstList::shared()->getArmPassiveParams(m_2a8, lv);
        for (size_t i = 0; arms.size() > i; i++) {
            std::vector<std::string> p = SummonerArmPassiveMstList::shared()->getArmPassiveParams(arms[i], lv);
            commonSkillCommandParamAdd(skill, cmd, p);
        }
    }
    {
        std::vector<std::string> ex = SummonerExSkillMstList::shared()->getExSkillParams(m_2c0, lv);
        commonSkillCommandParamAdd(skill, cmd, ex);
    }
    {
        std::vector<std::string> ex = SummonerExSkillMstList::shared()->getExSkillParams(m_2d8, lv);
        commonSkillCommandParamAdd(skill, cmd, ex);
    }
}
std::vector<std::string> BattleUnit::getCommandParams(std::string s) {
    std::vector<std::string> ret;
    std::string sep = ",";
    if (s.find(sep) == std::string::npos) sep = "&";
    ret = CommonUtils::parseList(s, sep);
    ret.push_back("0");
    ret.push_back("0");
    ret.push_back("0");
    return ret;
}
void BattleUnit::setRandomTargetWait(int idx, int val) {
    cocos2d::CCInteger* p = new cocos2d::CCInteger(val);
    p->autorelease();
    cocos2d::CCMutableArray<cocos2d::CCObject*>* list = (cocos2d::CCMutableArray<cocos2d::CCObject*>*)m_588;
    if ((unsigned)idx < list->count()) {
        list->replaceObjectAtIndex(idx, p);
    } else {
        list->addObject(p);
    }
}
std::string BattleUnit::getFeSkillParams() { return m_2f8; }
std::string BattleUnit::getSummonerAbilityParams() { return m_310; }
void BattleUnit::commonSkillCommandParamAdd(BattleUnitSkill* unitSkill, BattleCommandSkill* cmd, std::vector<std::string> params)
{
    int processId = cmd->getProcessID();
    for (size_t i = 0; params.size() > i; i++) {
        std::vector<std::string> list = CommonUtils::parseList(params[i], ":");
        if (list.size() < 2) continue;
        if (processId != CommonUtils::StrToInt(list[0])) continue;
        std::string result;
        std::string param = cmd->getProcessParam();
        if (param != "") {
            std::vector<std::string> base = CommonUtils::split(param, ",");
            std::vector<std::string> add = CommonUtils::split(list[1], ",");
            if (base.size() <= add.size()) {
                for (size_t j = 0; base.size() > j; j++) {
                    if (result != "") result.append(",");
                    result.append(CommonUtils::FloatToString(CommonUtils::StrToFloat(base[j]) + CommonUtils::StrToFloat(add[j]), -1));
                }
                if (result != "") cmd->setProcessParam(result);
            }
        }
    }
}
std::string BattleUnit::getSummonerArmPassiveID() { return m_2a8; }
std::string BattleUnit::getSummonerExSkillID1() { return m_2c0; }
std::string BattleUnit::getSummonerExSkillID2() { return m_2d8; }
void BattleUnit::decRandomTargetWait(int i) {
    if ((unsigned int)i < m_588->count()) {
        cocos2d::CCInteger* w = m_588->getObjectAtIndex(i);
        setRandomTargetWait(i, w->getValue() - 1);
    }
}
int BattleUnit::getRandomTargetWait(int i) {
    if ((unsigned int)i < m_588->count()) return m_588->getObjectAtIndex(i)->getValue();
    return 0;
}
static inline int indexOfUnit(cocos2d::CCMutableArray<BattleUnit*>* list, BattleUnit* unit) {
    if (list->begin() == list->end() || !unit) return 0;
    int i = 0;
    std::vector<BattleUnit*>::iterator it;
    for (it = list->begin(); it != list->end(); ++it, ++i) {
        if (*it == unit) return i;
    }
    return 0;
}
static const std::string s_procEventSep = "@";
static inline bool hasIntParam(cocos2d::CCMutableArray<BattlePassiveParam*>* list, int index) {
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* param = list->getObjectAtIndex(i);
        if (param && param->getIntParam(index)) return true;
    }
    return false;
}
static inline void clearBadState(BattleUnit* target, int state) {
    bool bad = target->m_1f8->isBadState(6);
    if ((state == 6 || state == 7) && bad) {
        target->recoverParalysis();
    }
    if (state == 7) {
        target->m_1f8->clear();
    } else {
        target->m_1f8->clear(state);
    }
}
void BattleUnit::procCommand(int a1, int procId, std::string params, BattleUnit* a4, BattleUnit* target, bool miss, int a7, std::string a8)
{
    std::vector<std::string> p;
    p = getCommandParams(params);

    BattleActionStatus* status = a4->m_4e8;
    int turns = 0;
    bool isUltimate = false;
    bool isDbb = false;
    int rate = 0;
    int element = 0;
    int dmgType = 0;
    bool isSub = false;
    if (a1 == 1) {
        if (a8.length() == 0) {
            a8 = m_238->getDamageFrame();
        }
        isUltimate = m_238->isUltimate();
        isDbb = m_238->isDbb();
        if (a4->m_4f8 && a4->m_4f8->exist(0x40)) {
            if (m_238->isExtra()) {
                rate += a4->m_4f8->getTotalParam(0x40, 1);
            } else if (m_238->isUltimate()) {
                rate += a4->m_4f8->getTotalParam(0x40, 2);
            } else {
                rate += a4->m_4f8->getTotalParam(0x40, 0);
            }
        }
        if (a4->m_4f8 && a4->m_4f8->exist(0x67)) {
            if (m_238->isExtra()) {
                rate += a4->m_4f8->getAttackSkillUpPerByHpCondition(1);
            } else if (m_238->isUltimate()) {
                rate += a4->m_4f8->getAttackSkillUpPerByHpCondition(2);
            } else {
                rate += a4->m_4f8->getAttackSkillUpPerByHpCondition(0);
            }
        }
        if (a4->m_1e8->exist(0x48)) {
            if (m_238->isExtra()) {
                rate += a4->m_1e8->getTotalParam(0x48, 1);
            } else if (m_238->isUltimate()) {
                rate += a4->m_1e8->getTotalParam(0x48, 2);
            } else {
                rate += a4->m_1e8->getTotalParam(0x48, 0);
            }
        }
        if (a4->m_1e8->exist(0x65)) {
            if (m_238->isExtra()) {
                rate += a4->m_1e8->getTotalParam(0x65, 1);
            } else if (m_238->isUltimate()) {
                rate += a4->m_1e8->getTotalParam(0x65, 2);
            } else {
                rate += a4->m_1e8->getTotalParam(0x65, 0);
            }
        }
        element = getActiveSkillElement(target);
        turns = 1;
        dmgType = 2;
    } else if (a1 == 2) {
        if (a8.length() == 0) {
            a8 += "0";
            a8 += ":";
            a8 += "100";
            a8 += ":";
            a8 += CommonUtils::IntToString(2);
            a8 += ":";
            a8 += CommonUtils::IntToString(1);
        }
        turns = 2;
        dmgType = 3;
        isSub = true;
    }

    if (procId == 1) {
        status->setReviseAtkPer(CommonUtils::StrToFloat(p[0]) + rate);
        status->setReviseAtkAdd(CommonUtils::StrToFloat(p[1]));
        status->setReviseCritical(CommonUtils::StrToFloat(p[2]));
        status->setReviseBattleCrystal(CommonUtils::StrToFloat(p[3]));
        status->setReviseHeartCrystal(CommonUtils::StrToFloat(p[4]));
        status->setReviseDamagePer(CommonUtils::StrToFloat(p[5]));
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        DamageParam* dp = calcAttack(a4, target, element, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, element, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 2 || procId == 901) {
        if (miss) return;
        long long heal = GameUtils::getHealHp(p, getTotalHeal(true, true, true), target->getTotalHeal(true, true, true));
        setDamage(dmgType, this, target, a8, DamageParam::create(heal), 2, false, element, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 3) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[3]);
        int v2 = CommonUtils::StrToInt(p[4]);
        cocos2d::CCMutableArray<BattlePassiveParam*>* list = target->m_4f8->getList(0x48);
        if (hasIntParam(list, 0)) v1++;
        std::string s;
        s += p[0];
        s += ",";
        s += p[1];
        s += ",";
        s += p[2];
        target->m_1e8->set(8, turns, 0, s, v1, v2, isUltimate, isDbb);
    }
    if (procId == 4) {
        if (miss) return;
        if (m_220) {
            target->incSkillGage(CommonUtils::StrToInt(p[0]), false, false);
            int cost = target->getSkillCost(target->m_220, false);
            if (target->isHaveExtraSkill()) {
                cost += target->getSkillCost(target->m_228, false);
            }
            if (target->m_230 && target->m_999) {
                cost = target->getSkillCost(target->m_230, false);
            }
            int gauge = CommonUtils::calcPercent((double)cost, (double)CommonUtils::StrToInt(p[1]));
            if (isSub) {
                target->incSkillGage(gauge, false, true);
            } else {
                target->incSkillGage(gauge, false, false);
            }
        }
    }
    if (procId == 5) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[0]);
        int v2 = CommonUtils::StrToInt(p[5]);
        int v3 = CommonUtils::StrToInt(p[6]);
        setStatusChangeBuff(target, 0, turns, v1, CommonUtils::StrToFloat(p[1]), v2, v3, isUltimate, isDbb);
        setStatusChangeBuff(target, 1, turns, v1, CommonUtils::StrToFloat(p[2]), v2, v3, isUltimate, isDbb);
        setStatusChangeBuff(target, 2, turns, v1, CommonUtils::StrToFloat(p[3]), v2, v3, isUltimate, isDbb);
        setStatusChangeBuff(target, 3, turns, v1, CommonUtils::StrToFloat(p[4]), v2, v3, isUltimate, isDbb);
        target->m_4a8 = target->getTotalHeal(true, true, true);
        target->updateHp();
    }
    if (procId == 6) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[3]);
        int v2 = CommonUtils::StrToInt(p[4]);
        int v = CommonUtils::StrToInt(p[0]);
        if (v) target->m_1e8->set(0xa, turns, 0, v, v1, v2, isUltimate, isDbb);
        v = CommonUtils::StrToInt(p[1]);
        if (v) target->m_1e8->set(9, turns, 0, v, v1, v2, isUltimate, isDbb);
        v = CommonUtils::StrToInt(p[2]);
        if (v) target->m_1e8->set(0xb, turns, 0, v, v1, v2, isUltimate, isDbb);
    }
    if (procId == 7) {
        if (miss) return;
        m_5cc = false;
        m_5d4 = false;
        int v = CommonUtils::StrToInt(p[1]);
        target->m_1e8->set(0xc, turns, 0, p[0], -1, v, isUltimate, isDbb);
    }
    if (procId == 8) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[0]);
        int v2 = CommonUtils::StrToInt(p[1]);
        if (target->m_5b4.get() < v1) {
            target->m_5b4 = SafeInt(v1);
        }
        if (target->m_5c0.get() < (float)v2) {
            target->m_5c0 = SafeFloat((float)v2);
        }
        target->updateUnitStatus();
    }
    if (procId == 9) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[0]);
        int v2 = CommonUtils::StrToInt(p[7]);
        int v3 = CommonUtils::StrToInt(p[8]);
        int type = CommonUtils::StrToInt(p[1]);
        if (type) {
            float value = CommonUtils::StrToFloat(p[2]);
            float per = CommonUtils::StrToFloat(p[3]);
            if (value < 0.0f) {
                int resist = target->getDefaultDebuffResist(type);
                resist += target->m_4f8->getTotalParam(0x49, type + 5);
                resist += target->m_1e8->getTotalParam(type + 0x77, 0);
                per = per - CommonUtils::calcPercent((double)per, (double)resist);
                if (per < 0.0f) per = 0.0f;
            }
            if (GameUtils::judgeBattlePercent(per)) {
                setStatusChangeBuff(target, type - 1, turns, v1, value, v2, v3, isUltimate, isDbb);
            }
        }
        type = CommonUtils::StrToInt(p[4]);
        if (type) {
            float value = CommonUtils::StrToFloat(p[5]);
            float per = CommonUtils::StrToFloat(p[6]);
            if (value < 0.0f) {
                int resist = target->getDefaultDebuffResist(type);
                resist += target->m_4f8->getTotalParam(0x49, type + 5);
                resist += target->m_1e8->getTotalParam(type + 0x77, 0);
                per = per - CommonUtils::calcPercent((double)per, (double)resist);
                if (per < 0.0f) per = 0.0f;
            }
            if (GameUtils::judgeBattlePercent(per)) {
                setStatusChangeBuff(target, type - 1, turns, v1, value, v2, v3, isUltimate, isDbb);
            }
        }
    }
    if (procId == 10) {
        if (miss) return;
        for (int i = 0; i < 8; i++) {
            int v = CommonUtils::StrToInt(p[i]);
            if (v) {
                clearBadState(target, v);
            }
        }
    }
    if (procId == 11) {
        if (miss) return;
        for (int i = 0; i < 4; i++) {
            int type = CommonUtils::StrToInt(p[i * 2]);
            float per = CommonUtils::StrToInt(p[i * 2 + 1]);
            if (BattleState::shared()->isPlayChallengeArena()) {
                float cap = ChallengeArenaSettingInfo::shared()->m_34 / 10.0f;
                per *= ChallengeArenaSettingInfo::shared()->m_2c / 1000.0f;
                if (per > cap) per = cap;
            }
            if (type >= 1 && per > 0.0f && judgeBadCondition(type, per, target)) {
                if (this && getType() == 1) {
                    BattleLog::shared()->incBadStateCnt(1);
                }
                target->setBadStateList(type, 3, 0);
            }
        }
    }
    if (procId == 12) {
        if (miss) return;
        float v = CommonUtils::StrToFloat(p[0]);
        if (target->getDeathByMartyr()) return;
        if (target->getTurnCountFromDoom() > 0) return;
        if (target->getDeathByFinalCharge()) return;
        ((PlayerUnit*)target)->revive((int)v);
    }
    if (procId == 13) {
        status->setReviseAtkPer(CommonUtils::StrToFloat(p[0]) + rate);
        status->setReviseAtkAdd(CommonUtils::StrToFloat(p[1]));
        status->setReviseCritical(CommonUtils::StrToFloat(p[2]));
        status->setReviseBattleCrystal(CommonUtils::StrToFloat(p[3]));
        status->setReviseHeartCrystal(CommonUtils::StrToFloat(p[4]));
        int num = CommonUtils::StrToInt(p[5]);
        DamageParam* dp = calcAttack(a4, target, element, false, miss);
        dp->setDamage(dp->getDamage() / num);
        setDamage(dmgType, this, target, a8, dp, 1, false, element, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 14) {
        status->setReviseAtkPer(CommonUtils::StrToFloat(p[0]) + rate);
        status->setReviseAtkAdd(CommonUtils::StrToFloat(p[1]));
        status->setReviseCritical(CommonUtils::StrToFloat(p[2]));
        status->setReviseBattleCrystal(CommonUtils::StrToFloat(p[3]));
        status->setReviseHeartCrystal(CommonUtils::StrToFloat(p[4]));
        status->setReviseDamagePer(CommonUtils::StrToFloat(p[5]));
        int mn = CommonUtils::StrToInt(p[6]);
        status->setDorainHpPer(GameUtils::getBattleRandom(mn, CommonUtils::StrToInt(p[7])));
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        DamageParam* dp = calcAttack(a4, target, element, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, element, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 15) {
        if (miss) return;
        int id = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[5]);
        int v2 = CommonUtils::StrToInt(p[6]);
        if (target->getUnitTypeID() == id) {
            for (int i = 0; i < 4; i++) {
                float v = CommonUtils::StrToFloat(p[i + 1]);
                if (v != 0.0f) {
                    if (v > 0.0f) {
                        target->m_1e8->set((i << 1) | 1, turns, 0, v, v1, v2, isUltimate, isDbb);
                    } else {
                        int buffId;
                        if (target != this) {
                            buffId = (i << 1) + 2;
                        } else {
                            buffId = i + 0x3d;
                            if (buffId == 0x3d || buffId == 0x3e || buffId == 0x3f) buffId = (i << 1) + 2;
                        }
                        target->m_1e8->set(buffId, turns, 0, v, v1, v2, isUltimate, isDbb);
                    }
                }
            }
        }
    }
    if (procId == 16) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[2]);
        int v2 = CommonUtils::StrToInt(p[3]);
        std::string s = p[1];
        int v = CommonUtils::StrToInt(p[0]);
        if (v >= 1) {
            target->m_1e8->set(v + 0x14, turns, 0, s, v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 17) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[6]);
        int v2 = CommonUtils::StrToInt(p[7]);
        for (int i = 0; i < 6; i++) {
            float v = CommonUtils::StrToFloat(p[i]);
            if (v != 0.0f) {
                target->m_1e8->set(0x1e + i, turns, 0, v, v1, v2, isUltimate, isDbb);
            }
        }
    }
    if (procId == 18) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        std::string s = p[0];
        target->m_1e8->set(0x24, turns, 0, s, v1, v2, isUltimate, isDbb);
    }
    if (procId == 19) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        cocos2d::CCMutableArray<BattlePassiveParam*>* list = target->m_4f8->getList(0x48);
        if (hasIntParam(list, 1)) v1++;
        std::string s = p[0];
        target->m_1e8->set(0x25, turns, 0, s, v1, v2, isUltimate, isDbb);
    }
    if (procId == 20) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[3]);
        int v2 = CommonUtils::StrToInt(p[4]);
        std::string s;
        s += p[0];
        s += ",";
        s += p[1];
        s += ",";
        s += p[2];
        target->m_1e8->set(0x26, turns, 0, s, v1, v2, isUltimate, isDbb);
    }
    if (procId == 22) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        std::string s = p[0];
        target->m_1e8->set(0x27, turns, 0, s, v1, v2, isUltimate, isDbb);
    }
    if (procId == 23) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[6]);
        int v2 = CommonUtils::StrToInt(p[7]);
        for (int i = 0; i < 6; i++) {
            if (p[i] != "0") {
                target->m_1e8->set(0x28 + i, turns, 0, p[i], v1, v2, isUltimate, isDbb);
            }
        }
    }
    if (procId == 24) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[4]);
        int v2 = CommonUtils::StrToInt(p[5]);
        for (int i = 0; i < 3; i++) {
            if (p[i + 1] != "0") {
                std::string s = p[0];
                s += ",";
                s += p[i + 1];
                target->m_1e8->set(0x2e + i, turns, 0, s, v1, v2, isUltimate, isDbb);
            }
        }
    }
    if (procId == 25) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[6]);
        int v2 = CommonUtils::StrToInt(p[7]);
        std::string s;
        s += p[0];
        s += ",";
        s += p[1];
        s += ",";
        s += p[2];
        s += ",";
        s += p[3];
        s += ",";
        s += p[4];
        s += ",";
        s += p[5];
        s += ",";
        target->m_1e8->set(0x31, turns, 0, s, v1, v2, isUltimate, isDbb);
    }
    if (procId == 26) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[7]);
        int v2 = CommonUtils::StrToInt(p[8]);
        std::string s;
        s += p[0];
        s += ",";
        s += p[1];
        s += ",";
        s += p[2];
        s += ",";
        s += p[3];
        s += ",";
        s += p[4];
        s += ",";
        s += p[5];
        s += ",";
        s += p[6];
        s += ",";
        target->m_1e8->set(0x32, turns, 0, s, v1, v2, isUltimate, isDbb);
    }
    if (procId == 27) {
        status->setReviseAtkPer(CommonUtils::StrToFloat(p[3]) + rate);
        status->setReviseAtkAdd(CommonUtils::StrToFloat(p[4]));
        status->setReviseCritical(CommonUtils::StrToFloat(p[5]));
        status->setReviseBattleCrystal(CommonUtils::StrToFloat(p[6]));
        status->setReviseHeartCrystal(CommonUtils::StrToFloat(p[7]));
        status->setReviseDamagePer(CommonUtils::StrToFloat(p[8]));
        int mn = CommonUtils::StrToInt(p[0]);
        int hpRate = GameUtils::getBattleRandom(mn, CommonUtils::StrToInt(p[1]));
        float per = CommonUtils::StrToFloat(p[2]);
        float resistPer = target->getDamageResist(0);
        per = per - CommonUtils::calcPercent((double)per, (double)resistPer);
        if (per < 0.0f) per = 0.0f;
        long long total;
        bool crit = false;
        bool guard = false;
        if (GameUtils::judgeBattlePercent(per)) {
            float dmg = (long long)CommonUtils::calcPercent((double)target->getTotalMaxHp(false, true), (double)hpRate);
            float cut = 0.0f;
            if (target->m_1e8->isElemBarrier()) {
                cut = target->m_1e8->elemBarrierDamage(dmg, miss);
                dmg = CommonUtils::calcPercent((double)dmg, (double)-cut) + dmg;
                if (dmg < 0.0f) dmg = 0.0f;
            }
            long long damage = dmg;
            int elem = getElement();
            dmg = damage;
            if (damage && FUNC_UNIT_VIRTUALLY) {
                int resist = 0;
                switch (elem) {
                case 1: resist = target->m_ad0[5]; break;
                case 2: resist = target->m_ad0[7]; break;
                case 3: resist = target->m_ad0[4]; break;
                case 4: resist = target->m_ad0[6]; break;
                case 5: resist = target->m_ad0[9]; break;
                case 6: resist = target->m_ad0[8]; break;
                }
                if (resist) dmg = dmg - CommonUtils::calcPercent((double)dmg, (double)resist);
            }
            float decPer = 0.0f;
            decPer -= target->m_4f8->getDecDamagePer(a4, target->getElement(), true);
            if (a4->m_4e8->getProcId() != 10020) {
                decPer -= target->m_1e8->getDecDamagePer(false);
            }
            int passive = 0;
            if (target->m_4f8) {
                cocos2d::CCMutableArray<BattlePassiveParam*>* list = target->m_4f8->getList(0x2718);
                for (unsigned int i = 0; i < list->count(); i++) {
                    BattlePassiveParam* param = list->getObjectAtIndex(i);
                    if (GameUtils::judgeBattlePercent(param->getParam(1))) {
                        passive += param->getParam(0);
                    }
                }
            }
            long long d = dmg;
            if (target->m_1e8) {
                passive = target->m_1e8->resistDamagePassiveModifierByBuff(passive, 0x291a);
            }
            float per2 = decPer - passive;
            total = CommonUtils::calcPercent((double)d, (double)per2) + d;
        } else {
            crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
            total = calcAttack(a4, target, element, crit, miss)->getDamage();
            guard = true;
        }
        DamageParam* dp = DamageParam::create(total);
        dp->setStrongResistRate(1.0f);
        setDamage(dmgType, this, target, a8, dp, 1, crit, element, miss, guard, true, false, false, per, hpRate, false);
    }
    if (procId == 28) {
        float dmg = CommonUtils::StrToInt(p[0]);
        float cut = 0.0f;
        if (target->m_1e8->isElemBarrier()) {
            cut = target->m_1e8->elemBarrierDamage(dmg, miss);
            dmg = CommonUtils::calcPercent((double)dmg, (double)-cut) + dmg;
            if (dmg < 0.0f) dmg = 0.0f;
        }
        int damage = dmg;
        int elem = getElement();
        dmg = damage;
        if (damage && FUNC_UNIT_VIRTUALLY) {
            int resist = 0;
            switch (elem) {
            case 1: resist = target->m_ad0[5]; break;
            case 2: resist = target->m_ad0[7]; break;
            case 3: resist = target->m_ad0[4]; break;
            case 4: resist = target->m_ad0[6]; break;
            case 5: resist = target->m_ad0[9]; break;
            case 6: resist = target->m_ad0[8]; break;
            }
            if (resist) dmg = dmg - CommonUtils::calcPercent((double)dmg, (double)resist);
        }
        int d = dmg;
        float decPer = 0.0f;
        decPer -= target->m_4f8->getDecDamagePer(a4, target->getElement(), true);
        if (a4->m_4e8->getProcId() != 10020) {
            decPer -= target->m_1e8->getDecDamagePer(false);
        }
        DamageParam* dp = DamageParam::create((int)(CommonUtils::calcPercent((double)d, (double)decPer) + d));
        dp->setStrongResistRate(1.0f);
        setDamage(dmgType, this, target, a8, dp, 1, false, element, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 29) {
        status->setReviseAtkPer(CommonUtils::StrToFloat(p[3]) + rate);
        status->setReviseAtkAdd(CommonUtils::StrToFloat(p[4]));
        status->setReviseCritical(CommonUtils::StrToFloat(p[5]));
        status->setReviseBattleCrystal(CommonUtils::StrToFloat(p[6]));
        status->setReviseHeartCrystal(CommonUtils::StrToFloat(p[7]));
        status->setReviseDamagePer(CommonUtils::StrToFloat(p[8]));
        std::string s;
        for (int i = 0; i < 3; i++) {
            int v = CommonUtils::StrToInt(p[i]);
            if (v) {
                if (v >= 7) {
                    for (int j = 1; j < 7; j++) {
                        s += CommonUtils::IntToString(j);
                        s += ",";
                    }
                    break;
                }
                s += p[i];
                s += ",";
            }
        }
        status->setSubElements(s);
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        element = getActiveSkillElement(target);
        DamageParam* dp = calcAttack(a4, target, element, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, element, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 30) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[6]);
        int v2 = CommonUtils::StrToInt(p[7]);
        for (int i = 0; i < 6; i++) {
            if (p[i] != "0") {
                int v = CommonUtils::StrToInt(p[i]);
                target->m_1e8->set(v + 0x32, turns, 0, std::string(), v1, v2, isUltimate, isDbb);
            }
        }
    }
    if (procId == 31) {
        if (miss) return;
        if (a4 != target) {
            target->incSkillGage(CommonUtils::StrToInt(p[0]), false, false);
            int cost = target->getSkillCost(target->m_220, false);
            if (target->isHaveExtraSkill() && target->isUseSkill()) {
                cost = target->getSkillCost(target->m_228, false);
            }
            target->incSkillGage((int)CommonUtils::calcPercent((double)cost, (double)CommonUtils::StrToInt(p[1])), false, false);
        }
    }
    if (procId == 32) {
        if (miss) return;
        m_3a0 = CommonUtils::StrToInt(p[0]);
        if (target->getType() == 2) {
            BattleState::shared()->getBattleManager()->resetEnemyStatus();
        }
    }
    if (procId == 33) {
        if (miss) return;
        if (target->m_1e8->exist(0x2778)) return;
        if (target->m_1e8->exist(0x2919)) return;
        if (GameUtils::judgeBattlePercent(CommonUtils::StrToFloat(p[0]))) {
            target->clearUpBuffList();
            if (p.size() >= 2) {
                int se = CommonUtils::StrToInt(p[1]);
                cocos2d::CCRect rect = target->getEffectDispRect();
                GameUtils::playEffectWithGroupID(3, "2040", rect, se, 2000);
            }
        }
    }
    if (procId == 34) {
        if (miss) return;
        if (target->m_1e8->exist(0x2779)) return;
        if (CommonUtils::judgePercent((float)CommonUtils::StrToInt(p[4]))) {
            int a = CommonUtils::StrToInt(p[0]);
            int b = CommonUtils::StrToInt(p[1]);
            int c = CommonUtils::StrToInt(p[2]);
            int d = CommonUtils::StrToInt(p[3]);
            int dec = GameUtils::getBattleRandom(a, b);
            int per = GameUtils::getBattleRandom(c, d);
            if (per >= 1) {
                int gauge = target->m_200.get();
                if (target->isHaveExtraSkill()) {
                    gauge += target->m_20c.get();
                }
                dec = CommonUtils::calcPercent((double)gauge, (double)per) + dec;
            }
            target->decSkillGage(dec);
            if (p.size() >= 6) {
                int se = CommonUtils::StrToInt(p[5]);
                cocos2d::CCRect rect = target->getEffectDispRect();
                GameUtils::playEffectWithGroupID(3, "2050", rect, se, 2000);
            }
        }
    }
    if (procId == 36) {
        if (miss) return;
        if (target->m_1e8->exist(0x2775)) return;
        float chance = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int se = CommonUtils::StrToInt(p[2]);
        if (CommonUtils::judgePercent(chance)) {
            target->m_1e8->set(0x3c, turns, 0, std::string(), v1, se, isUltimate, isDbb);
            cocos2d::CCRect rect = target->getEffectDispRect();
            GameUtils::playEffectWithGroupID(3, "2060", rect, se, 2000);
            target->resetSkillGage();
            target->updateSkillGage();
        }
    }
    if (procId == 37) {
        if (miss) return;
        std::string s = p[0];
        int id = CommonUtils::StrToInt(p[1]);
        float x = CommonUtils::StrToFloat(p[2]) * 0.5f;
        float y = CommonUtils::StrToFloat(p[3]) * 0.5f;
        int flag = CommonUtils::StrToInt(p[4]);
        int noName = CommonUtils::StrToInt(p[5]);
        float offset = 0.0f;
        y += offset;
        MonsterParty* party = (MonsterParty*)BattleState::shared()->getMissionBattleManager()->getMonsterParty();
        if (!party->existUnit(x, y)) {
            MonsterUnit* monster = party->entryReinforcement(s, id, x, y, flag != 0);
            if (!noName && monster) {
                monster->setMonsterName(monster->getMonsterMst()->getMonsterName());
                monster->setNameFlg(true);
            }
        }
    }
    if (procId == 38) {
        if (miss) return;
        for (int i = 0; i < 9; i++) {
            int v = CommonUtils::StrToInt(p[i]);
            if (v) {
                if (v >= 7) {
                    switch (v) {
                    case 7:
                    case 10:
                        target->clearBuff(2);
                        target->clearBuff(0x11);
                    }
                    switch (v) {
                    case 8:
                    case 10:
                        target->clearBuff(4);
                        target->clearBuff(0x12);
                    }
                    switch (v) {
                    case 9:
                    case 10:
                        target->clearBuff(6);
                        target->clearBuff(0x13);
                    }
                } else {
                    clearBadState(target, v);
                }
            }
        }
    }
    if (procId == 39) {
        if (miss) return;
        std::string s = p[6];
        int v1 = CommonUtils::StrToInt(p[7]);
        int v2 = CommonUtils::StrToInt(p[8]);
        for (int i = 0; i < 6; i++) {
            int v = CommonUtils::StrToInt(p[i]);
            if (v >= 1) {
                target->m_1e8->set(v + 0x14, turns, 0, s, v1, v2, isUltimate, isDbb);
            }
        }
    }
    if (procId == 902) {
        if (miss) return;
        for (int i = 0; i < 4; i++) {
            if (CommonUtils::StrToFloat(p[i]) > 0.0f) {
                target->m_1f0->set(i + 1000, p[i]);
            }
        }
    }
    if (procId == 907) {
        if (miss) return;
        target->m_1f0->set(0x3ec, p[0]);
    }
    if (procId == 42) {
        int mn = CommonUtils::StrToInt(p[0]);
        int mx = CommonUtils::StrToInt(p[1]);
        int add = CommonUtils::StrToInt(p[2]);
        int keep = CommonUtils::StrToInt(p[6]);
        long long damage = 0;
        damage += CommonUtils::calcPercent((double)target->getTotalMaxHp(false, true), (double)GameUtils::getBattleRandom(mn, mx));
        damage += add;
        if (keep && damage >= target->getHp()) damage = target->getHp() - 1;
        setDamage(dmgType, this, target, a8, DamageParam::create(damage), 1, false, 0, miss, true, true, false, false, 0.0f, 0, false);
        if (!miss && !m_8fc) {
            int per1 = CommonUtils::StrToInt(p[3]);
            int per2 = CommonUtils::StrToInt(p[4]);
            int keep2 = CommonUtils::StrToInt(p[5]);
            std::string frame = p[7];
            long long self = 0;
            self += CommonUtils::calcPercent((double)getTotalMaxHp(false, true), (double)per1);
            self += CommonUtils::calcPercent((double)getHp(), (double)per2);
            if (keep2 && self >= getHp()) self = getHp() - 1;
            std::string s = "";
            s += frame + ":";
            s += "100:";
            s += CommonUtils::IntToString(2) + ":";
            s += CommonUtils::IntToString(1);
            m_8fc = true;
            setDamage(dmgType, this, this, s, DamageParam::create(self), 1, false, 0, false, true, true, false, false, 0.0f, 0, false);
        }
    }
    if (procId == 40) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[8]);
        int v2 = CommonUtils::StrToInt(p[9]);
        for (int i = 0; i < 4; i++) {
            int v = CommonUtils::StrToInt(p[i * 2]);
            std::string s = p[i * 2 + 1];
            if (v) {
                std::string value = s;
                target->m_1e8->set(v + 0x3f, turns, 0, value, v1, v2, isUltimate, isDbb);
            }
        }
    }
    if (procId == 43) {
        BattleParty* party = target->getMyParty();
        if (!party->isUseOverDriveGageIncItem()) return;
        if (miss) return;
        int v = CommonUtils::StrToInt(p[0]);
        if (a1 == 1 && m_238) {
            int mod = 0;
            if (m_238->isUltimate()) {
                float k = DefineMst::shared()->getDBBCrystalValueOverdriveModifierUBB();
                mod = k * getMyParty()->getUBBActivationCountTotalForODModifier();
                getMyParty()->incrementUBBActivationCountTotalForODModifier();
            } else if (m_238->isNormal() || m_238->isExtra()) {
                float k = DefineMst::shared()->getDBBCrystalValueOverdriveModifierBBSBB();
                mod = k * getMyParty()->getBBSBBActivationCountTotalForODModifier();
                getMyParty()->incrementBBSBBActivationCountTotalForODModifier();
            }
            v = v - mod;
            if (v < 0) v = 0;
        }
        int gauge = CommonUtils::calcPercent((double)party->getOverDriveGageLimit(), (double)v);
        target->getMyParty()->incOverDriveGage(gauge);
    }
    if (procId == 44) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[5]);
        int v2 = CommonUtils::StrToInt(p[6]);
        std::string s = p[0] + "," + p[1] + "," + p[2] + "," + p[4] + "," + CommonUtils::IntToString(indexOfUnit((cocos2d::CCMutableArray<BattleUnit*>*)a4->getMyParty()->getBattleUnitList(), a4));
        if (CommonUtils::judgePercent(CommonUtils::StrToInt(p[3]))) {
            target->m_1e8->set(0x47, 1, 0, s, v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 45) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[3]);
        int v2 = CommonUtils::StrToInt(p[4]);
        std::string s = p[0] + "," + p[1] + "," + p[2];
        bool up = true;
        if (CommonUtils::StrToInt(p[0]) < 0) up = false;
        if (CommonUtils::StrToInt(p[1]) < 0) up = false;
        if (CommonUtils::StrToInt(p[2]) < 0) up = false;
        if (up) {
            target->m_1e8->set(0x48, 1, 0, s, v1, v2, isUltimate, isDbb);
        } else {
            target->m_1e8->set(0x65, 1, 0, s, v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 46) {
        if (!GameUtils::judgeBattlePercent(CommonUtils::StrToInt(p[2]))) {
            status->setReviseAtkPer(CommonUtils::StrToFloat(p[3]) + rate);
            status->setReviseAtkAdd(CommonUtils::StrToFloat(p[4]));
            status->setReviseCritical(CommonUtils::StrToFloat(p[5]));
            status->setReviseBattleCrystal(CommonUtils::StrToFloat(p[6]));
            status->setReviseHeartCrystal(CommonUtils::StrToFloat(p[7]));
            status->setReviseDamagePer(CommonUtils::StrToFloat(p[8]));
            bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
            DamageParam* dp = calcAttack(a4, target, element, crit, miss);
            setDamage(dmgType, this, target, a8, dp, 1, crit, element, miss, true, true, false, false, 0.0f, 0, false);
        } else {
            int mn = CommonUtils::StrToInt(p[0]);
            int mx = CommonUtils::StrToInt(p[1]);
            int keep = CommonUtils::StrToInt(p[9]);
            int hpRate = GameUtils::getBattleRandom(mn, mx);
            float dmg = (long long)CommonUtils::calcPercent((double)target->getHp(), (double)hpRate);
            float cut = 0.0f;
            if (target->m_1e8->isElemBarrier()) {
                cut = target->m_1e8->elemBarrierDamage(dmg, miss);
                dmg = CommonUtils::calcPercent((double)dmg, (double)-cut) + dmg;
                if (dmg < 0.0f) dmg = 0.0f;
            }
            long long damage = dmg;
            int elem = getElement();
            dmg = damage;
            if (damage && FUNC_UNIT_VIRTUALLY) {
                int resist = 0;
                switch (elem) {
                case 1: resist = target->m_ad0[5]; break;
                case 2: resist = target->m_ad0[7]; break;
                case 3: resist = target->m_ad0[4]; break;
                case 4: resist = target->m_ad0[6]; break;
                case 5: resist = target->m_ad0[9]; break;
                case 6: resist = target->m_ad0[8]; break;
                }
                if (resist) dmg = dmg - CommonUtils::calcPercent((double)dmg, (double)resist);
            }
            long long d = dmg;
            if (!keep && target->getHp() <= d) d = target->getHp() - 1;
            int passive = 0;
            if (target->m_4f8) {
                cocos2d::CCMutableArray<BattlePassiveParam*>* list = target->m_4f8->getList(0x2718);
                for (unsigned int i = 0; i < list->count(); i++) {
                    BattlePassiveParam* param = list->getObjectAtIndex(i);
                    if (GameUtils::judgeBattlePercent(param->getParam(1))) {
                        passive += param->getParam(0);
                    }
                }
            }
            if (target->m_1e8) {
                passive = target->m_1e8->resistDamagePassiveModifierByBuff(passive, 0x291a);
            }
            int per2 = -passive;
            long long total = CommonUtils::calcPercent((double)d, (double)per2) + d;
            DamageParam* dp = DamageParam::create(total);
            dp->setStrongResistRate(1.0f);
            setDamage(dmgType, this, target, a8, dp, 1, false, element, miss, false, true, false, false, 0.0f, 0, false);
        }
    }
    if (procId == 48) {
        int mn = CommonUtils::StrToInt(p[0]);
        int mx = CommonUtils::StrToInt(p[1]);
        int mn2 = CommonUtils::StrToInt(p[2]);
        int mx2 = CommonUtils::StrToInt(p[3]);
        int add = CommonUtils::StrToInt(p[4]);
        int keep = CommonUtils::StrToInt(p[6]);
        if (GameUtils::judgeBattlePercent(CommonUtils::StrToInt(p[5]))) {
            long long damage = 0;
            damage += CommonUtils::calcPercent((double)target->getMaxHp(), (double)GameUtils::getBattleRandom(mn, mx));
            long long hp = target->getHp();
            damage = CommonUtils::calcPercent((double)hp, (double)GameUtils::getBattleRandom(mn2, mx2)) + damage;
            damage += add;
            if (!keep && damage >= target->getHp()) {
                damage = target->getHp() - 1;
                if (target->isShielded()) target->m_1e8->removeObject(0x2712, 0);
            }
            setDamage(dmgType, this, target, a8, DamageParam::create(damage), 1, false, element, miss, false, true, true, false, 0.0f, 0, false);
        }
    }
    if (procId == 47) {
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int rev = CommonUtils::StrToInt(p[2]);
        float maxHp = a4->getMaxHp();
        int per = CommonUtils::getPercent(maxHp, a4->getHp());
        double range = v1 - v0;
        int rest = 100 - per;
        float add = v0 + CommonUtils::calcPercent(range, (double)(rev == 0 ? per : rest));
        status->setReviseAtkPer(rate + add);
        status->setReviseAtkAdd(CommonUtils::StrToFloat(p[3]));
        status->setReviseCritical(CommonUtils::StrToFloat(p[4]));
        status->setReviseBattleCrystal(CommonUtils::StrToFloat(p[5]));
        status->setReviseHeartCrystal(CommonUtils::StrToFloat(p[6]));
        status->setReviseDamagePer(CommonUtils::StrToFloat(p[7]));
        status->setProcId(0x2f);
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        DamageParam* dp = calcAttack(a4, target, element, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, element, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 49) {
        if (miss) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        if (GameUtils::judgeBattlePercent(v0)) {
            std::string s = "";
            s += CommonUtils::IntToString(v2) + s_procEventSep;
            s += a8;
            target->setBattleEvent(target, 2, v1, s);
        }
    }
    if (procId == 50) {
        if (miss) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int v3 = CommonUtils::StrToInt(p[3]);
        int v4 = CommonUtils::StrToInt(p[4]);
        std::string s = "";
        s += CommonUtils::IntToString(v0) + ",";
        s += CommonUtils::IntToString(v1) + ",";
        s += CommonUtils::IntToString(v2);
        target->m_1e8->set(0x49, 1, 0, s, v3, v4, isUltimate, isDbb);
    }
    if (procId == 51) {
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int v3 = CommonUtils::StrToInt(p[3]);
        int v4 = CommonUtils::StrToInt(p[4]);
        int v5 = CommonUtils::StrToInt(p[5]);
        int v6 = CommonUtils::StrToInt(p[6]);
        int v7 = CommonUtils::StrToInt(p[7]);
        int v8 = CommonUtils::StrToInt(p[8]);
        std::string s = "";
        if (v0 < 0) {
            s += CommonUtils::IntToString(v0) + ",";
            s += CommonUtils::IntToString(v3) + ",";
            s += CommonUtils::IntToString(v6);
            target->m_1e8->set(0x4a, 1, 0, s, v7, v8, isUltimate, isDbb);
        }
        if (v1 < 0) {
            s += CommonUtils::IntToString(v1) + ",";
            s += CommonUtils::IntToString(v4) + ",";
            s += CommonUtils::IntToString(v6);
            target->m_1e8->set(0x4b, 1, 0, s, v7, v8, isUltimate, isDbb);
        }
        if (v2 < 0) {
            s += CommonUtils::IntToString(v2) + ",";
            s += CommonUtils::IntToString(v5) + ",";
            s += CommonUtils::IntToString(v6);
            target->m_1e8->set(0x4c, 1, 0, s, v7, v8, isUltimate, isDbb);
        }
    }
    if (procId == 52) {
        if (miss) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        target->m_1e8->set(0x4d, 1, 0, v0, v1, v2, isUltimate, isDbb);
    }
    if (procId == 53) {
        int v1 = CommonUtils::StrToInt(p[6]);
        int v2 = CommonUtils::StrToInt(p[7]);
        for (int i = 0; i < 6; i++) {
            int v = CommonUtils::StrToInt(p[i]);
            if (v) target->m_1e8->set(0x4e + i, 1, 0, v, v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 54) {
        if (miss) return;
        float value = CommonUtils::StrToFloat(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        target->m_1e8->set(0x54, 1, 0, value, v1, v2, isUltimate, isDbb);
    }
    if (procId == 55) {
        if (miss) return;
        float value = CommonUtils::StrToFloat(p[6]);
        int v1 = CommonUtils::StrToInt(p[7]);
        int v2 = CommonUtils::StrToInt(p[8]);
        int v = CommonUtils::StrToInt(p[0]);
        if (v >= 1) target->m_1e8->set(v + 0x54, 1, 0, value, v1, v2, isUltimate, isDbb);
        v = CommonUtils::StrToInt(p[1]);
        if (v >= 1) target->m_1e8->set(v + 0x54, 1, 0, value, v1, v2, isUltimate, isDbb);
        v = CommonUtils::StrToInt(p[2]);
        if (v >= 1) target->m_1e8->set(v + 0x54, 1, 0, value, v1, v2, isUltimate, isDbb);
        v = CommonUtils::StrToInt(p[3]);
        if (v >= 1) target->m_1e8->set(v + 0x54, 1, 0, value, v1, v2, isUltimate, isDbb);
        v = CommonUtils::StrToInt(p[4]);
        if (v >= 1) target->m_1e8->set(v + 0x54, 1, 0, value, v1, v2, isUltimate, isDbb);
        v = CommonUtils::StrToInt(p[5]);
        if (v >= 1) target->m_1e8->set(v + 0x54, 1, 0, value, v1, v2, isUltimate, isDbb);
    }
    if (procId == 56) {
        if (miss) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int v3 = CommonUtils::StrToInt(p[3]);
        std::string s = "";
        s += CommonUtils::IntToString(v0) + ",";
        s += CommonUtils::IntToString(v1);
        target->m_1e8->set(0x5b, 1, 0, s, v2, v3, isUltimate, isDbb);
    }
    if (procId == 62) {
        if (miss) return;
        std::string x = p[0];
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int v3 = CommonUtils::StrToInt(p[3]);
        int v4 = CommonUtils::StrToInt(p[4]);
        std::string s = "";
        s += x + ",";
        s += CommonUtils::IntToString(v1) + ",";
        s += CommonUtils::IntToString(v1) + ",";
        s += CommonUtils::IntToString(v2) + ",";
        s += CommonUtils::IntToString(v3);
        target->m_1e8->elemBarrierRemove();
        int elem = CommonUtils::StrToInt(x);
        if (elem >= 1 && elem <= 6) {
            target->m_1e8->set(elem + 0x5e, 1, 0, s, -1, v4, isUltimate, isDbb);
        }
    }
    if (procId == 57) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[4]);
        int v2 = CommonUtils::StrToInt(p[5]);
        int n0 = CommonUtils::StrToInt(p[0]);
        int n1 = CommonUtils::StrToInt(p[1]);
        if (n0 || n1) {
            std::string s = "";
            s += CommonUtils::IntToString(n0) + ",";
            s += CommonUtils::IntToString(n1);
            target->m_1e8->set(0x5c, 1, 0, s, v1, v2, isUltimate, isDbb);
        }
        int n2 = CommonUtils::StrToInt(p[2]);
        int n3 = CommonUtils::StrToInt(p[3]);
        if (n2 || n3) {
            std::string s = "";
            s += CommonUtils::IntToString(n2) + ",";
            s += CommonUtils::IntToString(n3);
            target->m_1e8->set(0x5d, 1, 0, s, v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 58) {
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int v3 = CommonUtils::StrToInt(p[3]);
        if (GameUtils::judgeBattlePercent(v1)) {
            std::string s = "";
            s += CommonUtils::IntToString(v0);
            target->m_1e8->set(0x5e, 1, 0, s, v2, v3, isUltimate, isDbb);
        }
    }
    if (procId == 60) {
        float atk = CommonUtils::StrToFloat(p[2]);
        std::string x = p[0];
        std::vector<std::string> list = CommonUtils::parseList(x, "&");
        size_t i = 0;
        bool bad = false;
        for (; list.size() > i; i++) {
            int id = CommonUtils::StrToInt(list[i]);
            bad |= target->m_1f8->isBadState(id);
        }
        if (bad) atk += CommonUtils::StrToFloat(p[1]);
        status->setReviseAtkPer(atk);
        status->setReviseAtkAdd(CommonUtils::StrToFloat(p[3]));
        status->setReviseCritical(CommonUtils::StrToFloat(p[4]));
        status->setReviseBattleCrystal(CommonUtils::StrToFloat(p[5]));
        status->setReviseHeartCrystal(CommonUtils::StrToFloat(p[6]));
        status->setReviseDamagePer(CommonUtils::StrToFloat(p[7]));
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        DamageParam* dp = calcAttack(a4, target, element, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, element, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 61) {
        int v1 = CommonUtils::StrToInt(p[0]);
        int v2 = CommonUtils::StrToInt(p[1]);
        BattleParty* party = a4->getMyParty();
        if (a7 == 0 && miss) {
            float sum = 0.0f;
            int cnt = 0;
            for (int i = 0; i < 6; i++) {
                BattleUnit* u = party->getBattleUnitWithPosition(i);
                if (u != this) {
                    cnt++;
                    if (u && u->m_198 != 9 && !u->m_408) sum += u->getSkillGagePer();
                }
            }
            float avg = sum / cnt;
            m_9d8 = v1 + CommonUtils::calcPercent((double)(v2 - v1), (double)avg);
        }
        status->setReviseAtkPer(m_9d8 + rate);
        status->setReviseAtkAdd(CommonUtils::StrToFloat(p[2]));
        status->setReviseCritical(CommonUtils::StrToFloat(p[3]));
        status->setReviseBattleCrystal(CommonUtils::StrToFloat(p[4]));
        status->setReviseHeartCrystal(CommonUtils::StrToFloat(p[5]));
        status->setReviseDamagePer(CommonUtils::StrToFloat(p[6]));
        status->setProcId(61);
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        DamageParam* dp = calcAttack(a4, target, element, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, element, miss, true, true, false, false, 0.0f, 0, false);
        if (miss) {
            for (int i = 0; i < party->getCount(); i++) {
                BattleUnit* u = party->getBattleUnit(i);
                u->m_200 = 0;
                u->m_20c = 0;
                u->m_218 = 0;
            }
        }
    }
    if (procId == 63) {
        if (miss) return;
        std::vector<std::string> list = CommonUtils::parseList(p[0], "&");
        int chance = CommonUtils::StrToInt(p[1]);
        int se = CommonUtils::StrToInt(p[2]);
        if (GameUtils::judgeBattlePercent(chance)) {
            target->clearUpBuffList(list);
            cocos2d::CCRect rect = target->getEffectDispRect();
            GameUtils::playEffectWithGroupID(3, "2040", rect, se, 2000);
        }
    }
    if (procId == 64) {
        status->setReviseAtkPer(CommonUtils::StrToInt(p[0]) + rate);
        status->setReviseAtkAdd(CommonUtils::StrToInt(p[3]));
        status->setReviseCritical(CommonUtils::StrToInt(p[4]));
        status->setReviseBattleCrystal(CommonUtils::StrToInt(p[5]));
        status->setReviseHeartCrystal(CommonUtils::StrToInt(p[6]));
        status->setReviseDamagePer(CommonUtils::StrToInt(p[7]));
        int per = CommonUtils::StrToInt(p[1]);
        int max = CommonUtils::StrToInt(p[2]);
        int cnt = m_9dc;
        if (cnt >= 1) {
            if (cnt > max) cnt = max;
            status->incReviseAtkPer(cnt * per);
        }
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        DamageParam* dp = calcAttack(a4, target, element, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, element, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 65) {
        if (miss) return;
        int x0 = CommonUtils::StrToInt(p[0]);
        int x1 = CommonUtils::StrToInt(p[1]);
        int x2 = CommonUtils::StrToInt(p[2]);
        target->m_1e8->set(0x6e, 1, 0, x0, x1, x2, isUltimate, isDbb);
    }
    if (procId == 66) {
        if (miss) return;
        int hp = CommonUtils::StrToInt(p[0]);
        int per = CommonUtils::StrToInt(p[1]);
        if ((target->m_198 == 9 || target->m_408) && GameUtils::judgeBattlePercent(per)) {
            if (target->getDeathByMartyr()) return;
            if (target->getTurnCountFromDoom() > 0) return;
            if (target->getDeathByFinalCharge()) return;
            if (target->getType() == 1) {
                ((PlayerUnit*)target)->revive(hp);
            } else {
                target->revive(hp, true);
            }
            if (m_400->isArena()) {
                target->arenaDeadInfoDel(target);
            }
        }
    }
    if (procId == 67) {
        if (miss) return;
        int x0 = CommonUtils::StrToInt(p[0]);
        int x1 = CommonUtils::StrToInt(p[1]);
        int x2 = CommonUtils::StrToInt(p[2]);
        int x3 = CommonUtils::StrToInt(p[3]);
        int x4 = CommonUtils::StrToInt(p[4]);
        std::string s = "";
        s += CommonUtils::IntToString(x0) + ",";
        s += CommonUtils::IntToString(x1) + ",";
        s += CommonUtils::IntToString(x2) + ",";
        target->m_1e8->set(0x6f, 1, 0, s, x3, x4, isUltimate, isDbb);
    }
    if (procId == 68) {
        if (miss) return;
        int x0 = CommonUtils::StrToInt(p[0]);
        int x1 = CommonUtils::StrToInt(p[1]);
        int x2 = CommonUtils::StrToInt(p[2]);
        target->m_1e8->set(0x71, 1, 0, x0, x1, x2, isUltimate, isDbb);
    }
    if (procId == 69) {
        if (miss) return;
        int x0 = CommonUtils::StrToInt(p[0]);
        int x1 = CommonUtils::StrToInt(p[1]);
        int x2 = CommonUtils::StrToInt(p[2]);
        int x3 = CommonUtils::StrToInt(p[3]);
        std::string s = "";
        s += CommonUtils::IntToString(x0) + ",";
        s += CommonUtils::IntToString(x1) + ",";
        target->m_1e8->set(0x72, 1, 0, s, x2, x3, isUltimate, isDbb);
    }
    if (procId == 70) {
        if (miss) return;
        int x0 = CommonUtils::StrToInt(p[0]);
        int x1 = CommonUtils::StrToInt(p[1]);
        int x2 = CommonUtils::StrToInt(p[2]);
        int x3 = CommonUtils::StrToInt(p[3]);
        int x4 = CommonUtils::StrToInt(p[4]);
        int x5 = CommonUtils::StrToInt(p[5]);
        int x6 = CommonUtils::StrToInt(p[6]);
        int a7 = CommonUtils::StrToInt(p[7]);
        std::string s = "";
        s += CommonUtils::IntToString(x0) + ",";
        s += CommonUtils::IntToString(x1) + ",";
        s += CommonUtils::IntToString(x2) + ",";
        s += CommonUtils::IntToString(x3) + ",";
        s += CommonUtils::IntToString(x4) + ",";
        s += CommonUtils::IntToString(x5) + ",";
        target->m_1e8->set(0x73, 1, 0, s, x6, a7, isUltimate, isDbb);
    }
    if (procId == 71) {
        if (miss) return;
        if (target->m_1e8->exist(0x2779)) return;
        int x0 = CommonUtils::StrToInt(p[0]);
        int x1 = CommonUtils::StrToInt(p[1]);
        int x2 = CommonUtils::StrToInt(p[2]);
        target->m_1e8->set(0x70, 1, 0, x0, x1, x2, isUltimate, isDbb);
    }
    if (procId == 72) {
        if (miss) return;
        int x0 = CommonUtils::StrToInt(p[0]);
        int x1 = CommonUtils::StrToInt(p[1]);
        int x2 = CommonUtils::StrToInt(p[2]);
        int x3 = CommonUtils::StrToInt(p[3]);
        int x4 = CommonUtils::StrToInt(p[4]);
        int x5 = CommonUtils::StrToInt(p[5]);
        int x6 = CommonUtils::StrToInt(p[6]);
        if (x1 >= 1) {
            std::string s = "";
            s += CommonUtils::IntToString(x1 / x0) + ",";
            s += CommonUtils::IntToString(0) + ",";
            s += CommonUtils::IntToString(x1) + ",";
            target->m_1e8->set(0x74, 1, 0, s, x5, x6, isUltimate, isDbb);
        }
        if (x2 >= 1) {
            std::string s = "";
            s += CommonUtils::IntToString(x2 / x0) + ",";
            s += CommonUtils::IntToString(0) + ",";
            s += CommonUtils::IntToString(x2) + ",";
            target->m_1e8->set(0x75, 1, 0, s, x5, x6, isUltimate, isDbb);
        }
        if (x3 >= 1) {
            std::string s = "";
            s += CommonUtils::IntToString(x3 / x0) + ",";
            s += CommonUtils::IntToString(0) + ",";
            s += CommonUtils::IntToString(x3) + ",";
            target->m_1e8->set(0x76, 1, 0, s, x5, x6, isUltimate, isDbb);
        }
        if (x4 >= 1) {
            std::string s = "";
            s += CommonUtils::IntToString(x4 / x0) + ",";
            s += CommonUtils::IntToString(0) + ",";
            s += CommonUtils::IntToString(x4) + ",";
            target->m_1e8->set(0x77, 1, 0, s, x5, x6, isUltimate, isDbb);
        }
    }
    if (procId == 73) {
        if (miss) return;
        int x0 = CommonUtils::StrToInt(p[0]);
        int x1 = CommonUtils::StrToInt(p[1]);
        int x2 = CommonUtils::StrToInt(p[2]);
        int x3 = CommonUtils::StrToInt(p[3]);
        int x4v = CommonUtils::StrToInt(p[4]);
        if (x0 >= 1) target->m_1e8->set(0x78, 1, 0, x0, x3, x4v, isUltimate, isDbb);
        if (x1 >= 1) target->m_1e8->set(0x79, 1, 0, x1, x3, x4v, isUltimate, isDbb);
        if (x2 >= 1) target->m_1e8->set(0x7a, 1, 0, x2, x3, x4v, isUltimate, isDbb);
    }
    if (procId == 74) {
        if (miss) return;
        int x1 = CommonUtils::StrToInt(p[1]);
        int x2 = CommonUtils::StrToInt(p[2]);
        int x3 = CommonUtils::StrToInt(p[3]);
        int x4v = CommonUtils::StrToInt(p[4]);
        int x5 = CommonUtils::StrToInt(p[5]);
        int x6 = CommonUtils::StrToInt(p[6]);
        int x0 = CommonUtils::StrToInt(p[0]);
        int n = a4->getMyParty()->getCntByElement(x0, false, false);
        if (n >= 1) {
            if (x1 >= 1) target->m_1e8->set(1, 1, 0, n * x1, x5, x6, isUltimate, isDbb);
            if (x2 >= 1) target->m_1e8->set(3, 1, 0, n * x2, x5, x6, isUltimate, isDbb);
            if (x3 >= 1) target->m_1e8->set(5, 1, 0, n * x3, x5, x6, isUltimate, isDbb);
            if (x4v) target->m_1e8->set(7, 1, 0, n * x4v, x5, x6, isUltimate, isDbb);
        }
    }
    if (procId == 75) {
        status->setReviseAtkPer(CommonUtils::StrToInt(p[1]) + rate);
        status->setReviseAtkAdd(CommonUtils::StrToInt(p[3]));
        status->setReviseCritical(CommonUtils::StrToInt(p[4]));
        status->setReviseBattleCrystal(CommonUtils::StrToInt(p[5]));
        status->setReviseHeartCrystal(CommonUtils::StrToInt(p[6]));
        status->setReviseDamagePer(CommonUtils::StrToInt(p[7]));
        int elem = CommonUtils::StrToInt(p[0]);
        int cnt = a4->getMyParty()->getCntByElement(elem, false, false);
        status->incReviseAtkPer(CommonUtils::StrToInt(p[2]) * cnt);
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        DamageParam* dp = calcAttack(a4, target, element, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, element, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 76) {
        if (miss) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int v3 = CommonUtils::StrToInt(p[3]);
        std::string s;
        s += CommonUtils::IntToString(v0) + ",";
        s += CommonUtils::IntToString(v1) + ",";
        target->m_1e8->set(0x7b, 1, 0, s, v2, v3, isUltimate, isDbb);
    }
    if (procId == 78) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[4]);
        int v2 = CommonUtils::StrToInt(p[5]);
        float f0 = CommonUtils::StrToFloat(p[0]);
        if (f0 != 0.0f) {
            target->m_1e8->set(f0 > 0.0f ? 0x7c : 0x80, turns, 0, f0, v1, v2, isUltimate, isDbb);
        }
        float f1 = CommonUtils::StrToFloat(p[1]);
        if (f1 != 0.0f) {
            target->m_1e8->set(f1 > 0.0f ? 0x7d : 0x81, turns, 0, f1, v1, v2, isUltimate, isDbb);
        }
        float f2 = CommonUtils::StrToFloat(p[2]);
        if (f2 != 0.0f) {
            target->m_1e8->set(f2 > 0.0f ? 0x7e : 0x82, turns, 0, f2, v1, v2, isUltimate, isDbb);
        }
        float f3 = CommonUtils::StrToFloat(p[3]);
        if (f3 > 0.0f) {
            target->m_1e8->set(0x7f, turns, 0, f3, v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 83) {
        if (miss) return;
        int x0 = CommonUtils::StrToInt(p[0]);
        int x1 = CommonUtils::StrToInt(p[1]);
        int x2 = CommonUtils::StrToInt(p[2]);
        int x3 = CommonUtils::StrToInt(p[3]);
        std::string s = "";
        s += CommonUtils::IntToString(x0) + ",";
        s += CommonUtils::IntToString(x1) + ",";
        target->m_1e8->set(0x83, 1, 0, s, x2, x3, isUltimate, isDbb);
    }
    if (procId == 84) {
        if (miss) return;
        int x0 = CommonUtils::StrToInt(p[0]);
        int x1 = CommonUtils::StrToInt(p[1]);
        int x2 = CommonUtils::StrToInt(p[2]);
        target->m_1e8->set(0x84, turns, 0, x0, x1, x2, isUltimate, isDbb);
    }
    if (procId == 85) {
        if (miss) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int v3 = CommonUtils::StrToInt(p[3]);
        int v4 = CommonUtils::StrToInt(p[4]);
        std::string s;
        s += CommonUtils::IntToString(v0) + ",";
        s += CommonUtils::IntToString(v1) + ",";
        s += CommonUtils::IntToString(v2) + ",";
        target->m_1e8->set(0x85, 1, 0, s, v3, v4, isUltimate, isDbb);
    }
    if (procId == 86) {
        if (miss) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int v3 = CommonUtils::StrToInt(p[3]);
        int v4 = CommonUtils::StrToInt(p[4]);
        std::string s;
        s += CommonUtils::IntToString(v0) + ",";
        s += CommonUtils::IntToString(v1) + ",";
        s += CommonUtils::IntToString(v2) + ",";
        target->m_1e8->set(0x86, 1, 0, s, v3, v4, isUltimate, isDbb);
    }
    if (procId == 87) {
        if (miss) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int v3 = CommonUtils::StrToInt(p[3]);
        int v4 = CommonUtils::StrToInt(p[4]);
        std::string s;
        s += CommonUtils::IntToString(v0) + ",";
        s += CommonUtils::IntToString(v1) + ",";
        s += CommonUtils::IntToString(v2) + ",";
        target->m_1e8->set(0x87, 1, 0, s, v3, v4, isUltimate, isDbb);
    }
    if (procId == 82) {
        if (miss) return;
        BattleParty* party = m_400->getEnemyParty();
        if (party) {
        BattleUnit* unit = party->getBattleUnitWithMonsterID(p[0]);
        if (unit && !unit->m_ac0) {
            long long hp = unit->m_7a0;
            int base = unit->m_658;
            long long maxHp = unit->getTotalMaxHp(false, true);
            long long over;
            if (unit->m_1e8->exist(0x2919)) {
                over = maxHp;
            } else {
                over = hp - base;
                if (over > maxHp) {
                    unit->m_7a0 = maxHp + unit->m_658;
                    BattleManager* mgr = BattleState::shared()->getBattleManager();
                    if (mgr && !mgr->isExitBattle()) {
                        unit->updateHp();
                    }
                    over = maxHp;
                }
            }
            if (over <= 0 && (unit->m_198 == 9 || unit->m_408)) {
                int v1 = CommonUtils::StrToInt(p[1]);
                int v2 = CommonUtils::StrToInt(p[2]);
                int v3 = CommonUtils::StrToInt(p[3]);
                if (CommonUtils::judgePercent(v2)) {
                    unit->m_ac0 = true;
                    unit->m_ac8 = v1;
                    unit->m_ac4 = v3;
                }
            }
        }
        }
    }
    if (procId == 88) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[6]);
        int v2 = CommonUtils::StrToInt(p[7]);
        if (p[0] != "" && p[0] != "0") {
            target->m_1e8->set(0x88, turns, 0, p[0], v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 89) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[4]);
        int v2 = CommonUtils::StrToInt(p[5]);
        for (int i = 1; i < 4; i++) {
            if (p[i] != "0") {
                std::string s;
                s += p[0];
                s += ",";
                s += p[i];
                target->m_1e8->set(0x88 + i, turns, 0, s, v1, v2, isUltimate, isDbb);
            }
        }
    }
    if (procId == 90) {
        if (miss) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        target->m_1e8->set(0x8c, 1, 0, v0, v1, v2, isUltimate, isDbb);
    }
    if (procId == 91) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[3]);
        int v2 = CommonUtils::StrToInt(p[4]);
        cocos2d::CCMutableArray<BattlePassiveParam*>* list = target->m_4f8->getList(0x48);
        if (hasIntParam(list, 0)) v1++;
        std::string s;
        s += p[0];
        s += ",";
        s += p[1];
        s += ",";
        s += p[2];
        target->m_1e8->set(0x8d, turns, 0, s, v1, v2, isUltimate, isDbb);
    }
    if (procId == 92) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[0]);
        int v2 = CommonUtils::StrToInt(p[1]);
        if (target->m_5dc < v1) {
            target->m_5dc = v1;
        }
        if (target->m_5e0 < (float)v2) {
            target->m_5e0 = (float)v2;
        }
        target->updateUnitStatus();
    }
    if (procId == 94) {
        if (miss) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int v3 = CommonUtils::StrToInt(p[3]);
        std::string s;
        s += CommonUtils::IntToString(v0) + ",";
        s += CommonUtils::IntToString(v1) + ",";
        target->m_1e8->set(0x8e, 1, 0, s, v2, v3, isUltimate, isDbb);
    }
    if (procId == 93) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[6]);
        int v2 = CommonUtils::StrToInt(p[7]);
        float f = CommonUtils::StrToFloat(p[0]);
        int n = CommonUtils::StrToInt(p[1]);
        if (f != 0.0f || n != 0) {
            std::string s;
            s += CommonUtils::FloatToString(f, -1) + ",";
            s += CommonUtils::IntToString(n) + ",";
            target->m_1e8->set(0x8f, 1, 0, s, v1, v2, isUltimate, isDbb);
        }
        int a = CommonUtils::StrToInt(p[4]);
        short c = CommonUtils::StrToInt(p[5]);
        if (a > 0 || c > 0) {
            std::string s;
            s += CommonUtils::IntToString(a) + ",";
            s += CommonUtils::IntToString(c) + ",";
            target->m_1e8->set(0x90, 1, 0, s, v1, v2, isUltimate, isDbb);
        }
        float g = CommonUtils::StrToFloat(p[2]);
        int m = CommonUtils::StrToInt(p[3]);
        if (g != 0.0f || m > 0) {
            std::string s;
            s += CommonUtils::FloatToString(g, -1) + ",";
            s += CommonUtils::IntToString(m) + ",";
            target->m_1e8->set(0x91, 1, 0, s, v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 95) {
        if (miss) return;
        if (target->m_1e8->exist(0x2775)) return;
        float per = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        if (CommonUtils::judgePercent(per)) {
            target->m_1e8->set(0x92, turns, 0, std::string(), v1, v2, isUltimate, isDbb);
            cocos2d::CCRect rect = target->getEffectDispRect();
            GameUtils::playEffectWithGroupID(3, "2080", rect, v2, 2000);
            target->resetSkillGage();
            target->updateSkillGage();
        }
    }
    if (procId == 96) {
        if (miss) return;
        if (target->m_1e8->exist(0x2775)) return;
        float per = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        if (CommonUtils::judgePercent(per)) {
            target->m_1e8->set(0x93, turns, 0, std::string(), v1, v2, isUltimate, isDbb);
            cocos2d::CCRect rect = target->getEffectDispRect();
            GameUtils::playEffectWithGroupID(3, "2070", rect, v2, 2000);
            target->resetSkillGage();
            target->updateSkillGage();
        }
    }
    if (procId == 97) {
        status->setReviseAtkPer(CommonUtils::StrToInt(p[1]) + rate);
        status->setReviseAtkAdd(CommonUtils::StrToInt(p[2]));
        status->setReviseCritical(CommonUtils::StrToInt(p[3]));
        status->setReviseBattleCrystal(CommonUtils::StrToInt(p[4]));
        status->setReviseHeartCrystal(CommonUtils::StrToInt(p[5]));
        status->setReviseDamagePer(CommonUtils::StrToInt(p[6]));
        int e = CommonUtils::StrToInt(p[0]);
        float r = elementRate(a4->getElement(), target->getElement());
        bool weak = r > 1.0f;
        if (e >= 1 && !weak) {
            weak = elementRate(e, target->getElement()) > 1.0f;
        }
        if (!weak) return;
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        int elem = a4->getActiveElement(target);
        DamageParam* dp = calcAttack(a4, target, elem, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, elem, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 113) {
        if (miss) return;
        if (p.size() >= 5) {
        std::string s = p[3];
        std::string t = p[4];
        std::string a = p[0];
        std::string b = p[1];
        std::string c = p[2];
        std::string m;
        m += a;
        m += ",";
        m += b;
        m += ",";
        m += c;
        target->m_1e8->set(0x94, turns, 0, m, CommonUtils::StrToInt(s), CommonUtils::StrToInt(t), isUltimate, isDbb);
        }
    }
    if (procId == 119) {
        if (miss) return;
        if (p.size() >= 4) {
        std::string s = p[3];
        std::string t = p[4];
        std::string a = p[0];
        std::string b = p[1];
        std::string c = p[2];
        if (GameUtils::judgeBattlePercent(CommonUtils::StrToInt(c))) {
            std::string m;
            m += a;
            m += ",";
            m += b;
            target->m_1e8->set(0x95, turns, 0, m, CommonUtils::StrToInt(s), CommonUtils::StrToInt(t), isUltimate, isDbb);
        }
        }
    }
    if (procId == 123) {
        if (miss) return;
        if (target->m_1e8->exist(0x2779)) return;
        if (p.size() >= 2) {
            int v1 = CommonUtils::StrToInt(p[1]);
            int v2 = CommonUtils::StrToInt(p[2]);
            if (GameUtils::judgeBattlePercent(CommonUtils::StrToInt(p[0]))) {
                BattleParty* party = target->getMyParty();
                if (party) {
                    int down = CommonUtils::calcPercent(party->getOverDriveGage(), v2) + v1;
                    target->getMyParty()->incOverDriveGage(-down);
                }
            }
        }
    }
    if (procId == 126) {
        if (miss) return;
        if (p.size() >= 3) {
        std::string s = p[1];
        std::string t = p[2];
        std::string a = p[0];
        target->m_1e8->set(0x96, turns, 0, a, CommonUtils::StrToInt(s), CommonUtils::StrToInt(t), isUltimate, isDbb);
        }
    }
    if (procId == 127) {
        if (miss) return;
        if (p.size() >= 2) {
        std::string s = p[0];
        std::string t = p[1];
        target->m_1e8->set(0x97, turns, 0, std::string(), CommonUtils::StrToInt(s), CommonUtils::StrToInt(t), isUltimate, isDbb);
        }
    }
    if (procId == 128) {
        if (miss) return;
        if (p.size() >= 2) {
        std::string s = p[0];
        std::string t = p[1];
        target->m_1e8->set(0x98, turns, 0, std::string(), CommonUtils::StrToInt(s), CommonUtils::StrToInt(t), isUltimate, isDbb);
        }
    }
    if (procId == 130) {
        std::string s = p[7];
        std::string t = p[8];
        std::string a = p[0];
        std::string b = p[1];
        std::string c = p[2];
        std::string d = p[3];
        std::string e = p[4];
        std::string f = p[5];
        std::string g = p[6];
        if (CommonUtils::StrToInt(a) < 0) {
            std::string m;
            m += a;
            m += ",";
            m += d;
            m += ",";
            m += g;
            target->m_1e8->set(0x99, turns, 0, m, CommonUtils::StrToInt(s), CommonUtils::StrToInt(t), isUltimate, isDbb);
        }
        if (CommonUtils::StrToInt(b) < 0) {
            std::string m;
            m += b;
            m += ",";
            m += e;
            m += ",";
            m += g;
            target->m_1e8->set(0x9a, turns, 0, m, CommonUtils::StrToInt(s), CommonUtils::StrToInt(t), isUltimate, isDbb);
        }
        if (CommonUtils::StrToInt(c) < 0) {
            std::string m;
            m += c;
            m += ",";
            m += f;
            m += ",";
            m += g;
            target->m_1e8->set(0x9b, turns, 0, m, CommonUtils::StrToInt(s), CommonUtils::StrToInt(t), isUltimate, isDbb);
        }
    }
    if (procId == 131) {
        if (miss) return;
        if (p.size() >= 3) {
        std::string s = p[1];
        std::string t = p[2];
        std::string a = p[0];
        target->m_1e8->set(0x9c, turns, 0, a, CommonUtils::StrToInt(s), CommonUtils::StrToInt(t), isUltimate, isDbb);
        }
    }
    if (procId == 132) {
        if (miss) return;
        if (p.size() >= 6) {
        std::string s = p[4];
        std::string t = p[5];
        std::string a = p[0];
        std::string b = p[1];
        std::string c = p[2];
        std::string d = p[3];
        float fa = CommonUtils::StrToFloat(a);
        float fb = CommonUtils::StrToFloat(b);
        bool ra = GameUtils::judgeBattlePercent(CommonUtils::StrToInt(c));
        if (fa != 0.0f && ra) {
            target->m_1e8->set(0x9d, turns, 0, a, CommonUtils::StrToInt(s) - 1, CommonUtils::StrToInt(t), isUltimate, isDbb);
        }
        bool rb = GameUtils::judgeBattlePercent(CommonUtils::StrToInt(d));
        if (fb != 0.0f && rb) {
            target->m_1e8->set(0x9e, turns, 0, b, CommonUtils::StrToInt(s) - 1, CommonUtils::StrToInt(t), isUltimate, isDbb);
        }
        }
    }
    if (procId == 10000) {
        std::string s;
        s += p[0];
        s += ",";
        s += p[1];
        s += ",";
        s += p[2];
        s += ",";
        int v1 = CommonUtils::StrToInt(p[3]);
        int v2 = CommonUtils::StrToInt(p[4]);
        if (target->isStealth()) {
            target->m_1e8->removeObject(0x2711, 0);
        }
        if (target->m_1e8->isTaunting()) {
            target->m_1e8->removeObject(0x2710, 0);
        }
        target->m_1e8->set(0x2710, turns, 0, s, v1, v2, isUltimate, isDbb);
        if (target->getType() != 1 && BattleState::shared()->getBattleManager()) {
            ((PlayerParty*)BattleState::shared()->getPlayerParty())->changeNextTarget();
        }
    }
    if (procId == 10001) {
        std::string s;
        s += p[0];
        s += ",";
        s += p[1];
        s += ",";
        s += p[2];
        s += ",";
        s += p[3];
        s += ",";
        int v1 = CommonUtils::StrToInt(p[4]);
        int v2 = CommonUtils::StrToInt(p[5]);
        if (target->isTaunting()) {
            target->m_1e8->removeObject(0x2710, 0);
        }
        if (target->m_1e8->isStealth()) {
            target->m_1e8->removeObject(0x2711, 0);
        }
        target->m_1e8->set(0x2711, turns, 0, s, v1, v2, isUltimate, isDbb);
        if (target->getType() != 1 && BattleState::shared()->getBattleManager()) {
            ((PlayerParty*)BattleState::shared()->getPlayerParty())->changeNextTarget();
        }
    }
    if (procId == 10002) {
        if (target->m_1e8->exist(0x2919)) return;
        std::string s = "";
        s += p[0];
        s += ",";
        s += p[1];
        s += ",";
        s += p[2];
        s += ",";
        int v1 = CommonUtils::StrToInt(p[3]);
        int v2 = CommonUtils::StrToInt(p[4]);
        bool ok = true;
        if (target->m_1e8->isShielded()) {
            if (CommonUtils::StrToInt(p[1]) > target->m_1e8->getShieldHP()) {
                target->m_1e8->removeObject(0x2712, 0);
            } else {
                ok = false;
            }
        }
        if (ok) target->m_1e8->set(0x2712, turns, 0, s, v1, v2, isUltimate, isDbb);
        if (target->getType() == 1) {
            target->updateHp();
        } else {
            BattleManager* mgr = BattleState::shared()->getBattleManager();
            if (mgr) mgr->updateEnemyStatus();
        }
    }
    if (procId == 11000) {
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        float maxHp = a4->getTotalMaxHp(false, true);
        int hpPer = CommonUtils::getPercent(maxHp, a4->getHp());
        double range = v1 - v0;
        int rest = 100 - hpPer;
        float add = v0 + CommonUtils::calcPercent(range, (double)(v2 == 0 ? hpPer : rest));
        status->setReviseAtkPer(rate + add);
        status->setReviseAtkAdd(CommonUtils::StrToFloat(p[3]));
        status->setReviseCritical(CommonUtils::StrToFloat(p[4]));
        status->setReviseBattleCrystal(CommonUtils::StrToFloat(p[5]));
        status->setReviseHeartCrystal(CommonUtils::StrToFloat(p[6]));
        status->setReviseDamagePer(CommonUtils::StrToFloat(p[7]));
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        DamageParam* dp = calcAttack(a4, target, element, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, element, miss, true, true, false, false, 0.0f, 0, false);
    }
    if (procId == 10005) {
        if (miss) return;
        if (target->m_1e8->exist(0x277a)) return;
        float per = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        if (CommonUtils::judgePercent(per)) {
            target->m_1e8->set(0x2715, turns, 0, std::string(), v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 10006) {
        if (miss) return;
        if (target->m_1e8->exist(0x277a)) return;
        float per = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        if (CommonUtils::judgePercent(per)) {
            target->m_1e8->set(0x2716, turns, 0, std::string(), v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 10004) {
        if (miss) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        std::string s;
        s += p[3];
        s += ",";
        s += p[4];
        s += ",";
        s += p[5];
        s += ",";
        s += p[6];
        s += ",";
        s += p[7];
        s += ",";
        if (CommonUtils::judgePercent(v0)) {
            target->m_1e8->set(0x2714, turns, 0, s, v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 10003) {
        if (miss) return;
        float per = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        if (CommonUtils::judgePercent(per)) {
            target->m_1e8->set(0x2713, turns, 0, std::string(), v1, v2, isUltimate, isDbb);
            cocos2d::CCRect rect = target->getEffectDispRect();
            GameUtils::playEffectWithGroupID(3, "8000504", rect, v2, 2000);
            target->updateSkillGage();
        }
    }
    if (procId == 10007) {
        if (miss) return;
        float per = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int v3 = CommonUtils::StrToInt(p[3]);
        if (CommonUtils::judgePercent(per)) {
            target->m_1e8->set(0x2717, turns, 0, v3, v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 10009) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[5]);
        int v2 = CommonUtils::StrToInt(p[6]);
        int max = CommonUtils::StrToInt(p[4]);
        if (max) {
            ActiveLimitData* data = (ActiveLimitData*)getActiveSkillLimitData(0x2719);
            int count = data ? data->getCount() : 0;
            if (a4 == target) {
                count++;
                setActiveSkillLimitData(0x2719, count);
            }
            float num = count > max ? max : count;
            float val0 = CommonUtils::StrToFloat(p[0]) * num;
            target->m_1e8->set(0x27e0, turns, 0, val0, v1, v2, isUltimate, isDbb);
            float val1 = CommonUtils::StrToFloat(p[1]) * num;
            target->m_1e8->set(0x27e1, turns, 0, val1, v1, v2, isUltimate, isDbb);
            float val2 = CommonUtils::StrToFloat(p[2]) * num;
            target->m_1e8->set(0x27e2, turns, 0, val2, v1, v2, isUltimate, isDbb);
            float val3 = CommonUtils::StrToFloat(p[3]) * num;
            target->m_1e8->set(0x27e3, turns, 0, val3, v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 10012) {
        if (miss) return;
        float per = CommonUtils::StrToFloat(p[0]);
        int v = CommonUtils::StrToInt(p[1]);
        if (GameUtils::judgeBattlePercent(per)) {
            getOtherParty()->decOverDriveGage(v);
        }
    }
    bool isRaid = BattleState::shared()->isPlayGuildRaidMission();
    if (a4 && isRaid && !miss) {
        PlayerUnit* playerUnit = dynamic_cast<PlayerUnit*>(a4);
        if (target && playerUnit) {
            MonsterUnit* monsterUnit = dynamic_cast<MonsterUnit*>(target);
            if (monsterUnit) {
                int defElement = target->getElement();
                float elemRate = elementRate(a4->getElement(), defElement);
                if (elemRate > 1.0f) {
                    int count = BattleLog::shared()->getWeakElementalAttackCount();
                    BattleLog::shared()->setWeakElementalAttackCount(count + 1);
                }
            }
        }
    }
    if (procId == 70002) {
        std::string s = "";
        float v = CommonUtils::StrToFloat(p[0]);
        BattleParty* party = m_400->getAtkParty();
        std::string& bonus = p[2];
        for (int i = 3; i < 8; i++) {
            if (party->getBattleUnitWithUnitSeries(CommonUtils::StrToInt(p[i]))) v += CommonUtils::StrToFloat(bonus);
        }
        s += CommonUtils::FloatToString(v, -1);
        s += ",";
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[8]);
        target->m_1e8->set(0x2718, turns, 0, s, v1, v2, isUltimate, isDbb);
    }
    if (procId == 10015) {
        if (miss) return;
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int e = CommonUtils::StrToInt(p[3]);
        if (p[0] == "0") return;
        if (target->getElement() == e) {
            target->m_1e8->set(e + 0x283c, turns, e, p[0], v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 10016) {
        if (miss) return;
        float v = CommonUtils::StrToFloat(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int e = CommonUtils::StrToInt(p[3]);
        if (target->getElement() == e) {
            target->m_1e8->set(e + 0x28a0, 1, e, v, v1, v2, isUltimate, isDbb);
        }
    }
    if (procId == 10017) {
        if (miss) return;
        if (target->m_1e8->exist(0x2919)) return;
        std::string s = "";
        s += p[0] + ",";
        s += p[1] + ",";
        s += p[2] + ",";
        int v1 = CommonUtils::StrToInt(p[3]);
        int v2 = CommonUtils::StrToInt(p[4]);
        bool ok = true;
        if (target->m_1e8->isScreened()) {
            int hp = CommonUtils::StrToInt(p[1]);
            if (target->m_1e8->getScreenHP() > hp) {
                ok = false;
            } else {
                target->m_1e8->removeObject(0x2904, 0);
            }
        }
        if (ok) {
            target->m_1e8->set(0x2904, turns, 0, s, v1, v2, isUltimate, isDbb);
        }
        if (target->getType() == 1) {
            target->updateHp();
        } else {
            BattleManager* bm = BattleState::shared()->getBattleManager();
            if (bm) ((ChallengeArenaBattleManager*)bm)->updateEnemyStatus();
        }
    }
    if (procId == 10018) {
        if (miss) return;
        if (target->m_1e8->exist(0x2776)) return;
        int v0 = CommonUtils::StrToInt(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        std::string s = CommonUtils::IntToString(v0);
        target->m_1e8->set(0x2905, turns, 0, s, v1, v2, isUltimate, isDbb);
        target->updateUnitStatus();
    }
    if (procId == 10021) {
        if (miss) return;
        if (target->m_1e8->exist(0x2777)) return;
        float v = CommonUtils::StrToFloat(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        int n = v;
        if (n >= 1) {
            target->m_1e8->set(0x2936, turns, 0, n, v1, v2, false, false);
            target->updateUnitStatus();
        }
    }
    if (procId == 10022) {
        if (miss) return;
        if (target->m_1e8->exist(0x2777)) return;
        int n = CommonUtils::StrToFloat(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        if (n >= 1) {
            target->m_1e8->set(0x2937, turns, 0, n, v1, v2, false, false);
            target->updateUnitStatus();
        }
    }
    if (procId == 10023) {
        if (miss) return;
        if (target->m_1e8->exist(0x2777)) return;
        int n = CommonUtils::StrToFloat(p[0]);
        int v1 = CommonUtils::StrToInt(p[1]);
        int v2 = CommonUtils::StrToInt(p[2]);
        if (n >= 1) {
            target->m_1e8->set(0x2938, turns, 0, n, v1, v2, false, false);
            target->updateUnitStatus();
        }
    }
    if (procId == 10019) {
        if (miss) return;
        if (a4->getMyParty() != target->getMyParty() && target->m_1e8->exist(0x2778)) return;
        if (p.size() >= 10) {
            int r = 100 - CommonUtils::StrToInt(p[9]);
            std::vector<int> v;
            for (int i = 0; i < 9; i++) {
                int id = CommonUtils::StrToInt(p[i]);
                if (CommonUtils::getRandom(1, 100) > r) v.push_back(id);
            }
            target->m_1e8->purgeBuffs(v);
            for (size_t i = 0; v.size() > i; i++) {
                if (v[i] == 0x2715) {
                    PlayerUnit* pu = dynamic_cast<PlayerUnit*>(target);
                    if (pu) pu->updateUnitFrame();
                    break;
                }
            }
        }
    }
    if (procId == 10020) {
        status->setMitigationAtkPer(CommonUtils::StrToFloat(p[0]) + rate);
        status->setMitigationAtkAdd(CommonUtils::StrToFloat(p[1]));
        status->setMitigationActive(CommonUtils::StrToFloat(p[2]));
        status->setMitigationFire(CommonUtils::StrToFloat(p[3]));
        status->setMitigationWater(CommonUtils::StrToFloat(p[4]));
        status->setMitigationEarth(CommonUtils::StrToFloat(p[5]));
        status->setMitigationThunder(CommonUtils::StrToFloat(p[6]));
        status->setMitigationLight(CommonUtils::StrToFloat(p[7]));
        status->setMitigationDark(CommonUtils::StrToFloat(p[8]));
        status->setMitigationCap(CommonUtils::StrToFloat(p[9]));
        status->setProcId(0x2724);
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        DamageParam* dp = calcAttack(a4, target, element, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, target->getElement(), miss, true, true, false, false, 0.0f, 0, true);
        status->clearProcIdData(true);
    }
    if (procId == 10024) {
        status->setMitigationAtkPer(CommonUtils::StrToFloat(p[0]) + rate);
        status->setMitigationAtkAdd(CommonUtils::StrToFloat(p[1]));
        status->setMitigationPassive(CommonUtils::StrToFloat(p[2]));
        status->setMitigationFire(CommonUtils::StrToFloat(p[3]));
        status->setMitigationWater(CommonUtils::StrToFloat(p[4]));
        status->setMitigationEarth(CommonUtils::StrToFloat(p[5]));
        status->setMitigationThunder(CommonUtils::StrToFloat(p[6]));
        status->setMitigationLight(CommonUtils::StrToFloat(p[7]));
        status->setMitigationDark(CommonUtils::StrToFloat(p[8]));
        bool crit = GameUtils::judgeBattlePercent(getTotalCriticalPer(target));
        DamageParam* dp = calcAttack(a4, target, element, crit, miss);
        setDamage(dmgType, this, target, a8, dp, 1, crit, target->getElement(), miss, true, true, false, false, 0.0f, 0, false);
        status->clearProcIdData(false);
    }
    if (procId == 10030) {
        if (miss) return;
        int a = CommonUtils::StrToInt(p[8]);
        int b = CommonUtils::StrToInt(p[0]);
        int c = CommonUtils::StrToInt(p[1]);
        if (CommonUtils::judgePercent((float)a)) {
            float bonus = b;
            for (int i = 0; i < 6; i++) {
                if (CommonUtils::StrToInt(p[2 + i])) {
                    int id = i + 0x2910;
                    BattleUnitBuff* buff = target->m_1e8->getObjectWithBuffID(id);
                    int v = b;
                    if (buff) {
                        if (buff->getRestTurn() > c) c = buff->getRestTurn();
                        v = (int)(buff->getParam(0) + bonus);
                        v = v < 99 ? v : 99;
                    }
                    if (b >= 1) {
                        target->m_1e8->set(id, turns, 0, CommonUtils::IntToString(v), c, 0, isUltimate, isDbb);
                    }
                }
            }
        }
    }
    procCommand_SG(a1, procId, params, a4, target, miss, a7, a8, turns, dmgType, isUltimate, isDbb);
}
static inline float elemRate(int atk, int def)
{
    float r = 1.0f;
    switch (atk) {
    case 1: r = def == 2 ? 0.5f : 1.0f; r = def == 3 ? 1.5f : r; break;
    case 2: r = def == 4 ? 0.5f : 1.0f; r = def == 1 ? 1.5f : r; break;
    case 3: r = def == 1 ? 0.5f : 1.0f; r = def == 4 ? 1.5f : r; break;
    case 4: r = def == 3 ? 0.5f : 1.0f; r = def == 2 ? 1.5f : r; break;
    }
    bool s1 = (atk == 5) & (def == 6);
    bool s2 = (atk == 6) & (def == 5);
    bool special = s2 | s1;
    return special ? 1.5f : r;
}
int BattleUnit::getActiveSkillElement(BattleUnit* other)
{
    int active = getActiveElement(other);
    if (!m_220) return active;
    if (!m_238) m_238 = m_220;
    int el = m_238->getElement();
    if (el == 0) return active;
    float ra = elemRate(active, other->getElement());
    float rs = elemRate(el, other->getElement());
    return rs > ra ? el : active;
}
static inline float calcElementRate(int atk, int def) {
    float rate = 1.0f;
    switch (atk) {
        case 1:
            if (def == 2) rate = 0.5f;
            if (def == 3) rate = 1.5f;
            break;
        case 3:
            if (def == 1) rate = 0.5f;
            if (def == 4) rate = 1.5f;
            break;
        case 4:
            if (def == 3) rate = 0.5f;
            if (def == 2) rate = 1.5f;
            break;
        case 2:
            if (def == 4) rate = 0.5f;
            if (def == 1) rate = 1.5f;
            break;
    }
    bool lightDark = atk == 5 && def == 6;
    bool darkLight = atk == 6 && def == 5;
    if (darkLight | lightDark) rate = 1.5f;
    return rate;
}
static inline int sumResist(BattleUnitPassive* passive, int listId, int judgeKey, int valueKey) {
    int sum = 0;
    if (passive) {
        cocos2d::CCMutableArray<BattlePassiveParam*>* list = passive->getList(listId);
        for (unsigned int i = 0; i < list->count(); i++) {
            BattlePassiveParam* p = list->getObjectAtIndex(i);
            if (GameUtils::judgeBattlePercent(p->getParam(judgeKey))) {
                sum += p->getParam(valueKey);
            }
        }
    }
    return sum;
}
DamageParam* BattleUnit::calcAttack(BattleUnit* attacker, BattleUnit* target, int element, bool isCritical, bool isSimulate) {
    DamageParam* result = new DamageParam();
    BattleActionStatus* status = attacker->m_4e8;
    attacker->m_998 = false;

    cocos2d::CCMutableArray<BattlePassiveParam*>* passives = attacker->m_4f8->getList(0x4a);
    bool hit = false;
    int atkPer = 0;
    for (unsigned int i = 0; i < passives->count(); i++) {
        BattlePassiveParam* p = passives->getObjectAtIndex(i);
        std::vector<std::string> states = CommonUtils::parseList(p->getStrParam(0), "&");
        for (int j = 0; j < states.size(); j++) {
            int state = CommonUtils::StrToInt(states[j]);
            hit |= target->m_1f8->isBadState(state);
        }
        if (!hit) continue;
        atkPer += p->getIntParam(1);
    }
    if (hit) status->incReviseAtkPer(atkPer);

    if (target->m_1f8->isBadState()) {
        cocos2d::CCMutableArray<BattleUnitBuff*>* buffs = (cocos2d::CCMutableArray<BattleUnitBuff*>*)attacker->m_1e8->getList(0x6e);
        int sum = 0;
        for (unsigned int i = 0; i < buffs->count(); i++) {
            BattleUnitBuff* buff = buffs->getObjectAtIndex(i);
            sum += buff->getParam(0);
        }
        status->incReviseAtkPer(sum);
    }

    long long atk = attacker->getTotalAtk(true, true, true);
    long long def = target->getTotalDef(true, true, true);
    bool isNotSimulate = !isSimulate;
    float defValue;
    float rate;
    float baseDef = def / 3;
    if (target->isShielded()) {
        defValue = target->getShieldDefense() / 3;
        rate = calcElementRate(element, target->getShieldElement());
    } else {
        if (target->isScreened()) {
            defValue = baseDef + (float)(target->getScreenDefense() / 3);
            rate = calcElementRate(element, target->getScreenElement());
        } else {
            if (attacker->m_4f8->isIgnoreDef() || attacker->m_1e8->isIgnoreDef()) {
                defValue = 0;
                if (target->m_4f8->exist(0x5c)) {
                    if (GameUtils::judgeBattlePercent((int)target->m_4f8->getTotalParam(0x5c, 0))) defValue = baseDef;
                }
            } else {
                defValue = baseDef;
            }
            rate = calcElementRate(element, target->getElement());
        }
    }

    float unitRate = calcElementRate(attacker->getElement(), target->getElement());
    bool critical = isNotSimulate && isCritical;

    if (unitRate == 1.5f) {
        attacker->m_998 = true;
        float strong = rate;
        strong -= CommonUtils::calcPercent(strong, target->m_4f8->getBaseStrongElementDamageResistPer());
        strong -= CommonUtils::calcPercent(strong, target->m_1e8->getParams(0x91, 0));
        if (strong < 1.0f) strong = 1.0f;
        float up = 0;
        if (attacker->m_4f8 && attacker->m_4f8->exist(0x32)) {
            up = attacker->m_4f8->getStrongElementDamageUp();
        }
        up += attacker->m_1e8->getStrongElementDamageUp();
        if (target->getType() != 1 && (!FUNC_FIELD_AI || target->getType() != 3)
            && ((EnemyUnit*)target)->getEnemyType() == 1 && target->m_1f8->isBadState(3)) {
            up += 0.5f;
        }
        up -= CommonUtils::calcPercent(up, target->m_4f8->getPassiveStrongElementDamageResistPer());
        up -= CommonUtils::calcPercent(up, target->m_1e8->getParams(0x91, 1));
        up = CommonUtils::calcPercent(1.0, target->m_1e8->getParams(0x9e, 0)) + up;
        if (BattleState::shared()->isSandbag()) {
            if (target->m_164 == 2) up = 0;
            else if (target->m_164 == 1) up *= 0.5f;
        }
        if (up < 0) up = 0;
        rate = strong + up;
        if (rate != 1.5f) result->setStrongResistRate(rate);
    }

    float atkValue = atk;
    float random = GameUtils::getBattleRandomForFloat(0.9f, 1.0f);
    if (isSimulate) random = 0.9f;

    if (critical) {
        if (attacker->getType() == 1 && !isSimulate) {
            attacker->getMyParty()->incTurnCritical(1);
            BattleLog::shared()->incCriticalCnt(1);
        }
        if (!isSimulate) {
            if (target->m_7b0[40] != -1) target->m_7b0[40]++;
            if (target->m_7b0[41] != -1) target->m_7b0[41]++;
            if (target->m_7b0[42] != -1) target->m_7b0[42]++;
            if (target->m_7b0[43] != -1) target->m_7b0[43]++;
            if (target->m_7b0[44] != -1) target->m_7b0[44]++;
        }
        float crit = GameUtils::getBattleRandomForFloat(1.5f, 1.6f);
        crit -= CommonUtils::calcPercent(crit, target->m_4f8->getBaseCriticalDamageResist());
        crit -= CommonUtils::calcPercent(crit, target->m_1e8->getParams(0x8f, 0));
        if (crit < 0) crit = 0;
        float up = attacker->m_4f8->getCriticalDamageRate();
        up += attacker->m_1e8->getCriticalDamageRate();
        up -= CommonUtils::calcPercent(up, target->m_4f8->getPassiveCriticalDamageResist());
        up -= CommonUtils::calcPercent(up, target->m_1e8->getParams(0x8f, 1));
        if (BattleState::shared()->isSandbag()) {
            if (target->m_160 != 2) {
                if (target->m_160 == 1) up *= 0.5f;
            } else up = 0;
        }
        float critRate = crit + up;
        if (critRate < 0.9) critRate = 0.9f;
        float per = target->m_1e8->getParams(0x9d, 0);
        if (per != 0) critRate = CommonUtils::calcPercent(1.0, per) + critRate;
        random = critRate > 7.0f ? 7.0f : critRate;
    }

    float divisor = GameUtils::getBattleRandom(25, 32);
    if (isSimulate) divisor = 25.0f;
    float diff = atkValue - defValue;
    float base = atkValue / divisor;
    float damage = diff * rate * random + base;
    if (damage < 0) damage = 0;
    float revise = attacker->m_4e8->getReviseDamagePer();
    if (!isSimulate) {
        float normal = diff * random + base;
        if (normal < 0) normal = 0;
        float weak = damage - normal;
        if (weak < 0) weak = 0;
        BattleLog::shared()->incTurnStrongElemDamage(weak);
        ChallengeBattleResultList::shared()->incSgWeakAtkDmg(BattleState::shared()->getBattleOrder(), weak);
    }

    float damageUp = 0;
    damageUp += attacker->m_1e8->getDamageUpPer();
    float passiveUp = attacker->m_4f8->getDamageUpPer();
    if (FUNC_UNIT_VIRTUALLY) {
        int resist = 0;
        switch (element) {
            case 1: resist = target->m_ad0[5]; break;
            case 5: resist = target->m_ad0[9]; break;
            case 3: resist = target->m_ad0[4]; break;
            case 2: resist = target->m_ad0[7]; break;
            case 4: resist = target->m_ad0[6]; break;
            case 6: resist = target->m_ad0[8]; break;
        }
        if (resist != 0) damage -= CommonUtils::calcPercent(damage, resist);
    }
    damageUp += passiveUp;
    if (target->m_1e8->isElemBarrier()) {
        float barrier = target->elemBarrierRevise(attacker, element);
        float cut = target->m_1e8->elemBarrierDamage(atkValue, defValue, random, base, barrier, isSimulate);
        damage += CommonUtils::calcPercent(damage, -cut);
    }
    damageUp = revise + damageUp;
    if (BattleState::shared()->isPlayRaidMission()) {
        float raidDec = target->m_1f0->getRaidDecDamagePer();
        damage -= CommonUtils::calcPercent(damage, raidDec);
    }
    damageUp -= target->m_4f8->getDecDamagePer(attacker, target->getElement(), isNotSimulate);
    if (attacker->m_4e8->getProcId() != 0x2724) {
        damageUp -= target->m_1e8->getDecDamagePer(false);
    }
    damage += CommonUtils::calcPercent(damage, damageUp);
    m_640 = element;

    PvpFixedSettingMst* mst = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
    float total = damage;
    if (BattleState::shared()->isPlayChallengeArena() && m_238) {
        float mod;
        if (m_238->isExtra()) {
            mod = ((ChallengeArenaSettingInfo*)ChallengeArenaSettingInfo::shared())->m_1c;
            total = mod / 1000.0f * total;
        } else if (!m_238->isUltimate()) {
            mod = ((ChallengeArenaSettingInfo*)ChallengeArenaSettingInfo::shared())->m_18;
            total = mod / 1000.0f * total;
        }
    } else if (mst && m_238) {
        if (m_238->isNormal()) {
            total = mst->getBBDmgMod(m_b74) / 1000.0f * total;
        } else if (m_238->isExtra()) {
            total = mst->getSBBDmgMod(m_b74) / 1000.0f * total;
        } else if (!m_238->isUltimate()) {
            total = mst->getUBBDmgMod(m_b74) / 1000.0f * total;
        }
        if (total < 1.0f) total = 1.0f;
    }

    if (m_1bc == 0) {
        int resist = sumResist(target->m_4f8, 0x2718, 9, 8);
        if (target->m_1e8) resist = target->m_1e8->resistDamagePassiveModifierByBuff(resist, 0x291e);
        int per = -resist;
        total += CommonUtils::calcPercent(total, per);
    }

    if ((attacker->m_990 && attacker->m_990->getTargetArea() == 2) || (attacker->m_1c8 && attacker->m_1c8->count() >= 2)) {
        int resist = sumResist(target->m_4f8, 0x2718, 3, 2);
        if (target->m_1e8) resist = target->m_1e8->resistDamagePassiveModifierByBuff(resist, 0x291b);
        int per = -resist;
        total += CommonUtils::calcPercent(total, per);
    } else if (attacker->m_1c8 && attacker->m_1c8->count() == 1) {
        int resist = sumResist(target->m_4f8, 0x2718, 5, 4);
        if (target->m_1e8) resist = target->m_1e8->resistDamagePassiveModifierByBuff(resist, 0x291c);
        int per = -resist;
        total += CommonUtils::calcPercent(total, per);
    }

    if (m_1bc == 1) {
        if (m_238 && m_238->isNormal()) {
            if (target->m_4f8) {
                int resist = 0;
                cocos2d::CCMutableArray<BattlePassiveParam*>* list = target->m_4f8->getList(0x2719);
                for (unsigned int i = 0; i < list->count(); i++) {
                    BattlePassiveParam* p = list->getObjectAtIndex(i);
                    if (GameUtils::judgeBattlePercent(p->getParam(1))) {
                        resist += p->getParam(0);
                    }
                }
                int per = -resist;
                total += CommonUtils::calcPercent(total, per);
            }
        } else if (m_238 && m_238->isExtra()) {
            if (target->m_4f8) {
                int resist = 0;
                cocos2d::CCMutableArray<BattlePassiveParam*>* list = target->m_4f8->getList(0x2719);
                for (unsigned int i = 0; i < list->count(); i++) {
                    BattlePassiveParam* p = list->getObjectAtIndex(i);
                    if (GameUtils::judgeBattlePercent(p->getParam(3))) {
                        resist += p->getParam(2);
                    }
                }
                int per = -resist;
                total += CommonUtils::calcPercent(total, per);
            }
        } else if (m_238 && m_238->isUltimate()) {
            if (target->m_4f8) {
                int resist = 0;
                cocos2d::CCMutableArray<BattlePassiveParam*>* list = target->m_4f8->getList(0x2719);
                for (unsigned int i = 0; i < list->count(); i++) {
                    BattlePassiveParam* p = list->getObjectAtIndex(i);
                    if (GameUtils::judgeBattlePercent(p->getParam(5))) {
                        resist += p->getParam(4);
                    }
                }
                int per = -resist;
                total += CommonUtils::calcPercent(total, per);
            }
        }
    }

    result->setDamage(total);
    return result;
}
long long BattleUnit::getTotalHeal() { return getTotalHeal(true, true, true); }
void BattleUnit::incSkillGage(int inc, bool a2, bool a3)
{
    BattleUnitSkill* sk = m_220;
    if (!sk) return;
    size_t sidLen = sk->getSkillID().size();
    if (sidLen == 0) return;
    if (!a2 && m_1f8->exist(5)) return;
    if (inc >= 1) {
        int total = (int)m_1e8->getTotalParam(0x70, 0);
        if (BattleState::shared()->isEp3Mode()) {
            {
                std::string mid = UserState::shared()->getLastMissionID();
                int ep3 = CommonUtils::StrToInt(SummonerUnitUtils::getEp3MstParam(mid, "BB_RATE"));
                total += ep3 > 0 ? ep3 : 0;
            }
            if (!m_424 && getType() == 1 && m_900.empty()) {
                int lim = 100;
                if (m_410) lim -= SummonerUnitUtils::getunitLimitIncBBGageValue(getElement(), m_410->getRare());
                total -= lim;
            }
        }
        if (total != 0 && !a3) inc = (int)(CommonUtils::calcPercent(inc, total) + inc);
    }
    {
        PvpFixedSettingMst* fx = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
        if (fx) inc = (int)(fx->getGeneralBBFillRate(m_b74) / 1000.0f * (float)inc);
    }
    if (m_230 && m_999) {
        int old = m_218;
        inc = old + inc;
        if (inc < 0) inc = 0;
        m_218 = inc;
        if (inc >= getSkillCost(m_230, false)) {
            m_218 = getSkillCost(m_230, true);
            if (old < getSkillCost(m_230, false)) SoundPlayer::shared()->playLocalSe("bf232_se_skill_max.mp3");
        }
    } else if (inc >= 1) {
        int base = m_200.get();
        int v = base + inc;
        m_200.set(v);
        if (v > getSkillCost(m_220, false)) {
            int over = (m_200.get()) - getSkillCost(m_220, true);
            m_200 = SafeInt(getSkillCost(m_220, true));
            if (base < getSkillCost(m_220, false)) SoundPlayer::shared()->playLocalSe("bf232_se_skill_max.mp3");
            if (isHaveExtraSkill() && over >= 1) {
                int vB = m_20c.get();
                int nB = vB + over;
                m_20c.set(nB);
                if (nB > getSkillCost(m_228, false)) {
                    int c3 = getSkillCost(m_228, true);
                    m_20c = SafeInt(c3);
                    if (vB < getSkillCost(m_228, false)) SoundPlayer::shared()->playLocalSe("bf232_se_skill_max.mp3");
                }
            }
        } else {
            isHaveExtraSkill();
        }
    } else if (inc < 0) {
        int w20 = inc;
        bool done = false;
        if (isHaveExtraSkill() && (m_20c.get()) >= 1) {
            w20 = (m_20c.get()) + inc;
            m_20c.set(w20);
            if (w20 >= 0) {
                done = true;
            } else {
                m_20c = SafeInt(0);
            }
        }
        if (!done) {
            w20 = (m_200.get()) + w20;
            m_200.set(w20);
            if (w20 < 0) {
                m_200 = SafeInt(0);
            }
        }
    }
    updateSkillGage();
    setPassiveStateIcon();
}
bool BattleUnit::isBadState(int a0) { return m_1f8->isBadState(a0); }
float BattleUnit::getDamageResist(int i) {
  float r = 0.0f;
  if (!m_8e0.empty()) {
    std::vector<std::string> v = CommonUtils::parseList(m_8e0, ",");
    size_t n = v.size();
    if ((size_t)i < n) r = CommonUtils::StrToFloat(v[i].c_str());
  }
  return r;
}
static inline void clampZero(float& v) { if (v < 0.0f) v = 0.0f; }
float BattleUnit::elemBarrierTargetDamage(BattleUnit* target, float damage, bool flag)
{
    if (target->m_1e8->isElemBarrier()) {
        float barrier = target->m_1e8->elemBarrierDamage(damage, flag);
        damage = (float)(CommonUtils::calcPercent((double)damage, (double)(-barrier)) + (double)damage);
        clampZero(damage);
    }
    return damage;
}
float BattleUnit::feElementGuard(int elem, float v)
{
    if (v == 0.0f || !FUNC_UNIT_VIRTUALLY)
        return v;
    int g;
    switch (elem) {
    case 1: g = m_ad0[5]; break;
    case 2: g = m_ad0[7]; break;
    case 3: g = m_ad0[4]; break;
    case 4: g = m_ad0[6]; break;
    case 5: g = m_ad0[9]; break;
    case 6: g = m_ad0[8]; break;
    default: return v;
    }
    if (g == 0)
        return v;
    double d = (double)v;
    return (float)(d - CommonUtils::calcPercent(d, (double)g));
}
float BattleUnit::calcDecDamagePer(BattleUnit* a, BattleUnit* b, float v, bool f) {
    float r = v - b->m_4f8->getDecDamagePer(a, b->getElement(), f);
    if (a->m_4e8->getProcId() != 0x2724) {
        r = r - b->m_1e8->getDecDamagePer(false);
    }
    return r;
}
int BattleUnit::getRecoverSkillCost() {
    int cost = getSkillCost(m_220, false);
    if (isHaveExtraSkill() && isUseSkill()) return getSkillCost(m_228, false);
    return cost;
}
void BattleUnit::clearUpBuffList() {
    clearUpBuffList(std::vector<std::string>());
}
static inline int skillValue(const SafeInt& s)
{
    return s.m_enc ^ s.m_key;
}
void BattleUnit::resetSkillGage()
{
    if (m_230 && m_999) {
        int cur = m_218;
        if (cur >= getSkillCost(m_230, false))
            m_218 = getSkillCost(m_230, false);
    } else if (isHaveExtraSkill()) {
        int a = skillValue(m_20c);
        if (a >= 1) {
            int sum = skillValue(m_200) + a;
            int c1 = getSkillCost(m_220, false);
            if (sum >= getSkillCost(m_220, false)) {
                int d = sum - c1;
                if (d >= 1) {
                    int g = getSkillCost(m_220, false);
                    m_200 = SafeInt(0);
                    incSkillGage(g, true, false);
                    m_20c = SafeInt(0);
                    incSkillGage(d, true, false);
                    return;
                }
            }
            m_200 = SafeInt(0);
            incSkillGage(sum, true, false);
        }
    }
}
void BattleUnit::clearBuff(int buffId)
{
    cocos2d::CCMutableArray<BattleUnitBuff*>* list = new cocos2d::CCMutableArray<BattleUnitBuff*>();
    list->autorelease();
    for (int i = 0; i < m_1e8->getCount(); i++)
    {
        BattleUnitBuff* b = m_1e8->getObject(i);
        if (b->getBuffID() == buffId)
        {
            if (b->getClearEnable())
            {
                list->addObject(b);
            }
        }
    }
    m_1e8->clear(list);
}
template <class T> static inline int indexOf(cocos2d::CCMutableArray<T>* list, T unit) {
typename cocos2d::CCMutableArray<T>::CCMutableArrayIterator it; if (list->begin() == list->end() || !unit) return 0; int i = 0; for (it = list->begin(); it != list->end(); ++it) { if (*it == unit) return i; i++; } return 0;
}
int BattleUnit::getPartyIndex() { return indexOf<BattleUnit*>(getMyParty()->getBattleUnitList(), this); }
void BattleUnit::setBattleEvent(BattleUnit* a0, int a1, int a2, std::string a3) {
    BattleEventData* ev = new BattleEventData();
    ev->autorelease();
    ev->setTargetUnit(a0);
    ev->setEventID(a1);
    ev->setWaitFrame(a2);
    ev->setParams(a3);
    m_980->addObject(ev);
}
void BattleUnit::clearUpBuffList(std::vector<std::string> v) {
    cocos2d::CCMutableArray<BattleUnitBuff*>* arr = new cocos2d::CCMutableArray<BattleUnitBuff*>();
    arr->autorelease();
    for (int i = 0; i < m_1e8->getCount(); i++) {
        BattleUnitBuff* b = m_1e8->getObject(i);
        if (b->getBuffID() == 0x3c || b->getBuffID() == 0x3e8 || b->getBuffID() == 0x3e9 ||
            b->getBuffID() == 0x3ea || b->getBuffID() == 0x3eb || b->getBuffID() == 0x3ec ||
            b->getBuffID() == 0x5f || b->getBuffID() == 0x60 || b->getBuffID() == 0x61 ||
            b->getBuffID() == 0x62 || b->getBuffID() == 0x63 || b->getBuffID() == 0x64 ||
            b->getBuffID() == 0x5b || b->getBuffID() == 0x7d0 || b->getBuffID() == 0x92 ||
            b->getBuffID() == 0x93 || b->getBuffID() == 0x95 || b->getBuffID() == 0x97 ||
            b->getBuffID() == 0x98)
            continue;
        if (b->getRestTurn() < 0 && b->getBuffID() != 0xc) continue;
        bool keep = true;
        for (size_t k = 0; v.size() > k; k++) {
            keep &= b->getBuffID() != CommonUtils::StrToInt(v[k]);
        }
        if (keep) {
            arr->addObject(b);
        }
    }
    m_1e8->clear(arr);
}
void BattleUnit::setStatusMyChangeBuff(BattleUnit* p, int a, int b, int c, float f, int d, int e, bool g, bool h) {
  if (f != 0.0f) {
    if (f > 0.0f) {
      if (c == 0) p->m_1e8->set(a + 0x7c, b, 0, f, d, e, g, h);
    } else if (a + 0x80 <= 0x82 && c == 0) {
      p->m_1e8->set(a + 0x80, b, 0, f, d, e, g, h);
    }
  }
}
bool BattleUnit::isStrongElement(int attack, int defend)
{
    const float big = 1.5f;
    float v = 1.0f;
    switch (attack) {
    case 1:
        v = defend == 2 ? 0.5f : 1.0f;
        v = defend == 3 ? big : v;
        break;
    case 2:
        v = defend == 4 ? 0.5f : 1.0f;
        v = defend == 1 ? big : v;
        break;
    case 3:
        v = defend == 1 ? 0.5f : 1.0f;
        v = defend == 4 ? big : v;
        break;
    case 4:
        v = defend == 3 ? 0.5f : 1.0f;
        v = defend == 2 ? big : v;
        break;
    default:
        break;
    }
    bool p56 = (attack == 5) & (defend == 6);
    bool p65 = (attack == 6) & (defend == 5);
    bool pair = p65 | p56;
    v = pair ? big : v;
    return v > 1.0f;
}
static float elementMultiplier(int attacker, int defender) {
    const float one = 1.0f;
    const float strong = 1.5f;
    const float weak = 0.5f;
    float m = one;
    switch (attacker) {
        case 1: m = defender == 2 ? weak : one; m = defender == 3 ? strong : m; break;
        case 2: m = defender == 4 ? weak : one; m = defender == 1 ? strong : m; break;
        case 3: m = defender == 1 ? weak : one; m = defender == 4 ? strong : m; break;
        case 4: m = defender == 3 ? weak : one; m = defender == 2 ? strong : m; break;
    }
    bool first = (attacker == 5) & (defender == 6);
    bool pair = ((attacker == 6) & (defender == 5)) | first;
    m = pair ? strong : m;
    return m;
}
static inline void considerElement(float& best, int& bestEl, int e, int tel) {
    float m = elementMultiplier(e, tel);
    bool better = m > best;
    best = better ? m : best;
    bestEl = better ? e : bestEl;
}
int BattleUnit::getActiveElement(BattleUnit* target) {
    int bestEl = this->getElement();
    int tel = target->getElement();
    float best = elementMultiplier(bestEl, tel);
    for (int e = 1; e <= 6; e++) {
        if (m_1e8->isSubElement(e)) considerElement(best, bestEl, e, target->getElement());
        if (m_4f8->isSubElement(e)) considerElement(best, bestEl, e, target->getElement());
        if (m_4e8->isSubElement(e)) considerElement(best, bestEl, e, target->getElement());
    }
    return bestEl;
}
std::string BattleUnit::getBadStateResists() { return m_500; }
BattleUnitPassive* BattleUnit::getUnitPassive() { return m_4f8; }
bool BattleUnit::isBadState() { return m_1f8->isBadState(); }
long long BattleUnit::getTotalAtk() {
    return getTotalAtk(true, true, true);
}
long long BattleUnit::getTotalDef() {
    return getTotalDef(true, true, true);
}
float BattleUnit::getElementRevise(int a, int b) {
    float r = 1.5f;
    float v;
    switch (a) {
    case 1:
        v = b == 2 ? 0.5f : 1.0f;
        v = b == 3 ? r : v;
        break;
    case 2:
        v = b == 4 ? 0.5f : 1.0f;
        v = b == 1 ? r : v;
        break;
    case 3:
        v = b == 1 ? 0.5f : 1.0f;
        v = b == 4 ? r : v;
        break;
    case 4:
        v = b == 3 ? 0.5f : 1.0f;
        v = b == 2 ? r : v;
        break;
    default:
        v = 1.0f;
        break;
    }
    int c1 = (a == 5) & (b == 6);
    int c2 = (a == 6) & (b == 5);
    return (c2 | c1) ? r : v;
}
int BattleUnit::getWeakResistState() { return m_164; }
void BattleUnit::incAICriticalCntUp(int n) {
    if (m_7b0[40] != -1) m_7b0[40] += n;
    if (m_7b0[41] != -1) m_7b0[41] += n;
    if (m_7b0[42] != -1) m_7b0[42] += n;
    if (m_7b0[43] != -1) m_7b0[43] += n;
    if (m_7b0[44] != -1) m_7b0[44] += n;
}
int BattleUnit::getCriticalResistState() { return m_160; }
BattleActionStatus* BattleUnit::getActionStatus() { return m_4e8; }
float BattleUnit::getDamageUpPer() {
    float v = 0.0f;
    v += m_1e8->getDamageUpPer();
    return v + m_4f8->getDamageUpPer();
}
int BattleUnit::feElementRevise(int elem)
{
    switch (elem) {
    case 1: return m_ad0[5];
    case 2: return m_ad0[7];
    case 3: return m_ad0[4];
    case 4: return m_ad0[6];
    case 5: return m_ad0[9];
    case 6: return m_ad0[8];
    default: return 0;
    }
}
static inline float barrierRate(int elem, int barrier)
{
    float f = 1.0f;
    switch (elem) {
    case 1:
        if (barrier == 2) f = 0.5f;
        if (barrier == 3) f = 1.5f;
        break;
    case 2:
        if (barrier == 4) f = 0.5f;
        if (barrier == 1) f = 1.5f;
        break;
    case 3:
        if (barrier == 1) f = 0.5f;
        if (barrier == 4) f = 1.5f;
        break;
    case 4:
        if (barrier == 3) f = 0.5f;
        if (barrier == 2) f = 1.5f;
        break;
    }
    bool a = elem == 5 && barrier == 6;
    bool b = elem == 6 && barrier == 5;
    if (b | a)
        f = 1.5f;
    return f;
}
float BattleUnit::elemBarrierRevise(BattleUnit* other, int elem)
{
    int barrier = m_1e8->getElemBarrierElem();
    float f1 = barrierRate(elem, barrier);
    float f2 = barrierRate(other->getElement(), barrier);
    if (f2 == 1.5f) {
        float base = f1;
        if (base < 1.0f) base = 1.0f;
        float bonus = 0.0f;
        if (other->m_4f8 && other->m_4f8->exist(50))
            bonus = other->m_4f8->getStrongElementDamageUp();
        float s = bonus + other->m_1e8->getStrongElementDamageUp();
        if (s < 0.0f) s = 0.0f;
        return base + s;
    }
    return f1;
}
float BattleUnit::elemBarrierDamage(float a, float b, float c, float d, float e, bool f) {
    return m_1e8->elemBarrierDamage(a, b, c, d, e, f);
}
int BattleUnit::calcSlipDamage(BattleUnit* a, BattleUnit* b, bool elem, int p4, int p5, int p6)
{
    long long atk1 = a->getAtk();
    double pct = CommonUtils::calcPercent((double)getAtk(), (double)p5);
    long long dmg = (long long)(pct + (double)atk1) + p4;
    long long def = b->getDef();
    float mult = 1.0f;
    if (elem)
    {
        int e1 = a->getElement();
        int e2 = b->getElement();
        float f = 1.0f;
        switch (e1)
        {
        case 1:
            f = (e2 == 2) ? 0.5f : 1.0f;
            f = (e2 == 3) ? 1.5f : f;
            break;
        case 2:
            f = (e2 == 4) ? 0.5f : 1.0f;
            f = (e2 == 1) ? 1.5f : f;
            break;
        case 3:
            f = (e2 == 1) ? 0.5f : 1.0f;
            f = (e2 == 4) ? 1.5f : f;
            break;
        case 4:
            f = (e2 == 3) ? 0.5f : 1.0f;
            f = (e2 == 2) ? 1.5f : f;
            break;
        default:
            break;
        }
        bool x = (e1 == 5) & (e2 == 6);
        bool y = (e1 == 6) & (e2 == 5);
        mult = (y | x) ? 1.5f : f;
    }
    float r = GameUtils::getBattleRandomForFloat(0.9f, 1.0f);
    long long rnd = GameUtils::getBattleRandom(25, 32);
    float v = mult * (float)(dmg - def) * r + (float)(dmg / rnd);
    double d8 = v;
    double pct2 = CommonUtils::calcPercent(d8, (double)p6);
    return (int)(float)(pct2 + d8);
}
int BattleUnit::calcRecover(BattleUnit* other, float a, float b)
{
    float mine = (float)getTotalHeal(true, true, true);
    float theirs = (float)other->getTotalHeal(true, true, true);
    return GameUtils::calcRecover(mine, theirs, a, (int)b);
}
int BattleUnit::calcRecover(float a, float b, float c, float d) {
    return GameUtils::calcRecover(a, b, c, (int)d);
}
int BattleUnit::calcBuffRecover(BattleUnit* o, float rate, int add)
{
    double heal = (float)o->getTotalHeal(true, true, true);
    double p = CommonUtils::calcPercent(heal, rate);
    float v = (float)(p + heal);
    return (int)(v / 10.0f) + add;
}
int BattleUnit::atkSlipDamageCat(int dmg, BattleUnit* target) {
    if (!target) return dmg;
    int sum = 0;
    if (target->m_4f8) {
        auto* list = (cocos2d::CCMutableArray<BattlePassiveParam*>*)target->m_4f8->getList(127);
        for (unsigned int i = 0; i < list->count(); i++) {
            BattlePassiveParam* p = list->getObjectAtIndex(i);
            if (!p) continue;
            int pct = p->getIntParam(0);
            int val = p->getIntParam(1);
            sum += GameUtils::judgeBattlePercent((float)pct) ? val : 0;
        }
    }
    auto* fixed = (PvpFixedSettingMst*)PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
    if (sum != 0) {
        int capped;
        if (fixed) {
            float cap = fixed->getPassiveDamageOverTimeCap(target->getOmniLevel());
            capped = cap < (float)sum ? (int)cap : sum;
        } else {
            capped = sum < 50 ? sum : 50;
        }
        int r = (int)((double)dmg - CommonUtils::calcPercent((double)dmg, (double)capped));
        dmg = r > 1 ? r : 1;
    }
    auto* blist = (cocos2d::CCMutableArray<BattleUnitBuff*>*)target->m_1e8->getList(150);
    for (unsigned int i = 0; i < blist->count(); i++) {
        BattleUnitBuff* b = blist->getObjectAtIndex(i);
        if (!b) continue;
        int v = (int)b->getParam(0);
        if (fixed) {
            float cap = fixed->getPassiveDamageOverTimeCap(target->getOmniLevel());
            v = cap < (float)v ? (int)cap : v;
        }
        if (v == 0) continue;
        int r = (int)((double)dmg - CommonUtils::calcPercent((double)dmg, (double)v));
        dmg = r > 1 ? r : 1;
    }
    return dmg;
}
bool BattleUnit::isGuard() { return m_35c; }
int BattleUnit::getRecoverSkillGage(int n) {
    if (n < 1) return 0;
    double rate;
    int cap;
    if (n > 199) {
        rate = 100.0;
        cap = 100;
    } else {
        int m = (unsigned char)n % 100;
        rate = n > 99 ? 100.0 : (double)m;
        cap = n > 99 ? m : 0;
    }
    int r = (int)CommonUtils::calcPercent(getSkillCost(m_220, false), rate);
    if (cap >= 1) r = (int)(CommonUtils::calcPercent(getSkillCost(m_228, false), cap) + r);
    return r;
}
std::string BattleUnit::getGuestID() { return m_900; }
cocos2d::CCArray* BattleUnit::getDamageList(long long hp, std::string s)
{
    cocos2d::CCArray* ret = new cocos2d::CCArray();
    ret->autorelease();
    std::vector<std::string> rows = CommonUtils::parseList(s, ",");
    for (size_t i = 0; rows.size() > i; i++) {
        std::vector<std::string> p = CommonUtils::parseList(rows[i], ":");
        BattleUnit::DamageDivData* d = new BattleUnit::DamageDivData();
        d->setFrame(CommonUtils::StrToInt(p[0]));
        int pct = CommonUtils::StrToInt(p[1]);
        d->setPercentage(pct);
        d->setDamage((long long)CommonUtils::calcPercent((double)hp, (double)pct));
        d->setPos(CommonUtils::StrToInt(p[2]));
        d->setType(CommonUtils::StrToInt(p[3]));
        ret->addObject(d);
        d->release();
    }
    int total = 0;
    for (unsigned int i = 0; i < ret->count(); i++) {
        BattleUnit::DamageDivData* e = (BattleUnit::DamageDivData*)ret->objectAtIndex(i);
        total = e->getDamage() + total;
    }
    if (total < hp && ret->count() >= 2) {
        BattleUnit::DamageDivData* f = (BattleUnit::DamageDivData*)ret->objectAtIndex(0);
        long long cur = f->getDamage();
        f->setDamage(hp - total + cur);
    }
    return ret;
}
void BattleUnit::incReserveDamage(long long a0) { m_630 += a0; }
float BattleUnit::getBuffParam(int a0, int a1) { return m_1e8->getTotalParam(a0, a1); }
void BattleUnit::setCriInc() { m_16c += 1; }
static inline long long hpNow(BattleUnit* u) {
    long long hp = u->m_7a0 - u->m_658;
    long long mh = u->getTotalMaxHp(false, true);
    if (u->m_1e8->exist(0x2919)) {
        hp = mh;
    } else if (hp > mh) {
        u->m_7a0 = mh + u->m_658;
        BattleManager* bm = BattleState::shared()->getBattleManager();
        if (bm && !bm->isExitBattle()) u->updateHp();
        hp = mh;
    }
    return hp;
}
void BattleUnit::onCounter(BattleUnit* target) {
    if (!target) return;
    long long v = hpNow(this);
    if (v < 1) return;

    cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getList(0x72);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        if (!p) continue;
        int procId = p->getProcID();
        int k = p->getPassiveIndex();
        std::string sA = "";
        std::string sE = "";
        std::string sB = "";
        if (procId != 0x72) continue;

        sA = p->getStrParam(0);
        sB = p->getStrParam(1);
        float fB = p->getParam(2);
        sE = p->getStrParam(4);
        float fD = p->getParam(3);

        for (unsigned int j = 0; j < target->m_988->count(); j++) {
            BattleUnit::PassiveLimitData* q = target->m_988->getObjectAtIndex(j);
            if (q->getPassiveID() == 0x72 && q->getPassiveIndex() == k) break;
        }
        if (m_400) m_400->getTurnCnt();

        int calc = (int)fD;
        bool hit;
        {
            std::vector<std::string> parts = CommonUtils::parseList(sA, ":");
            int w = calc;
            if (parts.size() == 1) {
                int t = CommonUtils::StrToInt(parts[0]);
                if (t == 2) {
                    int r = (int)target->getDefaultDebuffResist(1);
                    r = (int)(target->m_4f8->getTotalParam(0x49, 6) + (float)r);
                    r = (int)(target->m_1e8->getTotalParam(0x78, 0) + (float)r);
                    double pct = CommonUtils::calcPercent((double)calc, (double)r);
                    int d = (int)((double)calc - pct);
                    w = d < 0 ? 0 : d;
                } else if (t == 4) {
                    int r = (int)target->getDefaultDebuffResist(2);
                    r = (int)(target->m_4f8->getTotalParam(0x49, 7) + (float)r);
                    r = (int)(target->m_1e8->getTotalParam(0x79, 0) + (float)r);
                    double pct = CommonUtils::calcPercent((double)calc, (double)r);
                    int d = (int)((double)calc - pct);
                    w = d < 0 ? 0 : d;
                } else if (t == 6) {
                    int r = (int)target->getDefaultDebuffResist(3);
                    r = (int)(target->m_4f8->getTotalParam(0x49, 8) + (float)r);
                    r = (int)(target->m_1e8->getTotalParam(0x7a, 0) + (float)r);
                    double pct = CommonUtils::calcPercent((double)calc, (double)r);
                    int d = (int)((double)calc - pct);
                    w = d < 0 ? 0 : d;
                }
            }
            hit = GameUtils::judgeBattlePercent((float)w);
        }
        if (hit) {
            std::string cond;
            if (target->getType() == 1) {
                cond = std::string(target->m_a90);
            } else {
                cond = std::string(target->m_458);
                cond += "_" + CommonUtils::IntToString(target->m_1d0);
            }
            cond += "_" + CommonUtils::IntToString(0x72) + "_" + CommonUtils::IntToString((int)i);
            this->setPassiveCounTerBuff(target, cond, 0x72, k, (int)fB, sA, sB, sE);
        }
    }

    if (!m_1e8) return;
    cocos2d::CCMutableArray<BattleUnitBuff*>* bl = m_1e8->getList();
    for (unsigned int i = 0; i < bl->count(); i++) {
        BattleUnitBuff* b = bl->getObjectAtIndex(i);
        if (!b) continue;
        bool a = b->getUltimateSkillFlg();
        bool c = b->getDbbSkillFlg();
        if (b->getBuffID() == 0x99) {
            float f1 = b->getParam(1);
            float f0 = b->getParam(0);
            float f2 = b->getParam(2);
            int ci = (int)f1;
            int r = (int)target->getDefaultDebuffResist(1);
            r = (int)(target->m_4f8->getTotalParam(0x49, 6) + (float)r);
            r = (int)(target->m_1e8->getTotalParam(0x78, 0) + (float)r);
            double pct = CommonUtils::calcPercent((double)ci, (double)r);
            int d = (int)((double)ci - pct);
            d = d < 0 ? 0 : d;
            if (GameUtils::judgeBattlePercent((float)d)) {
                target->m_1e8->set(2, 5, 0, f0, (int)f2, a, c);
            }
        }
        if (b->getBuffID() == 0x9a) {
            float f1 = b->getParam(1);
            float f0 = b->getParam(0);
            float f2 = b->getParam(2);
            int ci = (int)f1;
            int r = (int)target->getDefaultDebuffResist(2);
            r = (int)(target->m_4f8->getTotalParam(0x49, 7) + (float)r);
            r = (int)(target->m_1e8->getTotalParam(0x79, 0) + (float)r);
            double pct = CommonUtils::calcPercent((double)ci, (double)r);
            int d = (int)((double)ci - pct);
            d = d < 0 ? 0 : d;
            if (GameUtils::judgeBattlePercent((float)d)) {
                target->m_1e8->set(4, 5, 0, f0, (int)f2, a, c);
            }
        }
        if (b->getBuffID() == 0x9b) {
            float f1 = b->getParam(1);
            float f0 = b->getParam(0);
            float f2 = b->getParam(2);
            int ci = (int)f1;
            int r = (int)target->getDefaultDebuffResist(3);
            r = (int)(target->m_4f8->getTotalParam(0x49, 8) + (float)r);
            r = (int)(target->m_1e8->getTotalParam(0x7a, 0) + (float)r);
            double pct = CommonUtils::calcPercent((double)ci, (double)r);
            int d = (int)((double)ci - pct);
            d = d < 0 ? 0 : d;
            if (GameUtils::judgeBattlePercent((float)d)) {
                target->m_1e8->set(6, 5, 0, f0, (int)f2, a, c);
            }
        }
    }
}
void BattleUnit::isArenaBattle() { if (m_400) m_400->isArenaBattle(); }
int BattleUnit::getDamageDispCnt(std::string s)
{
    if (s.length() == 0)
        return 1;
    std::vector<std::string> list = CommonUtils::parseList(s, ",");
    return list.size();
}
int BattleUnit::getSkillMoveType() {
    int t = getActionMoveType();
    BattleUnitSkill* skill = m_238;
    if (!skill) {
        skill = m_220;
        m_238 = skill;
    }
    if (BattleState::shared()->isPlayGuildRaidMission() && BattleState::shared()->isGuildRaidBossBattle()) {
        if (skill) {
            GuildGuardianSkillMst* g = (GuildGuardianSkillMst*)GuildGuardianSkillMstList::shared()->getObject(CommonUtils::StrToInt(skill->getSkillID()));
            if (g && g->getMoveMotion() == 0) {
                t = 3;
            }
        }
    } else if (skill) {
        UnitSkillMst* m = UnitSkillMstList::shared()->getObject(skill->getSkillID());
        if (m && !m->getMoveFLg()) {
            t = 3;
        }
    }
    return t;
}
int BattleUnit::getUnitImgType() { return m_470; }
void* BattleUnit::decode(long long x) {
    return (void*)(x - m_658);
}
void* BattleUnit::encode(long long x) {
    return (void*)(m_658 + x);
}
void BattleUnit::setHpSubUnit(long long v) {
    m_7a0 = m_658 + v;
    if (m_400 && !m_400->isExitBattle()) {
        updateHpSubUnit();
    }
}
bool BattleUnit::incHp(long long v) {
  long long hp = m_7a0 - m_658 + v;
  if (hp > getTotalMaxHp(false, true)) hp = getTotalMaxHp(false, true);
  m_7a0 = hp + m_658;
  BattleManager* bm = BattleState::shared()->getBattleManager();
  if (bm && !bm->isExitBattle()) updateHp();
  BattleManager* am = BattleState::shared()->getBattleManager();
  if (getType() == 2) am->updateEnemyStatus();
  updateHp();
  setPassiveStateIcon();
  return BattleState::shared()->isPlayNewTrial();
}
void BattleUnit::updateFieldHpBar() {  }
void BattleUnit::incHpSubUnit(long long v) {
    long long hp = m_7a0 - m_658 + v;
    if (hp > getTotalMaxHp(false, true))
        hp = getTotalMaxHp(false, true);
    m_7a0 = hp + m_658;
    if (m_400 && !m_400->isExitBattle())
        updateHpSubUnit();
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (getType() == 2)
        ((ChallengeArenaBattleManager*)bm)->updateEnemyStatus();
}
void BattleUnit::decHp(int kind, long long dmg) {
    long long hp = m_7a0;
    long long base = m_658;
    if (UserDebugInfo::shared()->getAgeingFlg() && getType() == 1) {
        return;
    }
    long long n = hp - base - dmg;
    if (n <= 0) {
        if (m_6b5) {
            n = getType() == 2;
        } else {
            n = 0;
        }
    }
    if (!m_1b8) {
        m_4d4 = 1.0f;
        m_4d8 = 2.0f;
        m_4ca = true;
        m_4cc = 0;
        m_4d0 = 4;
    }
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (UserInfo::shared()->isTutoPlaying()) {
        if (getType() == 1 && n < 1) {
            n = 1;
        }
    }
    m_7a0 = m_658 + n;
    BattleManager* bm2 = BattleState::shared()->getBattleManager();
    if (bm2 && !bm2->isExitBattle()) {
        updateHp();
    }
    if (getType() == 2) {
        bm->updateEnemyStatus();
    }
    updateHp();
    if (getType() == 1) {
        m_644 += 1.0f;
    } else if (!m_392 && !m_393 && !m_391 && !m_390) {
        m_644 += 1.0f;
    } else if (m_648 < 4.0f && m_644 < 4.0f) {
        m_644 += 1.0f;
    }
    if ((unsigned int)kind <= 11u && ((1 << kind) & 0x806)) {
        m_630 -= dmg;
    }
}
float BattleUnit::damageBossRiseAdd() {
    float v = m_648;
    if (v < 4.0f) {
        v = m_644;
        if (v < 4.0f) {
            v += 1.0f;
            m_644 = v;
        }
    }
    return v;
}
void BattleUnit::decReserveDamage(long long x) {
    m_630 -= x;
}
bool BattleUnit::multSubIncHp(int a0) { return 0; }
bool BattleUnit::multSubDecHp(int a0, int a1) { return 0; }
long long BattleUnit::getHitDamage() { return m_480; }
void BattleUnit::setHitDamage(long long a0) { m_480 = a0; }
void BattleUnit::incHitDamage(long long a0) { m_480 += a0; }
bool BattleUnit::isAction() {
    return (unsigned int)(m_198 - 2) < 3u;
}
bool BattleUnit::isDefaultPosition() {
    if (m_188->getAnimeX() != m_1a8) {
        return false;
    }
    return m_188->getAnimeY() == m_1ac;
}
bool BattleUnit::isDispSkillAura() {
    if (!isUseSkill() || m_198 == 9 || m_408) return false;
    if (isActionEnable() && m_1bc != 5 && m_198 != 1) return false;
    if (m_188->getAnimeX() != m_1a8) return false;
    if (m_188->getAnimeY() == m_1ac) return isMyTurn();
    return false;
}
bool BattleUnit::isUseSkill() {
  if (m_999) return false;
  if (!m_220) return false;
  size_t n = m_220->getSkillID().length();
  if (n > 0) {
    if (m_198 == 9) return false;
    if (m_408) return false;
    if (m_1f8->exist(5)) return false;
    if (!m_b9e) return false;
    if (isSkillFree()) return true;
    if (m_b91) return false;
    int have = m_200.get();
    return have >= getSkillCost(m_220, false);
  }
  return false;
}
bool BattleUnit::isStartAction()
{
    if (!isActionEnable())
        return false;
    if (m_1bc == 5)
        return false;
    return m_198 != 1;
}
bool BattleUnit::isWaitAction() {
    if (isActionEnable() && m_198 == 1) return true;
    return false;
}
bool BattleUnit::isBehaviorFlg() { return m_408; }
bool BattleUnit::isEndAction() {
  if (!isActionEnable() || m_198 == 7) return true;
  DamageList::shared()->isActionUnit(this);
  return false;
}
bool BattleUnit::isReAction() { return m_63e; }
void BattleUnit::forcedEndAction() { m_198 = 7; }
bool BattleUnit::isGuradEnable() { return m_198 == 7; }
bool BattleUnit::isTargetSelect() {
    unsigned int s = m_198 - 8;
    if (s < 3) return false;
    return !m_408;
}
std::string BattleUnit::getTargetDisIDList() {
  std::string r = "";
  if (m_1c8) {
    for (unsigned int i = 0; i < m_1c8->count(); i++) {
      BattleUnit* u = m_1c8->getObjectAtIndex(i);
      if (!u) continue;
      int type = u->getType();
      if (!r.empty()) r += ",";
      if (type == 1) {
        std::string d = u->getUserUnitDisID();
        r += d;
      } else {
        std::string d = u->m_458;
        r += d;
      }
    }
  }
  return r;
}
void BattleUnit::setBehaviorFlg(bool a0) { m_408 = a0; }
bool BattleUnit::isHpActive()
{
    long long cur0 = m_7a0;
    long long sz = m_658;
    long long maxHp = getTotalMaxHp(false, true);
    if (m_1e8->exist(0x2919))
        return maxHp > 0;
    long long cur = cur0 - sz;
    if (cur <= maxHp)
        return cur > 0;
    m_7a0 = maxHp + m_658;
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm && !bm->isExitBattle())
        updateHp();
    return maxHp > 0;
}
void BattleUnit::debugSlow(int n) {
    m_188->setAnimeSlow((float)n);
}
int BattleUnit::getPartyPosition() { return m_1d0; }
void BattleUnit::setPartyPosition(int a0) { m_1d0 = a0; }
long BattleUnit::getTotalMaxHp(bool, bool withArena)
{
    long long hp = getMaxHp();
    float bonus;
    if (withArena) {
        bonus = 0.0f;
        bonus += m_4f8->getHpUpPer();
        hp += m_4f8->getHpUp();
        if (UserArenaRuleInfo::shared()->checkEnable(this, 5))
            bonus += (float)UserArenaRuleInfo::shared()->getParam(9);
        if (UserArenaRuleInfo::shared()->checkEnable(this, 6))
            bonus += (float)UserArenaRuleInfo::shared()->getParam(6);
    } else {
        bonus = 0.0f;
    }
    float t = bonus + m_5c0.get();
    float pctBase = m_5e0 + t;
    double d0 = CommonUtils::calcPercent((double)getMaxHp(), (double)pctBase);
    long long x12 = (long long)(d0 + (double)hp);
    int sv = m_5b4.get();
    long long x23 = (long long)m_5dc + x12 + sv;
    bool isType1 = getType() == 1;
    bool big = x23 >= 100000;
    bool capped = isType1 & big;

    int sumA = 0;
    cocos2d::CCMutableArray<BattleUnitBuff*>* list1 = m_1e8->getList(10501);
    for (unsigned int i = 0; i < list1->count(); i++) {
        BattleUnitBuff* b = list1->getObjectAtIndex(i);
        if (b)
            sumA += (int)b->getParam(0);
    }

    int sumB0 = 0, sumB1 = 0, mx = 0;
    cocos2d::CCMutableArray<BattleUnitBuff*>* list2 = m_1e8->getList(11002);
    for (unsigned int i = 0; i < list2->count(); i++) {
        BattleUnitBuff* b = list2->getObjectAtIndex(i);
        if (b) {
            sumB0 += (int)b->getParam(0);
            sumB1 += (int)b->getParam(1);
            int v = (int)b->getParam(2);
            if (mx < v)
                mx = v;
        }
    }

    float pct = (float)(sumB0 - sumA) / 100.0f;
    double base = capped ? 99999.0 : (double)x23;
    long long p = (long long)(base + base * (double)pct);
    if (sumB1 > 0) {
        double c = CommonUtils::calcPercent((double)m_4a8, (double)sumB1);
        p = (long long)(c + (double)p);
    }
    if (mx >= 1 && p > mx)
        p = mx;
    if (p <= 1)
        p = 1;

    PvpFixedSettingMst* mst = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
    if (mst) {
        float f = mst->getHpMod(m_b74) / 1000.0f * (float)p;
        long long q = (long long)f;
        if (q <= 1)
            q = 1;
        p = q;
    }
    return p;
}
long long BattleUnit::getTotalAtk(bool b1, bool b2, bool b3)
{
    long long atk = getAtk();
    float s8 = 0;
    if (!b1 || !b2 || !b3) {
    } else {
        int revise = (int)(m_4e8->getReviseAtkAdd() + s8);
        atk += (int)(m_4e8->getMitigationAtkAdd() + (float)revise);
        s8 = m_4e8->getReviseAtkPer() + s8;
    }
    if (b1) {
        s8 += m_1e8->getAtkUpPer();
        if (BattleState::shared()->isPlayRaidMission()) {
            s8 += m_1f0->getAtkUpPer();
        }
    }
    if (b2) {
        s8 += m_4f8->getAtkUpPer();
        if (UserArenaRuleInfo::shared()->checkEnable(this, 5)) {
            s8 += (float)UserArenaRuleInfo::shared()->getParam(6);
        }
        if (UserArenaRuleInfo::shared()->checkEnable(this, 6)) {
            s8 += (float)UserArenaRuleInfo::shared()->getParam(3);
        }
    }
    if (m_1f8->exist(4)) {
        s8 -= 50.0f;
    }
    if (m_999) {
        s8 += (float)getOverDriveUpAtk();
    }
    if (FUNC_UNIT_VIRTUALLY) {
        s8 += (float)m_ad0[0];
    }
    if (b1 && b2 && b3) {
        s8 += m_4e8->getMitigationAtkPer();
    }
    atk = (long long)(CommonUtils::calcPercent((double)getAtk(), (double)s8) + (double)atk);
    if (b1 && b3) {
        atk += m_1e8->getConvertAtk();
    }
    if (b2 && b3) {
        atk += m_4f8->getConvertAtk();
    }
    long long v = atk + m_4f8->getAtkUp();
    long long res = v;
    bool done = false;
    if (getType() == 1) {
        int lim = m_4f8 ? m_4f8->getParamMaxOver(0) : 0;
        if (lim < 0) {
            lim = 0;
        }
        if (m_1e8->exist(0x2918)) {
            int t = (int)m_1e8->getTotalParam(0x2918, 2);
            if (lim < t) {
                lim = t;
            }
        }
        res = (v > lim && lim > 99999) ? lim : v;
        done = lim > 99999;
    }
    if (!done && getType() == 1 && v > 99999) {
        res = 99999;
    }
    atk = res;
    PvpFixedSettingMst* p = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
    if (p) {
        float f = p->getAtkMod(m_b74) / 1000.0f;
        long long r = (long long)(f * (float)atk);
        if (r <= 1) {
            r = 1;
        }
        atk = r;
    }
    return atk;
}
int BattleUnit::getFeBonusStatusAtk() { return m_ad0[0]; }
long long BattleUnit::getTotalDef(bool a0, bool a1, bool a2) {
    long long total = getDef();
    float def = 0.0f;
    if (a0) {
        def = m_1e8->getDefUpPer() + 0.0f;
        if (BattleState::shared()->isPlayRaidMission()) def += m_1f0->getDefUpPer();
    }
    if (a1) {
        def += m_4f8->getDefUpPer();
        if (UserArenaRuleInfo::shared()->checkEnable(this, 5)) def += UserArenaRuleInfo::shared()->getParam(7);
        if (UserArenaRuleInfo::shared()->checkEnable(this, 6)) def += UserArenaRuleInfo::shared()->getParam(4);
    }
    if (m_1f8->exist(2)) def += -50.0f;
    if (m_999) def += getOverDriveUpDef();
    if (FUNC_UNIT_VIRTUALLY) def += m_ad0[1];
    total = (long long)(CommonUtils::calcPercent((double)getDef(), (double)def) + (double)total);
    if (a0 && a2) total += m_1e8->getConvertDef();
    if (a1 && a2) total += m_4f8->getConvertDef();
    long long r = total + m_4f8->getDefUp();
    if (getType() == 1 && r > 99999) r = 99999;
    PvpFixedSettingMst* p = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
    if (p) {
        float f = p->getDefMod(m_b74) / 1000.0f;
        long long v = (long long)(f * (float)r);
        r = v > 1 ? v : 1;
    }
    return r;
}
int BattleUnit::getFeBonusStatusDef() { return m_ad0[1]; }
long long BattleUnit::getTotalHeal(bool isBuff, bool isPassive, bool isConvert)
{
    long long heal = getHeal();
    float up = 0.0f;
    if (isBuff)
        up = m_1e8->getHealUpPer() + 0.0f;
    if (isPassive) {
        up = up + m_4f8->getHealUpPer();
        if (BattleState::shared()->isPlayRaidMission())
            up = up + m_1f0->getHealUpPer();
        if (UserArenaRuleInfo::shared()->checkEnable(this, 5))
            up = up + (float)UserArenaRuleInfo::shared()->getParam(8);
        if (UserArenaRuleInfo::shared()->checkEnable(this, 6))
            up = up + (float)UserArenaRuleInfo::shared()->getParam(5);
    }
    if (getType() == 1) {
        if (m_1f8->exist(3))
            up = up - 50.0f;
    }
    if (m_999)
        up = up + (float)getOverDriveUpHeal();
    if (FUNC_UNIT_VIRTUALLY)
        up = up + (float)m_ad0[2];
    double v = CommonUtils::calcPercent((double)getHeal(), (double)up) + (double)heal;
    heal = (long long)v;
    if (isBuff && isConvert)
        heal += m_1e8->getConvertHeal();
    if (isPassive && isConvert)
        heal += m_4f8->getConvertHeal();
    long long r = heal + m_4f8->getHealUp();
    if (getType() == 1 && r > 99999)
        r = 99999;
    PvpFixedSettingMst* fs = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
    if (fs) {
        float rec = fs->getRecMod(m_b74) / 1000.0f;
        long long s = (long long)(rec * (float)r);
        r = s > 1 ? s : 1;
    }
    return r;
}
int BattleUnit::getFeBonusStatusHel() { return m_ad0[2]; }
float BattleUnit::getTotalCriticalPer() { return getTotalCriticalPer(0); }
bool BattleUnit::isDropItem()
{
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (getType() == 1)
        return bm->isDropPlayer();
    return bm->isDropEnemy();
}
float BattleUnit::getDropBattleCrystalPer(BattleUnit* a, bool b) {
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm->isTutoPlaying()) return bm->getTutoDropBattleCrystalPer();
    BattleManager* bm2 = BattleState::shared()->getBattleManager();
    bool ok = (getType() == 1) ? bm2->isDropPlayer() : bm2->isDropEnemy();
    float s8 = 0.0f;
    if (!ok) return s8;
    if (!bm->isDropBattleCrystal()) return 0.0f;
    bool challenge = BattleState::shared()->isPlayChallengeMission();
    if (challenge) {
        s8 = ChallengeBattleSetting::shared()->getBattleCrystalDropPer();
    } else {
        s8 = 35.0f;
    }
    float s11 = 0.0f;
    if (!challenge || s8 > 0) {
        float s9 = ((BattleActionStatus*)m_4e8)->getReviseBattleCrystal() + 0.0f;
        s9 = s9 + m_1e8->getBattleCrystalDropUpPer(b);
        s9 = s9 + m_4f8->getBattleCrystalDropUpPer(b);
        s11 = s9;
    }
    float s9 = 0.0f;
    float s10 = 0.0f;
    if (a->m_4f8 && (a->m_4f8->exist(0x33) || (a->m_4f8 && a->m_4f8->exist(0x35)))) {
        s9 = a->m_4f8->getBaseBattleCrystalDropResistPer();
        s10 = a->m_4f8->getPassiveBattleCrystalDropResistPer();
    }
    s9 = s9 + a->m_1e8->getBaseBattleCrystalDropResistPer();
    float bp = a->m_1e8->getPassiveBattleCrystalDropResistPer();
    s10 = s10 + bp;
    if (s9 > 0) {
        s8 = (float)((double)s8 - CommonUtils::calcPercent((double)s8, (double)s9));
    }
    if (s10 > 0) {
        s11 = (float)((double)s11 - CommonUtils::calcPercent((double)s11, (double)s10));
    }
    s8 = s8 + s11;
    if (BattleState::shared()->isSandbag()) {
        if (a->m_15c == 2) return 0.0f;
        if (a->m_15c == 1) s8 = s8 * 0.5f;
    }
    return s8;
}
int BattleUnit::getDropCrystalState() { return m_15c; }
float BattleUnit::getDropHeartCrystalPer(BattleUnit* o, bool flag)
{
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm->isTutoPlaying())
        return bm->getTutoDropHeartCrystalPer();

    BattleManager* bm2 = BattleState::shared()->getBattleManager();
    bool drop = (getType() == 1) ? bm2->isDropPlayer() : bm2->isDropEnemy();
    float s8 = 0.0f;
    float s11 = 0.0f;
    if (drop)
    {
        if (bm->isDropHeartCrystal())
        {
            bool doMods = true;
            if (BattleState::shared()->isPlayChallengeMission())
            {
                s8 = ChallengeBattleSetting::shared()->getHeartCrystalDropPer();
                doMods = s8 > 0.0f;
            }
            else
            {
                s8 = 10.0f;
            }
            if (doMods)
            {
                float t = m_4e8->getReviseHeartCrystal() + 0.0f;
                t = t + m_1e8->getHeartCrystalDropUpPer(flag);
                s11 = t + m_4f8->getHeartCrystalDropUpPer(flag);
            }
            float s9 = 0.0f;
            float s10 = 0.0f;
            if (o->m_4f8 != nullptr)
            {
                if (o->m_4f8->exist(0x33) || (o->m_4f8 != nullptr && o->m_4f8->exist(0x35)))
                {
                    s9 = o->m_4f8->getBaseHeartCrystalDropResistPer();
                    s10 = o->m_4f8->getPassiveHeartCrystalDropResistPer();
                }
            }
            s9 = s9 + o->m_1e8->getBaseHeartCrystalDropResistPer();
            s10 = s10 + o->m_1e8->getPassiveHeartCrystalDropResistPer();
            if (s9 > 0.0f)
            {
                double d8 = s8;
                s8 = (float)(d8 - CommonUtils::calcPercent(d8, (double)s9));
            }
            if (s10 > 0.0f)
            {
                double d9 = s11;
                s11 = (float)(d9 - CommonUtils::calcPercent(d9, (double)s10));
            }
            s8 = s8 + s11;
            if (BattleState::shared()->isSandbag())
            {
                int t = o->m_15c;
                if (t == 2)
                    s8 = 0.0f;
                else if (t == 1)
                    s8 = s8 * 0.5f;
            }
        }
    }
    return s8;
}
static inline BattleUnitDropMaterial* dropAt(BattleUnit* other, int index)
{
    if (static_cast<unsigned int>(index) < other->m_570->count())
        return other->m_570->getObjectAtIndex(index);
    return nullptr;
}
float BattleUnit::getDropMaterialPer(BattleUnit* other, int index, bool flag)
{
    float result = 0.0f;
    if (BattleState::shared()->getBattleManager()->isDropMaterial()) {
        BattleManager* manager = BattleState::shared()->getBattleManager();
        bool typeOk = (getType() == 1) ? manager->isDropPlayer() : manager->isDropEnemy();
        if (typeOk && static_cast<unsigned int>(index) < other->m_570->count()) {
            if (dropAt(other, index)->getDropRest() >= 1 && !(dropAt(other, index)->getDropPer() <= 0.0f) && !BattleState::shared()->isPlayChallengeMission()) {
                ItemMst* item = ItemMstList::shared()->getObject(dropAt(other, index)->getItemID());
                if (item) {
                    int defaultResist = other->m_4f8->getDropMaterialDefaultResist(index);
                    int upResist = other->m_4f8->getDropMaterialUpResist(index);
                    double dp = dropAt(other, index)->getDropPer();
                    float part = (float)(dp - CommonUtils::calcPercent(dp, defaultResist));
                    if (MissionInfo::shared()->isBonusMaterialDrop())
                        part = MissionInfo::shared()->getBonusRate() * part;
                    float buff = m_1e8->getMaterialDropUpPer(flag);
                    float total = buff + m_4f8->getMaterialDropUpPer(flag);
                    double tot = total;
                    result = part + (float)(tot - CommonUtils::calcPercent(tot, upResist));
                }
            }
        }
    }
    return result;
}
int BattleUnit::getMaterialDropRest(int i) {
    if ((unsigned int)i < m_570->count()) return m_570->getObjectAtIndex(i)->getDropRest();
    return 0;
}
float BattleUnit::getMaterialDropPer(int i) {
    BattleUnitDropMaterial* p = nullptr;
    if ((unsigned int)i < m_570->count())
        p = m_570->getObjectAtIndex(i);
    return p->getDropPer();
}
std::string BattleUnit::getDropMaterialID(int i) {
    BattleUnitDropMaterial* p = nullptr;
    if ((unsigned int)i < m_570->count())
        p = m_570->getObjectAtIndex(i);
    return p->getItemID();
}
float BattleUnit::getDropZelPer(BattleUnit* a, bool b) {
    float s8 = 0.0f;
    if (!BattleState::shared()->getBattleManager()->isDropZel()) return s8;
    BattleManager* bm = BattleState::shared()->getBattleManager();
    bool ok = (getType() == 1) ? bm->isDropPlayer() : bm->isDropEnemy();
    if (!ok) return s8;
    if (a->m_518.get() < 1) return s8;
    if (a->m_524.get() < 1) return s8;
    int def = a->m_4f8->getDropZelDefaultResist();
    int up = a->m_4f8->getDropZelUpResist();
    if (BattleState::shared()->isPlayChallengeMission()) return 10.0f;
    double total = MissionInfo::shared()->isBonusZel() ? 15.0 : 10.0;
    float s9 = (float)(total - CommonUtils::calcPercent(total, (double)def));
    float x = m_1e8->getZelDropUpPer(b);
    float y = m_4f8->getZelDropUpPer(b);
    double t = (double)(x + y);
    float z = (float)(t - CommonUtils::calcPercent(t, (double)up));
    s8 = s9 + z;
    return s8;
}
float BattleUnit::getDropKarmaPer(BattleUnit* other, bool flag)
{
    float result = 0.0f;
    if (BattleState::shared()->getBattleManager()->isDropKarma()) {
        BattleManager* manager = BattleState::shared()->getBattleManager();
        bool typeOk = (getType() == 1) ? manager->isDropPlayer() : manager->isDropEnemy();
        if (typeOk && other->m_53c.get() >= 1 && other->m_548.get() >= 1 && !BattleState::shared()->isPlayChallengeMission()) {
            int defaultResist = other->m_4f8->getDropKarmaDefaultResist();
            int upResist = other->m_4f8->getDropKarmaUpResist();
            double base = MissionInfo::shared()->isBonusKarma() ? 15.0 : 10.0;
            float part = (float)(base - CommonUtils::calcPercent(base, defaultResist));
            float buff = m_1e8->getKarmaDropUpPer(flag);
            float total = buff + m_4f8->getKarmaDropUpPer(flag);
            double tot = total;
            result = part + (float)(tot - CommonUtils::calcPercent(tot, upResist));
        }
    }
    return result;
}
int BattleUnit::getHeartCrystalRecover()
{
    float total = (float)getTotalHeal(true, true, true);
    float r = total / GameUtils::getBattleRandomForFloat(3.0f, 4.2f);
    float base = r;
    if (base <= 0.0f)
        base = 1.0f;
    float per = m_4f8->getReviseHeartCrystalRecoverPer() + 0.0f;
    double d = CommonUtils::calcPercent((double)base, (double)per) + (double)base;
    PvpFixedSettingMst* pvp = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
    float v = (float)d;
    if (BattleState::shared()->isPlayChallengeArena()) {
        v = ((float)ChallengeArenaSettingInfo::shared()->m_24 / 1000.0f) * v;
    } else if (pvp != nullptr) {
        v = (pvp->getHeartCrystalRevRateMod(m_b74) / 1000.0f) * v;
        if (v < 1.0f)
            v = 1.0f;
    }
    return (int)v;
}
float BattleUnit::getSparkBreakPer() {
    float r = 0.0f;
    r += m_1e8->getSparkBreakPer();
    return r;
}
int BattleUnit::getSparkBaseResistPer() {
    float a = m_4f8->getTotalParam(0x4d, 0);
    float z = 0;
    int ia = (int)(a + z);
    float b = m_1e8->getParams(0x90, 0);
    return (int)(b + (float)ia);
}
int BattleUnit::getSparkBuffResistPer()
{
    float base = 0;
    base += m_4f8->getTotalParam(0x4d, 1);
    int b = (int)base;
    float r = m_1e8->getParams(0x90, 1);
    r += b;
    return (int)r;
}
void* BattleUnit::getReraisePassiveData()
{
    void* ret = nullptr;
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getList(0x45);
    if (list) {
        for (unsigned int i = 0; i < list->count(); i++) {
            BattlePassiveParam* p = list->getObjectAtIndex(i);
            if (!p)
                continue;
            if (!isPassiveReraise(p))
                continue;
            int pct = (int)CommonUtils::getPercent((float)getMaxHp(), (float)m_9d0);
            int a = p->getIntParam(4) == 0 ? pct : 100 - pct;
            int b = p->getIntParam(2);
            int c = p->getIntParam(3);
            int d = (int)CommonUtils::calcPercent((double)(c - b), (double)a);
            if (!GameUtils::judgeBattlePercent((float)(b + d)))
                continue;
            if (p->getIntParam(0) >= 0)
                ret = p;
        }
    }
    return ret;
}
bool BattleUnit::isPassiveReraise(BattlePassiveParam* param)
{
    if (m_1e8) {
        if (m_1e8->exist(0x290e))
            return false;
        bool hit = m_1e8->exist(0x2919);
        if (!param)
            return false;
        if (hit)
            return false;
    } else if (!param) {
        return false;
    }
    int v = param->getIntParam(1);
    int count = 0;
    for (unsigned int i = 0; i < m_988->count(); i++) {
        BattleUnit::PassiveLimitData* p = m_988->getObjectAtIndex(i);
        if (p->getPassiveID() == 0x45) {
            if (p)
                count = p->getCount();
            break;
        }
    }
    int cap = v;
    PvpFixedSettingMstList* l = PvpFixedSettingMstList::shared();
    PvpFixedSettingMst* s = l->getObject(BattleState::shared()->getArenaFixedSettingKey());
    if (s) {
        float fv = (float)v;
        if (s->getPassiveReraiseCap(m_b74) < fv)
            cap = (int)s->getPassiveReraiseCap(m_b74);
    }
    return count < cap;
}
int BattleUnit::getPassiveReraisePer(BattlePassiveParam* param)
{
    if (!param)
        return 0;
    int hpPer = CommonUtils::getPercent(getMaxHp(), m_9d0);
    int base = (param->getIntParam(4) == 0) ? hpPer : 100 - hpPer;
    int low = param->getIntParam(2);
    int high = param->getIntParam(3);
    return low + (int)CommonUtils::calcPercent(high - low, base);
}
int BattleUnit::getPassiveReraiseRecoverPer(BattlePassiveParam* p) {
    if (p) return p->getIntParam(0);
    return 0;
}
static inline BattlePartyPassive* findReraise(BattleUnit* u) {
  for (unsigned int j = 0; j < u->m_988->count(); j++) {
    BattlePartyPassive* o = (BattlePartyPassive*)u->m_988->getObjectAtIndex(j);
    if (o->getParentID() == 0x45) return o;
  }
  return nullptr;
}
bool BattleUnit::isPassiveReraise() {
  if (m_1e8) {
    if (m_1e8->exist(0x290e)) return false;
    if (m_1e8->exist(0x2919)) return false;
  }
  cocos2d::CCMutableArray<BattlePassiveParam*>* list = static_cast<cocos2d::CCMutableArray<BattlePassiveParam*>*>(m_4f8->getList(0x45));
  if (!list) return false;
  for (unsigned int i = 0; i < list->count(); i++) {
    BattlePassiveParam* p = list->getObjectAtIndex(i);
    if (p) {
      int v = p->getIntParam(1);
      int cnt = 0;
      BattlePartyPassive* f = findReraise(this);
      if (f) cnt = f->getPriority();
      PvpFixedSettingMstList* lst = PvpFixedSettingMstList::shared();
      PvpFixedSettingMst* s = static_cast<PvpFixedSettingMst*>(lst->getObject(BattleState::shared()->getArenaFixedSettingKey()));
      if (s) {
        float fv = (float)v;
        if (s->getPassiveReraiseCap(m_b74) < fv) v = (int)s->getPassiveReraiseCap(m_b74);
      }
      if (cnt < v) return true;
    }
  }
  return false;
}
int BattleUnit::getPassiveReraiseCnt() {
  BattlePartyPassive* f = findReraise(this);
  if (f) return f->getPriority();
  return 0;
}
void* BattleUnit::getPassiveLimitData(int id)
{
    for (unsigned int i = 0; i < m_988->count(); i++) {
        BattleUnit::PassiveLimitData* p = m_988->getObjectAtIndex(i);
        if (p->getPassiveID() == id)
            return p;
    }
    return nullptr;
}
static inline BattleUnit::PassiveLimitData* findPassive(BattleUnit* self) {
  for (unsigned int i = 0; i < self->m_988->count(); i++) {
    BattleUnit::PassiveLimitData* p = self->m_988->getObjectAtIndex(i);
    if (p->getPassiveID() == 0x45) return p;
  }
  return nullptr;
}
void BattleUnit::incPassiveReraiseCnt() {
  BattleUnit::PassiveLimitData* d = findPassive(this);
  if (!d) {
    d = new BattleUnit::PassiveLimitData;
    memset(&d->m_1c, 0, 0x1c);
    d->m_18 = 0x45;
    m_988->addObject(d);
  }
  d->setCount(d->getCount() + 1);
}
int BattleUnit::getActionType() { return m_1bc; }
void BattleUnit::setChangeElement(int a0) { m_3a0 = a0; }
int BattleUnit::getChangeElement() { return m_3a0; }
void BattleUnit::setSkillParam(BattleUnitSkill* a0, std::string a1, int a2) {
    if (a1.empty()) return;
    UnitSkillMst* m = UnitSkillMstList::shared()->getObject(a1);
    if (!m) return;
    UnitSkillLevelMst* l = UnitSkillLevelMstList::shared()->getObject(a1, a2);
    if (!l) return;
    a0->setSkillID(m->getSkillID());
    a0->setSkillName(m->getSkillName());
    a0->setSkillLevel(a2);
    a0->setDescription(m->getDescription());
    a0->setTargetArea(m->getTargetArea());
    a0->setTargetType(m->getTargetType());
    a0->setWait(m->getWait());
    a0->setDropCheckCnt(m->getDropCheckCnt());
    a0->setProcessID(m->getProcessID());
    a0->setElement(m->getElement());
    a0->setActiveTurn(l->getActiveTurn());
    a0->setBraveBurstCost(l->getBraveBurstCost());
    a0->setProcessParam(l->getProcessParam());
    a0->setDamageFrame(m->getDamageFrame());
    a0->setEffectFrame(m->getEffectFrame());
    a0->setStartFrame(m->getStartFrame());
}
void BattleUnit::addSkill(BattleUnitSkill* skill)
{
    if (skill)
        m_578->addObject(skill);
}
void BattleUnit::setActiveSkill() {
    cocos2d::CCMutableArray<BattleUnitSkill*>* arr = m_578;
    if (arr->count() == 0) return;
    m_220 = arr->getObjectAtIndex(0);
}
static inline void applyFirstSkillGage(BattleUnit* unit)
{
    if (!unit->m_220->getSkillID().empty()) {
        unit->m_4f1 = false;
        unit->updateSkillGage();
    }
}
void BattleUnit::setUnitSkill(MonsterMst* mst)
{
    std::string unitId = mst->getUnitID();
    UnitMst* unit = UnitMstList::shared()->getObject(unitId);
    if (mst->getMonsterSkillID().empty()) {
        if (unit)
            setUnitSkill(unit, unit->getSkillID(), mst->getSkillLevel());
    } else {
        std::vector<std::string> units = CommonUtils::parseList(mst->getMonsterSkillID(), "@");
        for (size_t i = 0; units.size() > i; i++) {
            std::vector<std::string> parts = CommonUtils::parseList(units[i], ":");
            std::string name = parts[0];
            int stat = 0;
            if (parts.size() >= 2) {
                stat = CommonUtils::StrToInt(parts[1]);
            }
            BattleUnitSkill* skill = new BattleUnitSkill();
            setSkillParam(skill, name, mst->getSkillLevel());
            skill->setSkillNameDispFlg(stat != 0);
            if (skill->getDamageFrame().empty()) {
                skill->setDamageFrame(mst->getDamageFrame());
            }
            if (skill->getEffectFrame().empty()) {
                skill->setEffectFrame(mst->getEffectFrame());
            }
            addSkill(skill);
        }
        if (m_578->count() > 0) {
            m_220 = m_578->getObjectAtIndex(0);
        }
        applyFirstSkillGage(this);
        m_238 = nullptr;
    }
}
static inline std::vector<std::string> gsParts(MonsterMst* m) {
    return CommonUtils::split(m->getMonsterSkillID(), ",");
}
void BattleUnit::setGuildGuardianUnitSkill(MonsterMst* mst) {
    size_t n = lenOf(mst->getMonsterSkillID());
    if (n > 0) {
        std::vector<std::string> parts = gsParts(mst);
        for (size_t i = 0; parts.size() > i; i++) {
            std::vector<std::string> sub = CommonUtils::split(parts[i], ":");
            int lv = CommonUtils::StrToInt(sub[2]);
            GuildGuardianSkillGroupMst* g = GuildGuardianSkillGroupMstList::shared()->getObject(CommonUtils::StrToInt(sub[3]));
            std::vector<std::string> pl = CommonUtils::parseList(g->getParams(), "@");
            for (size_t k = 0; pl.size() > k; k++) {
                std::vector<std::string> q = CommonUtils::parseList(pl[k], ":");
                int id = CommonUtils::StrToInt(q[0]);
                int flag = 0;
                if (q.size() >= 2) flag = CommonUtils::StrToInt(q[1]);
                BattleUnitSkill* skill = new BattleUnitSkill();
                setGuildGuardianSkillParam(skill, id, lv);
                skill->setSkillNameDispFlg(flag != 0);
                if (skill->getDamageFrame().empty()) skill->setDamageFrame(mst->getDamageFrame());
                if (skill->getEffectFrame().empty()) skill->setEffectFrame(mst->getEffectFrame());
                addSkill(skill);
            }
        }
        if (m_578->count() > 0) m_220 = m_578->getObjectAtIndex(0);
        if (!m_220->getSkillID().empty()) {
            m_4f1 = false;
            updateSkillGage();
        }
        m_238 = nullptr;
    }
}
void BattleUnit::setGuildGuardianSkillParam(BattleUnitSkill* a0, int a1, int a2) {
    if (a1 == 0) return;
    GuildGuardianSkillMst* g = (GuildGuardianSkillMst*)GuildGuardianSkillMstList::shared()->getObject(a1);
    GuildGuardianSkillLevelMst* l = (GuildGuardianSkillLevelMst*)GuildGuardianSkillLevelMstList::shared()->getObject(a1, a2);
    a0->setSkillID(CommonUtils::IntToString(g->getGuardianSkillID()));
    a0->setSkillName(g->getSkillName());
    a0->setSkillLevel(a2);
    a0->setDescription(std::string());
    a0->setTargetArea(g->getTargetArea());
    a0->setTargetType(g->getTargetType());
    a0->setWait(g->getWait());
    a0->setDropCheckCnt(0);
    a0->setProcessID(g->getProcessType());
    a0->setElement(g->getElement());
    a0->setActiveTurn(1);
    a0->setBraveBurstCost(0);
    a0->setProcessParam(l->getParams());
    a0->setDamageFrame(g->getDamageFrame());
    a0->setEffectFrame(g->getEffectFrame());
    a0->setStartFrame(g->getStartFrame());
}
static inline void upd(BattleUnit* u) { if (u->m_220->getSkillID().empty()) return; u->m_4f1 = false; u->updateSkillGage(); }
void BattleUnit::setFieldAISkill(MonsterMst* mst)
{
    if (!mst) return;
    if (mst->getMonsterSkillID().empty()) return;
    std::vector<std::string> names = CommonUtils::parseList(mst->getMonsterSkillID(), "@");
    for (size_t i = 0; names.size() > i; i++) {
        std::vector<std::string> parts = CommonUtils::parseList(names[i], ":");
        std::string name = parts[0];
        int lv = 0;
        if (parts.size() >= 2) lv = CommonUtils::StrToInt(parts[1]);
        BattleUnitSkill* skill = new BattleUnitSkill();
        setSkillParam(skill, name, mst->getSkillLevel());
        skill->setSkillNameDispFlg(lv != 0);
        if (skill->getDamageFrame().empty()) skill->setDamageFrame(mst->getDamageFrame());
        if (skill->getEffectFrame().empty()) skill->setEffectFrame(mst->getEffectFrame());
        addSkill(skill);
    }
    if (m_578->count() > 0) m_220 = m_578->getObjectAtIndex(0);
    upd(this);
    m_238 = nullptr;
}
bool BattleUnit::isHaveSkill() {
    bool r = false;
    if (m_220 != nullptr) r = m_220->getSkillID().size() != 0;
    return r;
}
bool BattleUnit::isUseExtraSkill() {
  if (m_999) return false;
  if (!isHaveExtraSkill()) return false;
  if (m_198 == 9) return false;
  if (m_408) return false;
  if (m_1f8->exist(5)) return false;
  if (!m_b9f) return false;
  if (isSkillFree()) return true;
  if (m_b92) return false;
  int cur = m_20c.get();
  return cur >= getSkillCost(m_228, false);
}
bool BattleUnit::isUseUltimateSkill() {
  if (!m_230) return false;
  if (!m_999) return false;
  if (m_1f8->exist(5)) return false;
  if (m_b93) return false;
  int cur = m_218;
  return cur >= getSkillCost(m_230, false);
}
bool BattleUnit::isGuest() {
    return m_900.size() != 0;
}
bool BattleUnit::isHaveUltimateSkill() { return m_230 != 0; }
bool BattleUnit::isExtraSkill(BattleUnitSkill* s) { return m_228 == s; }
BattleUnitSkill* BattleUnit::getBattleUnitSkill() { return m_220; }
BattleUnitSkill* BattleUnit::getBattleUnitExtraSkill() { return m_228; }
BattleUnitSkill* BattleUnit::getBattleUnitUltimateSkill() { return m_230; }
int BattleUnit::getDefaultSkillCost(BattleUnitSkill* s) {
    if (s) return s->getBraveBurstCost();
    return 0;
}
int BattleUnit::getSkillCost(BattleUnitSkill* s, bool b) {
 int cost = 0;
 if (s) {
cost = s->getBraveBurstCost();
    if (cost >= 1) {
        float rate = 0.0f;
        if (m_4f8 && m_4f8->exist(0x30)) {
            float reduce = m_4f8->getTotalParam(0x30, 0);
            PvpFixedSettingMst* f = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
            if (f) {
                float cap = f->getBBReduceCap(getOmniLevel());
                if (reduce > cap) reduce = cap;
            }
            rate += reduce;
        }
        if (!b && m_1e8->exist(0x188c9)) {
            rate = rate + m_1e8->getTotalParam(0x188c9, 0);
        }
        float pct = (float)CommonUtils::calcPercent((double)cost, (double)rate);
        cost = (int)(cost - pct);
    }
 }
 return std::max(cost, 0);
}
float BattleUnit::getPassiveParam(int a0, int a1) { return m_4f8->getTotalParam(a0, a1); }
int BattleUnit::getSkillType(BattleUnitSkill* skill)
{
    if (skill == nullptr)
        return 0;
    UnitSkillMst* m = UnitSkillMstList::shared()->getObject(skill->getSkillID());
    if (m == nullptr)
        return 0;
    return m->getSkillType();
}
int BattleUnit::getDefaultSkillCost() { if (m_220) return m_220->getBraveBurstCost(); return 0; }
static inline UnitSkillMst* findSkillMst(BattleUnitSkill* sk)
{
    return UnitSkillMstList::shared()->getObject(sk->getSkillID());
}
static inline size_t skillIdLen(BattleUnitSkill* sk)
{
    return sk->getSkillID().length();
}
bool BattleUnit::isHaveAttackSkill()
{
    int t = 0;
    if (m_220) {
        size_t n = skillIdLen(m_220);
        if (n != 0 && m_220) {
            UnitSkillMst* mst = findSkillMst(m_220);
            if (mst)
                t = mst->getSkillType();
        }
    }
    bool extra = false;
    if (isHaveExtraSkill()) {
        if (m_228) {
            UnitSkillMst* mst = findSkillMst(m_228);
            if (mst)
                extra = mst->getSkillType() == 1;
        }
    }
    return t == 1 || extra;
}
bool BattleUnit::isHaveHealSkill()
{
    int t = 0;
    if (m_220) {
        size_t n = skillIdLen(m_220);
        if (n != 0 && m_220) {
            UnitSkillMst* mst = findSkillMst(m_220);
            if (mst)
                t = mst->getSkillType();
        }
    }
    bool extra = false;
    if (isHaveExtraSkill()) {
        if (m_228) {
            UnitSkillMst* mst = findSkillMst(m_228);
            if (mst)
                extra = mst->getSkillType() == 2;
        }
    }
    return t == 2 || extra;
}
bool BattleUnit::isHaveSupportSkill()
{
    int t = 0;
    if (m_220) {
        size_t n = skillIdLen(m_220);
        if (n != 0 && m_220) {
            UnitSkillMst* mst = findSkillMst(m_220);
            if (mst)
                t = mst->getSkillType();
        }
    }
    bool extra = false;
    if (isHaveExtraSkill()) {
        if (m_228) {
            UnitSkillMst* mst = findSkillMst(m_228);
            if (mst)
                extra = mst->getSkillType() == 3;
        }
    }
    return t == 3 || extra;
}
bool BattleUnit::isBeforeTurnUseItem() { return m_8bc; }
bool BattleUnit::isBeforeTurnUseSkill() {
    if (m_1c0 == 1 && m_240) return true;
    return false;
}
bool BattleUnit::isBeforeTurnUseSkill(int t) {
    if (m_1c0 == 1) {
        BattleUnitSkill* sk = m_240;
        if (sk) {
            UnitSkillMst* mst = UnitSkillMstList::shared()->getObject(sk->getSkillID());
            int type;
            if (mst) type = mst->getSkillType();
            else type = 0;
            if (type == t) return true;
        }
    }
    return false;
}
bool BattleUnit::isBeforeTurnNormalAttack() { return m_1c0 == 0; }
bool BattleUnit::isBeforeTurnGuard() { return m_1c0 == 3; }
bool BattleUnit::isBeforeTurnOverDrive() { return m_a80; }
void BattleUnit::reserveSkill() { m_4f1 = 1; }
void BattleUnit::cancelReserveSkill() { m_4f1 = false; }
bool BattleUnit::isReserveSkill() { return m_4f1; }
void BattleUnit::reserveAttack() { m_4f0 = 1; }
bool BattleUnit::isReserveAttack() { return m_4f0; }
void BattleUnit::cancelReserveAttack() { m_4f0 = false; }
void BattleUnit::multiReserveBreakOD() { m_4f3 = 1; }
bool BattleUnit::isMultiReserveBreakOD() { return m_4f3; }
void BattleUnit::cancelMultiReserveBreakOD() { m_4f3 = false; }
typedef cocos2d::CCMutableArray<BattleUnit*> BattleUnitList;
static inline int indexOf(BattleUnitList* list, BattleUnit* unit) {
    if (list->begin() == list->end() || !unit) return 0;
    int i = 0;
    std::vector<BattleUnit*>::iterator it;
    for (it = list->begin(); it != list->end(); ++it) {
        if (*it == unit) return i;
        i++;
    }
    return 0;
}
int BattleUnit::getReservePartyIndex() {
    return indexOf((BattleUnitList*)getMyParty()->getReserveBattleUnitList(), this);
}
void BattleUnit::stopAction() {  }
void BattleUnit::reStartAction() {  }
float BattleUnit::getSortY() {
    cocos2d::CCRect rect = getEffectDispRect();
    if (isMyTurn() && m_198 == 4 && m_1c8->count() == 1) {
        BattleUnit* first = m_1c8->getObjectAtIndex(0);
        if (first != this && getActionMoveType() != 3) {
            double v = first->getSortY();
            v += 0.1;
            return (float)(v + (double)(m_1a4 / 1000.0f));
        }
    }
    if (m_a84 != 0)
        return (float)m_a84;
    return rect.origin.y + rect.size.height;
}
int BattleUnit::getEventZorderPosY() { return m_a84; }
static inline bool isUseOd(BattleUnit* u) {
    if (u->m_5b4.get() > 0) return false;
    if (u->m_5c0.get() > 0.0f) return false;
    return true;
}
static inline bool isShortGage(BattleUnit* u) {
    int a = u->m_218;
    if (a < u->getSkillCost(u->m_230, false)) return true;
    return false;
}
static inline bool isUseBbItem(BattleUnit* u) {
    if (u->m_1f8->isBadState(5)) return false;
    if (u->m_230 && u->m_999) {
        if (u->m_1f8->exist(5) || u->m_b93 || isShortGage(u)) return true;
        return false;
    }
    if (u->isUseExtraSkill()) return false;
    if (!u->isHaveExtraSkill() && u->isUseSkill()) return false;
    BattleUnitSkill* s = u->m_220;
    if (!s) return false;
    size_t n = s->getSkillID().length();
    if (n > 0) return true;
    return false;
    }
bool BattleUnit::isUseItem(ItemMst* item) {
    if (m_408) return false;
    int procId = CommonUtils::StrToInt(item->getProcessID());
    std::vector<std::string> p = getCommandParams(item->getProcessParam());
    if (procId == 12) {
        if ((m_198 == 9 || m_408) && m_b8c <= 0 && !m_b98 && !m_b99) return true;
        return false;
    }
    bool ret = true;
    long long v = hpNow(this);
    if (v < 1) {
        ret = false;
    } else {
        int s0, s1, s2, s3, xv;
        int a, b, c, d, e, f;
        switch (procId) {
        case 5:
        case 9: {
            a = CommonUtils::StrToInt(p[0]);
            b = CommonUtils::StrToInt(p[1]);
            c = CommonUtils::StrToInt(p[2]);
            d = CommonUtils::StrToInt(p[3]);
            e = CommonUtils::StrToInt(p[4]);
            f = CommonUtils::StrToInt(p[5]);
            if (a >= 1) {
                if (a != getElement()) return false;
                ret = true;
                if (b >= 1) {
                    BattleUnitBuff* o = m_1e8->getObject(0xd, 2, a);
                    if (o && o->getRestTurn() == f) ret = false;
                }
                if (c >= 1) {
                    BattleUnitBuff* o = m_1e8->getObject(0xe, 2, a);
                    if (o && o->getRestTurn() == f) ret = false;
                }
                if (d >= 1) {
                    BattleUnitBuff* o = m_1e8->getObject(0xf, 2, a);
                    if (o && o->getRestTurn() == f) ret = false;
                }
                break;
            }
            bool w20 = true;
            if (b >= 1) {
                BattleUnitBuff* o = m_1e8->getObject(1, 2, a);
                if (o) w20 = o->getRestTurn() != f;
            }
            if (c >= 1) {
                BattleUnitBuff* o = m_1e8->getObject(3, 2, a);
                if (o) w20 &= o->getRestTurn() != f;
            }
            if (d >= 1) {
                BattleUnitBuff* o = m_1e8->getObject(5, 2, a);
                if (o) w20 &= o->getRestTurn() != f;
            }
            if (e >= 1) {
                BattleUnitBuff* o = m_1e8->getObject(7, 2, a);
                if (o) w20 &= o->getRestTurn() != f;
            }
            return w20;
        }
        case 6: {
            int a = CommonUtils::StrToInt(p[0]);
            int b = CommonUtils::StrToInt(p[1]);
            int c = CommonUtils::StrToInt(p[2]);
            int d = CommonUtils::StrToInt(p[3]);
            bool w20 = true;
            if (a >= 1) {
                BattleUnitBuff* o = m_1e8->getObject(0xa, 2, 0);
                if (o) w20 = o->getRestTurn() != d;
            }
            if (b >= 1) {
                BattleUnitBuff* o = m_1e8->getObject(9, 2, 0);
                if (o) w20 &= o->getRestTurn() != d;
            }
            if (c >= 1) {
                BattleUnitBuff* o = m_1e8->getObject(0xb, 2, 0);
                if (o) w20 &= o->getRestTurn() != d;
            }
            return w20;
        }
        case 7:
            return !m_1e8->exist(0xc, 2, 0);
        case 43:
            return getMyParty()->isUseOverDriveGageIncItem();
        case 78: {
            s0 = CommonUtils::StrToInt(p[0]);
            s1 = CommonUtils::StrToInt(p[1]);
            s2 = CommonUtils::StrToInt(p[2]);
            s3 = CommonUtils::StrToInt(p[3]);
            xv = CommonUtils::StrToInt(p[4]);
            {
            int k = 0;
            if (s0 > 0) k = 0x7c;
            if (s1 > 0) k = 0x7d;
            if (s2 > 0) k = 0x7e;
            if (s3 > 0) k = 0x7f;
            if (!k) break;
            BattleUnitBuff* o = m_1e8->getObject(k, 2, 0);
            if (!o) break;
            return o->getRestTurn() != xv;
            }
        }
        case 0x2719: {
            s0 = CommonUtils::StrToInt(p[0]);
            s1 = CommonUtils::StrToInt(p[1]);
            s2 = CommonUtils::StrToInt(p[2]);
            s3 = CommonUtils::StrToInt(p[3]);
            xv = CommonUtils::StrToInt(p[5]);
            {
            int k = 0;
            if (s0 > 0) k = 0x7c;
            if (s1 > 0) k = 0x7d;
            if (s2 > 0) k = 0x7e;
            if (s3 > 0) k = 0x7f;
            if (!k) break;
            BattleUnitBuff* o = m_1e8->getObject(k, 2, 0);
            if (!o) break;
            return o->getRestTurn() != xv;
            }
        }
        case 84: {
            int x = CommonUtils::StrToInt(p[1]);
            BattleUnitBuff* o = m_1e8->getObject(0x84, 2, 0);
            if (!o || o->getRestTurn() != x) break;
            return false;
        }
        case 91: {
            int x = CommonUtils::StrToInt(p[3]);
            BattleUnitBuff* o = m_1e8->getObject(0x8d, 2, 0);
            if (!o || o->getRestTurn() != x) break;
            return false;
        }
        case 113: {
            int x = CommonUtils::StrToInt(p[3]);
            BattleUnitBuff* o = m_1e8->getObject(0x94, 2, 0);
            if (!o || o->getRestTurn() != x) break;
            return false;
        }
        case 2: {
            long long w = hpNow(this);
            return w != getTotalMaxHp(false, true);
        }
        case 3: {
            int x = CommonUtils::StrToInt(p[3]);
            BattleUnitBuff* o = m_1e8->getObject(8, 2, 0);
            if (!o || o->getRestTurn() != x) break;
            return false;
        }
        case 4:
            if (isUseBbItem(this)) break;
            return false;
        case 8:
            if (isUseOd(this)) break;
            return false;
        case 10: {
            int t0 = CommonUtils::StrToInt(p[0]);
            if (t0) {
                if ((t0 == 7 && m_1f8->isBadState()) || (t0 != 7 && m_1f8->isBadState(t0))) break;
            }
            int t1 = CommonUtils::StrToInt(p[1]);
            if (t1) {
                if ((t1 == 7 && m_1f8->isBadState()) || (t1 != 7 && m_1f8->isBadState(t1))) break;
            }
            int t2 = CommonUtils::StrToInt(p[2]);
            if (t2) {
                if ((t2 == 7 && m_1f8->isBadState()) || (t2 != 7 && m_1f8->isBadState(t2))) break;
            }
            int t3 = CommonUtils::StrToInt(p[3]);
            if (t3) {
                if ((t3 == 7 && m_1f8->isBadState()) || (t3 != 7 && m_1f8->isBadState(t3))) break;
            }
            int t4 = CommonUtils::StrToInt(p[4]);
            if (t4) {
                if ((t4 == 7 && m_1f8->isBadState()) || (t4 != 7 && m_1f8->isBadState(t4))) break;
            }
            int t5 = CommonUtils::StrToInt(p[5]);
            if (t5) {
                if ((t5 == 7 && m_1f8->isBadState()) || (t5 != 7 && m_1f8->isBadState(t5))) break;
            }
            int t6 = CommonUtils::StrToInt(p[6]);
            if (t6) {
                if ((t6 == 7 && m_1f8->isBadState()) || (t6 != 7 && m_1f8->isBadState(t6))) break;
            }
            int t7 = CommonUtils::StrToInt(p[7]);
            if (t7) {
                if ((t7 == 7 && m_1f8->isBadState()) || (t7 != 7 && m_1f8->isBadState(t7))) break;
            }
            return false;
        }
        case 17: {
            int x = CommonUtils::StrToInt(p[6]);
            BattleUnitBuff* o = m_1e8->getObject(0x1e, 2, 0);
            if (!o) break;
            if (o->getRestTurn() != x) break;
            o = m_1e8->getObject(0x1f, 2, 0);
            if (!o) break;
            if (o->getRestTurn() != x) break;
            o = m_1e8->getObject(0x20, 2, 0);
            if (!o) break;
            if (o->getRestTurn() != x) break;
            o = m_1e8->getObject(0x21, 2, 0);
            if (!o) break;
            if (o->getRestTurn() != x) break;
            o = m_1e8->getObject(0x22, 2, 0);
            if (!o) break;
            if (o->getRestTurn() != x) break;
            o = m_1e8->getObject(0x23, 2, 0);
            if (!o) break;
            return o->getRestTurn() != x;
        }
        case 18: {
            int x = CommonUtils::StrToInt(p[1]);
            BattleUnitBuff* o = m_1e8->getObject(0x24, 2, 0);
            if (!o) break;
            if (o->getRestTurn() == x) return false;
            break;
        }
        case 19: {
            int x = CommonUtils::StrToInt(p[1]);
            BattleUnitBuff* o = m_1e8->getObject(0x25, 2, 0);
            if (!o) break;
            if (o->getRestTurn() == x) return false;
            break;
        }
        case 38: {
            for (int i = 0; i < 9; i++) {
                int t = CommonUtils::StrToInt(p[i]);
                if (t == 0) continue;
                if (t >= 7) {
                    switch (t) {
                    case 7:
                        if (m_1e8->exist(2)) return true;
                        if (m_1e8->exist(0x11)) return true;
                        break;
                    case 8:
                        if (m_1e8->exist(4)) return true;
                        if (m_1e8->exist(0x12)) return true;
                        break;
                    case 9:
                        if (m_1e8->exist(6)) return true;
                        if (m_1e8->exist(0x13)) return true;
                        break;
                    case 10:
                        if (m_1e8->exist(2)) return true;
                        if (m_1e8->exist(4)) return true;
                        if (m_1e8->exist(6)) return true;
                        if (m_1e8->exist(0x11)) return true;
                        if (m_1e8->exist(0x12)) return true;
                        if (m_1e8->exist(0x13)) return true;
                        break;
                    }
                } else if (m_1f8->isBadState(t)) return true;
            }
            ret = false;
            break;
        }
        case 92:
            if (m_5dc > 0) ret = false;
            else if (m_5e0 > 0.0f) ret = false;
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 39:
        case 40:
        case 41:
        case 42:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
        case 58:
        case 59:
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 65:
        case 66:
        case 67:
        case 68:
        case 69:
        case 70:
        case 71:
        case 72:
        case 73:
        case 74:
        case 75:
        case 76:
        case 77:
        case 79:
        case 80:
        case 81:
        case 82:
        case 83:
        case 85:
        case 86:
        case 87:
        case 88:
        case 89:
        case 90:
        case 93:
        case 94:
        case 95:
        case 96:
        case 97:
        case 98:
        case 99:
        case 100:
        case 101:
        case 102:
        case 103:
        case 104:
        case 105:
        case 106:
        case 107:
        case 108:
        case 109:
        case 110:
        case 111:
        case 112:
            break;
        }
    }
    return ret;
}
void BattleUnit::procItem(ItemMst* a0, BattleUnit* a1) { procItem(a0, a1, 1); }
void BattleUnit::procItem(ItemMst* item, BattleUnit* target, bool effect) {
    cocos2d::CCSize size = target->m_188 ? target->m_188->getSize(1) : cocos2d::CCSize(0.0f, 0.0f);
    cocos2d::CCRect unitRect = target->getEffectDispRect();
    cocos2d::CCRect rect;
    cocos2d::CCRect field = BattleState::shared()->getBattleManager()->getFieldRect();
    if (target->getType() == 1) {
        rect = cocos2d::CCRect(field.size.width * 0.5f, 0.0f, field.size.width * 0.5f, field.size.height);
    } else {
        rect = cocos2d::CCRect(0.0f, 0.0f, field.size.width * 0.5f, field.size.height);
    }
    if (effect) {
        GameUtils::playEffectWithGroupID(6, item->getEffectGroupID(), unitRect, rect, 0, 0);
    }
    int processID = CommonUtils::StrToInt(item->getProcessID());
    procCommand(2, processID, item->getProcessParam(), this, this, false, 0, "");
    m_8bc = true;
}
void BattleUnit::itemEffect(ItemMst* item, BattleUnit* unit) {
    if (item == nullptr || unit == nullptr) return;
    cocos2d::CCSize size = (unit->m_188 != nullptr) ? unit->m_188->getSize(1) : cocos2d::CCSize(0.0f, 0.0f);
    cocos2d::CCRect disp = unit->getEffectDispRect();
    cocos2d::CCRect effect;
    cocos2d::CCRect field = BattleState::shared()->getBattleManager()->getFieldRect();
    if (unit->getType() == 1) {
        effect = cocos2d::CCRect(field.size.width * 0.5f, 0.0f, field.size.width * 0.5f, field.size.height);
    } else {
        effect = cocos2d::CCRect(0.0f, 0.0f, field.size.width * 0.5f, field.size.height);
    }
    GameUtils::playEffectWithGroupID(6, item->getEffectGroupID(), disp, effect, 0, 0);
}
void BattleUnit::multiUpdateItemArea() {  }
void BattleUnit::fullSkillGage() {
if (m_220) { size_t n = m_220->getSkillID().length(); if (n > 0) { m_200 = SafeInt(getSkillCost(m_220, false)); } }
}
void BattleUnit::fullExtraSkillGage() {
  if (isHaveExtraSkill()) {
    int cost = getSkillCost(m_228, false);
    m_20c = SafeInt(cost);
  }
}
void BattleUnit::fullUltimateSkillGage() {
    if (m_230 && m_999) m_218 = getSkillCost(m_230, false);
}
void BattleUnit::incSkillGage(int v, bool b) { incSkillGage(v, b, false); }
static inline int safeGet(const SafeInt& s) { return s.m_enc ^ s.m_key; }
void BattleUnit::incSkillGageSubUnit(int v) {
  if (m_220 == nullptr) return;
  size_t n = m_220->getSkillID().length();
  if (n == 0) return;
  if (m_230 && m_999) {
    int nv = m_218 + v;
    m_218 = nv;
    if (nv >= getSkillCost(m_230, false)) m_218 = getSkillCost(m_230, false);
    return;
  }
  int nv = safeGet(m_200) + v;
  m_200.m_val = nv;
  m_200.m_key = SafeInt::random();
  m_200.m_enc = nv ^ m_200.m_key;
  if (nv <= getSkillCost(m_220, false)) {
    isHaveExtraSkill();
    return;
  }
  int rem = safeGet(m_200) - getSkillCost(m_220, false);
  int c2 = getSkillCost(m_220, false);
  m_200 = SafeInt(c2);
  bool extra = isHaveExtraSkill();
  if (rem < 1 || !extra) return;
  int n2 = safeGet(m_20c) + rem;
  m_20c.m_val = n2;
  m_20c.m_key = SafeInt::random();
  m_20c.m_enc = n2 ^ m_20c.m_key;
  if (n2 > getSkillCost(m_228, false)) {
    int c4 = getSkillCost(m_228, false);
    m_20c = SafeInt(c4);
  }
}
int BattleUnit::getNowExtraSkillGage() { return m_20c.get(); }
int BattleUnit::getNowSkillGage() { return m_200.get(); }
void BattleUnit::setNowSkillGage(int v) {
    m_200 = SafeInt(0);
    incSkillGage(v, true, false);
}
void BattleUnit::setNowExtraSkillGage(int v)
{
    m_20c = SafeInt(0);
    incSkillGage(v, true, false);
}
void BattleUnit::refreshSkillGage()
{
    if (m_230 != nullptr && m_999) {
        if (m_218 >= getSkillCost(m_230, false))
            m_218 = getSkillCost(m_230, false);
    } else {
        int sum = m_200.get() + std::max(m_20c.get(), 0);
        m_200 = SafeInt(0);
        m_20c = SafeInt(0);
        if (sum < getSkillCost(m_220, false)) {
            m_200 = SafeInt(sum);
            isHaveExtraSkill();
        } else {
            int ca = getSkillCost(m_220, false);
            int cb = getSkillCost(m_220, false);
            int rem = sum - ca;
            m_200 = SafeInt(cb);
            if (cb > getSkillCost(m_220, false))
                m_200 = SafeInt(getSkillCost(m_220, false));
            bool has = isHaveExtraSkill();
            if (rem >= 1 && has) {
                int nv = m_20c.get() + rem;
                m_20c.set(nv);
                if (nv > getSkillCost(m_228, false))
                    m_20c = SafeInt(getSkillCost(m_228, false));
            }
        }
    }
}
bool BattleUnit::multSubIncSkillGage(int a0) { return 0; }
bool BattleUnit::multSubDecSkillGage(int a0) { return 0; }
int BattleUnit::getSkillTotalCost()
{
    if (m_230 && m_999)
        return getSkillCost(m_230, false);
    if (isHaveExtraSkill()) {
        int first = getSkillCost(m_220, false);
        return getSkillCost(m_228, false) + first;
    }
    if (!m_220)
        return 0;
    size_t n = skillIdLen(m_220);
    if (n == 0)
        return 0;
    return getSkillCost(m_220, false);
}
int BattleUnit::getSkillValurPer(int v) {
    if (m_230 && m_999)
        return (int)CommonUtils::calcPercent(getSkillCost(m_230, false), v);
    if (isHaveExtraSkill()) {
        int total = getSkillCost(m_220, false) + getSkillCost(m_228, false);
        return (int)CommonUtils::calcPercent(total, v);
    }
    if (!m_220)
        return 0;
    size_t n = m_220->getSkillID().length();
    if (n > 0)
        return (int)CommonUtils::calcPercent(getSkillCost(m_220, false), v);
    return 0;
}
int BattleUnit::getSpecificDamagePerOnCrirical() {
    BattlePassiveParam* p = m_4f8->get(0x4c);
    if (p) return p->getIntParam(1);
    return 0;
}
int BattleUnit::getSpecificDamagePerOnSpark() {
    BattlePassiveParam* p = m_4f8->get(0x4c);
    if (p) return p->getIntParam(0);
    return 0;
}
int BattleUnit::getSpecificDamagePerOnCriricalAndSpark() {
    BattlePassiveParam* p = m_4f8->get(0x4c);
    if (p) return p->getIntParam(2);
    return 0;
}
int BattleUnit::getNowUltimateSkillGage() { return m_218; }
int BattleUnit::getMaxSkillGage() { return getSkillCost(m_220, false); }
int BattleUnit::getMaxExtraSkillGage() { return getSkillCost(m_228, false); }
void BattleUnit::setMultiSkillGage(int a, int b, int c) {
  m_200 = SafeInt(a);
  m_20c = SafeInt(b);
  m_218 = c;
}
void BattleUnit::decMaterialDropRest(int v, int i) {
    cocos2d::CCMutableArray<BattleUnitDropMaterial*>* a = m_570;
    if ((unsigned int)i < a->count()) {
        BattleUnitDropMaterial* d = a->getObjectAtIndex(i);
        d->decDropRest(v);
    } else {
        BattleUnitDropMaterial* d = nullptr;
        d->decDropRest(v);
    }
}
int BattleUnit::getZelDropRest() { return m_518.get(); }
void BattleUnit::setZelDropRest(int v)
{
    m_518 = SafeInt(v);
}
void BattleUnit::decZelDropRest(int n)
{
    int v = m_518.get() - n;
    m_518.set(v);
    if (v < 0)
        m_518 = SafeInt(0);
}
int BattleUnit::getZelDropCnt() { return m_524.get(); }
void BattleUnit::setZelDropCnt(int v)
{
    m_524 = SafeInt(v);
}
void BattleUnit::decZelDropCnt(int n)
{
    int v = m_524.get() - n;
    m_524.set(v);
    if (v < 0)
        m_524 = SafeInt(0);
}
int BattleUnit::getKarmaDropRest() { return m_53c.get(); }
void BattleUnit::setKarmaDropRest(int v)
{
    m_53c = SafeInt(v);
}
void BattleUnit::decKarmaDropRest(int n)
{
    int v = m_53c.get() - n;
    m_53c.set(v);
    if (v < 0)
        m_53c = SafeInt(0);
}
int BattleUnit::getKarmaDropCnt() { return m_548.get(); }
void BattleUnit::setKarmaDropCnt(int v)
{
    m_548 = SafeInt(v);
}
void BattleUnit::decKarmaDropCnt(int n)
{
    int v = m_548.get() - n;
    m_548.set(v);
    if (v < 0)
        m_548 = SafeInt(0);
}
int BattleUnit::getZelDropValue() {
    int a = m_530.get();
    int b = m_518.get();
    return b < a ? b : a;
}
void BattleUnit::setZelDropValue(int v)
{
    m_530 = SafeInt(v);
}
int BattleUnit::getKarmaDropValue() {
    int a = m_554.get();
    int b = m_53c.get();
    return b < a ? b : a;
}
void BattleUnit::setKarmaDropValue(int v)
{
    m_554 = SafeInt(v);
}
void BattleUnit::addDropUnit(BattleDropUnit* d)
{
    if (d)
        m_560->addObject(d);
}
void BattleUnit::setBattleTreasure(BattleTreasure* a0) { m_598 = a0; }
BattleTreasure* BattleUnit::getBattleTreasure() { return m_598; }
std::string BattleUnit::getEquipItemID() { return m_260; }
std::string BattleUnit::getEquipItemID2() { return m_278; }
std::string BattleUnit::getLsShpereID() { return m_290; }
void BattleUnit::setPassiveList() {
    m_4f8->clear();
    setPartyPassive();
    setEquipPassive(false);
    setExtraPassive();
    setEventSkillPassive();
    checkBuffManipulation();
}
void BattleUnit::clearPassiveParam() { m_4f8->clear(); }
void BattleUnit::setEquipPassive() { setEquipPassive(0); }
void BattleUnit::setExtraPassive()
{
    m_a40->removeAllObjects();
    BattleParty* party = getMyParty();
    std::vector<std::string> ids;
    for (int i = 0; i < party->getCount(); i++) {
        ids.push_back(party->getBattleUnit(i)->getUnitID());
    }
    setExtraPassive(ids);
}
void BattleUnit::buffManipParser(const std::string& a0, std::map<int, int>& a1)
{
    std::vector<std::string> pairs = CommonUtils::split(a0, ",");
    for (size_t i = 0; pairs.size() > i; i += 2) {
        int val = atoi(pairs[i + 1].c_str());
        std::vector<std::string> keys = CommonUtils::split(pairs[i], ":");
        for (size_t k = 0; keys.size() > k; ++k) {
            a1[atoi(keys[k].c_str())] += val;
        }
    }
}
void BattleUnit::splitStrByDelim(const std::string& str, char delim, std::vector<std::string>& out)
{
    std::string::size_type start = 0;
    std::string::size_type pos = str.find(delim);
    while (pos != std::string::npos) {
        out.push_back(str.substr(start, pos - start));
        start = pos + 1;
        pos = str.find(delim, start);
    }
    out.push_back(str.substr(start));
}
void BattleUnit::setEquipPassive(bool b)
{
    m_a48->removeAllObjects();
    m_a50->removeAllObjects();
    if (FUNC_UNIT_VIRTUALLY) setFeSkillPassive(m_2f8, b);
    if (m_424) {
        setSummonerArmPassive(m_2a8, b);
        setSummonerPassive(m_310, b);
        setSummonerExSkill(m_2c0, b);
        setSummonerExSkill(m_2d8, b);
    }
    if (!UserArenaRuleInfo::shared()->checkEnable(8) && m_b9d) {
        setEquipPassive(m_260, b);
        setEquipPassive(m_278, b);
    }
}
static inline bool isTargetParam(std::string key)
{
    bool keep = false;
    int v = CommonUtils::StrToInt(key);
    if (v != 11 && v != 46)
        keep = true;
    return keep;
}
void BattleUnit::setFeSkillPassive(std::string id, bool flag)
{
    if (id.empty())
        return;
    std::vector<std::string> params = FESkillMstList::shared()->getFeSkillParams(id, 1);
    for (size_t i = 0; params.size() > i; i++) {
        std::vector<std::string> parts = CommonUtils::parseList(params[i], ":");
        if (parts.size() < 2)
            continue;
        if (flag) {
            if (!isTargetParam(parts[0]))
                continue;
        }
        setPassiveParam(CommonUtils::StrToInt(parts[0]), parts[1], 4, m_440);
    }
}
static inline void checkArmParam(std::string key, int& keep)
{
    int v = CommonUtils::StrToInt(key);
    if (v != 11 && v != 46) keep = 1;
}
void BattleUnit::setSummonerArmPassive(std::string a, bool flag)
{
    std::vector<std::string> params = SummonerArmPassiveMstList::shared()->getArmPassiveParams(a, 1);
    for (size_t i = 0; params.size() > i; i++) {
        std::vector<std::string> parts = CommonUtils::parseList(params[i], ":");
        if (parts.size() < 2) continue;
        if (flag) {
            int keep = 0;
            checkArmParam(parts[0], keep);
            if (!keep) continue;
        }
        int id = CommonUtils::StrToInt(parts[0]);
        setPassiveParam(id, parts[1], 10, m_440);
    }
}
static inline std::vector<std::string> splitStr(const std::string& s, std::string sep)
{
    return CommonUtils::parseList(s, sep);
}
void BattleUnit::setSummonerPassive(std::string s, bool b)
{
    if (s.empty()) {
        return;
    }
    SummonerAbilityLevelMstList* L = SummonerAbilityLevelMstList::shared();
    std::vector<std::string> ups = L->getAbilityUpMstList(s);
    for (size_t i = 0; ups.size() > i; i++) {
        SummonerAbilityUpMstList* U = SummonerAbilityUpMstList::shared();
        std::vector<std::string> params = U->getSummonerSkillParams(ups[i], 1);
        for (size_t j = 0; params.size() > j; j++) {
            std::vector<std::string> parts = splitStr(params[j], ":");
            if (parts.size() < 2) {
                continue;
            }
            if (b) {
                int keep = 0;
                {
                    std::string t = parts[0];
                    int a = CommonUtils::StrToInt(t);
                    if (a != 11 && a != 46) keep = 1;
                }
                if (!keep) continue;
            }
            int lv = CommonUtils::StrToInt(parts[0]);
            setPassiveParam(lv, parts[1], 10, m_440);
        }
    }
}
struct SkillVecHolder : public cocos2d::CCObject {
    std::vector<cocos2d::CCObject*> items;
};
static inline bool isUsable(std::string key) {
    int id = CommonUtils::StrToInt(key);
    if (id == 11 || id == 46) return false;
    return true;
}
void BattleUnit::setSummonerExSkill(std::string name, bool flag) {
    std::vector<std::string> params = SummonerExSkillMstList::shared()->getExSkillParams(name, 1);
    for (size_t i = 0; params.size() > i; i++) {
        std::vector<std::string> parts = CommonUtils::parseList(params[i], ":");
        if (parts.size() >= 2) {
            if (flag) {
                if (!isUsable(parts[0])) continue;
            }
            int id = CommonUtils::StrToInt(parts[0]);
            setPassiveParam(id, parts[1], 12, m_440);
        }
    }
    cocos2d::CCObject* o = static_cast<cocos2d::CCObject*>(SummonerExSkillMstList::shared()->getObjectAtPassiveID(name));
    if (o) {
        SkillVecHolder* h = reinterpret_cast<SkillVecHolder*>(m_a50);
        o->retain();
        h->items.push_back(o);
    }
}
static inline bool isKeep(std::string id) { int v = CommonUtils::StrToInt(id); if (v == 11 || v == 46) return false; return true; }
void BattleUnit::setEquipPassive(std::string name, bool flag)
{
    if (name.size() == 0) return;
    ItemMst* item = ItemMstList::shared()->getObject(name);
    if (item == nullptr) return;
    std::vector<std::string> ids;
    std::vector<std::string> params;
    ids = CommonUtils::parseList(item->getProcessID(), "@");
    params = CommonUtils::parseList(item->getProcessParam(), "@");
    for (size_t i = 0; params.size() > i; i++) {
        if (flag) {
            if (!isKeep(ids[i])) continue;
        }
        if (CommonUtils::StrToInt(ids[i]) == 0x2b01 && !flag) {
            buffManipParser(params[i], m_428);
            m_180 = true;
        }
        int slot = CommonUtils::StrToInt(ids[i]);
        setPassiveParam(slot, params[i], 2, m_440);
    }
    m_a48->addObject(item);
}
void BattleUnit::setEquipPassive(std::string name)
{
    setEquipPassive(name, false);
}
bool BattleUnit::unitStatusCheck(std::string s) {
    int n = CommonUtils::StrToInt(s);
    if (n == 11) return false;
    if (n == 46) return false;
    return true;
}
void BattleUnit::setPassiveParam(int a0, std::string a1, int a2, std::string a3) {
    setPassiveParam(a0, a1, false, false, a2, a3, false);
}
void BattleUnit::updateUnitStatusInfo()
{
    m_4f8->clear();
    m_a40->removeAllObjects();
    setEquipPassive(true);
    setExtraPassive(std::vector<std::string>(), true);
}
static inline bool isTargetProcess(std::string key)
{
    int id = CommonUtils::StrToInt(key);
    if (id == 11 || id == 46)
        return false;
    return true;
}
void BattleUnit::setExtraPassive(std::vector<std::string> a0, bool a1)
{
    {
    std::vector<std::string> ids = getExtraPassiveSkillIDList();
    for (size_t i = 0; ids.size() > i; i++) {
        if (!a1 && m_400 && (m_400->isArena() || ColosseumCommonInfo::shared()->isColosseumBattle())
            && UserArenaRuleInfo::shared()->checkEnable(9))
            continue;
        ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(ids[i]);
        if (!mst)
            continue;
        std::vector<int> processIds = mst->getProcessIDList();
        std::vector<std::string> params = mst->getProcessParamList();
        std::vector<int> targets = mst->getProcessTargetList();
        std::vector<std::string> terms = mst->getTermList();
        for (size_t j = 0; j < processIds.size(); j++) {
            if (a1) {
                std::string key = CommonUtils::IntToString(processIds[j]);
                if (!isTargetProcess(key))
                    continue;
            }
            if (targets[j] != 1)
                continue;
            if (!isEnableExtraPassive(mst, a0, terms[j]))
                continue;
            if (processIds[j] == 11009 && !a1) {
                buffManipParser(params[j], m_428);
                m_180 = true;
            }
            setPassiveParam(processIds[j], params[j], 3, m_440);
        }
        m_a40->addObject(mst);
    }

    if (BattleState::shared()->isPlayGuildRaidMission()) {
        GuildExtraSkillMst* guildSkill = getGRExtraPassiveSkillMst();
        if (guildSkill) {
            std::string id = CommonUtils::IntToString(guildSkill->getExtraSkillId());
            ExtraPassiveSkillMst* mst = ExtraPassiveSkillMstList::shared()->getObject(id);
            if (mst) {
                std::vector<int> processIds = mst->getProcessIDList();
                std::vector<std::string> params = mst->getProcessParamList();
                std::vector<int> targets = mst->getProcessTargetList();
                std::vector<std::string> terms = mst->getTermList();
                for (size_t j = 0; j < processIds.size(); j++) {
                    if (a1) {
                        std::string key = CommonUtils::IntToString(processIds[j]);
                        if (!isTargetProcess(key))
                            continue;
                    }
                    if (targets[j] != 1)
                        continue;
                    if (!isEnableExtraPassive(mst, a0, terms[j]))
                        continue;
                    setPassiveParam(processIds[j], params[j], 13, m_440);
                }
                m_a40->addObject(mst);
            }
        }
    }

    }

    if (ColosseumCommonInfo::shared()->isColosseumBattle()) {
        std::string rule = m_968;
        if (rule.length() != 0) {
            std::vector<std::string> list = CommonUtils::split(rule, "@");
            for (size_t i = 0; list.size() > i; i++) {
                std::vector<std::string> p = CommonUtils::split(list[i], ":");
                if (p.size() == 2) {
                    if (UserArenaRuleInfo::shared()->checkEnable(10) && CommonUtils::StrToInt(p[0]) == 1) {
                        std::vector<std::string> v = CommonUtils::parseList(p[1], ",");
                        if (v.size() >= 5) {
                            int a = CommonUtils::StrToInt(v[0]);
                            int b = CommonUtils::StrToInt(v[1]);
                            int c = CommonUtils::StrToInt(v[2]);
                            int d = CommonUtils::StrToInt(v[3]);
                            int e = CommonUtils::StrToInt(v[4]);
                            if (a)
                                a += UserArenaRuleInfo::shared()->getParam(0);
                            if (b)
                                b += UserArenaRuleInfo::shared()->getParam(1);
                            if (c)
                                c += UserArenaRuleInfo::shared()->getParam(2);
                            if (d)
                                d += UserArenaRuleInfo::shared()->getParam(3);
                            if (e)
                                e += UserArenaRuleInfo::shared()->getParam(4);
                            p[1] = "";
                            p[1].append(CommonUtils::IntToString(a) + ",");
                            p[1].append(CommonUtils::IntToString(b) + ",");
                            p[1].append(CommonUtils::IntToString(c) + ",");
                            p[1].append(CommonUtils::IntToString(d) + ",");
                            p[1].append(CommonUtils::IntToString(e));
                        }
                    }
                    setPassiveParam(CommonUtils::StrToInt(p[0]), p[1], 7, "");
                }
            }
        }
    }
}
void BattleUnit::setExtraPassive(std::vector<std::string> list)
{
    setExtraPassive(list, false);
}
extern bool FUNC_UNIT_TYPE_BONUS_SKILL;
std::vector<std::string> BattleUnit::getExtraPassiveSkillIDList()
{
    std::vector<std::string> ids;
    if (!m_938.empty() && m_b9b)
        ids.push_back(m_938);
    if (!m_950.empty() && m_b9c)
        ids.push_back(m_950);
    if (FUNC_UNIT_TYPE_BONUS_SKILL && !m_ba8.empty() && m_b9b)
        ids.push_back(m_ba8);
    return ids;
}
bool BattleUnit::isEnableExtraPassive(ExtraPassiveSkillMst* mst, std::vector<std::string> names, std::string name)
{
    return GameUtils::isEnableExtraPassive(mst, name, names, m_260, m_278, m_228 ? m_228->getSkillLevel() : 0) & 1;
}
std::string BattleUnit::getFormationParam() { return m_968; }
bool BattleUnit::isEnableExtraPassive(ExtraPassiveSkillMst* skill, std::string name)
{
    std::vector<std::string> ids;
    BattleParty* party = getMyParty();
    for (int i = 0; i < party->getCount(); i++) {
        BattleUnit* u = party->getBattleUnit(i);
        ids.push_back(u->getUnitID());
    }
    return isEnableExtraPassive(skill, ids, name);
}
int BattleUnit::getExtraSkillLv() { if (m_228) return m_228->getSkillLevel(); return 0; }
void BattleUnit::setPassiveParam(int a0, std::string a1, bool a2, bool a3, int a4, std::string a5, bool a6) {
    BattlePassiveParam* p = new BattlePassiveParam();
    p->create(a0, a1);
    p->setLeaderSkillFlg(a2);
    p->setFrogateFlg(a3);
    p->setPassiveType(a4);
    p->setUseUserDisID(a5);
    p->setSphereFlg(a6);
    m_4f8->add(p);
}
void BattleUnit::setIsLeader(bool a0) { m_2f0 = a0; }
bool BattleUnit::getIsLeader() { return m_2f0; }
void BattleUnit::setIsReinforcement(bool a0) { m_2f1 = a0; }
bool BattleUnit::getIsReinforcement() { return m_2f1; }
void BattleUnit::setDefeatUnit(BattleUnit* a0) { m_5a0 = a0; }
void BattleUnit::setTargetedPer(float v)
{
    m_5a8 = SafeFloat(v);
}
float BattleUnit::getTargetedPer() {
    return m_5a8.get();
}
void* BattleUnit::getUnitSkill() { return m_220; }
BattleUnitBuffList* BattleUnit::getRaidUnitBuffList() { return m_1f0; }
BattleUnitBadStateList* BattleUnit::getUnitBadSateList() { return m_1f8; }
bool BattleUnit::isBuffReraise() { return m_1e8->isReraise(); }
bool BattleUnit::isBuffReraisePer() { return m_1e8->isReraisePer(); }
int BattleUnit::getReraisePerSuccessPer() { return m_1e8->getReraisePerSuccessPer(); }
void BattleUnit::setReraiseExeFlg(bool a0) { m_5cc = a0; }
bool BattleUnit::getReraiseExeFlg() { return m_5cc; }
int BattleUnit::getReraiseHpRecover() { return m_5d0; }
int BattleUnit::getElemBarrierElem() { return m_1e8->getElemBarrierElem(); }
float BattleUnit::elemBarrierDamage(float a, bool b) {
    return m_1e8->elemBarrierDamage(a, b);
}
void BattleUnit::setFieldHpBar(ProgressBar* a0) {  }
void BattleUnit::turnSkillDeadListAdd(std::string id) {
    size_t n = lenOf(id);
    if (n > 0) m_9f8.push_back(id);
}
bool BattleUnit::turnSkillUsedCheck(std::string key)
{
    for (size_t i = 0; m_9e0.size() > i; i++) {
        if (m_9e0[i] == key)
            return true;
    }
    return false;
}
bool BattleUnit::turnSkillDeadCheck(std::string key) {
    for (size_t i = 0; m_9f8.size() > i; i++) {
        if (m_9f8[i] == key)
            return true;
    }
    return false;
}
static inline bool hasText(const std::string& s) { return s.length() != 0; }
void BattleUnit::raidSharingBuffListAdd(std::string a, std::string b)
{
    if (hasText(b))
        m_a10.push_back(a + "@" + b);
}
std::vector<std::string> BattleUnit::getRaidSharingBuffList()
{
    return m_a10;
}
void BattleUnit::updateStateIcon()
{
    updateRedTargetMark();
    bool active = false;
    if (!m_408 && !m_b90) {
        long long cur = m_7a0;
        int dur = m_658;
        long long hp = getTotalMaxHp(false, true);
        long long left;
        if (m_1e8->exist(0x2919)) {
            left = hp;
        } else {
            left = cur - dur;
            if (left > hp) {
                m_7a0 = hp + m_658;
                BattleManager* bm = BattleState::shared()->getBattleManager();
                if (bm && !bm->isExitBattle())
                    updateHp();
                left = hp;
            }
        }
        active = left > 0;
    }
    if (!active) {
        if (m_5e8)
            m_5e8->setVisible(false);
        if (m_5f8)
            m_5f8->setVisible(false);
        if (m_5f0)
            m_5f0->setIsVisible(false);
        if (m_608)
            m_608->setVisible(false);
    } else {
        cocos2d::CCMutableArray<BattleUnitState*>* list = (cocos2d::CCMutableArray<BattleUnitState*>*)getStateIconList();
        BattleUnitState* item = nullptr;
        if (list->count() == 0) {
            if (m_5e8) {
                m_5e8->setVisible(false);
                m_5e8->release();
            }
            if (m_5f0)
                m_5f0->setIsVisible(false);
            if (m_5f8)
                m_5f8->setVisible(false);
            if (m_608)
                m_608->setVisible(false);
            m_5e8 = nullptr;
        } else {
            unsigned int idx = (m_610 / 120) % list->count();
            item = list->getObjectAtIndex(idx);
            if (idx != m_614 || m_5e8 != item->getIcon()) {
                if (m_5e8)
                    m_5e8->setVisible(false);
                item->setLayerID(m_188->getLayerID());
                if (m_5e8)
                    m_5e8->release();
                GameSprite* icon = item->getIcon();
                m_5e8 = icon;
                if (icon)
                    icon->retain();
                m_5e8->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
                m_614 = idx;
                if (m_5e8)
                    m_580->addObject(m_5e8);
                BattleUnitBuff* buff = dynamic_cast<BattleUnitBuff*>(item);
                if (m_5f0) {
                    if (buff && buff->getBuffID() >= 0x2910 && buff->getBuffID() <= 0x2915) {
                        StringLabelList* lbl = m_5f0;
                        lbl->changeString(std::string(CommonUtils::IntToString((int)buff->getParam(0)).c_str()), false);
                        m_5f0->setIsVisible(true);
                    } else {
                        m_5f0->changeString(std::string(), false);
                        m_5f0->setIsVisible(false);
                    }
                }
            }
            {
                GameSprite*& spr = m_5f8;
                if (!spr) {
                    spr = (GameSprite*)GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource("buff_ubb_icon.png"));
                    spr->retain();
                    spr->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
                    GameLayer::shared()->addChild(2, 0x64a, spr);
                }
                if (!GameLayer::shared()->containsChild(item->getLayerID(), spr)) {
                    spr->retain();
                    GameLayer::shared()->removeChild(spr);
                    GameLayer::shared()->addChild(item->getLayerID(), 0x64a, spr);
                    spr->release();
                }
            }
            {
                GameSprite*& spr = m_608;
                if (!spr) {
                    spr = (GameSprite*)GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource("buff_dbb_icon.png"));
                    spr->retain();
                    spr->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
                    GameLayer::shared()->addChild(2, 0x654, spr);
                }
                if (!GameLayer::shared()->containsChild(item->getLayerID(), spr)) {
                    spr->retain();
                    GameLayer::shared()->removeChild(spr);
                    GameLayer::shared()->addChild(item->getLayerID(), 0x654, spr);
                    spr->release();
                }
            }
            item->update();
            m_610 += 1;
        }
        {
            if (m_5e8) {
                cocos2d::CCPoint p = getStateIconPoint();
                float px = p.x;
                float py = p.y;
                m_5e8->setPosition(px, py);
                StringLabelList* lbl = m_5f0;
                if (lbl)
                    lbl->setPosition(px, py - m_5e8->getHeight() / 2);
                bool c;
                if (!isMyTurn())
                    c = true;
                else if (m_198 != 9 && !m_408 && m_1a0 == m_1a8 && m_1a4 == m_1ac)
                    c = true;
                else
                    c = false;
                bool show = true; if (!c) show = false; if ((m_198 | 2) == 10) show = false;
                m_5e8->setVisible(show);
                if (m_5f0) {
                    std::string s = m_5f0->getString();
                    if (show && s.length() > 0)
                        m_5f0->setIsVisible(true);
                    else
                        m_5f0->setIsVisible(false);
                }
                if (m_5f8) {
                    bool u = show & item->isUltimateSkill();
                    m_5f8->setPosition(px, py - 10.0f);
                    m_5f8->setVisible(u);
                }
                if (m_608) {
                    bool d = show & item->isDBBSkill();
                    m_608->setPosition(px, py - 10.0f);
                    m_608->setVisible(d);
                }
            }
        }
    }
}
void BattleUnit::updateRedTargetMark()
{
    long long cur = m_7a0;
    int base = m_658;
    long long maxHp = getTotalMaxHp(false, true);
    long long v;
    if (m_1e8->exist(0x2919)) {
        v = maxHp;
    } else {
        v = cur - base;
        if (v > maxHp) {
            m_7a0 = maxHp + m_658;
            BattleManager* bm = BattleState::shared()->getBattleManager();
            if (bm && !bm->isExitBattle()) {
                updateHp();
            }
            v = maxHp;
        }
    }
    int show = 0;
    if (v >= 1 && m_1a0 == m_1a8 && m_1a4 == m_1ac) {
        cocos2d::CCMutableArray<BattleUnitBuff*>* list = m_1e8->getList();
        for (int i = 0; i < list->count(); ++i) {
            BattleUnitBuff* b = list->getObjectAtIndex(i);
            if (!b) continue;
            if (b->getBuffID() != 0x97) continue;
            if (!b->isDispIcon()) continue;
            if (m_198 == 8) continue;
            show = 1;
            break;
        }
    }
    if (!m_600) {
        m_600 = GameSprite::init(CommonUtils::getTextureForResource(std::string("multi_battle_target_mark_r.png")));
        m_600->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        GameLayer::shared()->addChild(3, 2000, m_600);
        m_600->setVisible(false);
        cocos2d::CCAction* act = cocos2d::CCRepeatForever::create((cocos2d::CCActionInterval*)cocos2d::CCSequence::create(cocos2d::CCRotateBy::create(2.0f, 180.0f), NULL));
        m_600->runAction(act);
    }
    if (m_600) {
        m_600->setVisible(show);
        cocos2d::CCPoint pos = getTargetCursorDispPos();
        m_600->setPosition(pos.x, pos.y);
    }
}
static inline bool hasSameIcon(cocos2d::CCMutableArray<BattleUnitState*>* arr, BattleUnitState* s)
{
    for (unsigned int j = 0; j < arr->count(); j++) {
        BattleUnitState* item = arr->getObjectAtIndex(j);
        if (item->getIconType() == s->getIconType() && item->getIconIndex() == s->getIconIndex())
            return true;
    }
    return false;
}
cocos2d::CCMutableArray<BattleUnitState*>* BattleUnit::getStateIconList()
{
    cocos2d::CCMutableArray<BattleUnitState*>* arr = new cocos2d::CCMutableArray<BattleUnitState*>();
    arr->autorelease();

    cocos2d::CCMutableArray<BattleUnitState*>* bad = (cocos2d::CCMutableArray<BattleUnitState*>*)m_1f8->getList();
    for (unsigned int i = 0; i < bad->count(); i++) {
        BattleUnitState* s = bad->getObjectAtIndex(i);
        if (s->isDispIcon()) {
            arr->addObject(s);
        }
    }

    cocos2d::CCMutableArray<BattleUnitState*>* buff1 = (cocos2d::CCMutableArray<BattleUnitState*>*)m_1e8->getList();
    for (unsigned int i = 0; i < buff1->count(); i++) {
        BattleUnitState* s = buff1->getObjectAtIndex(i);
        if (s->isDispIcon()) {
            arr->addObject(s);
        }
    }

    cocos2d::CCMutableArray<BattleUnitState*>* buff2 = (cocos2d::CCMutableArray<BattleUnitState*>*)m_1f0->getList();
    for (unsigned int i = 0; i < buff2->count(); i++) {
        BattleUnitState* s = buff2->getObjectAtIndex(i);
        if (s->isDispIcon()) {
            if (hasSameIcon(arr, s))
                continue;
            {
                arr->addObject(s);
            }
        }
    }
    return arr;
}
void BattleUnit::updateFeBonusAnim() {  }
void BattleUnit::changeStateIconLayer(int n) {
  cocos2d::CCMutableArray<BattleUnitState*>* list = getStateIconList();
  for (unsigned int i = 0; i < list->count(); i++) {
    BattleUnitState* s = list->getObjectAtIndex(i);
    s->changeLayer(n);
  }
  if (m_5f0) {
    m_5f0->changeLayer(n);
    m_5f0->changeZOrder(0x641);
  }
}
long long BattleUnit::getAddHp() { return m_660; }
long long BattleUnit::getExtHp() { return m_668; }
long long BattleUnit::getAddAtk() { return m_670; }
long long BattleUnit::getExtAtk() { return m_678; }
long long BattleUnit::getAddDef() { return m_680; }
long long BattleUnit::getExtDef() { return m_688; }
long long BattleUnit::getAddHeal() { return m_690; }
long long BattleUnit::getExtHeal() { return m_698; }
void BattleUnit::setMimicFlg(bool a0) { m_618 = a0; }
bool BattleUnit::isMimic() { return m_618; }
void BattleUnit::addDropMaterial(BattleUnitDropMaterial* d)
{
    if (d)
        m_570->addObject(d);
}
int BattleUnit::getDropMaretialCnt() { return m_570->count(); }
void BattleUnit::incGuardPer(float a0) {  }
float BattleUnit::getGuardPer() {
    return m_61c.get();
}
long long BattleUnit::getReserveDamage() { return m_630; }
bool BattleUnit::isErase() { return m_4c9; }
bool BattleUnit::isEraseState() { return m_198 == 8; }
void BattleUnit::initPartsDeadSet() {
  if (m_398) {
    m_188->setIsVisible(false);
    m_398->setIsVisible(true);
    m_398->setZorder(m_188->getZorder());
  }
  if (m_198 != 9 && !m_408) {
    m_198 = 9;
    initDead();
  }
  m_400 = BattleState::shared()->getBattleManager();
  if (m_400) m_400->changeEnemyFocus();
}
void BattleUnit::revive() {
    revive(100, true);
}
void BattleUnit::revive(int pct, bool flag)
{
    int heal = (int)CommonUtils::calcPercent((double)getTotalMaxHp(false, true), (double)pct);
    if (heal <= 1) heal = 1;
    m_7a0 = (unsigned int)heal + (long long)m_658;
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm && !bm->isExitBattle()) updateHp();
    m_acc = false;
    m_5cc = false;
    m_5d4 = false;
    m_6b4 = false;
    initParam();
    m_188->setOpacity(0);
    m_188->setScale(UserState::shared()->getUnitScale());
    cocos2d::CCFiniteTimeAction* d = cocos2d::CCDelayTime::create(0.5f);
    cocos2d::CCFiniteTimeAction* f = cocos2d::CCFadeIn::create(0.5f);
    cocos2d::CCAction* seq = cocos2d::CCSequence::create(d, f, NULL);
    m_188->runEdgeAction(seq);
    m_188->resumeAnime();
    cocos2d::CCSize size = m_188 ? m_188->getSize(1) : cocos2d::CCSize(0, 0);
    cocos2d::CCRect rect(m_1a8 + size.width * -0.5f, m_1ac - size.height, size.width, size.height);
    std::string s = CommonUtils::IntToString(610);
    if (flag) GameUtils::playEffectWithGroupID(3, s, rect, 0, 2000);
    m_188->setIsVisible(true);
    float px = m_1a8;
    float py = m_1ac;
    m_5e8 = nullptr;
    m_610 = 0;
    m_614 = -1;
    m_1a0 = px;
    m_1a4 = py;
    if (m_188) m_188->setPosition(px, py);
    m_400->updateOverDriveBar();
    if (getType() != 1 && !BattleState::shared()->isPlayRaidMission()) {
        if (m_392 || m_393) {
            if (!m_392) {
                BattleUnit* mon = (BattleUnit*)BossMonsterInfo::shared()->getMainMonster();
                if (mon && (BattleState::shared()->isRaidBossBattle() || mon->m_392 || mon->m_393)) {
                    mon->m_8f8 -= 100.0f;
                }
            }
            if (m_188 && m_398) {
                m_188->setIsVisible(true);
                m_398->setIsVisible(false);
                m_188->pauseAnime();
            }
        }
    }
}
void BattleUnit::setDeathAnimOff(bool a0) { m_acc = a0; }
void BattleUnit::reviveWithHp(long long hp, bool flag) {
    m_7a0 = m_658 + hp;
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm && !bm->isExitBattle()) updateHp();
    if (flag) m_acc = false;
    m_5cc = false;
    m_5d4 = false;
    m_6b4 = false;
    initParam();
    m_188->setOpacity(0);
    m_188->setScale(UserState::shared()->getUnitScale());
    if (hp >= 1) {
        cocos2d::CCFiniteTimeAction* d = cocos2d::CCDelayTime::create(0.5f);
        cocos2d::CCFiniteTimeAction* f = cocos2d::CCFadeIn::create(0.5f);
        cocos2d::CCAction* seq = cocos2d::CCSequence::create(d, f, NULL);
        m_188->runEdgeAction(seq);
        m_188->resumeAnime();
        cocos2d::CCSize size = m_188 ? m_188->getSize(1) : cocos2d::CCSize(0, 0);
        cocos2d::CCRect rect(m_1a8 + size.width * -0.5f, m_1ac - size.height, size.width, size.height);
        std::string s = CommonUtils::IntToString(610);
        GameUtils::playEffectWithGroupID(3, s, rect, 0, 2000);
        m_188->setIsVisible(true);
    }
    float px = m_1a8;
    float py = m_1ac;
    m_5e8 = nullptr;
    m_610 = 0;
    m_614 = -1;
    m_1a0 = px;
    m_1a4 = py;
    if (m_188) m_188->setPosition(px, py);
}
static inline cocos2d::CCSize edgeSize(EdgeAnime* e)
{
    if (e)
        return e->getSize(1);
    return cocos2d::CCSize(0, 0);
}
void BattleUnit::summonUnit()
{
    initParam();
    m_188->setOpacity(0);
    EdgeAnime* edge = m_188;
    edge->setScale(UserState::shared()->getUnitScale());
    cocos2d::CCFiniteTimeAction* delay = cocos2d::CCDelayTime::create(0.5f);
    cocos2d::CCFiniteTimeAction* fade = cocos2d::CCFadeIn::create(0.5f);
    cocos2d::CCAction* seq = cocos2d::CCSequence::create(delay, fade, NULL);
    m_188->runEdgeAction(seq);
    m_188->resumeAnime();
    cocos2d::CCSize size = edgeSize(m_188);
    cocos2d::CCRect rect(m_1a8 + size.width * -0.5f, m_1ac - size.height, size.width, size.height);
    m_188->setIsVisible(true);
}
static inline long long getAIDamage(BattleUnit* u, int flgId, int type) {
    for (unsigned int i = 0; i < u->m_a58->count(); i++) {
        BattleUnit::AIDamageLog* log = u->m_a58->getObjectAtIndex(i);
        if (log->getFlgID() == flgId) {
            if (type >= 1 && type <= 6) {
                switch (type) {
                case 1: return log->m_28;
                case 2: return log->m_30;
                case 3: return log->m_38;
                case 4: return log->m_40;
                case 5: return log->m_48;
                case 6: return log->m_50;
                }
                break;
            }
            return (int)log->m_20;
        }
    }
    return 0;
}
static inline int hasBb(BattleUnit* u) {
    if (u->m_1c0 == 1 && u->m_240) return 1;
    return 0;
}
static inline int isBbSkillType(BattleUnit* u, int type) {
    UnitSkillMst* mst = 0;
    if (u->m_1c0 == 1) {
        BattleUnitSkill* skill = u->m_240;
        if (skill) mst = UnitSkillMstList::shared()->getObject(skill->getSkillID());
    }
    if (mst && mst->getSkillType() == type) return 1;
    return 0;
}
bool BattleUnit::checkAiActionTerm(int target, std::string targetParam, std::string term, std::string value, AIMst* ai)
{
    int v = 0;
    if (value.find(",") == std::string::npos) v = CommonUtils::StrToInt(value);
    BattleParty* party = getMyParty();
    cocos2d::CCMutableArray<BattleUnit*>* list = new cocos2d::CCMutableArray<BattleUnit*>();
    list->autorelease();
    bool isAll = false;
    bool isAliveAll = false;
    if (target != 0) {
        switch (target) {
        case 1:
            party = getMyParty();
            if (!list->containsObject(this)) list->addObject(this);
            break;
        case 2: {
            party = BattleState::shared()->getEnemyParty();
            BattleUnit* u = party->getBattleUnitWithMonsterID(targetParam);
            if (!u) return 0;
            list->addObject(u);
            m_880 = list->getLastObject();
            break;
        }
        case 10: {
            party = BattleState::shared()->getEnemyParty();
            BattleUnit* u = (BattleUnit*)party->getBattleUnitWithMonsterIDRev(targetParam);
            if (!u) return 0;
            list->addObject(u);
            m_880 = list->getLastObject();
            break;
        }
        case 3: {
            party = BattleState::shared()->getEnemyParty();
            BattleUnit* u = (BattleUnit*)party->getBattleUnitWithGroupOrder(CommonUtils::StrToInt(targetParam));
            if (!u) return 0;
            list->addObject(u);
            m_880 = list->getLastObject();
            break;
        }
        case 4:
            party = getMyParty();
            list->addObjectsFromArray((cocos2d::CCMutableArray<BattleUnit*>*)party->getBattleUnitList());
            break;
        case 5:
            party = getOtherParty();
            list->addObjectsFromArray((cocos2d::CCMutableArray<BattleUnit*>*)party->getBattleUnitList());
            break;
        case 6:
            party = getOtherParty();
            for (int i = 0; i < party->getCount(); i++) {
                BattleUnit* u = party->getBattleUnit(i);
                std::string id = u->getUnitID();
                if (u->m_424) id = "1";
                if (id == targetParam) list->addObject(u);
            }
            m_880 = list->getLastObject();
            break;
        case 7: {
            party = BattleState::shared()->getPlayerParty();
            BattleUnit* u = (BattleUnit*)party->getBattleUnitWithPosition(CommonUtils::StrToInt(targetParam));
            if (!u) return 0;
            list->addObject(u);
            m_880 = list->getLastObject();
            break;
        }
        case 8:
            party = getOtherParty();
            for (int i = 0; i < party->getCount(); i++) {
                BattleUnit* u = party->getBattleUnit(i);
                std::string id = u->getUnitID();
                if (u->m_424) id = "1";
                UnitMst* mst = UnitMstList::shared()->getObject(id);
                if (mst->getCategoryNo() == CommonUtils::StrToInt(targetParam))
                    list->addObject(u);
            }
            if (list->count() > 0) m_880 = list->getLastObject();
            break;
        case 9: {
            party = getOtherParty();
            int i = 0;
            while (i < party->getCount()) {
                BattleUnit* u = party->getBattleUnit(i);
                if (!u->m_900.empty()) {
                    if (std::string(u->m_900) == targetParam) list->addObject(u);
                }
                i++;
            }
            if (list->count() > 0) m_880 = list->getLastObject();
            break;
        }
        case 11: {
            party = BattleState::shared()->getFieldParty();
            if (!party) return 0;
            BattleUnit* u = (BattleUnit*)party->getBattleUnitWithfieldAI(targetParam);
            if (!u) return 0;
            list->addObject(u);
            m_880 = list->getLastObject();
            break;
        }
        case 12: {
            party = BattleState::shared()->getFieldParty();
            BattleUnit* u = (BattleUnit*)party->getBattleUnitWithfieldAIRev(targetParam);
            if (!u) return 0;
            list->addObject(u);
            m_880 = list->getLastObject();
            break;
        }
        case 13: {
            party = BattleState::shared()->getFieldParty();
            BattleUnit* u = (BattleUnit*)party->getBattleUnitWithfieldAIIndex(CommonUtils::StrToInt(targetParam));
            if (!u) return 0;
            list->addObject(u);
            m_880 = list->getLastObject();
            break;
        }
        }
        isAll = targetParam == "all";
        isAliveAll = targetParam == "aliveall";
    } else {
        list->addObject(this);
    }

    if (term.compare("non") == 0) return 1;
    if (term.compare("act") == 0 && party->getTurnCount() == v) return 1;
    if (term.compare("actbetween") == 0 && party->getTurnCount() % v == 0) return 1;
    if (term.compare("player_members_over") == 0) {
        party = BattleState::shared()->getPlayerParty();
        if (party->getCount() >= v) return 1;
    }
    if (term.compare("player_members_under") == 0) {
        party = BattleState::shared()->getPlayerParty();
        if (party->getCount() < v) return 1;
    }
    if (list->count() == 0) return 0;

    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnit* u = list->getObjectAtIndex(i);
        if (isAliveAll && u->getHp() == 0) continue;
        bool flag = false;
        if (term.compare("skill") == 0) {
            int idx = v - 1;
            if (v == 0) idx = GameUtils::getBattleRandom(0, u->m_578->count() - 1);
            if (u->m_578->count() > 0)
            {
                if (idx < u->m_578->count()) u->m_220 = u->m_578->getObjectAtIndex(idx);
                else u->m_220 = u->m_578->getObjectAtIndex(0);
            }
            u->isUseSkill();
            flag |= u->isUseSkill();
            flag |= u->isUseExtraSkill();
        }
        if (term.compare("s_skill") == 0) flag |= u->isUseExtraSkill();
        if (term.compare("s_skill_stock") == 0) flag |= u->isHaveExtraSkill();
        if (term.compare("skill_pr_over") == 0) {
            int cost = u->getSkillCost(u->m_220, false);
            float pr = CommonUtils::getPercent(cost, u->m_200.get());
            flag |= (int)pr >= v;
        }
        if (term.compare("skill_pr_under") == 0) {
            int cost = u->getSkillCost(u->m_220, false);
            float pr = CommonUtils::getPercent(cost, u->m_200.get());
            flag |= (int)pr < v;
        }
        if (term.compare("s_skill_pr_over") == 0 && u->isHaveExtraSkill()) {
            int cost = u->getSkillCost(u->m_228, false);
            float pr = CommonUtils::getPercent(cost, u->m_20c.get());
            flag |= (int)pr >= v;
        }
        if (term.compare("s_skill_pr_under") == 0 && u->isHaveExtraSkill()) {
            int cost = u->getSkillCost(u->m_228, false);
            float pr = CommonUtils::getPercent(cost, u->m_20c.get());
            flag |= (int)pr < v;
        }
        if (term.compare("skill_use") == 0) flag |= u->isSkillUsed();
        if (term.compare("skill_unuse") == 0) flag |= !u->isSkillUsed();
        if (term.compare("bb_use") == 0 && u->m_1c0 == 1 && u->m_240 && !u->m_240->isExtra())
            flag |= !u->m_240->isUltimate();
        if (term.compare("sbb_use") == 0 && u->m_1c0 == 1 && u->m_240) flag |= u->m_240->isExtra();
        if (term.compare("ubb_use") == 0 && u->m_1c0 == 1 && u->m_240) flag |= u->m_240->isUltimate();
        if (term.compare("hp_pr_under") == 0) {
            float maxHp = u->getTotalMaxHp(false, true);
            float pr = CommonUtils::getPercent(maxHp, u->getHp());
            flag |= pr < v;
        }
        if (term.compare("hp_pr_over") == 0) {
            float maxHp = u->getTotalMaxHp(false, true);
            float pr = CommonUtils::getPercent(maxHp, u->getHp());
            flag |= pr >= v;
        }
        if (term.compare("hp_under") == 0) flag |= u->getHp() < v;
        if (term.compare("hp_over") == 0) flag |= u->getHp() >= v;
        if (term.compare("damage_over") == 0 || term.compare("damage_under") == 0) {
            std::vector<std::string> l = CommonUtils::parseList(value, ",");
            int a = CommonUtils::StrToInt(l[0]);
            int b = CommonUtils::StrToInt(l[1]);
            int c = CommonUtils::StrToInt(l[2]);
            long long dmg = getAIDamage(u, a + 34, b);
            flag |= (term.compare("damage_over") == 0) ^ (dmg < c);
        }
        if (term.compare("limited_act") == 0) {
            int cnt = 0;
            unsigned int n = u->m_590->count();
            for (unsigned int j = 0; j < n; j++) {
                BattleUnit::AIExecute* e = u->m_590->getObjectAtIndex(j);
                if (e->m_18 == ai) cnt = e->m_20;
            }
            flag |= cnt < v;
        }
        if (term.compare("turn_limited_act") == 0) {
            int cnt = 0;
            unsigned int n = u->m_590->count();
            for (unsigned int j = 0; j < n; j++) {
                BattleUnit::AIExecute* e = u->m_590->getObjectAtIndex(j);
                if (e->m_18 == ai) cnt = e->m_28;
            }
            flag |= cnt < v;
        }
        if (term.compare("turn_act") == 0) {
            if (u->m_1d8 > 1) continue;
            std::vector<std::string> l = CommonUtils::parseList(value, ",");
            int a = CommonUtils::StrToInt(l[0]);
            int b = CommonUtils::StrToInt(l[1]);
            int turn = party->getTurnCount();
            int last = 0;
            unsigned int n = u->m_590->count();
            for (unsigned int j = 0; j < n; j++) {
                BattleUnit::AIExecute* e = u->m_590->getObjectAtIndex(j);
                if (e->m_18 == ai) { last = e->m_24; break; }
            }
            int diff = turn - last;
            if (diff < a || diff > b) continue;
            bool hit = CommonUtils::judgePercent(50) || diff == b;
            flag |= hit;
            if (!hit) continue;
        }
        if (term.compare("abnormal_state") == 0)
        {
            if (v) flag |= u->m_1f8->isBadState(v);
            else flag |= u->m_1f8->isBadState();
        }
        if (term.compare("stup_buff") == 0) {
            for (int j = 0; j < u->m_1e8->getCount(); j++) {
                if (u->m_1e8->getObject(j)->getBuffCategory() == 1) { flag = true; break; }
            }
        }
        if (term.compare("stdown_buff") == 0) {
            for (int j = 0; j < u->m_1e8->getCount(); j++) {
                if (u->m_1e8->getObject(j)->getBuffCategory() == 2) { flag = true; break; }
            }
        }
        if (term.compare("party_members") == 0) flag |= v == party->getAliveCnt();
        if (term.compare("flg_on") == 0) flag |= u->m_7b0[v - 1] != 0;
        if (term.compare("flg_off") == 0) flag |= u->m_7b0[v - 1] == 0;
#define FLG_FLG(name, OP) \
        if (term.compare(name) == 0) { \
            std::vector<std::string> l = CommonUtils::parseList(value, ","); \
            std::vector<std::string> la = CommonUtils::parseList(l[0], ":"); \
            std::vector<std::string> lb = CommonUtils::parseList(l[1], ":"); \
            int a = CommonUtils::StrToInt(la[0]); \
            int ia = a - 1; \
            int b = CommonUtils::StrToInt(lb[0]); \
            int ib = b - 1; \
            long long va = u->m_7b0[ia]; \
            long long vb = u->m_7b0[ib]; \
            if (a <= 40 && ia >= 35 && la.size() == 2) va = getAIDamage(u, ia, CommonUtils::StrToInt(la[1])); \
            if (b <= 40 && ib >= 35 && lb.size() == 2) vb = getAIDamage(u, ib, CommonUtils::StrToInt(lb[1])); \
            flag |= va OP vb; \
        }
        FLG_FLG("flg_flg_over", <)
        FLG_FLG("flg_flg_act", ==)
#define FLG_CMP(name, arr, EXPR) \
        if (term.compare(name) == 0) { \
            std::vector<std::string> l = CommonUtils::parseList(value, ","); \
            int a = CommonUtils::StrToInt(l[0]); \
            int b = CommonUtils::StrToInt(l[1]); \
            int t = u->m_7b0[arr + a - 1]; \
            EXPR; \
        }
        FLG_CMP("flg_timer_over", 20, flag |= t >= b)
        FLG_CMP("flg_timer_under", 20, flag |= t > 0 && t < b)
        FLG_CMP("flg_timer_act", 20, flag |= t == b)
        FLG_CMP("flg_timer_between", 20, if (t - 1 > 0) flag |= (t - 1) % b == 0)
        FLG_CMP("flg_cntup_over", 25, flag |= t >= b)
        FLG_CMP("flg_cntup_under", 25, flag |= t < b)
        FLG_CMP("flg_cntup_act", 25, flag |= t == b)
        FLG_CMP("flg_tmp_cntup_over", 30, flag |= t >= b)
        FLG_CMP("flg_tmp_cntup_under", 30, flag |= t < b)
        FLG_CMP("flg_tmp_cntup_act", 30, flag |= t == b)
        FLG_CMP("flg_critical_cntup_over", 40, flag |= t >= b)
        FLG_CMP("flg_critical_cntup_under", 40, flag |= t < b)
        FLG_CMP("flg_critical_cntup_act", 40, flag |= t == b)
        FLG_CMP("flg_spark_cntup_over", 45, flag |= t >= b)
        FLG_CMP("flg_spark_cntup_under", 45, flag |= t < b)
        FLG_CMP("flg_spark_cntup_act", 45, flag |= t == b)
        if (term.compare("alive") == 0) {
            if (v) flag |= u->getHp() > 0;
            else flag |= u->getHp() == 0;
        }
        if (term.compare("before_turn_item") == 0) flag |= v == u->m_8bc;
        if (term.compare("before_turn_bb") == 0) flag |= v == hasBb(u);
#define BB_TYPE(name, N) \
        if (term.compare(name) == 0) \
            flag |= v == isBbSkillType(u, N);
        BB_TYPE("before_turn_bb_attack", 1)
        BB_TYPE("before_turn_bb_heal", 2)
        BB_TYPE("before_turn_bb_support", 3)
        if (term.compare("before_turn_attack") == 0) flag |= u->m_1c0 == 0;
        if (term.compare("before_turn_guard") == 0) flag |= u->m_1c0 == 3;
        if (term.compare("before_turn_over_drive") == 0) flag |= u->isBeforeTurnOverDrive();
        if (term.compare("bb_attack") == 0) flag |= v == u->isHaveAttackSkill();
        if (term.compare("bb_heal") == 0) flag |= v == u->isHaveHealSkill();
        if (term.compare("bb_support") == 0) flag |= v == u->isHaveSupportSkill();
        if (term.compare("party_alive_num") == 0) {
            std::vector<std::string> l = CommonUtils::parseList(value, ",");
            int a = CommonUtils::StrToInt(l[0]);
            int b = CommonUtils::StrToInt(l[1]);
            int n = party->getAliveCnt();
            flag |= n >= a && n <= b;
        }
        if (term.compare("atkdown_buff") == 0) {
            flag |= u->m_1e8->exist(2);
            flag |= u->m_1e8->exist(0x11);
            flag |= u->m_1e8->exist(0x3d);
            flag |= u->m_1e8->exist(0x80);
        }
        if (term.compare("defdown_buff") == 0) {
            flag |= u->m_1e8->exist(4);
            flag |= u->m_1e8->exist(0x12);
            flag |= u->m_1e8->exist(0x3e);
            flag |= u->m_1e8->exist(0x81);
        }
        if (term.compare("healdown_buff") == 0) {
            flag |= u->m_1e8->exist(6);
            flag |= u->m_1e8->exist(0x13);
            flag |= u->m_1e8->exist(0x3f);
            flag |= u->m_1e8->exist(0x82);
        }
        if (term.compare("elem") == 0) flag |= v == u->getElement();
        if (term.compare("target_buff") == 0) flag |= u->m_1e8->exist(v);
        if (term.compare("target_buff_null") == 0) flag |= !u->m_1e8->exist(v);
        if (term.compare("damage_cut") == 0) {
            flag |= u->m_1e8->exist(0x24);
            flag |= u->m_1e8->exist(0x15);
            flag |= u->m_1e8->exist(0x16);
            flag |= u->m_1e8->exist(0x17);
            flag |= u->m_1e8->exist(0x18);
            flag |= u->m_1e8->exist(0x19);
            flag |= u->m_1e8->exist(0x1a);
        }
        if (term.compare("party_num") == 0) flag |= party->getDeckNum() == v - 1;
        if (term.compare("atkup_buff") == 0) {
            flag |= u->m_1e8->exist(1);
            flag |= u->m_1e8->exist(0xd);
            flag |= u->m_1e8->exist(0x2e);
            flag |= u->m_1e8->exist(0x7c);
            flag |= u->m_1e8->exist(0x89);
        }
        if (term.compare("defup_buff") == 0) {
            flag |= u->m_1e8->exist(3);
            flag |= u->m_1e8->exist(0xe);
            flag |= u->m_1e8->exist(0x2f);
            flag |= u->m_1e8->exist(0x7d);
            flag |= u->m_1e8->exist(0x8a);
        }
        if (term.compare("healup_buff") == 0) {
            flag |= u->m_1e8->exist(5);
            flag |= u->m_1e8->exist(0xf);
            flag |= u->m_1e8->exist(0x30);
            flag |= u->m_1e8->exist(0x7e);
            flag |= u->m_1e8->exist(0x8b);
        }
        if (term.compare("criticalup_buff") == 0) {
            flag |= u->m_1e8->exist(7);
            flag |= u->m_1e8->exist(0x10);
            flag |= u->m_1e8->exist(0x7f);
        }
        if (term.compare("over_drive") == 0) flag |= u->isStartOverDrive();
        if (BattleState::shared()->isPlayRaidMission()) {
            if (term.compare("raid_timer_over") == 0) {
                std::vector<std::string> l = CommonUtils::parseList(value, ",");
                flag |= BattleState::shared()->getRaidQuestTime() >= CommonUtils::StrToInt(l[0]);
            }
            if (term.compare("raid_timer_under") == 0) {
                std::vector<std::string> l = CommonUtils::parseList(value, ",");
                flag |= BattleState::shared()->getRaidQuestTime() < CommonUtils::StrToInt(l[0]);
            }
            if (term.compare("raid_timer_space") == 0) {
                std::vector<std::string> l = CommonUtils::parseList(value, ",");
                int d = CommonUtils::StrToInt(l[0]);
                if (d) flag |= BattleState::shared()->getRaidEnemyNowTurnTime() / d > BattleState::shared()->getRaidEnemyBackTurnTime() / d;
            }
#define RAID_CMP(name, fn, OP) \
            if (term.compare(name) == 0 && BattleState::shared()->isRaidBossBattle()) { \
                std::vector<std::string> l = CommonUtils::parseList(value, ","); \
                flag |= fn() OP CommonUtils::StrToInt(l[0]); \
            }
            RAID_CMP("raid_encoun_over", getRaidBossEncountNum, >=)
            RAID_CMP("raid_encoun_under", getRaidBossEncountNum, <)
            if (term.compare("raid_encoun_space") == 0 && BattleState::shared()->isRaidBossBattle()) {
                std::vector<std::string> l = CommonUtils::parseList(value, ",");
                int d = CommonUtils::StrToInt(l[0]);
                if (d) {
                    int n = getRaidBossEncountNum();
                    if (n) flag |= n % d == 0;
                }
            }
            RAID_CMP("raid_boss_bat_num_over", getRaidBossBattleNum, >=)
            RAID_CMP("raid_boss_bat_num_under", getRaidBossBattleNum, <)
            if (term.compare("raid_escape") == 0) flag |= BattleState::shared()->getPlayerParty()->isEscape();
        }
        if (flag) {
            if (target != 0 & m_880 == 0) m_880 = u;
        }
        if (isAll || isAliveAll) {
            if (!flag) return 0;
        } else {
            if (flag) return 1;
        }
    }
    return isAll || isAliveAll;
}
static inline float getElementRate(int target, int me) {
    float v = 1.0f;
    switch (me) {
    case 4:
        if (target == 2) v = 1.5f;
        else if (target == 3) v = 0.5f;
        break;
    case 2:
        if (target == 1) v = 1.5f;
        else if (target == 4) v = 0.5f;
        break;
    case 1:
        if (target == 3) v = 1.5f;
        else if (target == 2) v = 0.5f;
        break;
    case 3:
        if (target == 4) v = 1.5f;
        else if (target == 1) v = 0.5f;
        break;
    }
    int c1 = (me == 5) & (target == 6);
    int c2 = (me == 6) & (target == 5);
    return (c2 | c1) ? 1.5f : v;
}
BattleUnit* BattleUnit::searchAiTarget(int type, std::string key, std::string from) {
    BattleManager* mgr = BattleState::shared()->getBattleManager();
    if (mgr->isTutoPlaying()) {
        void* t = mgr->getTutoTarget();
        if (t) return (BattleUnit*)t;
    }
    BattleParty* party = nullptr;
    if (from == "skill") {
        if (m_220) party = m_220->getMainTargetType() == 1 ? getMyParty() : getOtherParty();
    } else {
        party = type == 1 ? getMyParty() : getOtherParty();
    }
    cocos2d::CCMutableArray<BattleUnit*>* units = (cocos2d::CCMutableArray<BattleUnit*>*)party->getTargetUnitList();
    switch (type) {
    case 3:
        if (m_880) {
            units->removeAllObjects();
            units->addObject(m_880);
        }
        break;
    case 4: {
        cocos2d::CCMutableArray<BattleUnit*>* others = new cocos2d::CCMutableArray<BattleUnit*>();
        for (unsigned int i = 0; i < units->count(); i++) {
            BattleUnit* u = units->getObjectAtIndex(i);
            if (u != m_880) others->addObject(u);
        }
        units->removeAllObjects();
        units->addObjectsFromArray(others);
        break;
    }
    }
    cocos2d::CCMutableArray<BattleUnit*>* result = new cocos2d::CCMutableArray<BattleUnit*>();
    result->autorelease();
    BattleUnit* best = nullptr;
    for (unsigned int i = 0; i < units->count(); i++) {
        BattleUnit* u = units->getObjectAtIndex(i);
        if (u->getHp() < 1) continue;
        bool replace = false;
        bool match = key.compare("random") == 0;
        if (key.compare("hp_min") == 0) {
            if (!best || best->getHp() > u->getHp()) {
                replace = true;
                match = true;
                best = u;
            }
        }
        if (key.compare("hp_max") == 0) {
            if (!best || best->getHp() < u->getHp()) {
                replace = true;
                match = true;
                best = u;
            }
        }
        if (key.compare("hp_min_percent") == 0) {
            long long a = best->getHp();
            long long am = best->getTotalMaxHp(false, true);
            long long b = u->getHp();
            long long bm = u->getTotalMaxHp(false, true);
            long long pb = b * 100 / bm;
            long long pa = a * 100 / am;
            if (pa > pb) {
                replace = true;
                match = true;
                best = u;
            }
        }
        if (key.compare("hp_min_percent") == 0) {
            long long a = best->getHp();
            long long am = best->getTotalMaxHp(false, true);
            long long b = u->getHp();
            long long bm = u->getTotalMaxHp(false, true);
            long long pb = b * 100 / bm;
            long long pa = a * 100 / am;
            if (pa < pb) {
                replace = true;
                match = true;
                best = u;
            }
        }
        if (key.compare("atk_max") == 0) {
            if (!best || best->getTotalAtk(true, true, true) < u->getTotalAtk(true, true, true)) {
                replace = true;
                match = true;
                best = u;
            }
        }
        if (key.compare("atk_min") == 0) {
            if (!best || best->getTotalAtk(true, true, true) > u->getTotalAtk(true, true, true)) {
                replace = true;
                match = true;
                best = u;
            }
        }
        if (key.compare("def_max") == 0) {
            if (!best || best->getTotalDef(true, true, true) < u->getTotalDef(true, true, true)) {
                replace = true;
                match = true;
                best = u;
            }
        }
        if (key.compare("def_min") == 0) {
            if (!best || best->getTotalDef(true, true, true) > u->getTotalDef(true, true, true)) {
                replace = true;
                match = true;
                best = u;
            }
        }
        if (key.compare("hp_75pr_under") == 0) match |= CommonUtils::getPercent(u->getTotalMaxHp(false, true), u->getHp()) < 75.0f;
        if (key.compare("hp_75pr_over") == 0) match |= CommonUtils::getPercent(u->getTotalMaxHp(false, true), u->getHp()) >= 75.0f;
        if (key.compare("hp_50pr_under") == 0) match |= CommonUtils::getPercent(u->getTotalMaxHp(false, true), u->getHp()) < 50.0f;
        if (key.compare("hp_50pr_over") == 0) match |= CommonUtils::getPercent(u->getTotalMaxHp(false, true), u->getHp()) >= 50.0f;
        if (key.compare("hp_25pr_under") == 0) match |= CommonUtils::getPercent(u->getTotalMaxHp(false, true), u->getHp()) < 25.0f;
        if (key.compare("hp_25pr_over") == 0) match |= CommonUtils::getPercent(u->getTotalMaxHp(false, true), u->getHp()) >= 25.0f;
        if (key.compare("bad_status") == 0) match |= u->m_1f8->isBadState();
        if (key.compare("weakness") == 0) match |= getElementRate(u->getElement(), getElement()) > 1.0f;
        if (key.compare("bb_100pr") == 0) match |= CommonUtils::getPercent(u->getSkillCost(u->m_220, false), u->m_200.get()) >= 100.0f;
        if (key.compare("bb_50pr_over") == 0) match |= CommonUtils::getPercent(u->getSkillCost(u->m_220, false), u->m_200.get()) >= 50.0f;
        if (key.compare("bb_50pr_under") == 0) match |= CommonUtils::getPercent(u->getSkillCost(u->m_220, false), u->m_200.get()) < 50.0f;
        if (key.compare("bb_attack") == 0) match |= u->isHaveAttackSkill();
        if (key.compare("bb_heal") == 0) match |= u->isHaveHealSkill();
        if (key.compare("bb_support") == 0) match |= u->isHaveSupportSkill();
        if (key.compare("elem_fire") == 0) match |= u->getElement() == 1;
        if (key.compare("elem_water") == 0) match |= u->getElement() == 2;
        if (key.compare("elem_tree") == 0) match |= u->getElement() == 3;
        if (key.compare("elem_thunder") == 0) match |= u->getElement() == 4;
        if (key.compare("elem_light") == 0) match |= u->getElement() == 5;
        if (key.compare("elem_dark") == 0) match |= u->getElement() == 6;
        if (key.compare("stup_buff") == 0) {
            for (int j = 0; j < u->m_1e8->getCount(); j++) {
                if (u->m_1e8->getObject(j)->getBuffCategory() == 1) {
                    match = true;
                    break;
                }
            }
        }
        if (key.compare("stdown_buff") == 0) {
            for (int j = 0; j < u->m_1e8->getCount(); j++) {
                if (u->m_1e8->getObject(j)->getBuffCategory() == 2) {
                    match = true;
                    break;
                }
            }
        }
        if (key.compare("guard") == 0) match |= u->isGuard();
        if (key.compare("atk_down") == 0) {
            match |= u->m_1e8->exist(2);
            match |= u->m_1e8->exist(0x11);
            match |= u->m_1e8->exist(0x3d);
            match |= u->m_1e8->exist(0x80);
        }
        if (key.compare("def_down") == 0) {
            match |= u->m_1e8->exist(4);
            match |= u->m_1e8->exist(0x12);
            match |= u->m_1e8->exist(0x3e);
            match |= u->m_1e8->exist(0x81);
        }
        if (key.compare("heal_down") == 0) {
            match |= u->m_1e8->exist(6);
            match |= u->m_1e8->exist(0x13);
            match |= u->m_1e8->exist(0x3f);
            match |= u->m_1e8->exist(0x82);
        }
        if (key.compare("poison") == 0) match |= u->m_1f8->isBadState(1);
        if (key.compare("weakness") == 0) match |= u->m_1f8->isBadState(2);
        if (key.compare("sick") == 0) match |= u->m_1f8->isBadState(3);
        if (key.compare("injury") == 0) match |= u->m_1f8->isBadState(4);
        if (key.compare("paralysis") == 0) match |= u->m_1f8->isBadState(6);
        if (key.compare("curse") == 0) match |= u->m_1f8->isBadState(5);
        if (key.compare("damage_cut") == 0) {
            match |= u->m_1e8->exist(0x24);
            match |= u->m_1e8->exist(0x15);
            match |= u->m_1e8->exist(0x16);
            match |= u->m_1e8->exist(0x17);
            match |= u->m_1e8->exist(0x18);
            match |= u->m_1e8->exist(0x19);
            match |= u->m_1e8->exist(0x1a);
        }
        if (key.compare("atk_up") == 0) {
            match |= u->m_1e8->exist(1);
            match |= u->m_1e8->exist(0xd);
            match |= u->m_1e8->exist(0x7c);
        }
        if (key.compare("def_up") == 0) {
            match |= u->m_1e8->exist(3);
            match |= u->m_1e8->exist(0xe);
            match |= u->m_1e8->exist(0x7d);
        }
        if (key.compare("heal_up") == 0) {
            match |= u->m_1e8->exist(5);
            match |= u->m_1e8->exist(0xf);
            match |= u->m_1e8->exist(0x7e);
        }
        if (key.compare("critical_up") == 0) {
            match |= u->m_1e8->exist(7);
            match |= u->m_1e8->exist(0x10);
            match |= u->m_1e8->exist(0x7f);
        }
        if (key.compare("target_mark") == 0) {
            match |= u->m_1e8->exist(0x97);
        }
        if (key.compare("target_mark_off") == 0) match |= !u->m_1e8->exist(0x97);
        if (replace) result->removeAllObjects();
        if (match) result->addObject(u);
    }
    if (result->count() == 0) return nullptr;
    for (unsigned int i = 0; i < units->count(); i++) {
        BattleUnit* u = units->getObjectAtIndex(i);
        u->setTargetedPer(0.0f);
    }
    for (unsigned int i = 0; i < result->count(); i++) {
        BattleUnit* u = result->getObjectAtIndex(i);
        u->setTargetedPer(100 / result->count());
    }
    for (unsigned int i = 0; i < units->count(); i++) {
        BattleUnit* u = units->getObjectAtIndex(i);
        float per = u->m_4f8->getTargetdChangePer();
        if (per > 0.0f) upTargetedPer(u, units, per);
        else if (per < 0.0f) downTargetedPer(u, units, -per);
    }
    int stealthEnabled = 1;
    if (from == "skill" && m_220) stealthEnabled = !isSkillTargetAllOrRandom(m_220, true);
    int stealth = party->isPartyUnitStealth();
    if (stealthEnabled && stealth) {
        int rest = units->count() - party->getStealthUnitCount();
        for (unsigned int i = 0; i < units->count(); i++) {
            BattleUnit* u = units->getObjectAtIndex(i);
            if (u->isStealth()) u->setTargetedPer(0.0f);
            else if (rest > 0) {
                int per = 100u / rest;
                u->setTargetedPer(per);
            } else u->setTargetedPer(100.0f);
        }
    }
    if (party->isPartyTaunting()) {
        int n = party->getTauntUnitCount();
        for (unsigned int i = 0; i < units->count(); i++) {
            BattleUnit* u = units->getObjectAtIndex(i);
            if (u->isTaunting()) {
                int per = 100 / n;
                u->setTargetedPer(per);
            } else u->setTargetedPer(0.0f);
        }
    }
    unsigned int cnt = 0;
    while (cnt <= 100) {
        float rnd = GameUtils::getBattleRandomForFloat(1.0f, 100.0f);
        float sum = 0.0f;
        BattleUnit* target = nullptr;
        for (unsigned int i = 0; i < units->count(); i++) {
            BattleUnit* u = units->getObjectAtIndex(i);
            float prev = sum;
            sum += u->getTargetedPer();
            if (rnd > prev && rnd <= sum) {
                target = u;
                break;
            }
        }
        if (target == nullptr) cnt++;
        if (target != nullptr) return target;
    }
    return nullptr;
}
void BattleUnit::reserveAIFlgChange(int flg, bool enable) {
    BattleUnit::AIFlgChange* c = new BattleUnit::AIFlgChange;
    c->m_18 = 0;
    c->m_1c = false;
    c->autorelease();
    c->setFlgIndex(flg);
    c->setEnable(enable);
    m_a60->addObject(c);
}
void BattleUnit::clearAIDamageLog(int id) {
    for (unsigned int i = 0; i < m_a58->count(); i++) {
        BattleUnit::AIDamageLog* l = m_a58->getObjectAtIndex(i);
        if (l->getFlgID() == id) {
            memset(&l->m_20, 0, 0x38);
            break;
        }
    }
}
void BattleUnit::addAIExecuteList(AIMst* mst) {
    if (!getAIExecuteCount(mst)) {
        BattleUnit::AIExecute* e = new BattleUnit::AIExecute;
        e->autorelease();
        e->m_28 = 0;
        e->m_18 = mst;
        e->m_20 = 0;
        e->m_24 = 0;
        m_590->addObject(e);
    }
    setAIExecuteLastTurn(mst, getMyParty()->getTurnCount());
    incAIExecuteCount(mst);
}
bool BattleUnit::multitActionRegistration(std::string a0, std::string a1, int a2, BattleUnit* a3) { return 0; }
bool BattleUnit::multitActionRandAtk() { return 0; }
bool BattleUnit::multitActionTurnEnd() { return 0; }
void BattleUnit::setActiveSkill(int i) {
    unsigned int n = m_578->count();
    if (n == 0) return;
    if (n > (unsigned int)i)
        m_220 = m_578->getObjectAtIndex(i);
    else
        m_220 = m_578->getObjectAtIndex(0);
}
bool BattleUnit::isSkillUsed() { return m_4f2; }
bool BattleUnit::isNormalSkillUsed()
{
    if (m_1c0 == 1 && m_240 && !m_240->isExtra())
        return !m_240->isUltimate();
    return false;
}
bool BattleUnit::isExtraSkilllUsed() {
    if (m_1c0 == 1 && m_240)
        return m_240->isExtra();
    return false;
}
bool BattleUnit::isUltimateSkillUsed() {
    if (m_1c0 == 1 && m_240) return m_240->isUltimate();
    return false;
}
static inline long long damageOf(BattleUnit::AIDamageLog* item, int kind) {
    switch (kind) {
    case 1: return item->m_28;
    case 2: return item->m_30;
    case 3: return item->m_38;
    case 4: return item->m_40;
    case 5: return item->m_48;
    case 6: return item->m_50;
    }
    return 0;
}
long long BattleUnit::getAIDamageLog(int flg, int kind) {
    for (unsigned int i = 0; i < m_a58->count(); i++) {
        AIDamageLog* item = m_a58->getObjectAtIndex(i);
        if (item->getFlgID() == flg) {
            if (kind >= 1 && kind <= 6)
                return damageOf(item, kind);
            return (int)item->m_20;
        }
    }
    return 0;
}
int BattleUnit::getAIExecuteCount(AIMst* ai) {
    int r = 0;
    for (unsigned int i = 0; i < m_590->count(); i++) {
        BattleUnit::AIExecute* e = m_590->getObjectAtIndex(i);
        if (e->m_18 == ai) r = e->m_20;
    }
    return r;
}
int BattleUnit::getAIExecuteTurnCount(AIMst* ai) {
    int r = 0;
    for (unsigned int i = 0; i < m_590->count(); i++) {
        BattleUnit::AIExecute* e = m_590->getObjectAtIndex(i);
        if (e->m_18 == ai) r = e->m_28;
    }
    return r;
}
int BattleUnit::getAIExecuteLastTurn(AIMst* mst)
{
    for (unsigned int i = 0; i < m_590->count(); i++) {
        AIExecute* e = m_590->getObjectAtIndex(i);
        if (e->m_18 == mst) return e->m_24;
    }
    return 0;
}
bool BattleUnit::isStUpBuff()
{
    if (m_1e8->getCount() >= 1) {
        int i = 0;
        do {
            if (m_1e8->getObject(i)->getBuffCategory() == 1)
                return true;
            i++;
        } while (i < m_1e8->getCount());
    }
    return false;
}
bool BattleUnit::isStDownBuff() {
    for (int i = 0; i < m_1e8->getCount(); i++) {
        if (m_1e8->getObject(i)->getBuffCategory() == 2) return true;
    }
    return false;
}
int BattleUnit::getRaidBossEncountNum()
{
    UserTeamInfo* team = UserTeamInfo::shared();
    if (!team) return 0;
    RaidMissionUesrInfoList* list = RaidMissionUesrInfoList::shared();
    RaidMissionUesrInfo* info = list->getObjectUserID(team->getUserID());
    if (!info) return 0;
    return info->getBossEncountNum(m_360);
}
int BattleUnit::getRaidBossBattleNum()
{
    int cnt = 0;
    UserTeamInfo* team = UserTeamInfo::shared();
    if (team) {
        RaidMissionUesrInfo* me = RaidMissionUesrInfoList::shared()->getObjectUserID(team->getUserID());
        if (me) {
            int n = RaidMissionUesrInfoList::shared()->getCount();
            for (int i = 0; i < n; i++) {
                RaidMissionUesrInfo* o = RaidMissionUesrInfoList::shared()->getObject(i);
                if (!o)
                    continue;
                if (o->getNowPointNum() == me->getNowPointNum() && o->getBattleBossFlg() != 0)
                    cnt++;
            }
        }
    }
    return cnt;
}
int BattleUnit::getAiFlg(int i) {
    return m_7b0[i];
}
void BattleUnit::setAIExecuteLastTurn(AIMst* aiMst, int turn)
{
    for (unsigned int i = 0; i < m_590->count(); i++) {
        AIExecute* e = m_590->getObjectAtIndex(i);
        if (e->m_18 == aiMst) e->m_24 = turn;
    }
}
void BattleUnit::incAIExecuteCount(AIMst* ai) {
    for (unsigned int i = 0; i < m_590->count(); i++) {
        BattleUnit::AIExecute* e = m_590->getObjectAtIndex(i);
        if (e->m_18 == ai) {
            e->m_20++;
            e->m_28++;
        }
    }
}
void BattleUnit::upTargetedPer(BattleUnit* unit, cocos2d::CCMutableArray<BattleUnit*>* units, float per) {
    float cur = unit->getTargetedPer();
    float v = CommonUtils::calcPercent(cur, per) + cur;
    if (v > 100.0f) v = 100.0f;
    unit->setTargetedPer(v);
    if (units->count() == 0) return;
    float d = (v - cur) / (float)(units->count() - 1);
    for (unsigned int i = 0; i < units->count(); i++) {
        BattleUnit* u = units->getObjectAtIndex(i);
        if (u == unit) continue;
        float t = u->getTargetedPer() - d;
        if (t < 0.0f) t = 0.0f;
        u->setTargetedPer(t);
    }
}
void BattleUnit::downTargetedPer(BattleUnit* unit, cocos2d::CCMutableArray<BattleUnit*>* units, float per) {
    float cur = unit->getTargetedPer();
    float v = cur - CommonUtils::calcPercent(cur, per);
    if (v < 1.0f) v = 1.0f;
    unit->setTargetedPer(v);
    if (units->count() == 0) return;
    float d = (cur - v) / (float)(units->count() - 1);
    for (unsigned int i = 0; i < units->count(); i++) {
        BattleUnit* u = units->getObjectAtIndex(i);
        if (u == unit) continue;
        float t = u->getTargetedPer() + d;
        u->setTargetedPer(t);
    }
}
void BattleUnit::setActionOrder(int a0) { m_638 = a0; }
void BattleUnit::setUnitLevel(int lv) {
    m_328 = SafeInt(lv);
}
int BattleUnit::getUnitLevel() { return m_328.get(); }
int BattleUnit::getBadStateCount() {
    cocos2d::CCMutableArray<BattleUnitBadState*>* list = m_1f8->getList();
    if (list)
        return list->count();
    return 0;
}
bool BattleUnit::isWeakElement(int a, int b)
{
    float f = 1.0f;
    switch (a) {
    case 1:
        f = (b == 2) ? 0.5f : 1.0f;
        f = (b == 3) ? 1.5f : f;
        break;
    case 2:
        f = (b == 4) ? 0.5f : 1.0f;
        f = (b == 1) ? 1.5f : f;
        break;
    case 3:
        f = (b == 1) ? 0.5f : 1.0f;
        f = (b == 4) ? 1.5f : f;
        break;
    case 4:
        f = (b == 3) ? 0.5f : 1.0f;
        f = (b == 2) ? 1.5f : f;
        break;
    }
    bool t1 = (a == 5) & (b == 6);
    bool special = ((a == 6) & (b == 5)) | t1;
    f = special ? 1.5f : f;
    return f < 1.0f;
}
bool BattleUnit::isWeakElement(int a0) {
    int e = getElement();
    float m = 1.0f;
    float h = 1.5f;
    switch (e) {
    case 1: m = a0 == 2 ? 0.5f : m; m = a0 == 3 ? h : m; break;
    case 2: m = a0 == 4 ? 0.5f : m; m = a0 == 1 ? h : m; break;
    case 3: m = a0 == 1 ? 0.5f : m; m = a0 == 4 ? h : m; break;
    case 4: m = a0 == 3 ? 0.5f : m; m = a0 == 2 ? h : m; break;
    }
    bool y = (e == 5) & (a0 == 6);
    bool x = (e == 6) & (a0 == 5);
    bool c = x | y;
    float r = c ? h : m;
    return r < 1.0f;
}
bool BattleUnit::setActiveSkill_ID(std::string id)
{
    for (unsigned int i = 0; i < m_578->count(); i++) {
        BattleUnitSkill* s = m_578->getObjectAtIndex(i);
        if (!s)
            continue;
        bool same = s->getSkillID() == id;
        if (same) {
            m_220 = s;
            return true;
        }
    }
    return false;
}
int BattleUnit::getAttackElement() { return m_640; }
int BattleUnit::getSkillDropCheckCnt() { if (m_238) return m_238->getDropCheckCnt(); return 0; }
bool BattleUnit::isFriend() { return m_334; }
void BattleUnit::setFriendFLg(bool a0) { m_334 = a0; }
bool BattleUnit::isSubFriend() { return m_335; }
void BattleUnit::setSubFriendFLg(bool a0) { m_335 = a0; }
bool BattleUnit::isMyFriendFlg() { return m_336; }
void BattleUnit::setSummonerFlg(bool a0) { m_424 = a0; }
void BattleUnit::setMyFriendFlg(bool a0) { m_336 = a0; }
void BattleUnit::addBattleCrystal()
{
    float passive = m_4f8->getSkillGageUpPer();
    float buff = (float)m_1e8->getSkillGageUpPer();
    double pct = CommonUtils::calcPercent(100.0, passive + buff) + 100.0;
    int gage = (int)pct;
    PvpFixedSettingMst* setting = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
    if (setting) {
        float rate = setting->getBBCrystalRevRateMod(m_b74) / 1000.0f;
        int n = (int)(rate * gage);
        gage = n > 1 ? n : 1;
    }
    incSkillGage(gage, false, false);
}
void BattleUnit::addMultiSpCrystal() {  }
bool BattleUnit::isMultiParent() { return 0; }
void BattleUnit::multitSendAllUserParamOn() {  }
cocos2d::CCPoint BattleUnit::getStateIconPoint()
{
    float px = m_1a0;
    float py = m_1a4;
    float h = 0.0f;
    if (m_188) {
        cocos2d::CCSize sz = m_188->getSize(1);
        h = sz.height;
    }
    float y0 = py - h;
    std::vector<std::string> parts = CommonUtils::parseList(m_338, std::string(","));
    float a = CommonUtils::StrToFloat(parts[0]);
    float b = CommonUtils::StrToFloat(parts[1]);
    float x = px + (getType() == 2 ? -a : a);
    float y = y0 + b;
    return cocos2d::CCPoint(x, y);
}
std::string BattleUnit::getBuffSuspendData()
{
    std::string ret = "";
    std::string sep = "%";
    cocos2d::CCMutableArray<BattleUnitBuff*>* list = m_1e8->getList();
    if (list->count() != 0) {
        for (unsigned int i = 0; i < list->count(); i++) {
            BattleUnitBuff* buff = list->getObjectAtIndex(i);
            ret += CommonUtils::IntToString(buff->getBuffID()) + sep;
            ret += CommonUtils::IntToString(buff->getType()) + sep;
            ret += CommonUtils::IntToString(buff->getElement()) + sep;
            size_t n = lenOf(buff->getParams());
            if (n != 0) {
                ret += buff->getParams() + sep;
            } else {
                ret += "0" + sep;
            }
            ret += CommonUtils::IntToString(buff->getRestTurn()) + sep;
            ret += CommonUtils::IntToString(buff->getUltimateSkillFlg());
            ret += sep + CommonUtils::IntToString(buff->getDbbSkillFlg());
            ret += "$";
        }
    }
    if (ret.size() == 0) {
        ret = " ";
    }
    return ret;
}
std::string BattleUnit::getBadStateSuspendData()
{
    std::string ret = "";
    std::string sep = "%";
    cocos2d::CCMutableArray<BattleUnitBadState*>* list = m_1f8->getList();
    for (unsigned int i = 0; i < list->count(); i++) {
        BattleUnitBadState* st = list->getObjectAtIndex(i);
        ret += CommonUtils::IntToString(st->getBadStateID()) + sep;
        ret += CommonUtils::IntToString(st->getRestTurn()) + sep;
        ret += CommonUtils::IntToString(st->getDispIconTimer());
        ret += "$";
    }
    if (ret.empty()) {
        ret = " ";
    }
    return ret;
}
std::string BattleUnit::getUnitDropSuspendData()
{
    std::string result = "";
    std::string sep = "%";
    for (unsigned int i = 0; i < m_560->count(); i++) {
        BattleDropUnit* d = m_560->getObjectAtIndex(i);
        result += d->getUnitID() + sep;
        result += CommonUtils::IntToString(d->getLevel()) + sep;
        result += CommonUtils::FloatToString(d->getBonusPer(), -1) + sep;
        result += d->getBonusUnitID() + sep;
        result += CommonUtils::IntToString(d->getBonusLevel()) + sep;
        result += CommonUtils::IntToString(d->isBonus()) + sep;
        result += CommonUtils::IntToString(d->getUnitType()) + sep;
        result += CommonUtils::IntToString(d->getBonusUnitType()) + sep;
        result += d->getExtraSkill() + sep;
        result += "$";
    }
    if (result.empty()) {
        result = " ";
    }
    return result;
}
std::string BattleUnit::getAiFlgsSuspendData()
{
    const int* flags = m_7b0;
    std::string result = "";
    std::string sep = "%";
    for (unsigned int i = 0; i < 50; i++) {
        result += CommonUtils::IntToString(flags[i]) + sep;
    }
    return result;
}
void BattleUnit::loadAiFlgs(std::string s) {
    std::vector<std::string> list = CommonUtils::parseList(s, "%");
    for (size_t i = 0; list.size() > i; i++) {
        m_7b0[i] = CommonUtils::StrToInt(list[i]);
    }
}
std::string BattleUnit::getAiExecuteSuspendData()
{
    std::string r = "";
    std::string pct = "%";
    for (unsigned int i = 0; i < m_590->count(); i++) {
        BattleUnit::AIExecute* e = m_590->getObjectAtIndex(i);
        AIMst* m = e->m_18;
        r += m->getAiID() + pct;
        r += CommonUtils::IntToString(m->getPriority()) + pct;
        r += CommonUtils::IntToString(e->m_20) + pct;
        r += CommonUtils::IntToString(e->m_24) + pct;
        r += "$";
    }
    if (r.empty()) {
        r = " ";
    }
    return r;
}
void BattleUnit::loadAiExecute(std::string s)
{
    m_590->removeAllObjects();
    std::vector<std::string> entries = CommonUtils::parseList(s, "$");
    for (size_t i = 0; !(entries.size() <= i); ++i) {
        std::vector<std::string> sub = CommonUtils::parseList(entries[i], "%");
        std::string name = sub[0];
        int id = CommonUtils::StrToInt(sub[1]);
        AIMst* obj = (AIMst*)AIMstList::shared()->getObject(name, id);
        if (obj) {
            AIExecute* e = new AIExecute;
            e->autorelease();
            e->m_24 = 0;
            e->m_28 = 0;
            e->m_18 = obj;
            e->m_20 = CommonUtils::StrToInt(sub[2]);
            e->m_24 = CommonUtils::StrToInt(sub[3]);
            auto* arr = m_590;
            arr->addObject(e);
        }
    }
}
std::string BattleUnit::getAiEtcSuspendData()
{
    std::string r = "";
    std::string sep = "%";
    r += CommonUtils::IntToString(m_4f2) + sep;
    r += CommonUtils::IntToString(m_8bc) + sep;
    std::string id = "0";
    if (m_240) {
        id = m_240->getSkillID();
    }
    r += id + sep;
    r += CommonUtils::IntToString(m_1c0) + sep;
    r += CommonUtils::IntToString(m_3a0) + sep;
    return r;
}
void BattleUnit::loadAiEtc(std::string s)
{
    std::vector<std::string> parts = CommonUtils::parseList(s, "%");
    m_4f2 = CommonUtils::StrToInt(parts[0]) != 0;
    m_8bc = CommonUtils::StrToInt(parts[1]) != 0;
    {
        std::string name = parts[2];
        m_240 = nullptr;
        if (m_220 && m_220->getSkillID() == name) {
            m_240 = m_220;
        }
        if (m_228 && m_228->getSkillID() == name) {
            m_240 = m_228;
        }
        if (m_230 && m_230->getSkillID() == name) {
            m_240 = m_230;
        }
        if (m_248 && m_248->getSkillID() == name) {
            m_240 = m_248;
        }
        if (m_250 && m_250->getSkillID() == name) {
            m_240 = m_250;
        }
        if (m_258 && m_258->getSkillID() == name) {
            m_240 = m_258;
        }
    }
    if (parts.size() >= 4) {
        m_1c0 = CommonUtils::StrToInt(parts[3]);
    }
    if (parts.size() >= 5) {
        m_3a0 = CommonUtils::StrToInt(parts[4]);
    }
}
std::string BattleUnit::getAiDamageLogSuspendData()
{
    std::string sep = "$";
    std::string r = "";
    for (unsigned int i = 0; i < m_a58->count(); i++) {
        BattleUnit::AIDamageLog* l = m_a58->getObjectAtIndex(i);
        r += l->getSuspendCsv("%") + sep;
    }
    if (r.empty()) {
        r = " ";
    }
    return r;
}
std::string BattleUnit::AIDamageLog::getSuspendCsv(std::string sep) {
    std::string s = "";
    s += CommonUtils::IntToString(m_18) + sep;
    s += CommonUtils::LLToString(m_28) + sep;
    s += CommonUtils::LLToString(m_30) + sep;
    s += CommonUtils::LLToString(m_38) + sep;
    s += CommonUtils::LLToString(m_40) + sep;
    s += CommonUtils::LLToString(m_48) + sep;
    s += CommonUtils::LLToString(m_50) + sep;
    s += CommonUtils::LLToString(m_20) + sep;
    return s;
}
void BattleUnit::loadAiDamageLogSuspendData(std::string a0)
{
    std::string sep = "$";
    std::vector<std::string> lines = CommonUtils::parseList(a0, sep);
    for (size_t i = 0; lines.size() > i; ++i) {
        AIDamageLog* log = new AIDamageLog;
        log->autorelease();
        log->loadSuspendCsv(lines[i], "%");
        m_a58->addObject(log);
    }
}
void BattleUnit::AIDamageLog::loadSuspendCsv(std::string a, std::string b) {
    std::vector<std::string> v = CommonUtils::parseList(a, b);
    int i = 0;
    if (v.size() > (size_t)i) m_18 = CommonUtils::StrToInt(v[i++]);
    if (v.size() > (size_t)i) m_28 = CommonUtils::StrToLL(v[i++]);
    if (v.size() > (size_t)i) m_30 = CommonUtils::StrToLL(v[i++]);
    if (v.size() > (size_t)i) m_38 = CommonUtils::StrToLL(v[i++]);
    if (v.size() > (size_t)i) m_40 = CommonUtils::StrToLL(v[i++]);
    if (v.size() > (size_t)i) m_48 = CommonUtils::StrToLL(v[i++]);
    if (v.size() > (size_t)i) m_50 = CommonUtils::StrToLL(v[i++]);
    if (v.size() > (size_t)i) m_20 = CommonUtils::StrToLL(v[i++]);

}
std::string BattleUnit::getLogSuspendData() {
    std::string result = "";
    result += m_a68->getSuspendCsv(std::string("%")) + "$";
    result += m_a70->getSuspendCsv(std::string("%")) + "$";
    result += m_a78->getSuspendCsv(std::string("%")) + "$";
    return result;
}
std::string BattleUnit::DamageLog::getSuspendCsv(std::string sep)
{
    std::string ret = "";
    ret += CommonUtils::LLToString(m_18) + sep;
    ret += CommonUtils::LLToString(m_20) + sep;
    return ret;
}
std::string BattleUnit::CrystalLog::getSuspendCsv(std::string sep)
{
    std::string csv = "";
    csv += CommonUtils::IntToString(m_18) + sep;
    csv += CommonUtils::IntToString(m_1c) + sep;
    return csv;
}
std::string BattleUnit::SparkLog::getSuspendCsv(std::string sep) {
    std::string ret = "";
    ret += CommonUtils::IntToString(m_18) + sep;
    return ret;
}
static inline void loadSpark(BattleUnit::SparkLog* log, std::string data, std::string delim)
{
    std::vector<std::string> parts = CommonUtils::parseList(data, delim);
    if (parts.size() > 0)
        log->m_18 = CommonUtils::StrToInt(parts[0]);
}
void BattleUnit::loadLogSuspendData(std::string data)
{
    std::vector<std::string> lines = CommonUtils::parseList(data, "$");
    unsigned int i = 0;
    if (lines.size() > i) {
        m_a68->loadSuspendCsv(lines[i++], "%");
    }
    if (lines.size() > i) {
        m_a70->loadSuspendCsv(lines[i++], "%");
    }
    if (lines.size() > i) {
        loadSpark(m_a78, lines[i], "%");
    }
}
void BattleUnit::DamageLog::loadSuspendCsv(std::string csv, std::string sep) {
    std::vector<std::string> list = CommonUtils::parseList(csv, sep);
    unsigned int n = 0;
    if (list.size() > n)
        m_18 = CommonUtils::StrToLL(list[n++]);
    if (list.size() > n)
        m_20 = CommonUtils::StrToLL(list[n++]);
}
void BattleUnit::CrystalLog::loadSuspendCsv(std::string a, std::string b) {
  std::vector<std::string> v = CommonUtils::parseList(a, b);
  size_t idx = 0;
  if (v.size() != 0) {
    m_18 = CommonUtils::StrToInt(v[0]);
    idx = 1;
  }
  if (v.size() > idx) m_1c = CommonUtils::StrToInt(v[idx]);
}
std::string BattleUnit::getOverDriveSuspendData()
{
    std::string ret = "";
    std::string sep = "%";
    ret += CommonUtils::IntToString(m_999) + sep;
    ret += CommonUtils::IntToString(m_218) + sep;
    ret += CommonUtils::IntToString(m_99c) + sep;
    return ret;
}
void BattleUnit::loadOverDriveSuspendData(std::string s)
{
    std::vector<std::string> v = CommonUtils::parseList(s, "%");
    m_999 = CommonUtils::StrToInt(v[0]) != 0;
    m_218 = CommonUtils::StrToInt(v[1]);
    if (v.size() >= 3) m_99c = CommonUtils::StrToInt(v[2]);
}
std::string BattleUnit::getDropSuspendData()
{
    std::string ret = "";
    ret += CommonUtils::IntToString(m_518.get()) + "%";
    ret += CommonUtils::IntToString(m_524.get()) + "%";
    ret += CommonUtils::IntToString(m_53c.get()) + "%";
    ret += CommonUtils::IntToString(m_548.get()) + "%";
    ret += "$";
    for (unsigned int i = 0; i < m_570->count(); i++) {
        BattleUnitDropMaterial* mat = m_570->getObjectAtIndex(i);
        ret += CommonUtils::IntToString(mat->getDropRest()) + "%";
    }
    if (ret.empty())
        ret.assign(" ");
    return ret;
}
void BattleUnit::loadDropSuspendData(std::string s)
{
    std::vector<std::string> groups = CommonUtils::parseList(s, "$");
    {
        std::vector<std::string> parts = CommonUtils::parseList(groups[0], "%");
        m_518 = SafeInt(CommonUtils::StrToInt(parts[0]));
        m_524 = SafeInt(CommonUtils::StrToInt(parts[1]));
        m_53c = SafeInt(CommonUtils::StrToInt(parts[2]));
        m_548 = SafeInt(CommonUtils::StrToInt(parts[3]));
    }
    if (groups.size() >= 2) {
        std::vector<std::string> parts2 = CommonUtils::parseList(groups[1], "%");
        for (unsigned int i = 0; i < parts2.size() && i < m_570->count(); i++) {
            BattleUnitDropMaterial* d = m_570->getObjectAtIndex(i);
            d->setDropRest(CommonUtils::StrToInt(parts2[i]));
        }
    }
}
std::string BattleUnit::getPassiveLimitSuspendData()
{
    std::string result = "";
    std::string sep = "%";
    for (unsigned int i = 0; i < m_988->count(); i++) {
        BattleUnit::PassiveLimitData* p = m_988->getObjectAtIndex(i);
        result = GameUtils::appendSuspendCsv(result, p->getPassiveID(), sep);
        result = GameUtils::appendSuspendCsv(result, p->getBuffID(), sep);
        result = GameUtils::appendSuspendCsv(result, p->getCount(), sep);
        result = GameUtils::appendSuspendCsv(result, p->getEnable(), sep);
        result = GameUtils::appendSuspendCsv(result, p->getLastParam(), sep);
        result = GameUtils::appendSuspendCsv(result, p->getNextTurn(), sep);
        result = GameUtils::appendSuspendCsv(result, p->getPassiveIndex(), sep);
        result = GameUtils::appendSuspendCsv(result, "$", std::string());
    }
    if (result.empty()) {
        result = " ";
    }
    return result;
}
void BattleUnit::loadPassiveLimitSuspendData(std::string s) {
  m_988->removeAllObjects();
  std::vector<std::string> rows = CommonUtils::parseList(s, "$");
  for (size_t i = 0; rows.size() > i; i++) {
    BattleUnit::PassiveLimitData* d = new BattleUnit::PassiveLimitData;
    memset(&d->m_1c, 0, 28);
    std::vector<std::string> f = CommonUtils::parseList(rows[i], "%");
    d->setPassiveID(CommonUtils::StrToInt(f[0]));
    d->setBuffID(CommonUtils::StrToInt(f[1]));
    d->setCount(CommonUtils::StrToInt(f[2]));
    d->setEnable(CommonUtils::StrToInt(f[3]));
    d->setLastParam(CommonUtils::StrToInt(f[4]));
    d->setNextTurn(CommonUtils::StrToInt(f[5]));
    d->setPassiveIndex(CommonUtils::StrToInt(f[6]));
    m_988->addObject(d);
  }
}
void BattleUnit::clearUnitDropList() {
    m_560->removeAllObjects();
}
void BattleUnit::loadUnitDrop(std::string unitID, int level, float per, std::string bonusUnitID, int bonusLevel, int bonusFlg, int unitType, int bonusUnitType, std::string extraSkill) {
    BattleDropUnit* drop = new BattleDropUnit();
    drop->setUnitID(unitID);
    drop->setLevel(level);
    drop->setPer(per);
    drop->setBonusUnitID(bonusUnitID);
    drop->setBonusLevel(bonusLevel);
    drop->setBonusFlg(bonusFlg != 0);
    drop->setUnitType(unitType);
    drop->setBonusUnitType(bonusUnitType);
    drop->setExtraSkill(extraSkill);
    cocos2d::CCMutableArray<BattleDropUnit*>* list = m_560;
    list->addObject(drop);
}
void BattleUnit::clearBuffList() { m_1e8->clear(); }
void BattleUnit::clearRaidBuffList() { m_1f0->clear(); }
void BattleUnit::loadBuff(int a, int b, int c, std::string s, int d, bool e) {
    m_1e8->load(a, b, c, s, d, e);
}
void BattleUnit::clearBadStateList() { m_1f8->clear(); }
void BattleUnit::loadBadState(int a0, int a1) { m_1f8->load(a0, a1); }
bool BattleUnit::isBattleStart() { return m_198 >= 0; }
void BattleUnit::setSkillDamageFlg(bool a0) { m_354 = a0; }
long long BattleUnit::getBaseHp() { return m_488 - m_658; }
long long BattleUnit::getBaseAtk() { return m_490 - m_658; }
long long BattleUnit::getBaseDef() { return m_498 - m_658; }
long long BattleUnit::getBaseHeal() { return m_4a0 - m_658; }
float BattleUnit::getSparkDamageUpPer() {
    float s = m_4f8->getSparkDamageUpPer();
    float t = 0;
    s += t;
    s += m_1e8->getSparkDamageUpPer();
    s += m_4f8->getSparkUpPerByHpCondition(0);
    return s;
}
float BattleUnit::getSparkDamageDecPer() {
    float x = 0.0f;
    if (m_1e8) {
        float p = m_1e8->getParams(0x9c, 0);
        x += p;
    }
    return x;
}
float BattleUnit::getSparkCriticalDamageUpPer() {
    return m_4f8->getSparkCritiCalUpPer() + 0.0f;
}
int BattleUnit::getActionCount() { return m_1d8; }
int BattleUnit::getReActionCount() { return m_1e0; }
int BattleUnit::getPartyElementNum() {
    if (m_198 >= 0)
        return getMyParty()->getElementNum();
    return m_930;
}
void BattleUnit::setPartyElementNum(int a0) { m_930 = a0; }
std::string BattleUnit::getAtkStartVoiceFile() { return ""; }
std::string BattleUnit::getAtkVoiceFile() { return ""; }
std::string BattleUnit::getDamageVoiceFile() {
    return "";
}
std::string BattleUnit::getBbCutinVoiceFile() { return ""; }
std::string BattleUnit::getBbVoiceFile() { return ""; }
bool BattleUnit::isElement(int element, bool sub)
{
    if (getElement() == element)
        return true;
    if (sub) {
        if (m_1e8->isSubElement(element))
            return true;
        if (m_4f8->isSubElement(element))
            return true;
        if (m_4e8->isSubElement(element))
            return true;
    }
    return false;
}
int BattleUnit::getElementBit(bool b)
{
    int r = 0;
    for (int i = 1; i != 7; i++) {
        if (getElement() == i) {
            r += 1 << (i - 1);
        } else if (b && (m_1e8->isSubElement(i) || m_4f8->isSubElement(i) || m_4e8->isSubElement(i))) {
            r += 1 << (i - 1);
        }
    }
    return r;
}
void BattleUnit::statusCheckUp() { m_7a8->reset(this); }
void BattleUnit::setInsensitiveFlg(bool a0) { m_6b5 = a0; }
bool BattleUnit::getInsensitiveFlg() { return m_6b5; }
bool BattleUnit::getDeathAnimOff() { return m_acc; }
void* BattleUnit::getRecoverTargetSkill() {
    BattleUnitSkill* s = m_220;
    if (isHaveExtraSkill() && isUseSkill()) s = m_228;
    return s;
}
cocos2d::CCRect BattleUnit::getEffectDispRect()
{
    cocos2d::CCSize size = m_188 ? m_188->getSize(1) : cocos2d::CCSize(0.0f, 0.0f);
    return cocos2d::CCRect(m_1a0 + size.width * -0.5f, m_1a4 - size.height, size.width, size.height);
}
void BattleUnit::setTouchNaviAnime(SuperAnimEx* a0) { m_878 = a0; }
SuperAnimEx* BattleUnit::getTouchNaviAnime() { return m_878; }
void BattleUnit::createTouchNaviAnime(int id, float x, float y, int z)
{
    if (!m_878)
        m_878 = (SuperAnimEx*)SuperAnimList::shared()->addAnime(id, CommonUtils::getLocalPath("TouchFinger.sam"), x, y, 0, z + 10000);
    m_878->setPosition(x, y);
}
void* BattleUnit::getMultitouchBreakNaviAnim(int n) {
  if (n <= 29) return m_888;
  if (n <= 64) return m_890;
  if (n <= 99) return m_898;
  return m_8a0;
}
void BattleUnit::createMultitouchBreakNaviAnim(int a, float x, float y, int b) {
    if (!m_888) {
        std::string p1 = "MultiBattleTouchRush.sam";
        std::string p2 = "MultiBattleTouchRush1Add.sam";
        m_888 = (SuperAnimEx*)SuperAnimList::shared()->addAnime(a, CommonUtils::getLocalPath(p1), x, y, 0, b, CommonUtils::getLocalPath(p2));
    }
    if (!m_890) {
        std::string p1 = "MultiBattleTouchRush.sam";
        std::string p2 = "MultiBattleTouchRush2Add.sam";
        m_890 = (SuperAnimEx*)SuperAnimList::shared()->addAnime(a, CommonUtils::getLocalPath(p1), x, y, 0, b, CommonUtils::getLocalPath(p2));
    }
    if (!m_898) {
        std::string p1 = "MultiBattleTouchRush.sam";
        std::string p2 = "MultiBattleTouchRush3Add.sam";
        m_898 = (SuperAnimEx*)SuperAnimList::shared()->addAnime(a, CommonUtils::getLocalPath(p1), x, y, 0, b, CommonUtils::getLocalPath(p2));
    }
    if (!m_8a0) {
        std::string p1 = "MultiBattleTouchRush.sam";
        std::string p2 = "MultiBattleTouchRush4Add.sam";
        m_8a0 = (SuperAnimEx*)SuperAnimList::shared()->addAnime(a, CommonUtils::getLocalPath(p1), x, y, 0, b, CommonUtils::getLocalPath(p2));
    }
    m_888->setPosition(x, y);
    m_890->setPosition(x, y);
    m_898->setPosition(x, y);
    m_8a0->setPosition(x, y);
}
void BattleUnit::multitouchBreakNaviAnimOff() {
    if (m_888) m_888->setVisible(false);
    if (m_890) m_890->setVisible(false);
    if (m_898) m_898->setVisible(false);
    if (m_8a0) m_8a0->setVisible(false);
}
void BattleUnit::multitouchBreakImgVisible(bool a0) {  }
void BattleUnit::createMultitouchBreakImg(int a0, float a1, float a2, int a3) {  }
void BattleUnit::multitouchBreakImgUpdate() {  }
void BattleUnit::raidBossEscape() {
    cocos2d::CCMoveBy* a = cocos2d::CCMoveBy::create(2.0f, cocos2d::CCPoint(-240.0f, 0.0f));
    cocos2d::CCFiniteTimeAction* s = cocos2d::CCSequence::create(a, NULL);
    m_188->runEdgeAction(s);
    if (m_398) {
        cocos2d::CCMoveBy* b = cocos2d::CCMoveBy::create(2.0f, cocos2d::CCPoint(-240.0f, 0.0f));
        cocos2d::CCFiniteTimeAction* t = cocos2d::CCSequence::create(b, NULL);
        m_398->runEdgeAction(t);
    }
    m_1f8->clear();
    m_1e8->clear();
    m_1f0->clear();
    m_1f0->clear();
    updateStateIcon();
}
void BattleUnit::enemyEscape() {
    cocos2d::CCCallFunc* cf = cocos2d::CCCallFunc::create((cocos2d::CCObject*)this, (void (cocos2d::CCObject::*)())&BattleUnit::endEnemyEscape);
    cocos2d::CCMoveBy* mv;
    {
        cocos2d::CCPoint pt(-240.0f, 0.0f);
        mv = cocos2d::CCMoveBy::create(2.0f, pt);
    }
    cocos2d::CCSequence* seq = (cocos2d::CCSequence*)cocos2d::CCSequence::create((cocos2d::CCFiniteTimeAction*)mv, (cocos2d::CCFiniteTimeAction*)cf, (cocos2d::CCFiniteTimeAction*)0);
    m_188->runEdgeAction((cocos2d::CCAction*)seq);
    if ((unsigned)(m_198 - 9) >= 2u && !m_408) m_198 = 10;
}
void BattleUnit::endEnemyEscape() {
    if (m_198 != 9 && !m_408) {
        m_198 = 9;
        initDead();
    }
}
std::string BattleUnit::getRaidBossID() { return m_360; }
std::string BattleUnit::getRaidBossMonsterID() { return m_378; }
bool BattleUnit::isRaidBossBodyMain() { return m_391; }
void* BattleUnit::getStatusCheck() { return m_7a8; }
void BattleUnit::setDebuffResist(std::string a0) { m_8c8 = a0; }
void BattleUnit::setDamageResist(std::string a0) { m_8e0 = a0; }
cocos2d::CCRect BattleUnit::getTargetTouchRect() {
    return m_3a8;
}
cocos2d::CCRect& BattleUnit::setTargetTouchRect(cocos2d::CCRect r) {
    return *reinterpret_cast<cocos2d::CCRect*>(&m_3a8) = r;
}
void BattleUnit::updateTargetTouchRect()
{
    *reinterpret_cast<cocos2d::CCRect*>(&m_3a8) = getDefaultTargetTouchRect();
}
CCRect BattleUnit::getDefaultTargetTouchRect() {
    CCSize size(48.0f, 48.0f);
    if (m_188) {
        CCSize s = m_188->getSize(1);
        size = s;
    }
    float w = (float)CommonUtils::calcPercent(size.width, 70.0);
    float h = (float)CommonUtils::calcPercent(size.height, 70.0);
    if (w < 48.0f) w = 48.0f;
    if (h < 48.0f) h = 48.0f;
    CCSize hs(w, h);
    float x = m_1a8 - hs.width * 0.5f;
    float y = (m_1ac - size.height * 0.5f) - hs.height * 0.5f;
    return CCRect(x, y, w, h);
}
cocos2d::CCPoint BattleUnit::getTargetCursorDispPos() {
    int ix = (int)(m_3a8.origin.x + m_3a8.size.width * 0.5f);
    int iy = (int)(m_3a8.origin.y + m_3a8.size.height * 0.5f);
    cocos2d::CCPoint b = getTargetCursorDispOffset();
    return cocos2d::CCPoint(b.x + ix, b.y + iy);
}
void BattleUnit::setBadStateList(int a) { setBadStateList(a, 3, 0); }
void BattleUnit::setBadStateList(int a1, int a2, int a3)
{
    if (static_cast<unsigned int>(a1 - 1) <= 5)
        m_1f8->set(a1, 0, a2);
    if (!m_af8)
        return;
    if (!m_4f8)
        return;
    auto* list = static_cast<cocos2d::CCMutableArray<BattlePassiveParam*>*>(m_4f8->getList(0x6c));
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int id = p->getPassiveIndex();
        std::string s0 = p->getStrParam(0);
        std::string s1 = p->getStrParam(1);
        float f2 = p->getParam(2);
        float f3 = p->getParam(3);
        std::string s4 = p->getStrParam(4);
        setPassiveLimitBuff(0x6c, id, (int)f2, (int)f3, s0, s1, s4);
        m_af8 = false;
    }
}
bool BattleUnit::multiEnemyBadStateTime(int a0) { return 0; }
void BattleUnit::setMultiRecvStatus(int a0, bool a1) {  }
void BattleUnit::setMultiEnemyStatus(int a0, int a1) {  }
void BattleUnit::setMultiEffectAnim(int n) {
    if (n >= 1 && n <= 6) m_1f8->setEffectAnim(n, 0);
}
bool BattleUnit::isMultiEnemyStatusTimeRenewalCheck(int a0, int a1) { return 1; }
bool BattleUnit::isSubEnemyStatusEffectCheck(int a, int b) {
  if (getType() == 1) return false;
  BattleUnitBadState* s = m_1f8->get(a);
  if (s && s->getMultiEnemyLastTime() >= b) return false;
  return true;
}
void BattleUnit::initDropCntUpPer() { m_8f8 = 0; }
float BattleUnit::getDropCntUpPer()
{
    if (BattleState::shared()->isRaidBossBattle() || m_392 || m_393)
        return m_8f8;
    return 0.0f;
}
bool BattleUnit::isGuestFriend() { return !m_900.empty() && m_334; }
void BattleUnit::setGuestID(std::string a0) { m_900 = a0; }
void BattleUnit::setGuestLeaderSkillID(std::string a0) { m_918 = a0; }
std::string BattleUnit::getGuestLeaderSkillID() { return m_918; }
bool BattleUnit::judgePassiveBuff(long long a, long long b, BattleUnit::PassiveLimitData* d) {
    long long v = a;
    if (d)
        v -= d->getLastParam();
    return v >= b;
}
void BattleUnit::setPassiveLimitDataEnalabel(int id, int index) {
    for (unsigned int i = 0; i < m_988->count(); i++) {
        BattleUnit::PassiveLimitData* p = m_988->getObjectAtIndex(i);
        if (p->getPassiveID() == id && p->getPassiveIndex() == index)
            p->setEnable(1);
    }
}
void BattleUnit::multitPassiveLimitDataSet(BattleUnit::PassiveLimitData* a0) {  }
std::string BattleUnit::getExtraPassiveSkillID() { return m_938; }
std::string BattleUnit::getExtraPassiveSkillID2() { return m_950; }
void BattleUnit::setFormationParam(std::string a0) { m_968 = a0; }
int BattleUnit::getOverDriveUpAtk() { return 0; }
int BattleUnit::getOverDriveUpDef() { return 0; }
int BattleUnit::getOverDriveUpHeal() { return 0; }
int BattleUnit::getOverDriveIncCost() { return 0; }
cocos2d::CCPoint BattleUnit::getTargetCursorDispOffset() {
    return cocos2d::CCPoint(0.0f, 0.0f);
}
void BattleUnit::incAIDamageLog(int id, long long v)
{
    if (m_7b0[35]) incAIDamageLog(0x23, id, v);
    if (m_7b0[36]) incAIDamageLog(0x24, id, v);
    if (m_7b0[37]) incAIDamageLog(0x25, id, v);
    if (m_7b0[38]) incAIDamageLog(0x26, id, v);
    if (m_7b0[39]) incAIDamageLog(0x27, id, v);
}
void BattleUnit::incAIDamageLog(int flgId, int kind, long long val)
{
    BattleUnit::AIDamageLog* log = nullptr;
    for (unsigned int i = 0; i < m_a58->count(); i++) {
        BattleUnit::AIDamageLog* l = m_a58->getObjectAtIndex(i);
        if (l->getFlgID() == flgId) {
            log = l;
            break;
        }
    }
    if (!log) {
        log = new BattleUnit::AIDamageLog;
        memset(&log->m_20, 0, 0x38);
        log->autorelease();
        log->setFlgID(flgId);
        m_a58->addObject(log);
    }
    switch (kind) {
    case -1:
        log->m_20 += val;
        break;
    case 1:
        log->m_28 += val;
        break;
    case 2:
        log->m_30 += val;
        break;
    case 3:
        log->m_38 += val;
        break;
    case 4:
        log->m_40 += val;
        break;
    case 5:
        log->m_48 += val;
        break;
    case 6:
        log->m_50 += val;
        break;
    default:
        break;
    }
}
void BattleUnit::incAISparkCntUp(int n) {
    if (m_7b0[45] != -1) m_7b0[45] += n;
    if (m_7b0[46] != -1) m_7b0[46] += n;
    if (m_7b0[47] != -1) m_7b0[47] += n;
    if (m_7b0[48] != -1) m_7b0[48] += n;
    if (m_7b0[49] != -1) m_7b0[49] += n;
}
bool BattleUnit::getArenaDeadFlg() { return m_b40; }
void BattleUnit::setArenaDeadFlg(bool a0) { m_b40 = a0; }
void BattleUnit::initRecoverHp() {
    cocos2d::CCMutableArray<BattlePassiveParam*>* l = m_4f8->getList(0x48);
    unsigned i = 0;
    while (i < (unsigned)l->count()) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (p && p->getIntParam(0)) { turnRecoverHp(0); return; }
        i++;
    }
}
void BattleUnit::initRecoverSkillGage() {
    cocos2d::CCMutableArray<BattlePassiveParam*>* l = m_4f8->getList(0x48);
    unsigned i = 0;
    while (i < (unsigned)l->count()) {
        BattlePassiveParam* p = l->getObjectAtIndex(i);
        if (p && p->getIntParam(1)) { turnRecoverSkillGage(); return; }
        i++;
    }
}
int BattleUnit::setSharingBossBuff(int a1, int a2, int a3, std::string s, int a4, int a5, bool b6, int a7, bool b8) {
    void* r = m_1e8->setMain(a1, a2, a3, s, a4, a5, b6, true, a7, true, true, b8);
    return r != nullptr;
}
int BattleUnit::setSharingBossStatus(int a1, int a2, int a3)
{
    int r = 1;
    if (static_cast<unsigned int>(a1 - 1) > 5 || !m_1f8->set(a1, a3, a2, true))
        r = 0;
    return r;
}
void BattleUnit::incActDamageLog(long long v) { m_a68->m_18 += v; }
void BattleUnit::incDefDamageLog(long long v) { m_a68->m_20 += v; }
long long BattleUnit::getActDamageLog() { return m_a68->getActDamageLog(); }
long long BattleUnit::getDefDamageLog() { return m_a68->getDefDamageLog(); }
void BattleUnit::incHeartCrystalLog(int n) {
    m_a70->m_1c += n;
}
void BattleUnit::getHeartCrystalLog() { m_a70->getHeartCrystalLog(); }
void BattleUnit::incBattleCrystalLog(int n) {
    m_a70->m_18 += n;
}
void BattleUnit::getBattleCrystalLog() { m_a70->getBattleCrystalLog(); }
void BattleUnit::incSparkLog(int n) { m_a78->m_18 += n; }
void BattleUnit::getSparkLog() { m_a78->getSparkLog(); }
void BattleUnit::setEventZorderPosY(int a0) { m_a84 = a0; }
void BattleUnit::FeElementRelease(int e)
{
    if (getElement() == e) {
        memset(&m_ad0, 0, 16);
        updateFeBonusAnim();
    }
    if (e <= 6)
        (&m_ad0[3])[e] = 0;
}
void BattleUnit::setFeBonusOD(int a0) { m_ad0[3] = a0; }
void BattleUnit::setFeBonusStatusPer(int a, int b, int c) {
    m_ad0[0] = a;
    m_ad0[1] = b;
    m_ad0[2] = c;
}
void BattleUnit::setFeBonusElementGuard(int n, int v) {
    if (n > 6) return;
    (&m_ad0[3])[n] = v;
}
bool BattleUnit::isFeBonusStatus() { return m_ad0[0] != 0; }
bool BattleUnit::getFeBonusElementGuard(int n) {
    if (n <= 6) return (&m_ad0[3])[n] != 0;
    return false;
}
void BattleUnit::setDropCrystalState(int a0) { m_15c = a0; }
void BattleUnit::setCriticalResistState(int a0) { m_160 = a0; }
void BattleUnit::setWeakResistState(int a0) { m_164 = a0; }
void BattleUnit::setHitInc() { m_168 += 1; }
int BattleUnit::getHitCnt() { return m_168; }
void BattleUnit::setSparkInc() { m_170 += 1; }
int BattleUnit::getSparkCnt() { return m_170; }
void BattleUnit::setDamageInc(long long a0) { m_178 += a0; }
long long BattleUnit::getDamageCnt() { return m_178; }
void BattleUnit::initMultiTurn() {  }
void BattleUnit::initMultiParamWait() {  }
void BattleUnit::endMultiTurn() {  }
void BattleUnit::multiFixedPlay() {  }
void BattleUnit::overDriveNormalcyCheck() {  }
void BattleUnit::overDriveSetTime(int a0) { getType(); }
void BattleUnit::overDriveBuffDel() {
    if (getType() == 1)
        m_1e8->removeObject(0x7d0, 0);
}
int BattleUnit::getMultiBehaviorCount() { return m_afc; }
void BattleUnit::setMultiBehaviorCount(int a0) { m_afc = a0; }
void BattleUnit::incMultiBehaviorCount() { m_afc += 1; }
int BattleUnit::getMultiRandomSeed() { return m_b08; }
void BattleUnit::setMultiRandomSeed(int a0) { m_b08 = a0; }
bool BattleUnit::isMultiStateMyUnitEndCheck() {
    return (unsigned int)(m_198 - 13) < 2u;
}
bool BattleUnit::isMultiStateMyUnitWaitCheck() { return m_198 == 14; }
void BattleUnit::setMultiWaitTime() {  }
bool BattleUnit::getPassiveMultiWaitTimeReduction() { return 0; }
bool BattleUnit::isMultiStateWait() {
    switch (m_198) {
    case 1:
    case 9:
        return true;
    default:
        return false;
    }
}
double BattleUnit::getMultiWait() { return m_b10; }
void BattleUnit::setMultiWait(double a0) {  }
void BattleUnit::incMultiWait() {  }
int BattleUnit::getMultiWaitPer() {
    int a = (int)m_b10;
    if (a == 0) return 0;
    if (m_b18 == 0) return 0;
    int r = (a * 100 + 100) / m_b18;
    return r < 100 ? r : 100;
}
int BattleUnit::getMultiBreakTouchCount() { return m_b34; }
void BattleUnit::incMultiBreakTouchCount(int a0) { m_b34 += a0; }
float BattleUnit::getMultiBreakTouchPer() { return 0.0f; }
bool BattleUnit::isMultiUbbPlayTurn() { return m_b5c; }
void BattleUnit::setMultiUbbPlayTurn(bool a0) { m_b5c = a0; }
bool BattleUnit::isMultiSkillCutinOneOff() { return m_b5d; }
void BattleUnit::setMultiSkillCutinOneOff(bool a0) { m_b5d = a0; }
void BattleUnit::setMultiBreakTouchCount(int a0) { m_b34 = a0; }
bool BattleUnit::isMultiResultFlg() { return m_b3c != 0; }
void BattleUnit::setMultiResultFlg(bool b) {
    m_b3c = b;
}
void BattleUnit::multitTargetListReservationReg(std::string a0, bool a1) {  }
void BattleUnit::multitEnemyActionPlay(int a0, AIMst* a1, std::string a2) {  }
void BattleUnit::multitIsInputEnemyEnd()
{
    if (m_198 != 12 || m_408)
        return;
    EdgeAnime* anime = m_188;
    m_198 = 7;
    if (!anime)
        return;
    anime->setActiveCgs(1);
    if (m_198 == 8)
        initErase();
    if (m_198 == 9)
        initDead();
}
void BattleUnit::multiActionEnd()
{
    if (m_1c8) {
        for (unsigned int i = 0; i < m_1c8->count(); i++) {
            BattleUnit* u = m_1c8->getObjectAtIndex(i);
            if (u) {
                u->multiActionEndTarget();
            }
        }
    }
}
void BattleUnit::multiActionEndTarget() {
    if (m_5cc) {
        int recover = (int)CommonUtils::calcPercent(getTotalMaxHp(false, true), m_5d8);
        if (recover >= 1) {
            float px = m_1a0;
            float py = m_1a4;
            float off = 0.0f;
            if (m_188)
                { float h = m_188->getSize(1).height; off = h * 0.5f; }
            py = py - off;
            DamageList::shared()->setRecover(6, this, this, px, py, DamageParam::create(recover), 0);
            m_5d0 = recover;
        }
        m_1e8->multiSendClearBuffPool(12);
        m_1e8->multiSendClearBuffPool(0x5b);
        m_5cc = false;
    }
    m_5d4 = false;
}
void BattleUnit::multiRecoverChangeUnit() { changeState(1); }
bool BattleUnit::isFieldBuff(int a0) { return 0; }
int BattleUnit::multiFieldDamageCut(int a0) { return a0; }
void BattleUnit::multitBadStateClear(int a0, BattleUnit* a1) {  }
void BattleUnit::multitBuffSetup(bool a0) {  }
void BattleUnit::multitOverDriveBufferCheck(bool a0, bool a1) {  }
bool BattleUnit::isMultiBreakMode() { return 0; }
void BattleUnit::multiBreakEffectPlay(int a0) {  }
bool BattleUnit::isMonsterActiveBreak(int a0) { return 0; }
bool BattleUnit::getMonsterActiveBreakParam(int a0) { return 0; }
void BattleUnit::getMonsterActiveBreakReset()
{
    if (getType() == 1)
        return;
    if (FUNC_FIELD_AI && getType() == 3)
        return;
    static_cast<MonsterUnit*>(this)->getEnemyType();
}
void BattleUnit::multiBreakInitPassive(std::string a0, int a1) {  }
void BattleUnit::nonUserTargetDel(BattleUnit* t)
{
    if (t == nullptr)
        return;
    if (m_1c8 == nullptr)
        return;
    if (m_1c8->count() == 0)
        return;
    m_1c8->removeObject(t);
}
void BattleUnit::damageAndTargetListDel()
{
    if ((m_198 == 14 || m_198 == 1) && !m_408) {
        long long cur = m_7a0;
        long long base = m_658;
        long long maxHp = getTotalMaxHp(false, true);
        long long left;
        if (m_1e8->exist(0x2919)) {
            left = maxHp;
        } else {
            left = cur - base;
            if (left > maxHp) {
                m_7a0 = maxHp + m_658;
                BattleManager* bm = BattleState::shared()->getBattleManager();
                if (bm && !bm->isExitBattle())
                    updateHp();
                left = maxHp;
            }
        }
        if (left <= 0)
            DamageList::shared()->delDamageUserUnidDis(getUserUnitDisID());
    }
}
bool BattleUnit::isMultiBreakVibeFlag() { return m_b41; }
void BattleUnit::multiBreakVibeSet(int a, int b, int c) {
    m_b48 = b;
    m_b4c = 0;
    m_b50 = (int)m_1a0;
    m_b54 = (int)m_1a4;
    m_b44 = a;
    m_b41 = true;
    m_b58 = c;
}
void BattleUnit::multiBreakVibePlay() {  }
bool BattleUnit::isMultiEnemyErasePlay() {
    if (getType() == 1) return true;
    if (FUNC_FIELD_AI && getType() == 3) return true;
    int t = ((int (*)(BattleUnit*))((*(void***)this)[193]))(this);
    if (t == 1) return m_b5e != 0;
    return true;
}
void BattleUnit::setMultiEnemyErasePlay(bool a0) {  }
int BattleUnit::getMultiAnimIDBack() { return m_b38; }
void BattleUnit::updateUnitStatus() {  }
std::string BattleUnit::getUnitID() { return m_aa8; }
static inline BattleUnit::PassiveLimitData* findLimit(BattleUnit* self, int id, int idx)
{
    for (unsigned int j = 0; j < self->m_988->count(); j++) {
        BattleUnit::PassiveLimitData* d = self->m_988->getObjectAtIndex(j);
        if (d->getPassiveID() == id && d->getPassiveIndex() == idx)
            return d;
    }
    return nullptr;
}
void BattleUnit::onGiveDamge(long long)
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list =
        (cocos2d::CCMutableArray<BattlePassiveParam*>*)m_4f8->getListSpExs();
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* sp = list->getObjectAtIndex(i);
        int procId = sp->getProcID();
        int idx = sp->getPassiveIndex();
        std::string sA = "";
        std::string sB = "";
        std::string sC = "";
        bool cond = false;
        int r5c = 0;
        int r58 = 0;
        BattleUnit::PassiveLimitData* lim = nullptr;
        long long act = 0;
        int r54 = 0;
        switch (procId) {
        case 0x50: {
            sA = sp->getStrParam(0);
            sC = sp->getStrParam(1);
            float v8 = sp->getParam(2);
            float v9 = sp->getParam(3);
            sB = sp->getStrParam(4);
            lim = findLimit(this, 0x50, idx);
            r5c = (int)v8;
            long long n = (long long)v9;
            act = (long long)m_a68->getActDamageLog();
            long long cur = act;
            if (lim)
                cur = act - (long long)lim->getLastParam();
            cond = cur >= n;
            r58 = 0;
            r54 = m_400->getTurnCnt() + 2;
            break;
        }
        case 0x51: {
            float v8 = sp->getParam(0);
            int w25 = (int)sp->getParam(1);
            float v9 = sp->getParam(2);
            lim = findLimit(this, 0x51, idx);
            int w26 = (int)v8;
            long long n = (long long)v9;
            act = (long long)m_a68->getActDamageLog();
            long long cur = act;
            if (lim)
                cur = act - (long long)lim->getLastParam();
            cond = cur >= n;
            r58 = getRecoverSkillGage(w25) + w26;
            r5c = 0;
            r54 = m_400->getTurnCnt() + 2;
            break;
        }
        default:
            break;
        }
        long long cur7a0 = m_7a0;
        long long m658 = m_658;
        long long maxHp = getTotalMaxHp(false, true);
        long long delta;
        if (m_1e8->exist(0x2919)) {
            delta = maxHp;
        } else {
            delta = cur7a0 - m658;
            if (delta > maxHp) {
                m_7a0 = maxHp + m_658;
                BattleManager* bm = BattleState::shared()->getBattleManager();
                if (bm && !bm->isExitBattle())
                    updateHp();
                delta = maxHp;
            }
        }
        if (cond && delta > 0)
            setPassiveCondLimitBuff(lim, procId, idx, r5c, act, sA, sC, sB, r58, r54);
    }
}
void BattleUnit::onReceiveDamge(long long)
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = (cocos2d::CCMutableArray<BattlePassiveParam*>*)m_4f8->getListSpExs();
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int procId = p->getProcID();
        int idx = p->getPassiveIndex();
        std::string sa = "";
        std::string sc = "";
        std::string sb = "";
        int w20 = 0;
        int sp58 = 0;
        int sp5c = 0;
        BattleUnit::PassiveLimitData* lim = nullptr;
        long long dl = 0;
        int sp54 = 0;
        switch (procId) {
        case 0x4e: {
            sa = p->getStrParam(0);
            sb = p->getStrParam(1);
            float f0 = p->getParam(2);
            w20 = (int)p->getParam(3);
            sc = p->getStrParam(4);
            for (unsigned int j = 0; j < m_988->count(); j++) {
                BattleUnit::PassiveLimitData* e = m_988->getObjectAtIndex(j);
                if (e->getPassiveID() == 0x4e && e->getPassiveIndex() == idx) { lim = e; break; }
            }
            sp5c = (int)f0;
            dl = m_a68->getDefDamageLog();
            long long thr = w20;
            long long d = dl;
            if (lim) d -= (long long)lim->getLastParam();
            sp58 = 0;
            w20 = d >= thr;
            sp54 = m_400->getTurnCnt() + 2;
            break;
        }
        case 0x4f: {
            float f0 = p->getParam(0);
            int w25 = (int)p->getParam(1);
            w20 = (int)p->getParam(2);
            for (unsigned int j = 0; j < m_988->count(); j++) {
                BattleUnit::PassiveLimitData* e = m_988->getObjectAtIndex(j);
                if (e->getPassiveID() == 0x4f && e->getPassiveIndex() == idx) { lim = e; break; }
            }
            int w26 = (int)f0;
            dl = m_a68->getDefDamageLog();
            long long thr = w20;
            long long d = dl;
            if (lim) d -= (long long)lim->getLastParam();
            w20 = d >= thr;
            sp58 = getRecoverSkillGage(w25) + w26;
            sp5c = 0;
            sp54 = m_400->getTurnCnt() + 2;
            break;
        }
        default:
            sp54 = 0;
            break;
        }
        long long cur = m_7a0;
        long long base = m_658;
        long long maxHp = getTotalMaxHp(false, true);
        long long diff = maxHp;
        if (!m_1e8->exist(0x2919)) {
            diff = cur - base;
            if (diff > maxHp) {
                m_7a0 = maxHp + m_658;
                BattleManager* bm = BattleState::shared()->getBattleManager();
                if (bm && !bm->isExitBattle()) updateHp();
                diff = maxHp;
            }
        }
        if (w20 & (diff > 0)) {
            setPassiveCondLimitBuff(lim, procId, idx, sp5c, dl, sa, sb, sc, sp58, sp54);
        }
    }
}
static inline float edgeHeight(EdgeAnime* e)
{
    float h = 0.0f;
    if (e) {
        h = e->getSize(1).height;
    }
    return h;
}
void BattleUnit::onSpark()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* spexs = (cocos2d::CCMutableArray<BattlePassiveParam*>*)m_4f8->getListSpExs();
    for (unsigned int i = 0; i < spexs->count(); i++) {
        BattlePassiveParam* p = spexs->getObjectAtIndex(i);
        int procID = p->getProcID();
        int idx = p->getPassiveIndex();
        std::string sa = "";
        std::string sc = "";
        std::string sb = "";
        int w20 = 0;
        int spark = 0;
        int a9 = 0;
        int a4 = 0;
        int turnv = 0;
        BattleUnit::PassiveLimitData* found = nullptr;
        if (procID == 0x56) {
            sa = p->getStrParam(0);
            sb = p->getStrParam(1);
            float v8 = p->getParam(2);
            w20 = (int)p->getParam(3);
            sc = p->getStrParam(4);
            for (unsigned int j = 0; j < m_988->count(); j++) {
                BattleUnit::PassiveLimitData* d = m_988->getObjectAtIndex(j);
                if (d->getPassiveID() == 0x56 && d->getPassiveIndex() == idx) {
                    found = d;
                    break;
                }
            }
            a4 = (int)v8;
            spark = m_a78->getSparkLog();
            long long x25 = spark;
            long long x20 = w20;
            if (found) {
                x25 -= (long long)found->getLastParam();
            }
            w20 = x25 >= x20;
            a9 = 0;
            turnv = m_400->getTurnCnt() + 2;
        } else if (procID == 0x57) {
            float v8 = p->getParam(0);
            int w25 = (int)p->getParam(1);
            w20 = (int)p->getParam(2);
            for (unsigned int j = 0; j < m_988->count(); j++) {
                BattleUnit::PassiveLimitData* d = m_988->getObjectAtIndex(j);
                if (d->getPassiveID() == 0x57 && d->getPassiveIndex() == idx) {
                    found = d;
                    break;
                }
            }
            int w26 = (int)v8;
            spark = m_a78->getSparkLog();
            long long x27 = spark;
            long long x20 = w20;
            if (found) {
                x27 -= (long long)found->getLastParam();
            }
            w20 = x27 >= x20;
            int rec = getRecoverSkillGage(w25);
            a9 = rec + w26;
            turnv = m_400->getTurnCnt() + 2;
        } else {
            w20 = 0;
        }
        long long cur = m_7a0;
        long long n = m_658;
        long long maxhp = getTotalMaxHp(false, true);
        long long v;
        if (m_1e8->exist(0x2919)) {
            v = maxhp;
        } else if (cur - n > maxhp) {
            m_7a0 = maxhp + m_658;
            BattleManager* bm = BattleState::shared()->getBattleManager();
            if (bm && !bm->isExitBattle()) {
                updateHp();
            }
            v = maxhp;
        } else {
            v = cur - n;
        }
        if (w20 && v > 0) {
            setPassiveCondLimitBuff(found, procID, idx, a4, spark, sa, sb, sc, a9, turnv);
        }
    }
    cocos2d::CCMutableArray<BattleUnitBuff*>* buffs = new cocos2d::CCMutableArray<BattleUnitBuff*>();
    buffs->autorelease();
    buffs->addObjectsFromArray(m_1e8->getList(0x74));
    buffs->addObjectsFromArray(m_1e8->getList(0x75));
    buffs->addObjectsFromArray(m_1e8->getList(0x76));
    buffs->addObjectsFromArray(m_1e8->getList(0x77));
    for (unsigned int k = 0; k < buffs->count(); k++) {
        BattleUnitBuff* b = buffs->getObjectAtIndex(k);
        int a = (int)b->getParam(0);
        int c = (int)b->getParam(1);
        int d = (int)b->getParam(2);
        int s = c + a;
        b->setParam(1, s > d ? d : s);
    }
    cocos2d::CCMutableArray<BattlePassiveParam*>* exs = m_4f8->getList(0x65);
    if (exs->count() != 0) {
        for (unsigned int k = 0; k < exs->count(); k++) {
            BattlePassiveParam* q = exs->getObjectAtIndex(k);
            float v8 = q->getParam(0);
            float v9 = q->getParam(1);
            int pct = (int)q->getParam(2);
            int r = 0;
            if (CommonUtils::judgePercent((float)pct)) {
                int lo = (int)v8;
                int hi = (int)v9;
                if (UserState::shared()->getFixRandomSeed()) {
                    r = GameUtils::getBattleRandom(lo, hi);
                } else {
                    r = CommonUtils::getRandom(lo, hi);
                }
            }
            auto fix = UserState::shared()->getFixRandomSeed();
            float s8 = m_1a0;
            int rr;
            if (fix) {
                rr = GameUtils::getBattleRandom(-8, 8);
            } else {
                rr = CommonUtils::getRandom(-8, 8);
            }
            s8 += (float)rr;
            float s9 = m_1a4;
            s9 += edgeHeight(m_188) * -0.5f;
            DamageList::shared()->setRecover(7, this, this, s8, s9, DamageParam::create(r), k * 20);
        }
    }
    int hp = m_1e8->getSparkRecoverHp();
    auto fix = UserState::shared()->getFixRandomSeed();
    float s8 = m_1a0;
    int rr;
    if (fix) {
        rr = GameUtils::getBattleRandom(-8, 8);
    } else {
        rr = CommonUtils::getRandom(-8, 8);
    }
    s8 += (float)rr;
    float s9 = m_1a4;
    s9 -= edgeHeight(m_188) * 0.5f;
    DamageList::shared()->setRecover(6, this, this, s8, s9, DamageParam::create(hp), 0x14);
}
static inline BattleUnit::PassiveLimitData* findLimit(cocos2d::CCMutableArray<BattleUnit::PassiveLimitData*>* const& arr, int id, int type)
{
    for (unsigned int j = 0; j < arr->count(); j++) {
        BattleUnit::PassiveLimitData* e = arr->getObjectAtIndex(j);
        if (e->getPassiveID() == id && e->getPassiveIndex() == type)
            return e;
    }
    return nullptr;
}
static inline bool isOverLimit(BattleUnit::PassiveLimitData* pl, long long value, long long thr)
{
    if (pl)
        value -= pl->getLastParam();
    return value >= thr;
}
void BattleUnit::onGetBattleCrystal()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* spexs = m_4f8->getListSpExs();
    for (unsigned int i = 0; i < spexs->count(); i++) {
        BattlePassiveParam* p = spexs->getObjectAtIndex(i);
        int procID = p->getProcID();
        int type = p->getPassiveIndex();
        std::string s1 = "";
        std::string s2 = "";
        std::string s3 = "";
        bool flag = false;
        int hl = 0;
        BattleUnit::PassiveLimitData* pl = nullptr;
        int k = 0;
        int h = 0;
        int c = 0;
        switch (procID) {
        case 0x52: {
            s1 = p->getStrParam(0);
            s3 = p->getStrParam(1);
            float val = p->getParam(2);
            int thr = (int)p->getParam(3);
            s2 = p->getStrParam(4);
            pl = findLimit(m_988, 0x52, type);
            c = (int)val;
            int hlog = m_a70->getBattleCrystalLog();
            flag = isOverLimit(pl, hlog, thr);
            hl = hlog;
            k = m_400->getTurnCnt() + 2;
            break;
        }
        case 0x53: {
            float val = p->getParam(0);
            int w25 = (int)p->getParam(1);
            int thr = (int)p->getParam(2);
            pl = findLimit(m_988, 0x53, type);
            int a26 = (int)val;
            int hlog = m_a70->getBattleCrystalLog();
            flag = isOverLimit(pl, hlog, thr);
            h = getRecoverSkillGage(w25) + a26;
            hl = hlog;
            k = m_400->getTurnCnt() + 2;
            break;
        }
        }
        long long cur = m_7a0;
        long long base = m_658;
        long long maxhp = getTotalMaxHp(false, true);
        long long rest;
        if (m_1e8->exist(0x2919)) {
            rest = maxhp;
        } else {
            rest = cur - base;
            if (rest > maxhp) {
                m_7a0 = maxhp + m_658;
                BattleManager* bm = BattleState::shared()->getBattleManager();
                if (bm && !bm->isExitBattle())
                    updateHp();
                rest = maxhp;
            }
        }
        if (flag && rest > 0)
            setPassiveCondLimitBuff(pl, procID, type, c, hl, s1, s3, s2, h, k);
    }
}
void BattleUnit::onGetHeartCrystal()
{
    cocos2d::CCMutableArray<BattlePassiveParam*>* spexs = m_4f8->getListSpExs();
    for (unsigned int i = 0; i < spexs->count(); i++) {
        BattlePassiveParam* p = spexs->getObjectAtIndex(i);
        int procID = p->getProcID();
        int type = p->getPassiveIndex();
        std::string s1 = "";
        std::string s2 = "";
        std::string s3 = "";
        bool flag = false;
        int hl = 0;
        BattleUnit::PassiveLimitData* pl = nullptr;
        int k = 0;
        int h = 0;
        int c = 0;
        switch (procID) {
        case 0x54: {
            s1 = p->getStrParam(0);
            s3 = p->getStrParam(1);
            float val = p->getParam(2);
            int thr = (int)p->getParam(3);
            s2 = p->getStrParam(4);
            pl = findLimit(m_988, 0x54, type);
            c = (int)val;
            int hlog = m_a70->getHeartCrystalLog();
            flag = isOverLimit(pl, hlog, thr);
            hl = hlog;
            k = m_400->getTurnCnt() + 2;
            break;
        }
        case 0x55: {
            float val = p->getParam(0);
            int w25 = (int)p->getParam(1);
            int thr = (int)p->getParam(2);
            pl = findLimit(m_988, 0x55, type);
            int a26 = (int)val;
            int hlog = m_a70->getHeartCrystalLog();
            flag = isOverLimit(pl, hlog, thr);
            h = getRecoverSkillGage(w25) + a26;
            hl = hlog;
            k = m_400->getTurnCnt() + 2;
            break;
        }
        }
        long long cur = m_7a0;
        long long base = m_658;
        long long maxhp = getTotalMaxHp(false, true);
        long long rest;
        if (m_1e8->exist(0x2919)) {
            rest = maxhp;
        } else {
            rest = cur - base;
            if (rest > maxhp) {
                m_7a0 = maxhp + m_658;
                BattleManager* bm = BattleState::shared()->getBattleManager();
                if (bm && !bm->isExitBattle())
                    updateHp();
                rest = maxhp;
            }
        }
        if (flag && rest > 0)
            setPassiveCondLimitBuff(pl, procID, type, c, hl, s1, s3, s2, h, k);
    }
}
void BattleUnit::onGuard()
{
    int w20 = 0;
    int per = m_4f8->getGuardRecoverSkillGagePer();
    if (per >= 1) {
        w20 = getRecoverSkillGage(per);
    }
    incSkillGage(m_4f8->getGuardRecoverSkillGage() + w20, false, false);

    int a = (int)m_1e8->getTotalParam(0x72, 1);
    float s8 = 0.0f;
    if (a >= 1) {
        s8 = (float)getRecoverSkillGage(a);
    }
    incSkillGage((int)(s8 + m_1e8->getTotalParam(0x72, 0)), false, false);

    cocos2d::CCMutableArray<BattlePassiveParam*>* list = m_4f8->getList(0x58);
    for (unsigned int i = 0; i < list->count(); i++) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int id = p->getPassiveIndex();
        std::string A = p->getStrParam(0);
        std::string B = p->getStrParam(1);
        float v8 = p->getParam(2);
        float v9 = p->getParam(3);
        std::string C = p->getStrParam(4);
        setPassiveLimitBuff(0x58, id, (int)v8, (int)v9, A, B, C);
    }

    cocos2d::CCMutableArray<BattleUnitBuff*>* L = m_1e8->getList(0x73);
    for (unsigned int i = 0; i < L->count(); i++) {
        BattleUnitBuff* b = L->getObjectAtIndex(i);
        int p0 = (int)b->getParam(0);
        int p1 = (int)b->getParam(1);
        float f2 = b->getParam(2);
        float f3 = b->getParam(3);
        int p4 = (int)b->getParam(4);
        int p5 = (int)b->getParam(5);
        bool x = b->getUltimateSkillFlg();
        bool y = b->getDbbSkillFlg();
        if (p0 >= 1) {
            m_1e8->set(1, 1, 0, p0, p4, p5, x, y);
        }
        int q2 = (int)f2;
        if (p1 >= 1) {
            m_1e8->set(3, 1, 0, p1, p4, p5, x, y);
        }
        int q3 = (int)f3;
        if (q2 >= 1) {
            m_1e8->set(5, 1, 0, q2, p4, p5, x, y);
        }
        if (q3 >= 1) {
            m_1e8->set(7, 1, 0, q3, p4, p5, x, y);
        }
    }
}
bool BattleUnit::onDamageEvent(BattleUnit* a0, std::string a1) { return 0; }
void BattleUnit::arenaDeadInfoDel(BattleUnit* a0) {  }
void BattleUnit::setUserUnitID(std::string a0) { m_a90 = a0; }
void BattleUnit::incScore(int a0) {  }
bool BattleUnit::isSparkEnable() { return 1; }
bool BattleUnit::isCriticalEnable() { return 1; }
bool BattleUnit::isReserve() { return 0; }
bool BattleUnit::isReserveStatusDisp() { return 0; }
static inline bool isSoloFlag(BattleUnit* u)
{
    if (u->m_1e8->exist(142))
        return false;
    if (u->m_4f8 == nullptr)
        return true;
    return !u->m_4f8->exist(0x60);
}
static inline void consumeName(std::string)
{
}
bool BattleUnit::isDamageSoloTarget(int type, BattleUnit* target)
{
    bool r = false;
    switch (type) {
    case 1:
    case 6:
    case 7:
    case 11:
        r = isSoloFlag(this);
        break;
    }
    if (type == 2 && m_990 != nullptr)
        r |= m_990->getTargetArea() == 1;
    do {
        if (!r)
            break;
        if (getType() != 1)
            break;
        if (target->getType() == 1)
            break;
        if (FUNC_FIELD_AI) {
            if (target->getType() == 3)
                break;
        }
        EnemyUnit* enemy = (EnemyUnit*)target;
        if (enemy->getEnemyType() != 1)
            break;
        consumeName(m_440);
    } while (0);
    return false;
}
void BattleUnit::isColosseumBattle() { if (m_400) m_400->isColosseumBattle(); }
static inline void copyStr(std::string& d, const std::string& v) { d = v; }
void BattleUnit::copyMenuUnit(BattleUnit* dst)
{
    copyStr(dst->m_aa8, m_aa8);
    copyStr(dst->m_a90, m_a90);
    dst->m_478 = m_478;
    dst->m_1d0 = m_1d0;
    dst->m_410 = m_410;
    dst->m_2f0 = m_2f0;
    dst->m_334 = m_334;
    dst->m_200 = m_200;
    dst->m_20c = m_20c;
    dst->m_218 = m_218;
    dst->m_420 = m_420;
    dst->m_198 = m_198;
    long long cur = m_7a0 - m_658;
    long long maxHp = getTotalMaxHp(false, true);
    if (m_1e8->exist(0x2919)) {
        cur = maxHp;
    } else if (cur > maxHp) {
        m_7a0 = maxHp + m_658;
        BattleManager* bm = BattleState::shared()->getBattleManager();
        if (bm && !bm->isExitBattle())
            updateHp();
        cur = maxHp;
    }
    dst->m_7a0 = cur + dst->m_658;
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm && !bm->isExitBattle())
        dst->updateHp();
    dst->m_488 = m_488 - m_658 + dst->m_658;
    dst->m_660 = m_660;
    dst->m_668 = m_668;
    dst->m_4f8->release();
    dst->m_4f8 = m_4f8;
    dst->m_4f8->retain();
    dst->m_1e8->release();
    dst->m_1e8 = m_1e8;
    dst->m_1e8->retain();
    dst->m_220 = m_220;
    if (dst->m_220)
        dst->m_220->retain();
    dst->m_228 = m_228;
    if (dst->m_228)
        dst->m_228->retain();
    dst->m_230 = m_230;
    if (dst->m_230)
        dst->m_230->retain();
    dst->m_248 = m_248;
    if (dst->m_248)
        dst->m_248->retain();
    dst->m_250 = m_250;
    if (dst->m_250)
        dst->m_250->retain();
    dst->m_258 = m_258;
    if (dst->m_258)
        dst->m_258->retain();
}
long long BattleUnit::DamageLog::getActDamageLog() const { return m_18; }
void BattleUnit::DamageLog::setActDamageLog(long long a0) { m_18 = a0; }
long long BattleUnit::DamageLog::getDefDamageLog() const { return m_20; }
void BattleUnit::DamageLog::setDefDamageLog(long long a0) { m_20 = a0; }
int BattleUnit::CrystalLog::getBattleCrystalLog() const { return m_18; }
void BattleUnit::CrystalLog::setBattleCrystalLog(int a0) { m_18 = a0; }
int BattleUnit::CrystalLog::getHeartCrystalLog() const { return m_1c; }
void BattleUnit::CrystalLog::setHeartCrystalLog(int a0) { m_1c = a0; }
int BattleUnit::SparkLog::getSparkLog() const { return m_18; }
void BattleUnit::SparkLog::setSparkLog(int a0) { m_18 = a0; }
int BattleUnit::PassiveLimitData::getPassiveID() const { return m_18; }
void BattleUnit::PassiveLimitData::setPassiveID(int a0) { m_18 = a0; }
int BattleUnit::PassiveLimitData::getBuffID() const { return m_1c; }
void BattleUnit::PassiveLimitData::setBuffID(int a0) { m_1c = a0; }
int BattleUnit::PassiveLimitData::getCount() const { return m_20; }
void BattleUnit::PassiveLimitData::setCount(int a0) { m_20 = a0; }
int BattleUnit::PassiveLimitData::getEnable() const { return m_24; }
void BattleUnit::PassiveLimitData::setEnable(int a0) { m_24 = a0; }
long long BattleUnit::PassiveLimitData::getLastParam() const { return m_28; }
void BattleUnit::PassiveLimitData::setLastParam(long long a0) { m_28 = a0; }
int BattleUnit::PassiveLimitData::getNextTurn() const { return m_30; }
void BattleUnit::PassiveLimitData::setNextTurn(int a0) { m_30 = a0; }
int BattleUnit::PassiveLimitData::getPassiveIndex() const { return m_34; }
void BattleUnit::PassiveLimitData::setPassiveIndex(int a0) { m_34 = a0; }
long long BattleUnit::DamageDivData::getDamage() const { return m_18; }
void BattleUnit::DamageDivData::setDamage(long long a0) { m_18 = a0; }
int BattleUnit::DamageDivData::getFrame() const { return m_20; }
void BattleUnit::DamageDivData::setFrame(int a0) { m_20 = a0; }
int BattleUnit::DamageDivData::getPos() const { return m_24; }
void BattleUnit::DamageDivData::setPos(int a0) { m_24 = a0; }
int BattleUnit::DamageDivData::getType() const { return m_28; }
void BattleUnit::DamageDivData::setType(int a0) { m_28 = a0; }
int BattleUnit::DamageDivData::getPercentage() const { return m_2c; }
void BattleUnit::DamageDivData::setPercentage(int a0) { m_2c = a0; }
int BattleUnit::AIFlgChange::getFlgIndex() const { return m_18; }
void BattleUnit::AIFlgChange::setFlgIndex(int a0) { m_18 = a0; }
int BattleUnit::AIFlgChange::getEnable() const { return m_1c; }
void BattleUnit::AIFlgChange::setEnable(bool a0) { m_1c = a0; }
int BattleUnit::AIDamageLog::getFlgID() const { return m_18; }
void BattleUnit::AIDamageLog::setFlgID(int a0) { m_18 = a0; }
BattleUnit::BattleEventData::~BattleEventData()
{
}
const long long BattleUnit::BattleEventData::getTargetUnit() const { return m_18; }
void BattleUnit::BattleEventData::setTargetUnit(BattleUnit* a0) { m_18 = (long long)a0; }
int BattleUnit::BattleEventData::getEventID() const { return m_20; }
void BattleUnit::BattleEventData::setEventID(int a0) { m_20 = a0; }
int BattleUnit::BattleEventData::getWaitFrame() const { return m_24; }
void BattleUnit::BattleEventData::setWaitFrame(int a0) { m_24 = a0; }
std::string BattleUnit::BattleEventData::getParams() const { return m_28; }
void BattleUnit::BattleEventData::setParams(std::string a0) { m_28 = a0; }
