#pragma once
// BattlePartyPassive: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattlePartyPassive : public cocos2d::CCObject {
public:
    virtual int getParentID() const; // 0x28
    virtual void setParentID(int); // 0x30
    virtual int getGroupID() const; // 0x38
    virtual void setGroupID(int); // 0x40
    virtual int getPriority() const; // 0x48
    virtual void setPriority(int); // 0x50
    virtual int getProcessID() const; // 0x58
    virtual void setProcessID(int); // 0x60
    virtual std::string getProcessParam() const; // 0x68
    virtual void setProcessParam(std::string); // 0x70
    virtual bool getFrogateFlg() const; // 0x78
    virtual void setFrogateFlg(bool); // 0x80
    virtual bool getLeaderSkillFlg() const; // 0x88
    virtual void setLeaderSkillFlg(bool); // 0x90
    virtual int getPassiveType() const; // 0x98
    virtual void setPassiveType(int); // 0xa0
    virtual std::string getUseUserDisID() const; // 0xa8
    virtual void setUseUserDisID(std::string); // 0xb0
    BattlePartyPassive();
    ~BattlePartyPassive();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    std::string m_28;
    bool m_40;
    bool m_41;
    char _p42[0x2];
    int m_44;
    std::string m_48;
};
