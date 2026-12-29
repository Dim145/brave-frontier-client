#pragma once
// UserConfigInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserConfigInfo : public cocos2d::CCObject {
public:
    virtual int getRecMissionMode() const; // 0x28
    virtual void setRecMissionMode(int); // 0x30
    virtual int getRecRaidMode() const; // 0x38
    virtual void setRecRaidMode(int); // 0x40
    virtual int getRecArenaMode() const; // 0x48
    virtual void setRecArenaMode(int); // 0x50
    virtual int getRecFhMode() const; // 0x58
    virtual void setRecFhMode(int); // 0x60
    virtual int getRecTrialMode() const; // 0x68
    virtual void setRecTrialMode(int); // 0x70
    virtual int getRecCampaignMode() const; // 0x78
    virtual void setRecCampaignMode(int); // 0x80
    virtual int getRecLibraryMode() const; // 0x88
    virtual void setRecLibraryMode(int); // 0x90
    virtual int getRecFrogateMode() const; // 0x98
    virtual void setRecFrogateMode(int); // 0xa0
    static UserConfigInfo* shared();
    UserConfigInfo();
    ~UserConfigInfo();
    int getBgmVol();
    void setBgmVol(int);
    int getSeVol();
    void setSeVol(int);
    float getBgmVolPer();
    float getSeVolPer();
    void setDispSkillInfo(int);
    int getDispSkillInfo();
    void setBbCutin(int);
    int getBbCutin();
    void setDispBgEffect(int);
    int getDispBgEffect();
    void setDispBattleEffect(int);
    int getDispBattleEffect();
    void setRecWindow(int);
    int getRecWindow();
    void setPartyEditDispMode(int);
    double getPartyEditDispMode();
    void setGrowthPushMode(int);
    int getGrowthPushMode();
    void setAutoBb(int);
    int getAutoBb();
    void setAutoSBb(int);
    int getAutoSBb();
    void setAutoOpenTreasure(int);
    int getAutoOpenTreasure();
    void setMultiAutoOrbUse(int);
    int getMultiAutoOrbUse();
    void setPermitGuildInvitation(int);
    int getPermitGuildInvitation();
    void setAutoBattle(int);
    int getAutoBattle();
    void setAutoOptionDispFlg(int);
    int getAutoOptionDispFlg();
    bool isRecMission();
    bool isRecRaid();
    bool isRecArena();
    bool isRecFH();
    bool isRecTrial();
    void setLobiChatOpenFlag(int);
    int getLobiChatOpenFlag() const;
    void setRecMode(int);
    int getRecMode();
    void setRecMicFlag(int);
    int getRecMicFlag();
    void setDropItemDisp(int);
    int getDropItemDisp();
    int getDropItemDispPer();
    int getMaxDropItemDisp();
    void setDrawSparkDisp(int);
    int getDrawSparkDisp();
    int getDrawSparkDispPer();
    int getMaxDrawSparkDisp();
    void setOnceDropItemDisp(int);
    int getOnceDropItemDisp();
    void setTurnInfoDisp(int);
    int getTurnInfoDisp();
    int getMinDropItemDispPer();
    bool isGraphicsQualityLow();
    void setLowGraphicsQuality(bool);
    void setVideoReplayMode(bool);
    bool getVideoReplayMode();
    void setdeviceSupportedForVideoRecording(bool);
    bool getdeviceSupportedForVideoRecording();
    void setItemCnt(int);
    int getItemCnt();
    void setHealPriority(bool);
    bool isHealPriority();
    void setOverdriveUltimateBBPriority(bool);
    bool isOverdriveUltimateBBPriority();
    void setAutoLoot(bool);
    bool isAutoLoot();
    void setSuperBBPriority(bool);
    bool isSuperBBPriority();
    void setTargetPriority(int);
    int getTargetPriority();
    void setAutoBB(bool);
    bool isAutoBB();
    void setEnergyNotification(bool);
    bool getEnergyNotification();
    void setDailytaskNotification(bool);
    bool getDailytaskNotification();
    void setArenaOrbNotification(bool);
    bool getArenaOrbNotification();
    void setGuildContribNotification(bool);
    bool getGuildContribNotification();
    void setBattleSpeed(int);
    int getBattleSpeed();
    // members
    char _p15[0x3];
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int m_50;
    int m_54;
    int m_58;
    int m_5c;
    int m_60;
    int m_64;
    int m_68;
    int m_6c;
    int m_70;
    int m_74;
    int m_78;
    int m_7c;
    int m_80;
    int m_84;
    int m_88;
    int m_8c;
    int m_90;
    int m_94;
    bool m_98;
    bool m_99;
    bool m_9a;
    bool m_9b;
    bool m_9c;
    bool m_9d;
    char _p9e[0x2];
    int m_a0;
    bool m_a4;
    bool m_a5;
    bool m_a6;
    bool m_a7;
    bool m_a8;
    char _pa9[0x3];
    int m_ac;
};
