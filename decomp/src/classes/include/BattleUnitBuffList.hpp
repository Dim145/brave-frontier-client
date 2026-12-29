#pragma once
// BattleUnitBuffList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleUnit;
class BattleUnitBuff;
class BattleUnitBuffList : public cocos2d::CCObject {
public:
    BattleUnitBuffList(BattleUnit*);
    ~BattleUnitBuffList();
    void update();
    void removeAllObjects();
    void removeObject(int, int);
    void removeObject(BattleUnitBuff*);
    void removePassiveObjects();
    void removeDispObjects();
    int getCount();
    void load(int, int, int, std::string, int, bool);
    void setUpData(int, int, int, std::string, int, bool);
    void* getObject(int, int, int, bool, bool);
    void* set(int, int, int, float, int, bool, bool);
    BattleUnitBuff* set(int, int, int, std::string, int, int, bool, bool);
    BattleUnitBuff* set(int, int, int, int, int, bool, bool);
    void* set(int, int, int, std::string, int, bool, bool);
    void* set(int, int, int, float, int, int, bool, bool);
    BattleUnitBuff* set(int, int, int, int, int, int, bool, bool);
    BattleUnitBuff* setMain(int, int, int, std::string, int, int, bool, bool, int, bool, bool, bool);
    BattleUnitBuff* getSameBuff(int);
    bool exist(int);
    void effectPlay(bool, int, int);
    void raidSharingBuffListAdd(BattleUnitBuff*);
    void setRecvEnemyBuff(int, int, int, int, bool, std::string, int);
    void setMultiSendBuffPool(int, int, int, int, std::string, int, bool, int);
    void multiSendClearBuffPoolAll();
    bool isMultiParent();
    void multiSendClearBuffPool(cocos2d::CCMutableArray<BattleUnitBuff*>*);
    void multiSendClearBuffPool(int);
    void multiSendClearBuffPoolDeBuff();
    void multiBuffPoolDel(int);
    bool exist(int, int, int);
    BattleUnitBuff* getObject(int, int, int);
    bool exist(int, int, int, bool, bool);
    void addObject(BattleUnitBuff*);
    BattleUnitBuff* getObject(int);
    BattleUnitBuff* getObjectWithBuffID(int);
    void* getObjectFromPassive(int, int, int);
    float getTurnRecoverHp();
    float getTurnSlipDamage();
    int resistDamagePassiveModifierByBuff(int, int);
    bool isReraise();
    float getReraiseRecoverPer();
    bool isReraisePer();
    int getReraisePerRecoverPer();
    float getTotalParam(int, int);
    int getReraisePerSuccessPer();
    void elemBarrierRemove();
    BattleUnitBuff* getElemBarrier();
    bool isElemBarrier();
    bool isElemBarrierBreak();
    int getElemBarrierElem();
    float elemBarrierDamage(float, bool);
    void elemBarrierHpSet(BattleUnitBuff*, int);
    float elemBarrierDamage(float, float, float, float, float, bool);
    float getDecDamagePer(bool);
    float getDecElemDamagePer(int);
    float getIncElemDamagePer(int);
    bool multiElemBarrierRemoveSend();
    void multiElemBarrierRemoveSend(int);
    float getRaidDecDamagePer();
    float getResistBadState(int);
    int getTurnRecoverSkillGage();
    int getTurnDownSkillGage(int);
    int getDamageRecoverSkillGage();
    float getDamageRecoverHpPer();
    bool isIgnoreDefReserve();
    bool isIgnoreDef();
    float getBattleCrystalDropUpPer(bool);
    float getHeartCrystalDropUpPer(bool);
    float getMaterialDropUpPer(bool);
    float getZelDropUpPer(bool);
    float getKarmaDropUpPer(bool);
    float getDamageUpPer();
    float getSparkDamageUpPer();
    float getSparkCritiDamageUpPer();
    float getBadStateAddPer(int);
    int getConvertAtk();
    int getConvertStatus(int);
    float getParams(int, int);
    int getConvertDef();
    int getConvertHeal();
    int getReActionCount();
    int getActionCount();
    int getHitInc();
    float getHitIncDropParam(int);
    int getDamageReflectPer();
    int getAtkDebuffAddPer();
    int getDefDebuffAddPer();
    int getHelDebuffAddPer();
    long long getConvertBaseStatus(int);
    int getSkillGageUpPer();
    float getCriticalDamageRate();
    float getStrongElementDamageUp();
    int getCounterBadStatePer(int);
    bool judgeCounterBadState(int);
    cocos2d::CCMutableArray<BattleUnitBuff*>* getList(int);
    float getBaseBattleCrystalDropResistPer();
    float getPassiveBattleCrystalDropResistPer();
    float getBaseHeartCrystalDropResistPer();
    float getPassiveHeartCrystalDropResistPer();
    float getSparkBreakPer();
    int getSparkRecoverHp();
    float getDorainHp(int);
    cocos2d::CCMutableArray<BattleUnitBuff*>* getList();
    void* getDispList(int);
    void clear();
    void clear(cocos2d::CCMutableArray<BattleUnitBuff*>*);
    void clear(BattleUnitBuff*);
    bool isSubElement(int);
    void exitTurn();
    bool getMultiFieldBuffParamTotal(int, int);
    void updateMultiEnemy(bool, double);
    float getBraveBurstRagePer();
    void purgeBuffs(std::vector<int, std::allocator<int> >);
    float getAtkUpPer();
    float getDefUpPer();
    float getHealUpPer();
    float getHealReduction(int);
    float getCriticalUpPer();
    void decTurn();
    bool isTaunting();
    bool isStealth();
    bool isShielded();
    bool isScreened();
    int getShieldDefense();
    int getShieldHP();
    int getShieldElement();
    int getShieldMaxHP();
    void decShield(int, long long);
    int getScreenElement();
    long long getScreenHP();
    int getScreenDefense();
    int getScreenMaxHP();
    void decScreen(int, long long);
    float getDecDamagePer();
    // members
    char _p15[0x3];
    BattleUnit* m_18;
    cocos2d::CCMutableArray<BattleUnitBuff*>* m_20;
    bool m_28;
};
