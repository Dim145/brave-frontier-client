#pragma once
// DbbMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DbbMst;
class DbbMstList : public cocos2d::CCObject {
public:
    static DbbMstList* shared();
    DbbMstList();
    ~DbbMstList();
    void addDummy();
    void addObject(DbbMst*);
    DbbMst* getDbbMstById(std::string);
    std::string getDbbMstByFirstUnitId(std::string);
    std::string getDbbMstBySecondUnitId(std::string);
    void removeAllObjects();
    int getCount();
    std::string getKeys();
    DbbMst* getDbbMstByUnitIdsCombo(std::string, std::string);
    std::vector<void*> getDbbMstListByUnitId(std::string);
    // members
    char _p15[0x3];
    void* m_18;
    std::string m_20;
    std::string m_38;
};
