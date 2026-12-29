#pragma once
// CampaignSceneBase: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <GameScene.hpp>
class CampaignMissionBagInfo;
class CampaignMissionMst;
class CampaignMissionPartyDeckInfo;
class CampaignUnitDraw;
class FriendInfo;
class GameLayer;
class GuestUnitMst;
class LayoutCache;
class UserPartyInfo;
class UserUnitInfo;
class CampaignSceneBase : public GameScene {
public:
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual bool checkConnectResult(); // 0x310
    CampaignSceneBase(char const*);
    ~CampaignSceneBase();
    void fieleEndCall();
    std::string PtFixCheck(CampaignMissionMst*, int, int);
    int guestMapDrawFlgCheck(CampaignMissionMst*, int, std::string);
    void fieldUnitInfoListCope();
    void fieldDeckCreate();
    void missionDeckInfoAdd(int);
    void missionDeckInfoPartyMy(int, UserPartyInfo*, UserUnitInfo*);
    void missionDeckInfoPartyGuest(CampaignMissionMst*, int, UserPartyInfo*, GuestUnitMst*);
    void missionDeckInfoPartyFriend(int, FriendInfo*);
    void missionDeckInfoPartyGuestFriend(CampaignMissionMst*, int, GuestUnitMst*);
    void missionDeckInfoPartyAdd(int, UserUnitInfo*, int, int, std::string, std::string, bool);
    std::string fieldDeckLeaderUnitID(int);
    void fieldDeckMoveSet(int, int, std::string);
    void fieldDeckMoveReflect();
    void* fieldDetailStatus(CampaignMissionPartyDeckInfo*);
    int getUnitImgType(CampaignMissionPartyDeckInfo*);
    int getBagItemNum(std::string);
    void incBagItem(std::string, int, bool);
    int getCreateFrameID(std::string);
    void decBagItem(CampaignMissionBagInfo*, int, bool);
    void decBagItem(std::string, int);
    void decBagItem(std::string, int, bool);
    void setMissionOnFlg();
    void fieldRestTime();
    void missionClearCheck();
    int conditionedFlgCheck(std::string);
    int flgCheckMission(std::string);
    int flgInitLock(std::string);
    void campaignEncodeSuspendData();
    void campaigneSuspendDataDel();
    bool campaignDecodeSuspendData();
    void missionDeckSuspendConstruction();
    void backMask();
    void backMaskRemove();
    void sceneMask();
    void sceneMask(int);
    int LIMIT(int, int);
    void sceneMaskRemove();
    void FieldBlackMask();
    GameLayer* footerMask();
    GameLayer* footerMaskRemove();
    long long btnSetLayout(std::string, std::string, std::string, int, int, float);
    void* btnSetLayout(std::string, std::string, std::string, int, int, float, int, int);
    void* btnSet(float, float, std::string, std::string, int, int, float);
    void* btnSetZorder(float, float, std::string, int, int, float, int);
    void windowFrameSet3(int);
    void windowBar(int, int, int, int, int, int, int);
    void systemWindow(std::string, int);
    void systemWindowYesNo(std::string, std::string, int, bool);
    void unitIllsImage(CampaignUnitDraw const*, LayoutCache*, int, int, int, float);
    std::string getCampaignThumImg(CampaignMissionMst*);
    int stringListSameCheck(std::string, std::string);
    void slideLayerOn();
    void slideLayerOff();
    void bgmPlay(std::string);
    void bgmVolumePer(float, float);
    void bgmVolumeReset();
    // members
    double m_338;
    int m_340;
};
