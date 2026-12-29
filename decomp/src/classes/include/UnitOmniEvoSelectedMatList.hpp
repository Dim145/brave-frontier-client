#pragma once
// UnitOmniEvoSelectedMatList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitOmniEvoSelectedMatList : public cocos2d::CCObject {
public:
    virtual std::string getSelectedBaseUserUnitID() const; // 0x28
    virtual void setSelectedBaseUserUnitID(std::string); // 0x30
    static UnitOmniEvoSelectedMatList* shared();
    UnitOmniEvoSelectedMatList();
    ~UnitOmniEvoSelectedMatList();
    void addUnit(std::string);
    void addDupUnit(std::string);
    void addEleShard(std::string, int);
    void addItem(std::string, int);
    void* getUnitArray();
    void* getDupUnitArray();
    void* getEleShardDict();
    void* getItemDict();
    void removeAllData();
    // members
    char _p15[0x3];
    std::string m_18;
    void* m_30;
    void* m_38;
    void* m_40;
    void* m_48;
};
