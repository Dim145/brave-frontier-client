#pragma once
// MedalMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MedalMst : public cocos2d::CCObject {
public:
    virtual std::string getMedalID() const; // 0x28
    virtual void setMedalID(std::string); // 0x30
    virtual std::string getMedalName() const; // 0x38
    virtual void setMedalName(std::string); // 0x40
    virtual std::string getThumImg() const; // 0x48
    virtual void setThumImg(std::string); // 0x50
    virtual int getPossessionLimit() const; // 0x58
    virtual void setPossessionLimit(int); // 0x60
    MedalMst();
    ~MedalMst();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    int m_60;
};
