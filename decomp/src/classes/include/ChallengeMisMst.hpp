#pragma once
// ChallengeMisMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ChallengeMisMst : public cocos2d::CCObject {
public:
    ChallengeMisMst();
    ~ChallengeMisMst();
    std::string getMissionID();
    void setMissionID(std::string);
    std::string getEntryTerm();
    void setEntryTermt(std::string);
    void setEntryTermtList(std::string);
    std::string getScoreRate();
    void setScoreRate(std::string);
    std::string getScoreLimit();
    void setScoreLimit(std::string);
    int getItemFlag();
    void setItemFlag(int);
    std::vector<std::string> getEntryTermtList();
    void setEntryTermtListAdd(std::string);
    std::string getUrl();
    void setUrl(std::string);
    std::string getDescription();
    void setDescription(std::string);
    std::string getBonusParam();
    void setBonusParam(std::string);
    std::string getComment();
    void setComment(std::string);
    std::string getFixPt();
    void setFixPt(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    void* m_48;
    void* m_50;
    char _p58[0x8];
    std::string m_60;
    std::string m_78;
    int m_90;
    char _p94[0x4];
    std::string m_98;
    bool m_b0;
    char _pb1[0xf];
    void* m_c0;
    std::string m_c8;
    std::string m_e0;
    bool m_f8;
    char _pf9[0xf];
    void* m_108;
};
