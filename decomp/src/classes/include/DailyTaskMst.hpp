#pragma once
// DailyTaskMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DailyTaskMst : public cocos2d::CCObject {
public:
    DailyTaskMst();
    ~DailyTaskMst();
    void setTypeKey(std::string);
    std::string getTypeKey();
    void setTypeTitle(std::string);
    std::string getTypeTitle();
    void setTypeDescription(std::string);
    std::string getTypeDescription();
    void convertTypeDescription();
    void setTaskCount(int);
    int getTaskCount();
    void setTaskBravePoints(int);
    int getTaskBravePoints();
    void setBravePointsTotal(int);
    int getBravePointsTotal();
    void setBravePoints(int);
    int getBravePoints();
    void setTaskAreaIds(std::string);
    std::string getTaskAreaIds();
    void setTimesCompleted(int);
    int getTimesCompleted();
    std::string getImageName();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    int m_60;
    int m_64;
    int m_68;
    int m_6c;
    std::string m_70;
    int m_88;
    bool m_8c;
};
