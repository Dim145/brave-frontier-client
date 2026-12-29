#pragma once
// UserUnitInfoBase: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitInfoBase : public cocos2d::CCObject {
public:
    virtual void setUserUnitID(std::string const&); // 0x28
    virtual const std::string& getUserUnitID() const; // 0x30
    virtual void setSkillLv(int); // 0x38
    virtual int getSkillLv() const; // 0x40
    virtual void setExtraSkillLv(int); // 0x48
    virtual int getExtraSkillLv() const; // 0x50
    virtual void* getTotalHp(); // 0x58
    virtual long long getTotalAtk(); // 0x60
    virtual long long getTotalDef(); // 0x68
    virtual long long getTotalHeal(); // 0x70
    virtual bool isSummoner() const; // 0x78
    virtual void* getPlayerUnit(); // 0x80
    virtual void updatePlayerUnit(int); // 0x88
    virtual std::string getUnitID() const; // 0x90
    virtual void setUnitID(std::string); // 0x98
    virtual int getUnitTypeID() const; // 0xa0
    virtual void setUnitTypeID(int); // 0xa8
    virtual int getUnitLv() const; // 0xb0
    virtual void setUnitLv(int); // 0xb8
    virtual std::string getSkillID() const; // 0xc0
    virtual void setSkillID(std::string); // 0xc8
    virtual std::string getExtraSkillID() const; // 0xd0
    virtual void setExtraSkillID(std::string); // 0xd8
    virtual std::string getExtraPassiveSkillID() const; // 0xe0
    virtual void setExtraPassiveSkillID(std::string); // 0xe8
    virtual std::string getExtraPassiveSkillID2() const; // 0xf0
    virtual void setExtraPassiveSkillID2(std::string); // 0xf8
    virtual std::string getExtraPassiveSkillID3() const; // 0x100
    virtual void setExtraPassiveSkillID3(std::string); // 0x108
    virtual long long getBaseHp() const; // 0x110
    virtual void setBaseHp(long long); // 0x118
    virtual long long getBaseAtk() const; // 0x120
    virtual void setBaseAtk(long long); // 0x128
    virtual long long getBaseDef() const; // 0x130
    virtual void setBaseDef(long long); // 0x138
    virtual long long getBaseHeal() const; // 0x140
    virtual void setBaseHeal(long long); // 0x148
    virtual int getAddHp() const; // 0x150
    virtual void setAddHp(int); // 0x158
    virtual int getExtHp() const; // 0x160
    virtual void setExtHp(int); // 0x168
    virtual int getAddAtk() const; // 0x170
    virtual void setAddAtk(int); // 0x178
    virtual int getExtAtk() const; // 0x180
    virtual void setExtAtk(int); // 0x188
    virtual int getAddDef() const; // 0x190
    virtual void setAddDef(int); // 0x198
    virtual int getExtDef() const; // 0x1a0
    virtual void setExtDef(int); // 0x1a8
    virtual int getAddHeal() const; // 0x1b0
    virtual void setAddHeal(int); // 0x1b8
    virtual int getExtHeal() const; // 0x1c0
    virtual void setExtHeal(int); // 0x1c8
    virtual std::string getEquipItemFrameID() const; // 0x1d0
    virtual void setEquipItemFrameID(std::string); // 0x1d8
    virtual std::string getEquipItemID() const; // 0x1e0
    virtual void setEquipItemID(std::string); // 0x1e8
    virtual std::string getEquipItemFrameID2() const; // 0x1f0
    virtual void setEquipItemFrameID2(std::string); // 0x1f8
    virtual std::string getEquipItemID2() const; // 0x200
    virtual void setEquipItemID2(std::string); // 0x208
    virtual void* getSummonLimitHp() const; // 0x210
    virtual void setSummonLimitHp(long long); // 0x218
    virtual void* getSummonLimitAtk() const; // 0x220
    virtual void setSummonLimitAtk(long long); // 0x228
    virtual void* getSummonLimitDef() const; // 0x230
    virtual void setSummonLimitDef(long long); // 0x238
    virtual void* getSummonLimitHeal() const; // 0x240
    virtual void setSummonLimitHeal(long long); // 0x248
    virtual void* getSummonLimitExtHp() const; // 0x250
    virtual void setSummonLimitExtHp(long long); // 0x258
    virtual void* getSummonLimitExtAtk() const; // 0x260
    virtual void setSummonLimitExtAtk(long long); // 0x268
    virtual void* getSummonLimitExtDef() const; // 0x270
    virtual void setSummonLimitExtDef(long long); // 0x278
    virtual void* getSummonLimitExtHeal() const; // 0x280
    virtual void setSummonLimitExtHeal(long long); // 0x288
    virtual int getOmniLevel() const; // 0x290
    virtual void setOmniLevel(int); // 0x298
    UserUnitInfoBase();
    ~UserUnitInfoBase();
    void getBBCost();
    int getSBBCost();
    bool isHaveExtraSkill();
    int getUBBCost();
    std::string getUltimateSkillID(std::string);
    void updateSummonLimitUnitStatusInfo();
    void copy(UserUnitInfoBase*);
    bool isHaveUltimateSkill(std::string, std::string, int);
    std::string getExtraPassiveSkillIDList();
    bool isHaveAddExtraSkill();
    std::string getFeSkillInfoChangeData();
    void setFeSkillInfoChangeData(std::string);
    void setFeSkillInfo(std::string);
    std::string getFeSkillInfo();
    bool isFeSkill(std::string);
    std::string getFeSkillInfoList();
    std::string getFeEffectiveSkillInfo();
    int isFeSkillLvCheck(std::string);
    std::string getFeCategory();
    std::string getSummonerAbilityInfo();
    std::string getSummonerAbilityCategory();
    // members
    char _p15[0x3];
    std::string m_18;
    int m_30;
    int m_34;
    BattleUnit* m_38;
    std::string m_40;
    int m_58;
    int m_5c;
    std::string m_60;
    std::string m_78;
    std::string m_90;
    std::string m_a8;
    std::string m_c0;
    void* m_d8;
    void* m_e0;
    void* m_e8;
    void* m_f0;
    int m_f8;
    int m_fc;
    int m_100;
    int m_104;
    int m_108;
    int m_10c;
    int m_110;
    int m_114;
    std::string m_118;
    std::string m_130;
    std::string m_148;
    std::string m_160;
    void* m_178;
    void* m_180;
    void* m_188;
    void* m_190;
    void* m_198;
    void* m_1a0;
    void* m_1a8;
    void* m_1b0;
    std::string m_1b8;
    std::string m_1d0;
    std::string m_1e8;
    std::string m_200;
    std::string m_218;
    std::string m_230;
    bool m_248;
    char _p249[0x3];
    int m_24c;
};
