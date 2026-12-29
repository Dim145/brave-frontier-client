#pragma once
// UnitFEGategoryMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitFEGategoryMst : public cocos2d::CCObject {
public:
    UnitFEGategoryMst();
    ~UnitFEGategoryMst();
    std::string getUnitID();
    void setUnitID(std::string);
    std::string getCategoryID();
    void setCategoryID(std::string);
    std::string getCategoryName();
    void setCategoryName(std::string);
    int getDisporder();
    void setDisporder(int);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    bool m_48;
    char _p49[0xf];
    void* m_58;
    int m_60;
};
