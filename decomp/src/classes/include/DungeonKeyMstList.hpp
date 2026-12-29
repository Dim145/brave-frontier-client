#pragma once
// DungeonKeyMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DungeonKeyMst;
class DungeonMst;
class DungeonKeyMstList : public cocos2d::CCObject {
public:
    static DungeonKeyMstList* shared();
    DungeonKeyMstList();
    ~DungeonKeyMstList();
    void addObject(DungeonKeyMst*);
    void removeAllObjects();
    int getCount();
    DungeonKeyMst* getObject(std::string);
    DungeonKeyMst* getObjectAtIndex(int);
    void* getObjectList();
    void* getObjectAtDungeonMst(DungeonMst*);
    int getValidCount();
    // members
    char _p15[0x3];
    void* m_18;
};
