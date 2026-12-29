#pragma once
// UnitSelectorGachaMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitSelectorGachaMst : public cocos2d::CCObject {
public:
    UnitSelectorGachaMst();
    ~UnitSelectorGachaMst();
    void setTicketId(std::string);
    std::string getTicketId();
    void setUnitList(std::string);
    std::string getUnitList();
    void setTicketImage(std::string);
    std::string getTicketImage();
    void setTicketName(std::string);
    std::string getTicketName();
    void setGachaGateId(std::string);
    std::string getGachaGateId();
    void setRequiredTickets(int);
    int getRequiredTickets();
    // members
    char _p15[0x3];
    std::string m_18;
    void* m_30;
    void* m_38;
    void* m_40;
    std::string m_48;
    std::string m_60;
    std::string m_78;
    int m_90;
};
