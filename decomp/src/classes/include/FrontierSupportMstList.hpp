#pragma once
// FrontierSupportMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FrontierSupportMst;
class FrontierSupportMstList : public cocos2d::CCObject {
public:
    static FrontierSupportMstList* shared();
    FrontierSupportMstList();
    ~FrontierSupportMstList();
    int getCount();
    void addObject(FrontierSupportMst*);
    void removeAllObjects();
    void* getObject(int);
    void* getObjectID(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
