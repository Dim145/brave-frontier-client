#pragma once
// BattleMonsterGroupMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleMonsterGroupMst : public cocos2d::CCObject {
public:
    BattleMonsterGroupMst();
    ~BattleMonsterGroupMst();
    std::string getBattleMonsterGroupID();
    void setBattleMonsterGroupID(std::string);
    std::string getMonsterID();
    void setMonsterID(std::string);
    std::string getPosition();
    void setPosition(std::string);
    std::string getItemDrop();
    void setItemDrop(std::string);
    std::string getUnitDrop();
    void setUnitDrop(std::string);
    std::string getTreasureDrop();
    void setTreasureDrop(std::string);
    void setGroupOrder(int);
    int getGroupOrder();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
    std::string m_78;
    std::string m_90;
    int m_a8;
};
