#include "cocos2d.h"
#include "CCMutableArray.h"

using namespace cocos2d;

class CommonUtils
{
public:
    static float getPercent(float max, float value);
};

class BattleUnit
{
public:
    long getTotalMaxHp();
    long getHp();
};

class BattlePassiveParam
{
public:
    float getParam(int index);
    int getIntParam(int index);
};

class BattleUnitPassive : public CCObject
{
public:
    CCMutableArray<BattlePassiveParam *> *getList(int type);
    float getAttackSkillUpPerByHpCondition(int index);

private:
    char m_pad[0x10];
    BattleUnit *m_unit; // 0x28
};

float BattleUnitPassive::getAttackSkillUpPerByHpCondition(int index)
{
    float ret = 0.0f;
    CCMutableArray<BattlePassiveParam *> *list = getList(103);
    for (int i = 0; i < list->count(); i++) {
        BattlePassiveParam *param = list->getObjectAtIndex(i);
        BattleUnit *unit = m_unit;
        float hpPer = CommonUtils::getPercent(unit->getTotalMaxHp(), unit->getHp());
        int condType = param->getIntParam(4);
        float condPer = param->getParam(3);
        if (condType == 1) {
            if (hpPer >= condPer)
                ret += param->getParam(index);
        } else {
            if (hpPer < condPer)
                ret += param->getParam(index);
        }
    }
    return ret;
}
