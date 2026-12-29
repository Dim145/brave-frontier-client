#pragma once
// ColosseumFormationMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ColosseumFormationMst : public cocos2d::CCObject {
public:
    ColosseumFormationMst();
    ~ColosseumFormationMst();
    std::string getFormationID();
    void setFormationID(std::string);
    std::string getFormationName();
    void setFormationName(std::string);
    int getDeckType();
    void setDeckType(int);
    int getElement();
    void setElement(int);
    std::string getSupportParam();
    void setSupportParam(std::string);
    std::string getIconList();
    void setIconList(std::string);
    std::string getDescription();
    void setDescription(std::string);
    std::string getImg(bool);
    std::string getSupportParamIndex(int);
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    int m_48;
    int m_4c;
    std::string m_50;
    std::string m_68;
    bool m_80;
    char _p81[0xf];
    void* m_90;
    bool m_98;
    char _p99[0xf];
    void* m_a8;
};
