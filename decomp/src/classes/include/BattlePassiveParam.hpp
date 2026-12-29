#pragma once
// BattlePassiveParam: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattlePassiveParam : public cocos2d::CCObject {
public:
    virtual int getPassiveIndex() const; // 0x28
    virtual void setPassiveIndex(int); // 0x30
    BattlePassiveParam();
    ~BattlePassiveParam();
    void create(int, std::string);
    int getProcID();
    float getParam(int);
    int getIntParam(int);
    std::string getStrParam(int);
    int getParamSize();
    bool isLeaderSkill();
    void setLeaderSkillFlg(bool);
    bool isFrogateFlg();
    void setFrogateFlg(bool);
    int getPassiveType();
    void setPassiveType(int);
    std::string getUseUserDisID();
    void setUseUserDisID(std::string);
    bool isSphereFlg();
    void setSphereFlg(bool);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    void* m_28;
    int m_30;
    bool m_34;
    bool m_35;
    char _p36[0x2];
    int m_38;
    char _p3c[0x4];
    std::string m_40;
    bool m_58;
    char _p59[0x3];
    int m_5c;
};
