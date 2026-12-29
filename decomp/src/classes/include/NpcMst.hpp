#pragma once
// NpcMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class NpcMst : public cocos2d::CCObject {
public:
    NpcMst();
    ~NpcMst();
    std::string getNpcID();
    void setNpcID(std::string);
    std::string getHandleName();
    void setHandleName(std::string);
    std::string getTeamInfo();
    void setTeamInfo(std::string);
    std::string getPartyInfo();
    void setPartyInfo(std::string);
    std::string getUnitInfo();
    void setUnitInfo(std::string);
    std::string getArenaRankID();
    void setArenaRankID(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    std::string m_48;
    std::string m_60;
    std::string m_78;
    std::string m_90;
};
