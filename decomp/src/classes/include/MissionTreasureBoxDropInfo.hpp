#pragma once
// MissionTreasureBoxDropInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MissionTreasureBoxDropInfo : public cocos2d::CCObject {
public:
    MissionTreasureBoxDropInfo();
    ~MissionTreasureBoxDropInfo();
    int getGroupOrder();
    void setGroupOrder(int);
    int getTreasureBoxType();
    void setTreasureBoxType(int);
    int getTargetType();
    void setTargetType(int);
    std::string getTargetID();
    void setTargetID(std::string);
    int getTargetNum();
    void setTargetNum(int);
    bool isMimic();
    bool isDropZel();
    bool isDropKarma();
    bool isDropBattleCrystal();
    int isDropItem();
    void setMimicParams(std::string);
    std::string getMimicParams();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    char _p24[0x4];
    std::string m_28;
    int m_40;
    char _p44[0x4];
    std::string m_48;
};
