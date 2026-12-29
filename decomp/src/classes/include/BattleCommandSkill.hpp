#pragma once
// BattleCommandSkill: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleUnit;
class BattleCommandSkill : public cocos2d::CCObject {
public:
    BattleCommandSkill();
    ~BattleCommandSkill();
    std::string getSkillID();
    void setSkillID(std::string);
    int getStartFrame();
    void setStartFrame(int);
    void decStartFrame(int);
    int getRange();
    void setRange(int);
    int getTarget();
    void setTarget(int);
    std::string getEffectFrame();
    void setEffectFrame(std::string);
    std::string getDamageFrame();
    void setDamageFrame(std::string);
    int getProcessID();
    void setProcessID(int);
    std::string getProcessParam();
    void setProcessParam(std::string);
    void addTarget(BattleUnit*);
    void addTarget(cocos2d::CCMutableArray<BattleUnit*>*);
    void removeTargetList();
    int getTargetCnt();
    void* getTarget(int);
    cocos2d::CCMutableArray<BattleUnit*>* getTargetList();
    void addRandomSeed(int);
    int getRandomSeed(int);
    void setTargetArea(int);
    int getTargetArea();
    void shiftTargetToFront(BattleUnit*);
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
    int m_38;
    char _p3c[0x4];
    std::string m_40;
    std::string m_58;
    int m_70;
    char _p74[0x4];
    std::string m_78;
    int m_90;
    char _p94[0x4];
    void* m_98;
    void* m_a0;
};
