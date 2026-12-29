#pragma once
// BattleUnitBuff: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BattleUnitState.hpp>
#include "GameSprite.hpp"
class GameSprite;
class BattleUnit;
class BattleUnitBuff : public BattleUnitState {
public:
    struct BuffParamRow { int id; int v1; int v2; int disp; };
    static const BuffParamRow BUFF_PARAM_TBL[220];
    virtual GameSprite* getIcon(); // 0x28
    virtual int getIconIndex(); // 0x30
    virtual int getIconType(); // 0x38
    virtual std::string getDesc(); // 0x40
    virtual std::string getShortDesc(); // 0x48
    virtual cocos2d::CCNode* createIcon(); // 0x50
    virtual bool isDispIcon(); // 0x58
    virtual void update(); // 0x60
    virtual void clearIcon(); // 0x68
    virtual bool isUltimateSkill(); // 0x70
    virtual int isDBBSkill(); // 0x78
    virtual bool getUltimateSkillFlg() const; // 0x80
    virtual void setUltimateSkillFlg(bool); // 0x88
    virtual int getPassiveIndex() const; // 0x90
    virtual void setPassiveIndex(int); // 0x98
    BattleUnitBuff(BattleUnit*);
    ~BattleUnitBuff();
    int getBuffCategory();
    float getParam(int);
    bool isDebuff();
    int getTableIndex();
    int getBuffID();
    void setBuffID(int);
    int getRestTurn();
    void setRestTurn(int);
    void decRestTurn(int);
    int getType();
    void setType(int);
    std::string getParams();
    void setParams(std::string);
    int getElement();
    void setElement(int);
    void incParam(int, int);
    void setParam(int, int);
    void buffParamsClean();
    void setClearEnable(bool);
    bool getClearEnable();
    int getEvaluateValud();
    void upDateMultiEnemyTime(double);
    void setMultiEnemyTime(int);
    int getMultiEnemyLastTime();
    void setDbbSkillFlg(bool);
    bool getDbbSkillFlg();
    float getParamSg(int);
    int getBuffDisplayType();
    // members
    bool m_34;
    char _p35[0x3];
    int m_38;
    int m_3c;
    int m_40;
    char _p44[0x4];
    std::string m_48;
    int m_60;
    char _p64[0x4];
    cocos2d::CCNode* m_68;
    std::string m_70;
    int m_88;
    bool m_8c;
    char _p8d[0x3];
    int m_90;
    char _p94[0xc];
    std::vector<std::string> m_a0;
    int m_b8;
    bool m_bc;
    char _pbd[0x3];
    int m_c0;
    char _pc4[0x4];
    void* m_c8;
    double m_d0;
    int m_d8;
    int m_dc;
};
