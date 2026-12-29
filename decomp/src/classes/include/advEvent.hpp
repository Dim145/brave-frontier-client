#pragma once
// advEvent: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AdventureLoad;
class advEvent {
public:
    void advConnect(cocos2d::CCMutableArray<AdventureLoad*>*);
    void advEffect(int, int, int);
    void advPlayBGM(int);
    void advPlaySE(int);
    // members
};
