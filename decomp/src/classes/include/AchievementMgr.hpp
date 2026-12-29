#pragma once
// AchievementMgr: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AchievementMgr {
public:
    static AchievementMgr* shared();
    AchievementMgr();
    ~AchievementMgr();
    void checkAllAchievements();
    void unitLevelUp(int);
    void unlockAchievementAllFiveStarUnits();
    void unlockAchievementAllSixStarUnits();
    void tutorialCompleted();
    void unitEvolved(int);
    void arenaRankAchieved(int);
    void questCleared(int);
    // members
};
