#pragma once
// MissionUnitDropInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MissionUnitDropInfo : public cocos2d::CCObject {
public:
    MissionUnitDropInfo();
    ~MissionUnitDropInfo();
    int getGroupOrder();
    void setGroupOrder(int);
    std::string getUnitID();
    void setUnitID(std::string);
    int getUnitLevel();
    void setUnitLevel(int);
    int getUnitType();
    void setUnitType(int);
    std::string getExtraSkill();
    void setExtraSkill(std::string);
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    std::string m_20;
    int m_38;
    int m_3c;
    std::string m_40;
};
