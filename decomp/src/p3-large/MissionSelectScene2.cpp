#include <string>
#include <vector>

#include "cocos2d.h"
#include "CCMutableArray.h"

extern unsigned char FUNC_DLC_POPUP; // read as a byte compared with 0 (cmp/cset), not as a bool
extern bool FUNC_FEATURE_GATING;
extern bool FUNC_SPECIAL_QUEST;
extern bool FUNC_VIDEO_ADS;

class CommonUtils
{
public:
    static std::vector<std::string> parseList(const std::string &str, const std::string &delim);
};

class Utils
{
public:
    static void trackEvent2(const char *eventName, const char *value);
};

class UserInfo
{
public:
    static UserInfo *shared();
    bool isTutoPlaying();
};

class DLCManager
{
public:
    static DLCManager *shared();
    bool getHasFinishedInitialDLC();
};

class FeatureGatingHandler
{
public:
    static FeatureGatingHandler *shared();
    float getLevelCampaignRewardIconSlideDistance();
    void slideLevelCampaignRewardIcon(bool isOpen);
};

class GameLayer
{
public:
    static GameLayer *shared();
    void clear(int layerId);
    void setSlideEnable(int layerId, bool enable);
    float getScrlY(int layerId);
};

// Vtable of MissionMst: that of CCObject, then its virtual accessors (vtable.sh 10MissionMst).
class MissionMst : public cocos2d::CCObject
{
public:
    virtual bool getContinueFlg() const;                  // 0x28
    virtual void setContinueFlg(bool flg);                // 0x30
    virtual std::string getNpcUnitID() const;             // 0x38
    virtual void setNpcUnitID(std::string npcUnitID);     // 0x40
    virtual std::string getNeedSubjectID() const;         // 0x48

    std::string getMissionID();
    std::string getMissionName();
    std::string getNeedMissionID();
    int getUseActionP();
};

class MissionMstList
{
public:
    static MissionMstList *shared();
    MissionMst *getObjectWithMissionID(std::string missionID);
};

class DungeonMst
{
public:
    std::string getDungeonID();
};

class PermitPlaceInfo
{
public:
    bool isEnterable();
};

class PermitPlaceInfoList
{
public:
    static PermitPlaceInfoList *shared();
    PermitPlaceInfo *getObjectMission(std::string missionID);
};

class AchievementSubjectMst
{
public:
    const std::string &getSubjectName() const;
    int getSubjectType() const { return m_subjectType; }

private:
    char m_pad0[0x48];
    int m_subjectType; // 0x48
};

class AchievementSubjectMstList
{
public:
    static AchievementSubjectMstList *shared();
    AchievementSubjectMst *find(const char *subjectID);
};

class UserState
{
public:
    static UserState *shared();
    int getQuestBonusType();
    float getQuestBonusRate();
    void setLastDungeonID(std::string dungeonID);
    void setLastMissionID(std::string missionID);
};

class UserTeamInfo
{
public:
    static UserTeamInfo *shared();
    int getActionPoint();
    int getMaxActionPoint();
    int getBraveCoin();
};

class DefineMst
{
public:
    static DefineMst *shared();
    int getActionPointHealCnt();
};

class ParamList
{
public:
    static ParamList *shared();
    void setValue(std::string key, int value);
};

class MarketingMediator
{
public:
    static MarketingMediator *shared();
    bool isMediatorInitialised();
};

class VideoAdHandler
{
public:
    static VideoAdHandler *shared();
    bool isVideoEnabled(int type);
    bool isVideoAvailable(int type);
};

class UserPaymentInfo
{
public:
    static UserPaymentInfo *shared();
    bool getIsUserPaying();
};

// Vtable of the scenes: CCNode, then the virtual functions of BaseScene and GameScene (vtable.sh).
class BaseScene : public cocos2d::CCNode
{
public:
    virtual void initialize();                                                    // 0x228
    virtual void onSceneVisible();                                                // 0x230
    virtual void onSceneChange();                                                 // 0x238
    virtual void onSceneInitialize();                                             // 0x240
    virtual void onSceneInvisible();                                              // 0x248
    virtual void onScenePush();                                                   // 0x250
    virtual void onResumeFromMultiInvateScheme();                                 // 0x258
    virtual void initConnect();                                                   // 0x260
    virtual void downloadFiles();                                                 // 0x268
    virtual void loadFiles();                                                     // 0x270
    virtual bool touchBegan(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);    // 0x278
    virtual void touchMoved(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);    // 0x280
    virtual void touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);    // 0x288
    virtual void touchEnded2(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);   // 0x290
    virtual void touchCancelled(cocos2d::CCTouch *touch, cocos2d::CCEvent *event); // 0x298
    virtual void touchesBegan(cocos2d::CCSet *touches, cocos2d::CCEvent *event);  // 0x2a0
    virtual void touchesMoved(cocos2d::CCSet *touches, cocos2d::CCEvent *event);  // 0x2a8
    virtual void touchesEnded(cocos2d::CCSet *touches, cocos2d::CCEvent *event);  // 0x2b0
    virtual void touchesEnded2(cocos2d::CCSet *touches, cocos2d::CCEvent *event); // 0x2b8
    virtual void touchesCancelled(cocos2d::CCSet *touches, cocos2d::CCEvent *event); // 0x2c0
    virtual void touchLong(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);     // 0x2c8
    virtual void touchBackPressed();                                              // 0x2d0
    virtual void startTouchEffect(int layerId, cocos2d::CCPoint pos);             // 0x2d8
    virtual cocos2d::CCNode *getNode(int tag);                                    // 0x2e0
    virtual cocos2d::CCNode *getNode(int layerId, int tag);                       // 0x2e8
    virtual bool isTouchEnable();                                                 // 0x2f0
    virtual void pushScene(BaseScene *scene, bool flg);                           // 0x2f8
    virtual void onConnectError();                                                // 0x300
    virtual void onBackPressedTutorial();                                         // 0x308
    virtual bool checkConnectResult();                                            // 0x310
    virtual void changeScene(BaseScene *scene);                                   // 0x318
    virtual void changeScene(BaseScene *scene, bool flg);                         // 0x320

    bool isTouchObject(int tag, cocos2d::CCTouch *touch);
    bool isTouchObject(int tag, cocos2d::CCTouch *touch, int offsetX, int offsetY);
};

class GameScene : public BaseScene
{
public:
    virtual void touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);

    const std::string &getText(const char *key);
    void playOkSe();
    void playCancelSe();
    void setBaseLayer();
    bool isOverUnitBox(int a, int b);
    bool isOverItemBox(int a, int b);
    void changeSceneWithSceneID(int sceneID);
    void slideLayer(int layerId, cocos2d::CCPoint from, cocos2d::CCPoint to, float duration, float delay,
                    float rate, float scale);
    void changeNoticeScene(int sceneID, const std::string &text, bool flg, int tag);
    void changeConfirmScene(int sceneID, const std::string &text);
    void changeConfirmSceneWithNavi(int sceneID, const std::string &text, int a, int b);
    void changeConfirmScene(int sceneID, const std::string &title, const std::string &text, bool flg,
                            const std::string &yesImg1, const std::string &yesImg2, const std::string &noImg1,
                            const std::string &noImg2);
    void changeConfirmScene(int sceneID, const std::string &title, const std::string &text, bool flg,
                            const std::string &yesImg1, const std::string &yesImg2, const std::string &noImg1,
                            const std::string &noImg2, bool flg2, bool flg3);
    void changeConfirmSceneVideoAd(int sceneID, const std::string &title, const std::string &text, bool flg,
                                   const std::string &yesImg1, const std::string &yesImg2,
                                   const std::string &noImg1, const std::string &noImg2, bool flg2, bool flg3,
                                   const char *str, bool flg4, bool flg5);

protected:
    // + 4: the members start in the tail padding of CCNode (dsize < sizeof).
    char m_padGameScene[0x238 - sizeof(BaseScene)];
    float m_touchWait; // 0x234
};

class MissionFlgConfirmScene : public GameScene
{
public:
    MissionFlgConfirmScene();
    void setBackScene(int sceneID);

private:
    char m_pad[0x368 - sizeof(GameScene)];
};

class MissionSelectScene2 : public GameScene
{
public:
    virtual void touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);

    cocos2d::CCMutableArray<MissionMst *> *getMissionList();
    void selectMission();
    bool isLockDungeon(MissionMst *missionMst);

private:
    char m_pad238[0x33c - sizeof(GameScene)];
    int m_scrlLayerId;           // 0x33c
    char m_pad340[0x348 - 0x340];
    int m_slideLayerId;          // 0x348
    char m_pad34c[0x350 - 0x34c];
    DungeonMst *m_dungeonMst;    // 0x350
    MissionMst *m_selectMission; // 0x358
    char m_pad360[0x366 - 0x360];
    bool m_isSceneChange;        // 0x366
    char m_pad367[0x381 - 0x367];
    bool m_isSlideOpen;          // 0x381
};

bool MissionSelectScene2::isLockDungeon(MissionMst *missionMst)
{
    bool isLock = false;
    if (missionMst != NULL && FUNC_SPECIAL_QUEST) {
        PermitPlaceInfo *placeInfo = PermitPlaceInfoList::shared()->getObjectMission(missionMst->getMissionID());
        if (placeInfo != NULL)
            isLock = !placeInfo->isEnterable();
    }
    return isLock;
}

void MissionSelectScene2::touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event)
{
    if (m_isSceneChange)
        return;

    bool isNeedDLC = UserInfo::shared()->isTutoPlaying() ? false : !DLCManager::shared()->getHasFinishedInitialDLC();
    bool isDLCPopup = isNeedDLC && FUNC_DLC_POPUP;

    GameScene::touchEnded(touch, event);

    if (FUNC_FEATURE_GATING) {
        if (isTouchObject(7, touch)) {
            playOkSe();
            if (isDLCPopup) {
                changeConfirmSceneWithNavi(666666, getText("TUTORIAL_NODLC_GETDLC_CONFIRMATION"), 1, 0);
            } else {
                GameLayer::shared()->clear(1);
                setBaseLayer();
                changeSceneWithSceneID(101800);
            }
            return;
        }
        if (isTouchObject(8, touch)) {
            playCancelSe();
            GameLayer::shared()->setSlideEnable(m_slideLayerId, true);
            float distance = FeatureGatingHandler::shared()->getLevelCampaignRewardIconSlideDistance();
            FeatureGatingHandler::shared()->slideLevelCampaignRewardIcon(m_isSlideOpen);
            if (m_isSlideOpen) {
                slideLayer(m_slideLayerId, ccp(distance, 0), ccp(0, 0), 0.3f, 0, 0, 1.0f);
                m_isSlideOpen = false;
            } else {
                slideLayer(m_slideLayerId, ccp(0, 0), ccp(distance, 0), 0.3f, 0, 0, 1.0f);
                m_isSlideOpen = true;
            }
            GameLayer::shared()->setSlideEnable(m_slideLayerId, false);
            return;
        }
    }

    int scrlY = GameLayer::shared()->getScrlY(m_scrlLayerId);
    cocos2d::CCMutableArray<MissionMst *> *missionList = getMissionList();
    for (int i = 0; i < missionList->count(); i++) {
        if (!isTouchObject(i + 100000, touch, 0, scrlY))
            continue;

        m_touchWait = 0.15f;
        playOkSe();
        m_selectMission = missionList->getObjectAtIndex(i);
        UserTeamInfo *teamInfo = UserTeamInfo::shared();

        if (isLockDungeon(m_selectMission)) {
            std::string msg = getText("LOCK_DUNGEON_NOTICE") + "<br><br>";
            std::vector<std::string> needList = CommonUtils::parseList(m_selectMission->getNeedMissionID(), ",");
            for (int j = 0; j < needList.size(); j++) {
                MissionMst *needMission = MissionMstList::shared()->getObjectWithMissionID(needList[j]);
                if (needMission != NULL) {
                    msg += getText("QUEST") + "<br>";
                    msg += "\"" + needMission->getMissionName() + "\" " + getText("TEXT_CLEAR") + "<br>";
                }
            }
            std::vector<std::string> subjectList = CommonUtils::parseList(m_selectMission->getNeedSubjectID(), ",");
            for (int j = 0; j < subjectList.size(); j++) {
                AchievementSubjectMst *subject = AchievementSubjectMstList::shared()->find(subjectList[j].c_str());
                if (subject != NULL) {
                    switch (subject->getSubjectType()) {
                    case 1:
                        msg += getText("LOCK_DUNGEON_NOTICE_RECORD") + "<br>";
                        break;
                    case 2:
                        msg += getText("LOCK_DUNGEON_NOTICE_CHALLENGE") + "<br>";
                        break;
                    case 3:
                        msg += getText("LOCK_DUNGEON_NOTICE_TRADE") + "<br>";
                        break;
                    case 4:
                        msg += getText("LOCK_DUNGEON_NOTICE_SP_RECORD") + "<br>";
                        break;
                    case 5:
                        msg += getText("LOCK_DUNGEON_NOTICE_SP_CHALLENGE") + "<br>";
                        break;
                    }
                    msg += "\"" + subject->getSubjectName() + "\" " + getText("TEXT_CLEAR") + "<br>";
                }
            }
            MissionFlgConfirmScene *scene = new MissionFlgConfirmScene();
            UserState::shared()->setLastDungeonID(m_dungeonMst->getDungeonID());
            UserState::shared()->setLastMissionID(m_selectMission->getMissionID());
            scene->setBackScene(112);
            changeScene(scene);
            return;
        }

        int bonusType = UserState::shared()->getQuestBonusType();
        float bonusRate = UserState::shared()->getQuestBonusRate();
        if (bonusType != 1)
            bonusRate = 1.0f;
        float useActionP = bonusRate * m_selectMission->getUseActionP();
        if (useActionP - (int)useActionP != 0)
            useActionP += 1.0f;

        int actionPoint = teamInfo->getActionPoint();
        int maxActionPoint = teamInfo->getMaxActionPoint();
        int braveCoin = teamInfo->getBraveCoin();
        int healCnt = DefineMst::shared()->getActionPointHealCnt();

        if (isOverUnitBox(6, 2))
            return;
        if (isOverItemBox(6, 3))
            return;

        int needActionP = (int)useActionP;
        if (maxActionPoint < needActionP && actionPoint < needActionP) {
            changeNoticeScene(110000, getText("NOT_CHALLENGE_QUEST"), true, -1);
        } else if (actionPoint < needActionP) {
            ParamList *paramList = ParamList::shared();
            if (healCnt > braveCoin) {
                paramList->setValue("coin", DefineMst::shared()->getActionPointHealCnt());
                if (FUNC_VIDEO_ADS && MarketingMediator::shared()->isMediatorInitialised() &&
                    VideoAdHandler::shared()->isVideoEnabled(1) && VideoAdHandler::shared()->isVideoAvailable(1)) {
                    changeConfirmSceneVideoAd(4, getText("MISSION_SELECT_SHORTAGE_BRAVECOIN_TITLE"),
                                              getText("MISSION_SELECT_SHORTAGE_BRAVECOIN_TEXT"), true,
                                              "sub_ss_btn_purchase_label1.png", "sub_ss_btn_purchase_label2.png",
                                              "sub_ss_btn_back_label1.png", "sub_ss_btn_back_label2.png",
                                              true, false, NULL, false, false);
                } else if (UserPaymentInfo::shared()->getIsUserPaying()) {
                    changeConfirmScene(4, getText("MISSION_SELECT_SHORTAGE_BRAVECOIN_TITLE"),
                                       getText("MISSION_SELECT_SHORTAGE_BRAVECOIN_TEXT"), true,
                                       "buy_coin_action_btn_label1.png", "buy_coin_action_btn_label2.png",
                                       "back_btn_label1.png", "back_btn_label2.png");
                } else {
                    changeConfirmScene(4, getText("MISSION_SELECT_SHORTAGE_BRAVECOIN_TITLE"),
                                       getText("MISSION_SELECT_SHORTAGE_BRAVECOIN_TEXT"), true,
                                       "buy_coin_action_btn_label1.png", "buy_coin_action_btn_label2.png",
                                       "free_gem_btn_label1.png", "free_gem_btn_label2.png", true, true);
                }
            } else {
                paramList->setValue("coin", DefineMst::shared()->getActionPointHealCnt());
                if (FUNC_VIDEO_ADS && MarketingMediator::shared()->isMediatorInitialised() &&
                    VideoAdHandler::shared()->isVideoEnabled(1) && VideoAdHandler::shared()->isVideoAvailable(1)) {
                    changeConfirmSceneVideoAd(5, getText("MISSION_SELECT_SHORTAGE_STAMINA_TITLE"),
                                              getText("MISSION_SELECT_SHORTAGE_STAMINA_TEXT"), true,
                                              "sub_ss_btn_recover_label1.png", "sub_ss_btn_recover_label2.png",
                                              "sub_ss_btn_back_label1.png", "sub_ss_btn_back_label2.png",
                                              true, false, NULL, false, false);
                } else {
                    changeConfirmScene(5, getText("MISSION_SELECT_SHORTAGE_STAMINA_TITLE"),
                                       getText("MISSION_SELECT_SHORTAGE_STAMINA_TEXT"), true,
                                       "sub_ss_btn_recover_label1.png", "sub_ss_btn_recover_label2.png",
                                       "sub_ss_btn_back_label1.png", "sub_ss_btn_back_label2.png");
                }
            }
            Utils::trackEvent2("Mission_OEE_visit", NULL);
        } else if (maxActionPoint < needActionP) {
            changeConfirmScene(6, getText("OVER_CHALLENGE_QUEST"));
        } else {
            selectMission();
        }
        return;
    }
}
