#pragma once
// CampaignRewardBonusInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignRewardBonusInfo : public cocos2d::CCNode {
public:
    CampaignRewardBonusInfo();
    ~CampaignRewardBonusInfo();
    std::string getRewardID();
    void setRewardID(std::string);
    int getPresentType();
    void setPresentType(int);
    std::string getTargetID();
    void setTargetID(std::string);
    int getTargetCnt();
    void setTargetCnt(int);
    std::string getTargetParam();
    void setTargetParam(std::string);
    int getRewardType();
    void setRewardType(int);
    std::string getRewardParam();
    void setRewardParam(std::string);
    // members
    char _p15c[0x4];
    std::string m_160;
    int m_178;
    char _p17c[0x4];
    std::string m_180;
    int m_198;
    char _p19c[0x4];
    std::string m_1a0;
    int m_1b8;
    char _p1bc[0x4];
    std::string m_1c0;
};
