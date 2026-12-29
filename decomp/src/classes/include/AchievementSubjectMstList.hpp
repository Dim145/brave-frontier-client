#pragma once
// AchievementSubjectMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AchievementSubjectMst;
class AchievementSubjectMstList {
public:
    static AchievementSubjectMstList* shared();
    void removeAllObjects();
    void addObject(AchievementSubjectMst*);
    void* get(int);
    void* find(char const*);
    int getCount() const;
    // members
    char _p0[0x8];
    void* m_8;
    void* m_10;
};
