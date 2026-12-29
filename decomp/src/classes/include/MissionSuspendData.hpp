#pragma once
// MissionSuspendData: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MissionSuspendData : public cocos2d::CCObject {
public:
    virtual std::string getOverDriveInfo() const; // 0x28
    virtual void setOverDriveInfo(std::string); // 0x30
    static MissionSuspendData* shared();
    MissionSuspendData();
    ~MissionSuspendData();
    std::string getMissionInfo();
    void setMissionInfo(std::string);
    std::string getUnitInfo();
    void setUnitInfo(std::string);
    std::string getEnemyInfo();
    void setEnemyInfo(std::string);
    std::string getFocusInfo();
    void setFocusInfo(std::string);
    std::string getEquipItemInfo();
    void setEquipItemInfo(std::string);
    std::string getUseItemInfo();
    void setUseItemInfo(std::string);
    std::string getRewardZel();
    void setRewardZel(std::string);
    std::string getRewardKarma();
    void setRewardKarma(std::string);
    std::string getRewardUnit();
    void setRewardUnit(std::string);
    std::string getRewardMaterial();
    void setRewardMaterial(std::string);
    std::string getLogInfo();
    void setLogInfo(std::string);
    void setTreasureInfo(std::string);
    std::string getTreasureInfo();
    void setChallengeMissionInfo(std::string);
    std::string getChallengeMissionInfo();
    void setScriptInfo(std::string);
    std::string getScriptInfo();
    void setTrialMissionInfo(std::string);
    std::string getTrialMissionInfo();
    void setChangeResourceInfo(std::string);
    std::string getChangeResourceInfo();
    void setFeInfoSaveData(std::string);
    std::string getFeInfoSaveData();
    void setSkillLogInfo(std::string);
    std::string getSkillLogInfo();
    void setFieldAIInfo(std::string);
    std::string getFieldAIInfo();
    void setNewTrialInfo(std::string);
    std::string getNewTrialInfo();
    void setDbbGaugeValue(std::string);
    std::string getDbbGaugeValue();
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
    std::string m_78;
    std::string m_90;
    std::string m_a8;
    std::string m_c0;
    std::string m_d8;
    std::string m_f0;
    std::string m_108;
    std::string m_120;
    std::string m_138;
    std::string m_150;
    std::string m_168;
    std::string m_180;
    std::string m_198;
    std::string m_1b0;
    std::string m_1c8;
    std::string m_1e0;
    std::string m_1f8;
    std::string m_210;
};
