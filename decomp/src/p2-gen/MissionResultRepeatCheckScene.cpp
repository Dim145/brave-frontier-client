#include <string>

#include "cocos2d.h"

using namespace cocos2d;

class GuestUnitMst;

class GuestUnitMstList
{
public:
    static GuestUnitMstList *shared();
    GuestUnitMst *getObjectID(std::string guestID);
};

class FriendInfo
{
public:
    FriendInfo *clone();
};

class GameUtils
{
public:
    static FriendInfo *copyFriendInfo(GuestUnitMst *guest);
};

class UserState
{
public:
    static UserState *shared();
    void setReinforcementUserID(std::string userID);
    void setReinforcementUserDeckNo(int deckNo);
    void setReinforcementGuestID(std::string guestID);
    void setFriendPoint(int point);
    bool getEp3ModeFlg();
};

class DungeonMst
{
public:
    int getDungeonType();
};

class MissionMst : public CCObject
{
public:
    virtual bool getContinueFlg() const;
    virtual void setContinueFlg(bool flg);
    virtual std::string getNpcUnitID() const;
};

class ReinforcementInfo
{
public:
    std::string getUserID();
    int getDeckNo();
    int getFriendPoint();
};

class ReinforcementInfoList
{
public:
    static ReinforcementInfo *getRandom();
};

class SummonerReinforcementInfo
{
public:
    std::string getUserID();
    int getFriendPoint();
};

class MissionResultRepeatCheckScene
{
public:
    void resetFriendUnit();
    bool isNormalQuestGuestExist();
    bool isMissionFixPt();
    bool isFixPtQuestGuestExist();
    std::string getFixPtQuestGuestID();
    ReinforcementInfo *getRandReinforcement();
    SummonerReinforcementInfo *getRandSummonerReinforcement();

private:
    char m_pad[0x358];
    DungeonMst *m_dungeonMst; // 0x358
    MissionMst *m_missionMst; // 0x360
};

void MissionResultRepeatCheckScene::resetFriendUnit()
{
    if (isNormalQuestGuestExist()) {
        GuestUnitMst *guest = GuestUnitMstList::shared()->getObjectID(m_missionMst->getNpcUnitID());
        FriendInfo *friendInfo = NULL;
        if (guest != NULL)
            friendInfo = GameUtils::copyFriendInfo(guest)->clone();
        if (friendInfo != NULL) {
            UserState::shared()->setReinforcementUserID("0");
            UserState::shared()->setReinforcementUserDeckNo(-1);
            UserState::shared()->setReinforcementGuestID(m_missionMst->getNpcUnitID());
        } else {
            UserState::shared()->setReinforcementUserID("0");
            UserState::shared()->setReinforcementUserDeckNo(-1);
            UserState::shared()->setReinforcementGuestID("0");
        }
        UserState::shared()->setFriendPoint(0);
    } else if (isFixPtQuestGuestExist()) {
        std::string guestID = getFixPtQuestGuestID();
        GuestUnitMst *guest = GuestUnitMstList::shared()->getObjectID(guestID);
        FriendInfo *friendInfo = NULL;
        if (guest != NULL)
            friendInfo = GameUtils::copyFriendInfo(guest)->clone();
        if (friendInfo != NULL) {
            UserState::shared()->setReinforcementUserID("0");
            UserState::shared()->setReinforcementUserDeckNo(-1);
            UserState::shared()->setReinforcementGuestID(guestID);
        } else {
            UserState::shared()->setReinforcementUserID("0");
            UserState::shared()->setReinforcementUserDeckNo(-1);
            UserState::shared()->setReinforcementGuestID("0");
        }
        UserState::shared()->setFriendPoint(0);
    } else if (!UserState::shared()->getEp3ModeFlg()) {
        ReinforcementInfo *info = getRandReinforcement();
        if (info != NULL) {
            UserState::shared()->setReinforcementUserID(info->getUserID());
            UserState::shared()->setReinforcementUserDeckNo(info->getDeckNo());
            UserState::shared()->setReinforcementGuestID("0");
            UserState::shared()->setFriendPoint(info->getFriendPoint());
        } else {
            UserState::shared()->setReinforcementUserID("0");
            UserState::shared()->setReinforcementUserDeckNo(-1);
            UserState::shared()->setReinforcementGuestID("0");
            UserState::shared()->setFriendPoint(0);
        }
    } else {
        SummonerReinforcementInfo *info = getRandSummonerReinforcement();
        if (info != NULL) {
            UserState::shared()->setReinforcementUserID(info->getUserID());
            UserState::shared()->setReinforcementUserDeckNo(-1);
            UserState::shared()->setReinforcementGuestID("0");
            UserState::shared()->setFriendPoint(info->getFriendPoint());
        } else {
            UserState::shared()->setReinforcementUserID("0");
            UserState::shared()->setReinforcementUserDeckNo(-1);
            UserState::shared()->setReinforcementGuestID("0");
            UserState::shared()->setFriendPoint(0);
        }
    }
}

bool MissionResultRepeatCheckScene::isFixPtQuestGuestExist()
{
    if (m_dungeonMst->getDungeonType() == 7 && isMissionFixPt())
        return getFixPtQuestGuestID() != "";
    return false;
}

// Scaffolding: in the game, getRandReinforcement (824 bytes) is defined in this same file and does not use
// `this`; clang then passes an undefined `this` at the call (dead argument elimination). Reduced body,
// not inlined, which does not use `this` either.
__attribute__((noinline)) ReinforcementInfo *MissionResultRepeatCheckScene::getRandReinforcement()
{
    return ReinforcementInfoList::getRandom();
}
