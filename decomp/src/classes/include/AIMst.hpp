#pragma once
// AIMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AITerm;
class AIMst : public cocos2d::CCObject {
public:
    AIMst();
    ~AIMst();
    std::string getAiID();
    void setAiID(std::string);
    int getPriority();
    void setPriority(int);
    int getActTarget();
    void setActTarget(int);
    std::string getSearchTerm();
    void setSearchTerm(std::string);
    std::string getActionID();
    void setActionID(std::string);
    float getPercent();
    void setPercent(float);
    void setActTermParams(std::string);
    void parseAITerm(std::string);
    cocos2d::CCMutableArray<AITerm*>* getActTermList();
    cocos2d::CCMutableArray<AITerm*>* getPartyActTermList();
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
    std::string m_38;
    std::string m_50;
    float m_68;
    char _p6c[0x4];
    bool m_70;
    char _p71[0xf];
    void* m_80;
    std::string m_88;
};
