#pragma once
// MonsterParty: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <EnemyParty.hpp>
class BattleDropUnit;
class BattleTreasure;
class BattleUnit;
class MonsterUnit;
class MonsterParty : public EnemyParty {
public:
    virtual void entry(); // 0x28
    virtual void initBattleChild(); // 0x68
    virtual bool isReady(); // 0x88
    MonsterParty();
    ~MonsterParty();
    void entryCampaign();
    void entryMonstersSandbag(std::string, bool, bool);
    void entryMonsters(std::string, bool, bool);
    void entryMimic(BattleTreasure*);
    void setMaterialDrop(MonsterUnit*, std::string);
    void setKarmaDrop(MonsterUnit*, int, int);
    void setZelDrop(MonsterUnit*, int, int);
    MonsterUnit* entryReinforcement(std::string, int, float, float, bool);
    void* entryReinforcementWithMonsterID(std::string, int, float, float, bool);
    int getMaxGroupOrder();
    void setMonsterName();
    void changeMonster(MonsterUnit*, std::string, bool);
    void setUnitDrop(MonsterUnit*, BattleDropUnit*, std::string);
    void* getMonsterList(std::string);
    void* getMonsterUnitList();
    void* getMonsterUnit(std::string);
    void nonUserTargetDel(BattleUnit*);
    std::string getMissionBgm();
    void moveBattlePosition();
    bool isBodyMainAlive();
    void monsterBreakInitPassiveParty(std::string, int);
    void multiWaitTimeClear(std::string);
    // members
    char _p15e[0x2];
    std::string m_160;
};
