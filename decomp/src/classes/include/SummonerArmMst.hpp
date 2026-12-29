#pragma once
// SummonerArmMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SummonerArmMst : public cocos2d::CCObject {
public:
    SummonerArmMst();
    ~SummonerArmMst();
    void setSummonerArmID(std::string);
    std::string getSummonerArmID();
    void setSummonerArmName(std::string);
    std::string getSummonerArmName();
    void setGettingType(int);
    int getGettingType();
    void setRare(int);
    int getRare();
    void setImgThum(std::string);
    std::string getImgThum();
    void setDescription(std::string);
    std::string getDescription();
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    int m_48;
    int m_4c;
    std::string m_50;
    bool m_68;
    char _p69[0xf];
    void* m_78;
};
