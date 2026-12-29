#pragma once
// UnitCommentMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitCommentMst;
class UnitCommentMstList : public cocos2d::CCObject {
public:
    static UnitCommentMstList* shared();
    UnitCommentMstList();
    ~UnitCommentMstList();
    void addObject(UnitCommentMst*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    void* getObjectWithKey(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
