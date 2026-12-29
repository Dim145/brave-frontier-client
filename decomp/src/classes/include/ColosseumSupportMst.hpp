#pragma once
// ColosseumSupportMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ColosseumSupportMst : public cocos2d::CCObject {
public:
    ColosseumSupportMst();
    ~ColosseumSupportMst();
    std::string getSupportID();
    void setSupportID(std::string);
    std::string getName();
    void setName(std::string);
    int getSupportType();
    void setSupportType(int);
    std::string getProcessType();
    void setProcessType(std::string);
    std::string getProcessParam();
    void setProcessParam(std::string);
    std::string getDescription();
    void setDescription(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    int m_48;
    char _p4c[0x4];
    std::string m_50;
    std::string m_68;
    bool m_80;
    char _p81[0xf];
    void* m_90;
};
