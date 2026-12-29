#pragma once
// FrontierGateUtils: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FriendInfo;
class GameScene;
class UnitMst;
class UserUnitInfo;
class UserUnitSummonerInfoBase;
class FrontierGateUtils {
public:
    static void frontierEndClean(bool);
    static void frontierGateTopScene(GameScene*);
    static void* getFrontierGateMst(bool);
    static void* getFrontierGateInfo(bool);
    static void frontierGateBonusInfoSet(bool);
    static int nowFrontierGate(bool);
    static bool isFixPt();
    static std::string getFixPt();
    static bool isEntryData();
    static int entryCheck(GameScene*);
    static int entryCheckCost(std::vector<std::string, std::allocator<std::string > >, GameScene*);
    static int entryCheckRare(std::vector<std::string, std::allocator<std::string > >, GameScene*);
    static int entryCheckElement(std::vector<std::string, std::allocator<std::string > >, GameScene*);
    static bool entryCheckHr(std::vector<std::string, std::allocator<std::string > >, GameScene*);
    static int entryCheckSex(std::vector<std::string, std::allocator<std::string > >, GameScene*);
    static int entryCheckNumber(std::vector<std::string, std::allocator<std::string > >, GameScene*);
    static int entryCheckUnitCost(std::vector<std::string, std::allocator<std::string > >, GameScene*);
    static int getUnitRare(int);
    static int getUnitElement(int);
    static int getUnitSex(int);
    static void* getUnitMst(int);
    static void* getUnitInfo(int);
    static bool isEntryUnit(UnitMst*, UserUnitSummonerInfoBase const*);
    static int entryUnitRare(std::vector<std::string, std::allocator<std::string > > const&, int);
    static bool entryUnitElement(std::vector<std::string, std::allocator<std::string > > const&, int);
    static bool entryUnitSex(std::vector<std::string, std::allocator<std::string > > const&, int);
    static int entryUnitCost(std::vector<std::string, std::allocator<std::string > > const&, int);
    static int getEntryCostDown();
    static int entryNumberOver();
    static void dummySet();
    static void dummyDeck();
    static void dummyUnit();
    static void dummySupport();
    static void dummySupportCreate(std::string, std::string, int, std::string, std::string, std::string);
    static void dummyReward();
    static void dummyRewardCreate(int, int, std::string, int, std::string);
    static int isFGPlus(std::string);
    static bool isFGPlusPreBattle();
    static int checkFGPlusUnit(UserUnitInfo*);
    static int checkFGPlusOmniOnly(std::vector<std::string, std::allocator<std::string > >, int);
    static int checkFGPlusOmni(std::vector<std::string, std::allocator<std::string > >, int, int);
    static int checkFGPlusRare(std::vector<std::string, std::allocator<std::string > >, int);
    static int checkFGPlusElement(std::vector<std::string, std::allocator<std::string > >, int);
    static int checkFGPlusSex(std::vector<std::string, std::allocator<std::string > >, int);
    static int checkFGPlusUnitCost(std::vector<std::string, std::allocator<std::string > >, int);
    static int checkFGPlusFriend(FriendInfo*);
    static int checkFGPlusReinforcement(UserUnitInfo*);
    static void checkFGPlusCost(std::vector<std::string, std::allocator<std::string > >, int);
    static std::string getFGPlusUnitErrorString(int);
    static void* getFrontierGateSgMst(bool);
    static std::string getVectorOfAllowedElementsByDungeonID(std::string);
    static std::vector<int> getVectorOfAllowedElementsByMissionID(std::string);
    // members
    char _p0[0x8];
    void* m_8;
    void* m_10;
};
