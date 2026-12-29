#pragma once
// GuildUtils: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameScene;
class GuildUtils {
public:
    static void loadDummyData();
    static long long createGuardianAnimation(int, int, int, int, int, bool, float);
    static void getMonsterMstFromGuildGuardianPartMst(std::string);
    static void createUnitMstForGuildGuardians();
    static void createMonsterMstForGuildGuardiansInRoom();
    static void* getGuildOutpostBuff(int);
    static void createMonsterMstForBattleGuardian(int);
    static void createAIMstForGuildGuardians();
    static bool replaceWithSuccessFlag(std::string&, std::string const&, std::string const&);
    static void createAIMstForBattleGuardian(int);
    static void initGuildRaidBattle();
    static bool roomInfoUpDate();
    static void questTimeCount(GameScene*, int);
    // members
};
