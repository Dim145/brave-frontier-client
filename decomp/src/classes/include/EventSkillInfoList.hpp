#pragma once
// EventSkillInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class EventSkillInfo;
class EventSkillInfoList : public cocos2d::CCObject {
public:
    static EventSkillInfoList* shared();
    EventSkillInfoList();
    ~EventSkillInfoList();
    void addObject(EventSkillInfo*);
    void removeAllObject();
    int getCount();
    void* getObject(int);
    void addDummy();
    // members
    char _p15[0x3];
    void* m_18;
};
