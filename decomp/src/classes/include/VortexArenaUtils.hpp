#pragma once
// VortexArenaUtils: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitInfo;
class VortexArenaUtils {
public:
    static int checkUnitConstraint(UserUnitInfo*);
    static int checkCondition(std::string, std::string, std::string, std::string);
    static std::string getUnitConditionValue(UserUnitInfo*, std::string);
    static std::string generateConstraintErrorMessage(int);
    // members
    char _p0[0x8];
    void* m_8;
};
