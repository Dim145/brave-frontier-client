#pragma once
// UnitEvoMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitEvoMst : public cocos2d::CCObject {
public:
    UnitEvoMst();
    ~UnitEvoMst();
    std::string getUnitID();
    void setUnitID(std::string);
    std::string getEvoUnitID();
    void setEvoUnitID(std::string);
    int getEvoType();
    void setEvoType(int);
    int getAmount();
    void setAmount(int);
    int getKarma();
    void setKarma(int);
    void addElemUnit(std::string);
    cocos2d::CCMutableArray<cocos2d::CCString*>* getElemList();
    void addElemType(std::string);
    cocos2d::CCMutableArray<cocos2d::CCString*>* getElemTypeList();
    void addElemID(std::string);
    cocos2d::CCMutableArray<cocos2d::CCString*>* getElemIDList();
    void addElemTypeID(std::string, std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    SafeInt m_48;
    SafeInt m_54;
    int m_60;
    char _p64[0x4];
    void* m_68;
    void* m_70;
    void* m_78;
};
