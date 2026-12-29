// DamageData: functions in the order of the library
#include "DamageData.hpp"
#include "ArenaBattleLog.hpp"
#include "BattleItemList.hpp"
#include "BattleLog.hpp"
#include "BattleManager.hpp"
#include "BattleObject.hpp"
#include "BattleParty.hpp"
#include "BattlePassiveParam.hpp"
#include "BattleRewardList.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitBuff.hpp"
#include "BattleUnitBuffList.hpp"
#include "BattleUnitPassive.hpp"
#include "BattleUnitSkill.hpp"
#include "BitmapLabelEx.hpp"
#include "ChallengeArenaBattleInfo.hpp"
#include "ChallengeBattleResultList.hpp"
#include "CommonUtils.hpp"
#include "DamageList.hpp"
#include "DamageLogList.hpp"
#include "GameDirector.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameUtils.hpp"
#include "GuildRaidInfo.hpp"
#include "MonsterUnit.hpp"
#include "PvpFixedSettingMst.hpp"
#include "PvpFixedSettingMstList.hpp"
#include "RaidBossDamageLogList.hpp"
#include "RaidBossMemberRecoverLogList.hpp"
#include "RaidBossRecoverLogList.hpp"
#include "RaidBossTotalDamageLogList.hpp"
#include "RaidMissionDefeatMonsterList.hpp"
#include "SafeInt.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UserDebugInfo.hpp"
#include "UserState.hpp"
using namespace cocos2d;

DamageData::DamageData()
{
    m_188 = SafeInt(0);
    m_194 = true;
    m_1a8 = SafeInt(0);
    m_1b4 = SafeInt(0);
    m_1c8 = 0;
    m_1d9 = true;
    m_1ec = 0;
    m_1f4 = 0;
    m_1f8 = SafeInt(0);
    m_224 = 0.0f;
    m_1cc = 0;
    m_236 = false;
    m_1d8 = false;
    m_1f0 = false;
    m_1f1 = true;
    m_1f2 = false;
    m_1e8 = false;
    m_208 = 0;
    m_20c = 0;
    m_1e0 = nullptr;
    m_204 = false;
    m_205 = true;
    m_210 = false;
    m_234 = false;
    m_235 = false;
    m_220 = true;
    m_1d0 = new cocos2d::CCMutableArray<cocos2d::CCLabelBMFont*>();
    m_218 = nullptr;
    m_228 = nullptr;
    m_1e9 = false;
    m_1ea = false;
    m_1eb = false;
    m_238 = 0;
    m_23c = 0;
    m_240 = 0;
    m_244 = 0;
    m_230 = 1;
}
DamageData::~DamageData() {
    m_1d0->release();
    if (m_1e0) {
        m_1e0->removeSprites();
        GameLayer::shared()->removeChild(m_170, m_1e0);
        m_1e0->release();
    }
}
void DamageData::damageLabelRelease() {
    if (m_1e0) {
        m_1e0->removeSprites();
        GameLayer::shared()->removeChild(m_170, m_1e0);
        m_1e0->release();
        m_1e0 = nullptr;
    }
}
extern bool FUNC_UNIT_VIRTUALLY;
static inline int getSkillType(BattleUnit* unit)
{
    int type = 0;
    if (unit) {
        BattleUnitSkill* skill = unit->getSelectSkill();
        if (skill) {
            if (skill->isNormal()) type = 1;
            else if (skill->isExtra()) type = 2;
            else if (skill->isUltimate()) type = 3;
        }
    }
    return type;
}
static inline int addDropCntUp(DamageData* data, int cnt)
{
    float up = data->m_168->getDropCntUpPer();
    if (!data->m_204) up = 0.0f;
    if (up > 0.0f) cnt += CommonUtils::calcPercent(cnt, up);
    return cnt;
}
void DamageData::update()
{
    if (!m_194) return;
    if (m_188.get() > 0) return;
    BattleManager* manager = BattleState::shared()->getBattleManager();
    if (m_1e0) return;
    m_1f0 = true;
    std::string damageStr = CommonUtils::LongLongToString(m_180);
    GameScene* scene = manager->getBattleScene();
    CCSpriteBatchNode* batch;
    if (m_198.get() == 1) {
        std::string batchName = "batch_damage";
        if (m_168->isShielded() || m_168->isScreened()) {
            batch = (CCSpriteBatchNode*)scene->getCacheBatchNode("batch_shield", "");
        } else {
            batch = (CCSpriteBatchNode*)scene->getCacheBatchNode(batchName, "");
        }
        if (!GameLayer::shared()->containsChild(m_170, batch)) {
            GameLayer::shared()->addChild(m_170, 3000, batch);
        }
    } else {
        batch = (CCSpriteBatchNode*)scene->getCacheBatchNode("batch_recover", "");
        if (!GameLayer::shared()->containsChild(m_170, batch)) {
            GameLayer::shared()->addChild(m_170, 3000, batch);
        }
    }

    float scale = 1.7f;
    if (m_198.get() == 1) {
        switch (m_1a4) {
        case 1:
        case 2:
        case 6:
        case 7:
        case 11:
            if (m_224 != 0.0f) {
                if (m_224 >= 1.5f) scale = 2.5f;
                else if (m_224 <= 0.5f) scale = 1.3f;
            } else if (m_160->isStrongElement(m_1f4, m_168->isShielded() ? m_168->getShieldElement() : m_168->getElement())
                    || m_160->isStrongElement(m_1f4, m_168->isScreened() ? m_168->getScreenElement() : m_168->getElement())) {
                m_1f2 = true;
                scale = 2.5f;
                if (BattleState::shared()->isPlayChallengeMission() && m_160->isPlayerUnit() && m_1f2) {
                    ChallengeBattleResultList::shared()->incWeakAtkCnt(BattleState::shared()->getBattleOrder(), 1);
                }
            } else if (m_160->isWeakElement(m_1f4, m_168->isShielded() ? m_168->getShieldElement() : m_168->getElement())
                    || m_160->isWeakElement(m_1f4, m_168->isScreened() ? m_168->getScreenElement() : m_168->getElement())) {
                scale = 1.3f;
            }
            break;
        }
    }

    bool immune = false;
    if (m_168->existUnitBuff(10004) && m_198.get() != 2) {
        int skillType = getSkillType(m_160);
        if (m_168->isImmuneToDamageType(m_1a4, skillType)) {
            damageStr = "IMMUNE";
            DamageList::shared()->addImmune(this);
            scale = 1.7f;
            immune = true;
        }
    }
    if (m_218 && m_218->getBuffID() == 11001) {
        batch = (CCSpriteBatchNode*)scene->getCacheBatchNode("batch_shield", "");
        scale = 3.0f;
    }

    std::string font = "battle_damage_font.fnt";
    m_1e0 = BitmapLabelEx::create(m_174, m_178, damageStr, batch, scale, font, CCPoint(0.5f, 0.5f));
    m_1e0->retain();
    GameLayer::shared()->addChild(m_170, m_1e0);
    CCScaleTo* scaleTo = CCScaleTo::create(0.15f, scale - 0.5f);
    CCFadeOut* fadeOut = CCFadeOut::create(0.2f);
    CCCallFunc* callFunc = CCCallFunc::create(this, callfunc_selector(DamageData::endVibe));
    CCAction* action = CCSequence::create(CCSpawn::create(scaleTo, NULL), CCSpawn::create(callFunc, NULL), CCSpawn::create(fadeOut, NULL), NULL);
    m_1e0->runAction(action);

    if (m_198.get() == 1) {
        if (m_1a4 == 8) {
            if (m_168->isShielded()) {
                m_168->decShield(m_1a4, m_180);
            } else if (m_168->isScreened() && (m_1a4 == 1 || m_1a4 == 10 || (m_1a4 == 6 && m_198.get() == 1))) {
                m_168->decScreen(m_1a4, m_180);
            } else {
                m_168->decHp(m_1a4, m_180);
            }
            return;
        }
        double damage = m_180;
        bool critical = false;
        bool spark = false;
        int criticalPer = m_168->getSpecificDamagePerOnCrirical();
        if (criticalPer >= 1) {
            if (m_210) damage = CommonUtils::calcPercent(damage, criticalPer);
            critical = true;
        }
        int sparkPer = m_168->getSpecificDamagePerOnSpark();
        if (sparkPer >= 1) {
            if (m_1d8) damage = CommonUtils::calcPercent(damage, sparkPer);
            spark = true;
        }
        if (critical && spark) {
            if (!m_1d8 && !m_210) damage = 0;
        } else if (critical) {
            if (!m_210) damage = 0;
        } else if (spark) {
            if (!m_1d8) damage = 0;
        }
        int bothPer = m_168->getSpecificDamagePerOnCriricalAndSpark();
        if (bothPer >= 1) {
            if (m_210 && m_1d8) damage = CommonUtils::calcPercent(damage, bothPer);
            else damage = 0;
        }

        if (m_1d8) {
            m_160->incSparkLog(1);
            m_168->incAISparkCntUp(1);
            if (FUNC_UNIT_VIRTUALLY && m_1e8 == 1 && m_160) {
                UnitMst* mst = UnitMstList::shared()->getObject(m_160->getUnitID());
                if (mst) {
                    int element = mst->getElement();
                    if (element != -1) {
                        BattleManager* battleManager = BattleState::shared()->getBattleManager();
                        if (battleManager) {
                            int cnt = m_208;
                            BattleParty* party = m_160->isPlayerUnit() ? battleManager->getPlayerParty() : battleManager->getEnemyParty();
                            if (party && party->incFeElementSparkCnt(element, cnt)) m_20c = element;
                        }
                    }
                }
            }
            float rate = m_160->getSparkDamageUpPer() / 100.0f;
            rate -= m_168->getSparkDamageDecPer() / 100.0f;
            rate += m_168->getSparkBreakPer() / 100.0f;
            bool sparkUp = false;
            if (m_160->existUnitPassive(100)) {
                float per = m_160->getUnitPassive()->getSparkCritiCalUpPer() / 100.0f;
                if (per > 0.0f) {
                    rate += per;
                    sparkUp = true;
                }
            }
            if (m_160->existUnitBuff(131)) {
                float per = m_160->getUnitBuffList()->getSparkCritiDamageUpPer() / 100.0f;
                if (per > 0.0f) {
                    rate += per;
                    sparkUp = true;
                }
            }
            if (m_20c != 0) m_230 = 3;
            else if (sparkUp) m_230 = 2;
            DamageList::shared()->addSpark(this);

            int baseResist = m_168->getSparkBaseResistPer();
            int buffResist = m_168->getSparkBuffResistPer();
            float mult = 1.5f;
            if (baseResist > 0) mult -= CommonUtils::calcPercent(0.5, baseResist);
            if (buffResist > 0) rate -= CommonUtils::calcPercent(rate, buffResist);
            if (m_205) {
                float total = mult + rate;
                if (total < 1.0f) total = 1.0f;
                double base = damage;
                damage = base * total;
                if (m_160->isPlayerUnit()) {
                    long long up = damage - (long long)base;
                    BattleLog::shared()->incTurnSparkUpDamage(up);
                    ChallengeBattleResultList::shared()->incSgSparkDmg(BattleState::shared()->getBattleOrder(), up);
                }
            }
            if (m_160->existUnitPassive(47)) {
                int gage = m_160->getUnitPassive()->getSparkIncBraveBurstGage();
                m_160->incSkillGage(gage);
            }
            CCMutableArray<BattleUnitBuff*>* list = m_160->getUnitBuffList()->getList(111);
            for (unsigned int i = 0; i < list->count(); i++) {
                BattleUnitBuff* buff = list->getObjectAtIndex(i);
                int gage = GameUtils::getBattleRandom((int)buff->getParam(0), (int)buff->getParam(1));
                int per = buff->getParam(2);
                if (GameUtils::judgeBattlePercent(per)) m_160->incSkillGage(gage);
            }
            m_160->onSpark();
        }

        bool alive = false;
        if (m_168->getHp() >= 1) {
            if (m_168->getHp() - damage <= 0.0) m_168->setDefeatUnit(m_160);
            alive = true;
        }
        long long dmg = damage;
        if (!immune) {
            m_1e0->updateString(CommonUtils::LongLongToString(dmg));
        }
        bool aiTarget = m_198.get() != 2 && (m_1a4 == 1 || m_1a4 == 2);
        if (aiTarget || m_1a4 == 11 || m_236) {
            m_168->incAIDamageLog(-1, dmg);
            for (int i = 1; i <= 6; i++) {
                if (m_160->isElement(i, true) || m_1f4 == i) m_168->incAIDamageLog(i, dmg);
            }
            m_160->incActDamageLog(dmg);
            m_168->incDefDamageLog(dmg);
        }
        if (m_168->isShielded()) {
            m_168->decShield(m_1a4, dmg);
        } else if (m_168->isScreened() && (m_1a4 == 1 || m_1a4 == 10 || (m_1a4 == 6 && m_198.get() == 1))) {
            m_168->decScreen(m_1a4, dmg);
        } else {
            m_168->decHp(m_1a4, dmg);
        }
        m_160->onGiveDamge(dmg);
        m_168->onReceiveDamge(dmg);

        if (m_160->isPlayerUnit()) {
            BattleLog::shared()->incSumDamage(dmg);
            BattleLog::shared()->incTurnDamage(dmg);
            if (BattleState::shared()->isPlayChallengeMission() && m_1a4 != 10) {
                ChallengeBattleResultList::shared()->incTotalDmg(BattleState::shared()->getBattleOrder(), dmg);
            }
            if (BattleState::shared()->isPlayChallengeArena() && m_1a4 != 10) {
                ChallengeArenaBattleInfo::shared()->setHighestDmgDealtByPlayerUnit(dmg);
            }
            if (m_1a4 == 1 || m_1a4 == 2 || m_1a4 == 11) {
                if (m_160->isStrongElement(m_168->getElement())) BattleLog::shared()->incStrongElemDamage(dmg);
                if (m_160->isWeakElement(m_168->getElement())) BattleLog::shared()->incWeakElemDamage(dmg);
            }
        } else {
            if (BattleState::shared()->isPlayChallengeMission()) {
                ChallengeBattleResultList::shared()->incTotalRevDmg(BattleState::shared()->getBattleOrder(), dmg);
            }
            if (BattleState::shared()->isPlayGuildRaidMission()) {
                long long received = BattleLog::shared()->getReceivedDamage();
                BattleLog::shared()->setReceivedDamage(received + dmg);
            }
        }

        if (BattleState::shared()->isRaidBossBattle() && m_168->getType() == 2) {
            MonsterUnit* monster = (MonsterUnit*)m_168;
            RaidBossDamageLogList::shared()->incDamage(monster->getMonsterID(), dmg);
            RaidBossTotalDamageLogList::shared()->incDamage(monster->getMonsterID(), dmg);
        }
        if (BattleState::shared()->isGuildRaidBossBattle() && m_168->getType() == 2) {
            MonsterUnit* monster = (MonsterUnit*)m_168;
            RaidBossDamageLogList::shared()->incDamage(monster->getMonsterID(), dmg);
            RaidBossTotalDamageLogList::shared()->incDamage(monster->getMonsterID(), dmg);
        }

        if (!m_1f1 && m_168->getHp() <= 0) m_168->setHp(1);

        if (m_168->getHp() <= 0) {
            BattleManager* battleManager;
            if (!(BattleState::shared()->isPlayAreana() && (battleManager = BattleState::shared()->getBattleManager()) != NULL && battleManager->isBattleEnd())) {
                if (m_168->getReraiseExeFlg()) {
                    m_168->setHp(1);
                } else {
                    PvpFixedSettingMst* mst = PvpFixedSettingMstList::shared()->getObject(BattleState::shared()->getArenaFixedSettingKey());
                    if (m_168->isBuffReraise()) {
                        bool ok = true;
                        if (mst) {
                            float count = m_168->getVortexArenaReraiseCount();
                            if (mst->getActiveReraiseCap(m_168->getOmniLevel()) > count) {
                                BattleUnit* unit = m_168;
                                unit->setVortexArenaReraiseCount(unit->getVortexArenaReraiseCount() + 1);
                            } else {
                                ok = false;
                            }
                        }
                        if (ok) {
                            m_168->setHp(1);
                            m_168->setReraiseExeFlg(true);
                            int per = m_168->getUnitBuffList()->getReraiseRecoverPer();
                            m_168->setReraiseRecoverPer(per);
                            m_168->setReraiseJudgeFlg(true);
                        }
                    } else if (m_168->isBuffReraisePer() && !m_168->getReraiseJudgeFlg()) {
                        bool ok = true;
                        if (mst) {
                            float count = m_168->getVortexArenaReraiseCount();
                            if (mst->getActiveReraiseCap(m_168->getOmniLevel()) > count) {
                                BattleUnit* unit = m_168;
                                unit->setVortexArenaReraiseCount(unit->getVortexArenaReraiseCount() + 1);
                            } else {
                                ok = false;
                            }
                        }
                        if (ok) {
                            CCMutableArray<BattleUnitBuff*>* list = m_168->getUnitBuffList()->getList(91);
                            int best = -1;
                            for (unsigned int i = 0; i < list->count(); i++) {
                                BattleUnitBuff* buff = list->getObjectAtIndex(i);
                                if (buff && GameUtils::judgeBattlePercent(buff->getParam(0))) {
                                    int per = buff->getParam(1);
                                    if (best < per) best = per;
                                }
                            }
                            if (best != -1) {
                                m_168->setHp(1);
                                m_168->setReraiseExeFlg(true);
                                m_168->setReraiseRecoverPer(best);
                                m_168->setReraiseJudgeFlg(true);
                            }
                        }
                    }
                    if (m_168->isPassiveReraise() && !m_168->getReraiseJudgeFlg()) {
                        BattlePassiveParam* data = (BattlePassiveParam*)m_168->getReraisePassiveData();
                        if (data) {
                            m_168->setHp(1);
                            m_168->incPassiveReraiseCnt();
                            m_168->setReraiseExeFlg(true);
                            int per = m_168->getPassiveReraiseRecoverPer(data);
                            m_168->setReraiseRecoverPer(per);
                        }
                    }
                    m_168->setReraiseJudgeFlg(true);
                }
            }
        }

        bool overKill = false;
        if (alive) {
            if (m_168->getHp() <= 0 && m_1a4 == 2) {
                BattleUnitSkill* skill = m_160->getSelectSkill();
                if (skill) {
                    std::string skillID = skill->getSkillID();
                    if (skillID.length() > 0) m_160->turnSkillDeadListAdd(skillID);
                }
            }
            if (m_168->getHp() <= 0) {
                if (BattleState::shared()->isPlayAreana()) m_168->setArenaDeadFlg(true);
                if (BattleState::shared()->isPlayRaidMission() && m_168->getType() == 2) {
                    MonsterUnit* monster = (MonsterUnit*)m_168;
                    RaidMissionDefeatMonsterList::shared()->add(monster->getMonsterID());
                }
                if (BattleState::shared()->isPlayGuildRaidMission() && m_168->getType() == 2) {
                    MonsterUnit* monster = (MonsterUnit*)m_168;
                    GuildRaidInfo::shared()->addDefeatMonsterList(monster->getMonsterID());
                }
                if (m_160->isPlayerUnit()) {
                    BattleLog::shared()->incDefeatUnitCnt(1);
                    BattleLog::shared()->setUnitKoMonsterCnt(m_160->getUnitID());
                    if (m_1a4 == 2) {
                        BattleLog::shared()->incBbKnockDownCnt(1);
                        if (BattleState::shared()->isPlayChallengeMission()) {
                            ChallengeBattleResultList::shared()->incBbKillCnt(BattleState::shared()->getBattleOrder(), 1);
                        }
                        if (m_160->getSelectSkill()->isUltimate()) {
                            BattleLog::shared()->incUBBKoCnt(1);
                            BattleLog::shared()->setUnitUBBKoMonsterCnt(m_160->getUnitID());
                            BattleLog::shared()->setUBBDefeatMonsterElem(m_168->getElement());
                        } else if (m_160->getSelectSkill()->isExtra()) {
                            BattleLog::shared()->incSBBKoCnt(1);
                            BattleLog::shared()->setUnitSBBKoMonsterCnt(m_160->getUnitID());
                            BattleLog::shared()->setSBBDefeatMonsterElem(m_168->getElement());
                        } else {
                            BattleLog::shared()->incBBKoCnt(1);
                            BattleLog::shared()->setUnitBBKoMonsterCnt(m_160->getUnitID());
                            BattleLog::shared()->setBBDefeatMonsterElem(m_168->getElement());
                        }
                    }
                    if (BattleState::shared()->isPlayAreana() && m_160->isStrongElement(m_168->getElement())) {
                        ArenaBattleLog::shared()->incWeakElemKillCnt(1);
                    }
                }
            }
        } else if (m_168->getHp() <= 0) {
            if (m_160->isPlayerUnit()) {
                BattleLog::shared()->incOverKillAttackCnt(1);
                if (BattleState::shared()->isPlayChallengeMission()) {
                    ChallengeBattleResultList::shared()->incOverKillCnt(BattleState::shared()->getBattleOrder(), 1);
                }
                m_160->getMyParty()->incTurnOverKill(1);
            }
            overKill = true;
        }

        m_160->getMyParty()->incTotalTurnDamge(dmg);
        if (BattleState::shared()->isPlayChallengeArena() && !m_160->isPlayerUnit()) {
            ChallengeArenaBattleInfo::shared()->increaseTotalDmgReceivedByPlayer(dmg);
        }
        DamageLogList::shared()->add(m_160, m_168, dmg);
        m_160->incHitDamage(dmg);

        int crystalCnt = m_160->getDropCheckCnt();
        if (m_1a4 == 2) crystalCnt = m_160->getSkillDropCheckCnt();
        crystalCnt = addDropCntUp(this, crystalCnt);
        bool drop = false;
        if (m_1a4 != 10 && m_220) {
            for (int i = 0; i < crystalCnt; i++) {
                float per = m_160->getDropBattleCrystalPer(m_168, m_1d8);
                if (overKill) per += per;
                if (!m_168->isDropBattleCrystal()) per = 0;
                if (UserDebugInfo::shared()->isDebugMode(0)) per = 0;
                if (m_1a4 == 6) { if (m_218) per += m_218->getParam(3); }
                if (m_1a4 == 11) { if (m_228) per += m_228->getParam(3); }
                if (GameUtils::judgeBattlePercent(per)) BattleItemList::shared()->setBattleCrystal(2, m_168);
            }
            drop = crystalCnt > 0;
        }
        int heartCnt = addDropCntUp(this, 1);
        if (m_1a4 != 10 && m_220) {
            for (int i = 0; i < heartCnt; i++) {
                float per = m_160->getDropHeartCrystalPer(m_168, m_1d8);
                if (overKill) per += per;
                if (!m_168->isDropHeartCrystal()) per = 0;
                if (UserDebugInfo::shared()->isDebugMode(0)) per = 0;
                if (m_1a4 == 6) { if (m_218) per += m_218->getParam(4); }
                if (m_1a4 == 11) { if (m_228) per += m_228->getParam(4); }
                if (GameUtils::judgeBattlePercent(per)) BattleItemList::shared()->setHeartCrystal(2, m_168);
            }
        }

        bool isDrop = m_168->getType() == 2 && drop;
        if (isDrop) {
            int index = GameUtils::getBattleRandom(0, m_168->getDropMaretialCnt() - 1);
            float per = m_160->getDropMaterialPer(m_168, index, m_1d8);
            if (overKill) per += per;
            if (UserDebugInfo::shared()->isDebugMode(0)) per = 0;
            if (m_1a4 == 6) { if (m_218) per += m_218->getParam(5); }
            if (m_1a4 == 11) { if (m_228) per += m_228->getParam(5); }
            if (GameUtils::judgeBattlePercent((m_1a4 == 10 || !m_220) ? 0.0f : per)) {
                m_168->decMaterialDropRest(1, index);
                std::string materialID = m_168->getDropMaterialID(index);
                BattleItemList::shared()->setMaterial(2, m_168, materialID);
            }

            bool challenge = BattleState::shared()->isPlayChallengeMission();
            per = m_160->getDropZelPer(m_168, m_1d8);
            if (overKill) per += per;
            if (UserDebugInfo::shared()->isDebugMode(0)) per = 0;
            if (m_1a4 == 6) { if (m_218) per += m_218->getParam(6); }
            if (m_1a4 == 11) { if (m_228) per += m_228->getParam(6); }
            if (GameUtils::judgeBattlePercent((m_1a4 == 10 || !m_220) ? 0.0f : per)) {
                int value = m_168->getZelDropValue();
                int unit = 20;
                if (value > 619) unit = value / 30;
                if (!challenge) BattleRewardList::shared()->incSendZel(value);
                m_168->decZelDropCnt(1);
                m_168->decZelDropRest(value);
                int rest = value % unit;
                int cnt = value / unit;
                if (rest != 0) cnt++;
                for (int i = 0; i < cnt; i++) {
                    int amount = unit;
                    if (i == cnt - 1 && rest != 0) amount = rest;
                    if (!challenge) BattleItemList::shared()->setZel(2, m_168, amount);
                    else BattleItemList::shared()->setScoreCrystal(2, m_168, amount);
                }
            }

            per = m_160->getDropKarmaPer(m_168, m_1d8);
            if (overKill) per += per;
            if (UserDebugInfo::shared()->isDebugMode(0)) per = 0;
            if (GameUtils::judgeBattlePercent((m_1a4 == 10 || !m_220) ? 0.0f : per)) {
                int value = m_168->getKarmaDropValue();
                int unit = 20;
                if (value > 619) unit = value / 30;
                BattleRewardList::shared()->incSendKarma(value);
                m_168->decKarmaDropCnt(1);
                m_168->decKarmaDropRest(value);
                int rest = value % unit;
                int cnt = value / unit;
                if (rest != 0) cnt++;
                for (int i = 0; i < cnt; i++) {
                    int amount = unit;
                    if (i == cnt - 1 && rest != 0) amount = rest;
                    BattleItemList::shared()->setKarma(2, m_168, amount);
                }
            }
        }

        if (BattleState::shared()->isSandbag()) {
            m_160->setHitInc();
            if (m_1d8) m_160->setSparkInc();
        }
        m_160->setDamageInc(dmg);
    }

    if (m_198.get() == 2) {
        if (m_1a4 == 9) {
            m_168->incHp(m_180);
        } else if (m_168->getHp() >= 1) {
            m_168->incHp(m_180);
            if (m_160->isPlayerUnit()) BattleLog::shared()->incSumHeal(m_180);
            if (BattleState::shared()->isRaidBossBattle() && m_168->getType() == 2) {
                MonsterUnit* monster = (MonsterUnit*)m_168;
                RaidBossRecoverLogList::shared()->incRecover(monster->getMonsterID(), m_180);
                RaidBossMemberRecoverLogList::shared()->incRecover(monster->getMonsterID(), m_180);
            }
        }
    }
}
void DamageData::endVibe() { m_1f0 = false; }
unsigned char DamageData::getFeSparkEnable() { return m_1e8; }
int DamageData::getDamPercentage() { return m_208; }
void DamageData::setSparkBonusElement(int a0) { m_20c = a0; }
bool DamageData::isCheckSpark()
{
    if (m_198.get() == 2)
        return false;
    unsigned int t = m_1a4 - 1;
    return t < 2;
}
bool DamageData::getBuffHitAddFlg() { return m_236; }
bool DamageData::isDropItem()
{
    if (m_1a4 == 10)
        return false;
    return m_220 != 0;
}
void DamageData::endDamage() { m_194 = false; }
void DamageData::updateTimer() {
    int t = m_188.get() - 1;
    if (t >= 0) {
        m_188.set(t);
    } else {
        m_1ec++;
    }
    if (m_1e0 != nullptr) {
        if (m_1f0) {
            int dx;
            int dy;
            if (UserState::shared()->getFixRandomSeed() != nullptr) {
                dx = CommonUtils::getRandom(2, 4);
                dy = CommonUtils::getRandom(0, 1);
                if (m_1f2) {
                    dx = CommonUtils::getRandom(6, 8);
                    dy = CommonUtils::getRandom(2, 4);
                }
            } else {
                dx = GameUtils::getBattleRandom(2, 4);
                dy = GameUtils::getBattleRandom(0, 1);
                if (m_1f2) {
                    dx = GameUtils::getBattleRandom(6, 8);
                    dy = GameUtils::getBattleRandom(2, 4);
                }
            }
            if ((m_1ec & 1) == 0) dx = -dx;
            if ((m_1ec & 1) == 0) dy = -dy;
            cocos2d::CCDirector* director = cocos2d::CCDirector::sharedDirector();
            const cocos2d::CCPoint& pos = m_1e0->getPosition();
            cocos2d::CCPoint ui = director->convertToUI(pos);
            m_1e0->setUIPosition(ui.x + (float)dx, ui.y + (float)dy);
        }
        if (m_1e0 != nullptr && m_1e0->numberOfRunningActions() == 0) {
            m_1ec = 0xb5;
        }
    }
    if (m_194 && m_1ec >= 0xb5) {
        m_194 = false;
    }
}
float DamageData::getPosX() { return m_174; }
void DamageData::setPosX(float a0) { m_174 = a0; }
float DamageData::getPosY() { return m_178; }
void DamageData::setPosY(float a0) { m_178 = a0; }
long long DamageData::getDamage() { return m_180; }
void DamageData::setDamage(long long a0) { m_180 = a0; }
int DamageData::getWaitCount() { return m_188.get(); }
void DamageData::setWaitCount(int count) {
    float f = (float)count;
    float speed = gameDirector()->getSpeedFactor();
    m_188 = SafeInt((int)(f / speed));
}
bool DamageData::isEnable() { return m_194; }
void DamageData::setLayerID(int a0) { m_170 = a0; }
int DamageData::getLayerID() { return m_170; }
void DamageData::setProc(int v)
{
    m_198 = SafeInt(v);
}
int DamageData::getProc() { return m_198.get(); }
void DamageData::setType(int a0) { m_1a4 = a0; }
int DamageData::getType() { return m_1a4; }
void DamageData::setActionUnit(BattleUnit* a0) { m_160 = a0; }
void* DamageData::getActionUnit() { return m_160; }
void DamageData::setDamageUnit(BattleUnit* a0) { m_168 = a0; }
void* DamageData::getDamageUnit() { return m_168; }
void DamageData::remove()
{
    GameLayer::shared()->removeChild(m_170, this);
}
void DamageData::setDestY(float a0) { m_17c = a0; }
void DamageData::setZorder(int a0) { m_1c4 = a0; }
void DamageData::setReviseComboFrame(int a0) { m_1c8 = a0; }
void DamageData::stopAction() {  }
void DamageData::reStartAction() {  }
void DamageData::setSparkEnable(bool a0) { m_1d8 = a0; }
bool DamageData::getSparkEnableTime() { return m_1d9; }
void DamageData::setFeSparkEnable(int v)
{
    m_1e8 = v != 0;
}
bool DamageData::getMultiComboSparkEnable() { return m_1e9; }
void DamageData::setMultiComboSparkEnable(bool a0) { m_1e9 = a0; }
bool DamageData::getMultiComboSparkEnableDrawOff() { return m_1ea; }
void DamageData::setMultiComboSparkEnableDrawOff(bool a0) { m_1ea = a0; }
bool DamageData::getMultiUbbSparkEnable() { return m_1eb; }
void DamageData::setMultiUbbSparkEnable(bool a0) { m_1eb = a0; }
void DamageData::setDeathFlg(bool a0) { m_1f1 = a0; }
void DamageData::setElement(int a0) { m_1f4 = a0; }
int DamageData::getElement() { return m_1f4; }
int DamageData::getRarity() { return m_1cc; }
void DamageData::setRarity(int a0) { m_1cc = a0; }
void DamageData::setTargetAllAtkFlg(bool a0) { m_204 = a0; }
void DamageData::setSparkDamageUpFlg(bool a0) { m_205 = a0; }
void DamageData::setDamPercentage(int a0) { m_208 = a0; }
int DamageData::getSparkBonusElement() { return m_20c; }
void DamageData::setBuffHitAddFlg(int v)
{
    m_236 = v != 0;
}
void DamageData::multiSpDropItemCheck(int a0, BattleUnit* a1, int a2) {  }
void DamageData::multiPassiveHitPAram(int a, int b, int c, int d)
{
    m_238 = a;
    m_23c = b;
    m_240 = c;
    m_244 = d;
}
void DamageData::setMultiDamagePool(int a0, BattleUnit* a1, BattleUnit* a2, int a3) {  }
bool DamageData::isMultiParent() { return 0; }
bool DamageData::getCriticalFlg() const { return m_210; }
void DamageData::setCriticalFlg(bool a0) { m_210 = a0; }
void* DamageData::getBuff() const { return m_218; }
void DamageData::setBuff(BattleUnitBuff* a0) { m_218 = a0; }
bool DamageData::getDropEnable() const { return m_220; }
void DamageData::setDropEnable(bool a0) { m_220 = a0; }
float DamageData::getStrongResistRate() const { return m_224; }
void DamageData::setStrongResistRate(float a0) { m_224 = a0; }
void* DamageData::getPassiveParam() const { return m_228; }
void DamageData::setPassiveParam(BattlePassiveParam* a0) { m_228 = a0; }
int DamageData::getsparType() const { return m_230; }
void DamageData::setsparType(int a0) { m_230 = a0; }
bool DamageData::getMultiBadStateFlag() const { return m_234; }
void DamageData::setMultiBadStateFlag(bool a0) { m_234 = a0; }
bool DamageData::getMultiSoloFlag() const { return m_235; }
void DamageData::setMultiSoloFlag(bool a0) { m_235 = a0; }
