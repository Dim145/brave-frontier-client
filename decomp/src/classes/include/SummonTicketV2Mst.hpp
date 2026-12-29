#pragma once
// SummonTicketV2Mst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonTicketV2Mst : public cocos2d::CCObject {
public:
    SummonTicketV2Mst();
    ~SummonTicketV2Mst();
    void setImage(std::string);
    std::string getImage();
    void setName(std::string);
    std::string getName();
    std::string getSummonTicketV2Id();
    void setSummonTicketV2Id(std::string);
    void setTargetGachaId(std::string);
    void setRequiredTickets(int);
    int getRequiredTickets();
    std::string getTargetGachaId();
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    std::string m_48;
    std::string m_60;
    int m_78;
};
