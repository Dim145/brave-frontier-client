#pragma once
// GeneralEventMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GeneralEventMst;
class GeneralEventMstList : public cocos2d::CCObject {
public:
    static GeneralEventMstList* shared();
    GeneralEventMstList();
    ~GeneralEventMstList();
    void addObject(GeneralEventMst*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    void* getObject(int, int);
    void* getObject(int, int, std::string);
    void* getObjectAtIndex(int);
    void* getObjectWithGeneralEventID(std::string const&);
    std::string getResouceFiles();
    std::string getReelAddImg(int);
    void* getArenaCamp();
    void* getColosseumCamp();
    // members
    char _p15[0x3];
    void* m_18;
};
