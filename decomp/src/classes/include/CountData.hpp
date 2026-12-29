#pragma once
// CountData: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CountData : public cocos2d::CCObject {
public:
    virtual ~CountData();
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    CountData() { m_18 = ""; m_30 = 0; }
    void setName(std::string v) { m_18 = v; }
    void setCount(int v) { m_30 = v; }
    int getCount() { return m_30; }
    std::string getName() { return m_18; }
};
