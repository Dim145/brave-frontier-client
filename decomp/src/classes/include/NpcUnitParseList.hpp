#pragma once
// NpcUnitParseList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class NpcUnitParse;
class NpcUnitParseList : public cocos2d::CCObject {
public:
    NpcUnitParseList(std::string);
    void parse(std::string);
    ~NpcUnitParseList();
    void removeAllObjects();
    void addObject(NpcUnitParse*);
    int getCount();
    NpcUnitParse* getObject(int);
    void* getObjectWithUserUnitID(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
