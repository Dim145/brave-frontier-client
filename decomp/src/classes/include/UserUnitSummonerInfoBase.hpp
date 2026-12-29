#pragma once
// UserUnitSummonerInfoBase: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <UserUnitInfoBase.hpp>
class UserUnitSummonerInfoBase : public UserUnitInfoBase {
public:
    virtual ~UserUnitSummonerInfoBase();
    virtual bool isSummoner() const; // 0x78
    void copy(UserUnitSummonerInfoBase const&);
    // members
    void* m_250;
    int m_258;
    char _p25c[0x4];
    std::string m_260;
    std::string m_278;
    void* m_290;
    std::string m_298;
    std::string m_2b0;
};
