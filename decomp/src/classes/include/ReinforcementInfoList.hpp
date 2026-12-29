#pragma once
// ReinforcementInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ReinforcementInfo;
class ReinforcementInfoList : public cocos2d::CCObject {
public:
    static ReinforcementInfoList* shared();
    ReinforcementInfoList();
    ~ReinforcementInfoList();
    void addObject(ReinforcementInfo*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    ReinforcementInfo* getObjectWithUserID(std::string);
    ReinforcementInfo* getObjectWithUserID(std::string, int);
    void removeObjectAtIndex(int);
    // members
    char _p15[0x3];
    void* m_18;
};
