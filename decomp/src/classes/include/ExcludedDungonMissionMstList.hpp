#pragma once
// ExcludedDungonMissionMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ExcludedDungonMissionMst;
class ExcludedDungonMissionMstList : public cocos2d::CCObject {
public:
    static ExcludedDungonMissionMstList* shared();
    ExcludedDungonMissionMstList();
    ~ExcludedDungonMissionMstList();
    void addObject(ExcludedDungonMissionMst*);
    void removeAllObjects();
    void* getCount();
    void* getObject(int);
    void* getObjectWithMissionID(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
