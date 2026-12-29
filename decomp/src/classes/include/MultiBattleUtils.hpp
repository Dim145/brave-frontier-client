#pragma once
// MultiBattleUtils: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MultiBattleUtils {
public:
    static void init();
    static void SkillCutinSet(BattleUnit*, int, bool, bool, bool, int);
    static bool isSkillCutinData(int);
    static int maxCutinZorder();
    static void SkillCutinShifted(bool);
    static void mbbSkillCutinSet(BattleUnit*, int, int, int, int);
    static bool isSkillCutinData();
    static void SkillCutinDel();
    static void SkillCutinDel(bool);
    static int getScreenWidth();
    static void labelsAimePause();
    static void labelsAimeFadeOut();
    // members
};
