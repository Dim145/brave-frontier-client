#pragma once
// SandbagConfigInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SandbagConfigInfo : public cocos2d::CCObject {
public:
    virtual ~SandbagConfigInfo();
    virtual int getSandbagBbGauge() const; // 0x28
    virtual void setSandbagBbGauge(int); // 0x30
    virtual int getSandbagCritical() const; // 0x38
    virtual void setSandbagCritical(int); // 0x40
    virtual int getSandbagOverDrive() const; // 0x48
    virtual void setSandbagOverDrive(int); // 0x50
    virtual int getSandbagDualBraveBurst() const; // 0x58
    virtual void setSandbagDualBraveBurst(int); // 0x60
    virtual std::string getUnitBuffList() const; // 0x68
    virtual void setUnitBuffList(std::string); // 0x70
    virtual std::string getPartyFeParam() const; // 0x78
    virtual void setPartyFeParam(std::string); // 0x80
    virtual std::string getSandbagBGM() const; // 0x88
    virtual void setSandbagBGM(std::string); // 0x90
    static SandbagConfigInfo* shared();
    SandbagConfigInfo();
    bool checkEnemyExist();
    bool getEnemyExist(int);
    void setEnemyExist(int, bool);
    int getEnemyElement(int);
    void setEnemyElement(int, int);
    int getEnemyHp(int);
    void setEnemyHp(int, int);
    int getEnemyDef(int);
    void setEnemyDef(int, int);
    bool getEnemyAutoRecovery(int);
    void setEnemyAutoRecovery(int, bool);
    bool getEnemyTurnResurrection(int);
    void setEnemyTurnResurrection(int, bool);
    int getEnemyBcHcDrop(int);
    void setEnemyBcHcDrop(int, int);
    int getEnemyCriDmgResist(int);
    void setEnemyCriDmgResist(int, int);
    int getEnemyWeakDmgResist(int);
    void setEnemyWeakDmgResist(int, int);
    std::string getEnemyMonsterID(int);
    void setEnemyMonsterID(int, std::string);
    void setUnitHp(int, int);
    int getUnitHp(int);
    void setTurnNum(int);
    int getTrunNum();
    void clearBuffList();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    std::string m_28;
    std::string m_40;
    std::string m_58;
    void* m_70;
    void* m_78;
    char _p80[0x8];
    void* m_88;
    void* m_90;
    void* m_98;
    void* m_a0;
    void* m_a8;
    char _pb0[0x8];
    void* m_b8;
    void* m_c0;
    char _pc8[0x8];
    void* m_d0;
    void* m_d8;
    char _pe0[0x8];
    void* m_e8;
    void* m_f0;
    char _pf8[0x8];
    void* m_100;
    void* m_108;
    char _p110[0x8];
    void* m_118;
    void* m_120;
    char _p128[0x8];
    void* m_130;
    void* m_138;
    char _p140[0x8];
    void* m_148;
    void* m_150;
    void* m_158;
    void* m_160;
    void* m_168;
    char _p170[0x8];
    int m_178;
};
