#pragma once
// AutobattleRecordManager: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AutobattleRecordManager {
public:
    struct Slot { int a; int b; int c; short d; };
    static AutobattleRecordManager* shared();
    AutobattleRecordManager();
    void loadAutoBattleScheme();
    void loadAutoBattleTimes();
    ~AutobattleRecordManager();
    bool getIsAutobattleRecordOn();
    void setIsAutobattleRecordOn(bool);
    int getActualAutoBattleScheme();
    void setActualAutoBattleScheme(int);
    void saveAutoBattleScheme();
    static std::string getShortActionName(int);
    int getIsApenAutoBattleSettingsFromMenuOption();
    void setIsApenAutoBattleSettingsFromMenuOption(int);
    int getIsFirstTimeOpen();
    void setIsFirstTimeOpen(int);
    int getMinRandomTime();
    void setMinRandomTime(int);
    int getMaxRandomTime();
    void setMaxRandomTime(int);
    void saveAutoBattleTimes();
    // members
    Slot m_0[8][6];
};
