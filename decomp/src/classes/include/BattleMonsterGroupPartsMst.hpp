#pragma once
// BattleMonsterGroupPartsMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleMonsterGroupPartsMst : public cocos2d::CCObject {
public:
    BattleMonsterGroupPartsMst();
    ~BattleMonsterGroupPartsMst();
    void setBattleMonsterGroupID(std::string);
    std::string getBattleMonsterGroupID();
    std::string getMonsterID();
    void setMonsterID(std::string);
    int getMainBodyFlg();
    void setMainBodyFlg(int);
    int getZOrder();
    void setZOrder(int);
    std::string getImgAnime();
    void setImgAnime(std::string);
    std::string getImgCgg();
    void setImgCgg(std::string);
    std::string getImgCgs();
    void setImgCgs(std::string);
    void setTargetArea(std::string);
    std::string getTargetArea();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
    int m_4c;
    std::string m_50;
    std::string m_68;
    std::string m_80;
    std::string m_98;
};
