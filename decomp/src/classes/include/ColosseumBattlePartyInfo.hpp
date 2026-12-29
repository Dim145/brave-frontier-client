#pragma once
// ColosseumBattlePartyInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ColosseumBattlePartyInfo : public cocos2d::CCObject {
public:
    static ColosseumBattlePartyInfo* shared();
    ColosseumBattlePartyInfo();
    void clear();
    ~ColosseumBattlePartyInfo();
    std::string getAtkPartyInfo();
    void setAtkPartyInfo(std::string);
    std::string getDefpartyInfo();
    void setDefpartyInfo(std::string);
    std::string getUserUnitInfo();
    void setUserUnitInfo(std::string);
    std::string getAtkFormationID();
    void setAtkFormationID(std::string);
    std::string getAtkSupportID();
    void setAtkSupportID(std::string);
    std::string getDefFormationID();
    void setDefFormationID(std::string);
    std::string getDefSupportID();
    void setDefSupportID(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
    std::string m_78;
    std::string m_90;
    std::string m_a8;
};
