#pragma once
// ExtraPassiveSkillMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ExtraPassiveSkillMst : public cocos2d::CCObject {
public:
    virtual int getGroupID() const; // 0x28
    virtual void setGroupID(int); // 0x30
    virtual int getPriority() const; // 0x38
    virtual void setPriority(int); // 0x40
    virtual int getSkillType() const; // 0x48
    virtual void setSkillType(int); // 0x50
    virtual int getRare() const; // 0x58
    virtual void setRare(int); // 0x60
    ExtraPassiveSkillMst();
    ~ExtraPassiveSkillMst();
    std::string getSkillID();
    void setSkillID(std::string);
    std::string getSkillName();
    void setSkillName(std::string);
    std::string getSkillNameS();
    void setSkillNameS(std::string);
    std::string getTermParam();
    void setTermParam(std::string);
    std::string getProcessID();
    void setProcessID(std::string);
    std::string getProcessParam();
    void setProcessParam(std::string);
    void setTarget(int);
    int getTarget();
    std::string getDescription();
    void setDescription(std::string);
    std::vector<int> getProcessIDList();
    std::vector<int> getProcessTargetList();
    std::vector<std::string> getProcessParamList();
    std::vector<std::string> getTermList();
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    bool m_48;
    char _p49[0xf];
    void* m_58;
    std::string m_60;
    std::string m_78;
    std::string m_90;
    int m_a8;
    char _pac[0x4];
    bool m_b0;
    char _pb1[0xf];
    void* m_c0;
    int m_c8;
    int m_cc;
    int m_d0;
    int m_d4;
};
