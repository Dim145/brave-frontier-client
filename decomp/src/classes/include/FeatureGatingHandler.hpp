#pragma once
// FeatureGatingHandler: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AreaMst;
class FeatureGateMst;
class GameLayer;
class GameSprite;
class FeatureGatingHandler : public cocos2d::CCObject {
public:
    static FeatureGatingHandler* shared();
    FeatureGatingHandler();
    void clearLvUpUnlocking();
    ~FeatureGatingHandler();
    void removeAllObj();
    void addObj(FeatureGateMst*);
    bool dungeonCategExist(int, int);
    bool featureIDExist(int);
    bool featureIDExistForReq(int, int);
    void* getFeatureGatingInfoForFeature(int);
    void* getLevelGatingInfoForFeature(int);
    bool shouldGateLocked(int);
    bool levelReqFulfilled(int);
    bool spendReqFulfilled(int);
    bool withinLockPeriod(int);
    std::string getLockedText(int);
    std::string getUnlockedText(int);
    std::string getUnlockedGiftText(int);
    std::string getFeatureName(int);
    int getLevelRequired(int);
    void setPreGatingStage(int);
    void sortLvGatingInfoList();
    int getPreGatingStage();
    void setCurGatingStage();
    int getCurGatingStage();
    void checkLvUpUnlocking(int);
    GameLayer* removeLvUpUnlocking();
    int getCurLvUpUnlocking();
    int getFeatureIDForNextLevel(int);
    int getFeatureIDForDungeon(int);
    bool enteredCheckByFeatureID(int);
    int enteredCheckByDungeonID(int);
    bool setNewForRandall();
    bool setNewForRandallAdminOffice();
    void checkNewForVortex();
    void setVortexDungeonList();
    void* getDungeonMst(AreaMst*);
    int setUnlockForParade(std::string);
    void setNewForVortex(bool);
    int setUnlockForArea(std::string);
    bool getNewForVortex(bool);
    bool setNewForVortexGGC();
    bool setNewForArena();
    bool setNewForGuild();
    bool setNewForHome();
    int setNewForParadeGardenDungeon(int);
    bool setNewForSpecificParade(int, int);
    int getDungeonMstCount(AreaMst*);
    void setFeatureGate(bool);
    int getLvUpRewardCount();
    void changeToLevelCampaignReward();
    void addLevelCampaignRewardIcon(int, float, float, float, float, int, int);
    float getLevelCampaignRewardIconSlideDistance();
    void slideLevelCampaignRewardIcon(bool);
    void setLevelUpSlideIn(bool);
    bool getLevelUpSlideIn();
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    void* m_28;
    int m_30;
    int m_34;
    void* m_38;
    void* m_40;
    void* m_48;
    char _p50[0x8];
    void* m_58;
    void* m_60;
    int m_68;
    bool m_6c;
    char _p6d[0x3];
    void* m_70;
    void* m_78;
    GameSprite* m_80;
    GameSprite* m_88;
    float m_90;
    bool m_94;
    bool m_95;
    bool m_96;
    bool m_97;
    bool m_98;
};
