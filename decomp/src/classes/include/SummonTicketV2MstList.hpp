#pragma once
// SummonTicketV2MstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonTicketV2Mst;
class SummonTicketV2MstList : public cocos2d::CCObject {
public:
    static SummonTicketV2MstList* shared();
    SummonTicketV2MstList();
    ~SummonTicketV2MstList();
    void removeAllObjects();
    void addObject(SummonTicketV2Mst*);
    int getCount();
    SummonTicketV2Mst* getObject(int);
    // members
    char _p15[0x3];
    void* m_18;
};
