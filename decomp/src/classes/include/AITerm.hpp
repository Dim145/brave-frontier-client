#pragma once
// AITerm: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AITerm : public cocos2d::CCObject {
public:
    AITerm();
    ~AITerm();
    std::string getTermID();
    void setTermID(std::string);
    const std::string& getIntParam();
    std::string getParam();
    void setParam(std::string);
    void setTargetID(int);
    int getTargetID();
    void setTargetParam(std::string);
    std::string getTargetParam();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
    char _p4c[0x4];
    std::string m_50;
};
