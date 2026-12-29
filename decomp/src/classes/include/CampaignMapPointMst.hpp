#pragma once
// CampaignMapPointMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class CampaignMapPointMst : public cocos2d::CCObject {
public:
    CampaignMapPointMst();
    ~CampaignMapPointMst();
    std::string getMissionID();
    void setMissionID(std::string);
    int getPointNum();
    void setPointNum(int);
    std::string getPointName();
    void setPointName(std::string);
    int getPointX();
    void setPointX(int);
    int getPointY();
    void setPointY(int);
    std::string getBattleImg();
    void setBattleImg(std::string);
    std::string getBattleEffect();
    void setBattleEffect(std::string);
    std::string getBattleBgm();
    void setBattleBgm(std::string);
    std::string getConditionedFlag();
    void setConditionedFlag(std::string);
    bool getPermitNew();
    void setPermitNew(bool);
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    int m_48;
    char _p4c[0x4];
    bool m_50;
    char _p51[0xf];
    void* m_60;
    int m_68;
    int m_6c;
    std::string m_70;
    std::string m_88;
    std::string m_a0;
    std::string m_b8;
    bool m_d0;
};
