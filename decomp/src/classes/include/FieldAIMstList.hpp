#pragma once
// FieldAIMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FieldAIMst;
class FieldAIMstList : public cocos2d::CCObject {
public:
    static FieldAIMstList* shared();
    FieldAIMstList();
    ~FieldAIMstList();
    void removeAllObjects();
    int getCount();
    void addObject(FieldAIMst*);
    void* getObject(int);
    void* getObjectID(std::string);
    void* getList();
    // members
    char _p15[0x3];
    void* m_18;
};
