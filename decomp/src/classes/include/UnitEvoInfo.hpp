#pragma once
// UnitEvoInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitEvoInfo : public cocos2d::CCObject {
public:
    UnitEvoInfo();
    ~UnitEvoInfo();
    std::string getUnitID();
    void setUnitID(std::string);
    std::string getUserUnitID();
    void setUserUnitID(std::string);
    std::string getUnitIDBefore();
    void setUnitIDBefore(std::string);
    std::string getUserUnitIDBefore();
    void setUserUnitIDBefore(std::string);
    int getEvolutionType();
    void setEvolutionType(int);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
    int m_78;
};
