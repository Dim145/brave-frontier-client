#pragma once
// BattleUnitDropMaterial: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleUnitDropMaterial : public cocos2d::CCObject {
public:
    BattleUnitDropMaterial();
    ~BattleUnitDropMaterial();
    float getDropPer();
    void setDropPer(float);
    std::string getItemID();
    void setItemID(std::string);
    int getDropRest();
    void setDropRest(int);
    void decDropRest(int);
    // members
    char _p15[0x3];
    float m_18;
    bool m_1c;
    char _p1d[0x2];
    bool m_1f;
    float m_20;
    char _p24[0x4];
    std::string m_28;
    SafeInt m_40;
};
