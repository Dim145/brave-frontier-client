#pragma once
// UserAchievementInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserAchievementInfo : public cocos2d::CCObject {
public:
    UserAchievementInfo();
    ~UserAchievementInfo();
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0xc];
    static UserAchievementInfo* shared() { static UserAchievementInfo* pInstance = nullptr; if (!pInstance) pInstance = new UserAchievementInfo(); return pInstance; }
};
