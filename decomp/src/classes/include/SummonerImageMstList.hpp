#pragma once
// SummonerImageMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerImageMst;
class SummonerImageMstList : public cocos2d::CCObject {
public:
    static SummonerImageMstList* shared();
    SummonerImageMstList();
    ~SummonerImageMstList();
    void addObject(SummonerImageMst*);
    void removeAllObjects();
    int getCount();
    void* getObjectAtIndex(int);
    SummonerImageMst* getObject(int, int, std::string, std::string);
    SummonerImageMst* getObjectMySelf();
    void* getObjectAtImageID(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
