#pragma once
// FrontierGateMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FrontierGateMst;
class FrontierGateMstList : public cocos2d::CCObject {
public:
    virtual ~FrontierGateMstList();
    static FrontierGateMstList* shared();
    FrontierGateMstList();
    void removeAllObjects();
    int getCount();
    void addObject(FrontierGateMst*);
    void* getObject(int);
    void* getObjectwithFrogateID(std::string);
    void* getListNormal();
    void getFGPlusMstList();
    // members
    char _p15[0x3];
    void* m_18;
};
