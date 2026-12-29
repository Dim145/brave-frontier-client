#pragma once
// CrashlyticsUtil: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CrashlyticsUtil {
public:
    void crashlyticsSetUserIdentifier(std::string);
    void crashlyticsSetUserName(std::string);
    void crashlyticsForceCrash();
    static void crashlyticsCustomLog(std::string, std::string);
    // members
};
