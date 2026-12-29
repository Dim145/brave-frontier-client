#pragma once
// BattleUnitPassive: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
#include <string>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include "cocos2d.h"
#include "CCMutableArray.h"
#include "CCMutableDictionary.h"
#include <SafeInt.hpp>
class BattlePassiveParam;
class BattleUnit;
class BattleUnitPassive : public cocos2d::CCObject {
public:
    BattleUnitPassive(BattleUnit*);
    void clear();
    ~BattleUnitPassive();
    void add(BattlePassiveParam*);
    int getAtkUp();
    float getTotalParam(int, int);
    int getDefUp();
    int getHealUp();
    int getCriticalUp();
    int getHpUp();
    float getAtkUpPer();
    float getStUpPerByHpCondition(int);
    float getStUpPerBySkillGageCondition(int);
    float getRealtimeAtkUpPerByHpCondition();
    float getStUpPerByTurnNum(int);
    float getStUpPerByAliveCnt(int);
    float getDefUpPer();
    float getRealtimeDefUpPerByHpCondition();
    float getHealUpPer();
    float getRealtimeHealUpPerByHpCondition();
    float getCriticalUpPer();
    float getHpUpPer();
    float getResistBadState(int);
    float getDamageUpPer();
    float getDecDamagePer(BattleUnit*, int, bool);
    float getTotalParam(int, int, int, int);
    cocos2d::CCMutableArray<BattlePassiveParam*>* getList(int);
    int calcDecDamage(int, int, bool);
    int getTurnRecoverSkillGage();
    float getReviseHeartCrystalRecoverPer();
    float getBattleCrystalDropUpPer(bool);
    float getDropPerByHpCondition(int);
    float getSparkUpPerByHpCondition(int);
    float getHeartCrystalDropUpPer(bool);
    float getMaterialDropUpPer(bool);
    float getZelDropUpPer(bool);
    float getKarmaDropUpPer(bool);
    void* getBattleUnitWithGroupOrder(BattlePassiveParam*, int);
    float getRealtimeStUpPerByHpCondition(int);
    float getAttackSkillUpPerByHpCondition(int);
    bool exist(int);
    int getDefeatRecoverSkillGage();
    float getDefeatRecoverHpPer();
    float getBattleEndRecoverHpPer();
    float getDorainHpPer();
    float getGiveBadStatePer(int);
    bool isEnable(BattlePassiveParam*);
    bool isEnableSpExs(BattlePassiveParam*);
    int getBattleEndRecoverSkillGage();
    float getDamageRecoverHpPer();
    int getDamageRecoverSkillGage();
    int getSparkIncBraveBurstGage();
    int getUseBraveBurstGageDecPer();
    float getDamageReflectPer();
    float getTargetdChangePer();
    bool isIgnoreDefReserve();
    bool isIgnoreDef();
    float getSparkDamageUpPer();
    float getSparkCritiCalUpPer();
    float getSkillGageUpPer();
    int getTurnRecoverHp();
    float getCriticalDamageRate();
    int getAttackBBInc();
    int getActionCount();
    int getReActionCount();
    int getHitInc();
    int getConvertAtk();
    int getConvertStatus(int);
    int getConvertDef();
    int getConvertHeal();
    long long getConvertBaseStatus(int);
    float getBaseCriticalDamageResist();
    float getPassiveCriticalDamageResist();
    float getBaseStrongElementDamageResistPer();
    float getPassiveStrongElementDamageResistPer();
    float getBaseCriticalResistPer();
    float getPassiveCriticalResistPer();
    float getBaseBattleCrystalDropResistPer();
    float getPassiveBattleCrystalDropResistPer();
    float getBaseHeartCrystalDropResistPer();
    float getPassiveHeartCrystalDropResistPer();
    float getGuardUpPer();
    int getGuardDmgRecoverSkillGagePer();
    int getGuardDmgRecoverSkillGage();
    int getGuardRecoverSkillGagePer();
    int getGuardRecoverSkillGage();
    float getStrongElementDamageUp();
    float getGuardAtkUpPer();
    float getGuardDefUpPer();
    float getGuardHealUpPer();
    float getGuardCriticalUpPer();
    int getDropMaterialDefaultResist(int);
    int getDropMaterialUpResist(int);
    int getDropZelDefaultResist();
    int getDropZelUpResist();
    int getDropKarmaDefaultResist();
    int getDropKarmaUpResist();
    int getCounterBadStatePer(int);
    int getIncNormalDamCatPer();
    int getIncNormalDamCatHitAddPer(int);
    bool judgeCounterBadState(int);
    BattlePassiveParam* get(int);
    void* getList();
    cocos2d::CCMutableArray<BattlePassiveParam*>* getListType(int);
    cocos2d::CCMutableArray<BattlePassiveParam*>* getListSpExs();
    float getTotalParam(cocos2d::CCMutableArray<BattlePassiveParam*>*, int);
    int getTurnBattleCrystal();
    void setTurnBattleCrystal(int);
    void incTurnBattleCrystal(int);
    void* getBattleUnitWithGroupOrder(int);
    int getParamMaxOver(int);
    bool isSubElement(int);
    bool isMultiPassiveInvalid(BattlePassiveParam*);
    std::string getMultiBuffPassiveInvalidList(bool, bool);
    float getBraveBurstRagePer();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    cocos2d::CCMutableArray<BattlePassiveParam*>* m_20;
    BattleUnit* m_28;
    bool m_30;
};
