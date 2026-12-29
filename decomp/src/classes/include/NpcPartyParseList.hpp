#pragma once
// NpcPartyParseList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class NpcPartyParse;
class NpcPartyParseList : public cocos2d::CCObject {
public:
    NpcPartyParseList(std::string);
    void parse(std::string);
    ~NpcPartyParseList();
    void removeAllObjects();
    void addObject(NpcPartyParse*);
    int getCount();
    NpcPartyParse* getObject(int);
    void* getObjectOrder(int);
    NpcPartyParse* getObjectWithUserUnitID(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
