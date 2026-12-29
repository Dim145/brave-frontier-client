#pragma once
// DamageList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleDbbSelectScene;
class BattleUnit;
class DamageData;
class DamageParam;
class DamageList : public cocos2d::CCObject {
public:
    static DamageList* shared();
    DamageList();
    ~DamageList();
    void update();
    void setSparkEffect();
    void setImmuneEffect();
    void addObject(DamageData*);
    void removeAllObjects();
    void removeObjectsExcludeProcInc();
    int getCount();
    int getCount(int);
    void setDamage(int, BattleUnit*, BattleUnit*, int, float, float, DamageParam*, int);
    void setDamage(int, BattleUnit*, BattleUnit*, int, float, float, DamageParam*, int, int);
    void setDamage(int, BattleUnit*, BattleUnit*, int, float, float, DamageParam*, int, int, int);
    DamageData* setDamageDec(int, BattleUnit*, BattleUnit*, float, float, DamageParam*, int);
    DamageData* setDamageDec(int, BattleUnit*, BattleUnit*, float, float, DamageParam*, int, int);
    DamageData* setDamagePerDec(int, BattleUnit*, BattleUnit*, float, float, DamageParam*, int, int, int);
    void setRecover(int, BattleUnit*, BattleUnit*, float, float, DamageParam*, int);
    void arenaModHealingCap(int, BattleUnit*, DamageParam*);
    bool isActionUnit(BattleUnit*);
    bool isDamageUnit(BattleUnit*);
    bool isDamageTypeDecUnit(BattleUnit*);
    void addSpark(DamageData*);
    void* getSparkBonusElementAnim(int, int, int, int);
    void addImmune(DamageData*);
    bool isUnsetDamage(BattleUnit*);
    BattleDbbSelectScene* setItemUseFlg(bool);
    void onlySparkBonusElementAnim(bool, int);
    void delDamage(std::string);
    void delDamageUserUnidDis(std::string);
    void delSpark(std::string);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    bool m_28;
    char _p29[0x7];
    void* m_30;
    void* m_38;
    void* m_40;
};
