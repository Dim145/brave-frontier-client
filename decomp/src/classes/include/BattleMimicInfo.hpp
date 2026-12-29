#pragma once
// BattleMimicInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleMimicInfo : public cocos2d::CCObject {
public:
    BattleMimicInfo();
    ~BattleMimicInfo();
    std::string getMonsterGroupID();
    void setMonsterGroupID(std::string);
    int getAppearPer();
    void setAppearPer(int);
    void setDropUnitID(std::string);
    std::string getDropUnitID();
    void setDropUnitType(int);
    int getDropUnitType();
    void setDropUnitLevel(int);
    int getDropUnitLevel();
    std::string getDropExtraSkill();
    void setDropExtraSkill(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    SafeInt m_30;
    char _p3c[0x4];
    std::string m_40;
    int m_58;
    int m_5c;
    std::string m_60;
};
