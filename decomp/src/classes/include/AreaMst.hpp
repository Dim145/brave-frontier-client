#pragma once
// AreaMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AreaMst : public cocos2d::CCObject {
public:
    AreaMst();
    ~AreaMst();
    std::string getAreaID();
    void setAreaID(std::string);
    std::string getAreaName();
    void setAreaName(std::string);
    int getAreaType();
    void setAreaType(int);
    int getDispOrder();
    void setDispOrder(int);
    std::string getImg();
    void setImg(std::string);
    std::string getAreaNameImg();
    void setAreaNameImg(std::string);
    std::string getNeedMissionID();
    void setNeedMissionID(std::string);
    std::string getDescription();
    void setDescription(std::string);
    bool isSpecial();
    void setScript(std::string);
    std::string getScript();
    void setLandID(std::string);
    std::string getLandID();
    void setPlayBgm(std::string);
    std::string getPlayBgm();
    bool isML();
    void setParentId(std::string);
    std::string getParentId();
    bool hasParentArea();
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
    std::string m_80;
    bool m_98;
    char _p99[0xf];
    void* m_a8;
    std::string m_b0;
    std::string m_c8;
    std::string m_e0;
    std::string m_f8;
};
