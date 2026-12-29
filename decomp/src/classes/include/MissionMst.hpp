#pragma once
// MissionMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MissionMst : public cocos2d::CCObject {
public:
    virtual bool getContinueFlg() const; // 0x28
    virtual void setContinueFlg(bool); // 0x30
    virtual std::string getNpcUnitID() const; // 0x38
    virtual void setNpcUnitID(std::string); // 0x40
    virtual std::string getNeedSubjectID() const; // 0x48
    virtual void setNeedSubjectID(std::string); // 0x50
    virtual std::string getNeedAppearID() const; // 0x58
    virtual void setNeedAppearID(std::string); // 0x60
    virtual std::string getNeedAppearType() const; // 0x68
    virtual void setNeedAppearType(std::string); // 0x70
    virtual bool getIsDiscloseFixPT() const; // 0x78
    virtual void setIsDiscloseFixPT(bool); // 0x80
    MissionMst();
    ~MissionMst();
    std::string getMissionID();
    void setMissionID(std::string);
    std::string getMissionName();
    void setMissionName(std::string);
    void setLandID(std::string);
    std::string getLandID();
    std::string getAreaID();
    void setAreaID(std::string);
    std::string getDungeonID();
    void setDungeonID(std::string);
    int getDispOrder();
    void setDispOrder(int);
    int getDifficulty();
    void setDifficulty(int);
    int getBattleCnt();
    void setBattleCnt(int);
    int getUseActionP();
    void setUseActionP(int);
    std::string getImg();
    void setImg(std::string);
    int getEffectType();
    void setEffectType(int);
    std::string getNeedMissionID();
    void setNeedMissionID(std::string);
    std::string getDescription();
    void setDescription(std::string);
    void setMimicInfo(std::string);
    std::string getMimicInfo();
    std::string getBgmNormalBattle();
    void setBgmNormalBattle(std::string);
    std::string getBgmBossBattle();
    void setBgmBossBattle(std::string);
    int getEffectWeather();
    void setEffectWeather(int);
    int getEffectSpecial();
    void setEffectSpecial(int);
    std::string getStartScript();
    void setStartScript(std::string);
    std::string getEndScript();
    void setEndScript(std::string);
    void setEffectBg(std::string);
    std::string getEffectBg();
    void setBattleBgImg(std::string);
    std::string getBattleBgImg();
    void parseNeedAppearParam(std::string);
    void parseNpcUnitID(std::string);
    MissionMst(MissionMst const&);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
    std::string m_78;
    int m_90;
    int m_94;
    SafeInt m_98;
    SafeInt m_a4;
    std::string m_b0;
    int m_c8;
    char _pcc[0x4];
    std::string m_d0;
    std::string m_e8;
    std::string m_100;
    std::string m_118;
    std::string m_130;
    int m_148;
    int m_14c;
    std::string m_150;
    std::string m_168;
    std::string m_180;
    std::string m_198;
    bool m_1b0;
    char _p1b1[0x7];
    std::string m_1b8;
    std::string m_1d0;
    std::string m_1e8;
    std::string m_200;
    bool m_218;
};
