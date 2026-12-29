#pragma once
// ColosseumFormationMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ColosseumFormationMst;
class ColosseumFormationMstList : public cocos2d::CCObject {
public:
    static ColosseumFormationMstList* shared();
    ColosseumFormationMstList();
    ~ColosseumFormationMstList();
    void removeAllObjects();
    int getCount();
    void addObject(ColosseumFormationMst*);
    void* getObject(int);
    void* getObjectID(std::string);
    void* getObjectType(int);
    void* getList();
    // members
    char _p15[0x3];
    void* m_18;
};
