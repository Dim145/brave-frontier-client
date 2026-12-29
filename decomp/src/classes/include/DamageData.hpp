#pragma once
// DamageData: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BattleObject.hpp>
class BattlePassiveParam;
class BattleUnit;
class BattleUnitBuff;
class BitmapLabelEx;
class DamageData : public BattleObject {
public:
    virtual void stopAction(); // 0x228
    virtual void reStartAction(); // 0x230
    virtual void setZorder(int); // 0x240
    virtual bool getCriticalFlg() const; // 0x248
    virtual void setCriticalFlg(bool); // 0x250
    virtual void* getBuff() const; // 0x258
    virtual void setBuff(BattleUnitBuff*); // 0x260
    virtual bool getDropEnable() const; // 0x268
    virtual void setDropEnable(bool); // 0x270
    virtual float getStrongResistRate() const; // 0x278
    virtual void setStrongResistRate(float); // 0x280
    virtual void* getPassiveParam() const; // 0x288
    virtual void setPassiveParam(BattlePassiveParam*); // 0x290
    virtual int getsparType() const; // 0x298
    virtual void setsparType(int); // 0x2a0
    virtual bool getMultiBadStateFlag() const; // 0x2a8
    virtual void setMultiBadStateFlag(bool); // 0x2b0
    virtual bool getMultiSoloFlag() const; // 0x2b8
    virtual void setMultiSoloFlag(bool); // 0x2c0
    DamageData();
    ~DamageData();
    void damageLabelRelease();
    void update();
    void endVibe();
    unsigned char getFeSparkEnable();
    int getDamPercentage();
    void setSparkBonusElement(int);
    bool isCheckSpark();
    bool getBuffHitAddFlg();
    bool isDropItem();
    void endDamage();
    void updateTimer();
    float getPosX();
    void setPosX(float);
    float getPosY();
    void setPosY(float);
    long long getDamage();
    void setDamage(long long);
    int getWaitCount();
    void setWaitCount(int);
    bool isEnable();
    void setLayerID(int);
    int getLayerID();
    void setProc(int);
    int getProc();
    void setType(int);
    int getType();
    void setActionUnit(BattleUnit*);
    void* getActionUnit();
    void setDamageUnit(BattleUnit*);
    void* getDamageUnit();
    void remove();
    void setDestY(float);
    void setReviseComboFrame(int);
    void setSparkEnable(bool);
    bool getSparkEnableTime();
    void setFeSparkEnable(int);
    bool getMultiComboSparkEnable();
    void setMultiComboSparkEnable(bool);
    bool getMultiComboSparkEnableDrawOff();
    void setMultiComboSparkEnableDrawOff(bool);
    bool getMultiUbbSparkEnable();
    void setMultiUbbSparkEnable(bool);
    void setDeathFlg(bool);
    void setElement(int);
    int getElement();
    int getRarity();
    void setRarity(int);
    void setTargetAllAtkFlg(bool);
    void setSparkDamageUpFlg(bool);
    void setDamPercentage(int);
    int getSparkBonusElement();
    void setBuffHitAddFlg(int);
    void multiSpDropItemCheck(int, BattleUnit*, int);
    void multiPassiveHitPAram(int, int, int, int);
    void setMultiDamagePool(int, BattleUnit*, BattleUnit*, int);
    bool isMultiParent();
    // members
    char _p15c[0x4];
    BattleUnit* m_160;
    BattleUnit* m_168;
    int m_170;
    float m_174;
    float m_178;
    float m_17c;
    long long m_180;
    SafeInt m_188;
    bool m_194;
    char _p195[0x3];
    SafeInt m_198;
    int m_1a4;
    SafeInt m_1a8;
    SafeInt m_1b4;
    char _p1c0[0x4];
    int m_1c4;
    int m_1c8;
    int m_1cc;
    cocos2d::CCMutableArray<cocos2d::CCLabelBMFont*>* m_1d0;
    bool m_1d8;
    bool m_1d9;
    char _p1da[0x6];
    BitmapLabelEx* m_1e0;
    unsigned char m_1e8;
    bool m_1e9;
    bool m_1ea;
    bool m_1eb;
    int m_1ec;
    bool m_1f0;
    bool m_1f1;
    bool m_1f2;
    char _p1f3[0x1];
    int m_1f4;
    SafeInt m_1f8;
    bool m_204;
    bool m_205;
    char _p206[0x2];
    int m_208;
    int m_20c;
    bool m_210;
    char _p211[0x7];
    BattleUnitBuff* m_218;
    bool m_220;
    char _p221[0x3];
    float m_224;
    BattlePassiveParam* m_228;
    int m_230;
    bool m_234;
    bool m_235;
    bool m_236;
    char _p237[0x1];
    int m_238;
    int m_23c;
    int m_240;
    int m_244;
};
