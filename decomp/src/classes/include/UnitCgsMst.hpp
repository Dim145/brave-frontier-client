#pragma once
// UnitCgsMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitCgsMst : public cocos2d::CCObject {
public:
    UnitCgsMst();
    ~UnitCgsMst();
    std::string getUnitID();
    void setUnitID(std::string);
    int getCgsType();
    void setCgsType(int);
    std::string getAnmCgs();
    void setAnmCgs(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    char _p34[0x4];
    std::string m_38;
};
