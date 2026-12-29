#pragma once
// MissionDropInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MissionDropInfo;
class MissionDropInfoList : public cocos2d::CCObject {
public:
    static MissionDropInfoList* shared();
    MissionDropInfoList();
    ~MissionDropInfoList();
    void addObject(MissionDropInfo*);
    void removeAllObjects();
    void* getCount();
    MissionDropInfo* getObject(int);
    void parse(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
