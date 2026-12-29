#pragma once
// RaidWorldMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidWorldMst : public cocos2d::CCObject {
public:
    RaidWorldMst();
    ~RaidWorldMst();
    std::string getWorldID();
    void setWorldID(std::string);
    std::string getWorldName();
    void setWorldName(std::string);
    std::string getURL();
    void setURL(std::string);
    std::string getDB();
    void setDB(std::string);
    int getIntervalSec();
    void setIntervalSec(int);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
    int m_78;
};
