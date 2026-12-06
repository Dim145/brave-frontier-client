#include "GameScene.hpp"

class RaidMissionMst : public cocos2d::CCObject
{
public:
    int getMemberLimit();
};

class RaidRoomInfo : public cocos2d::CCObject
{
public:
    int getRoomMemberNum();
};

class CommonUtils
{
public:
    static std::string IntToString(int conv);
};

class ParamList
{
public:
    static ParamList *shared();
    void setValue(std::string key, std::string value);
};

class RaidFriendListScene : public GameScene
{
public:
    std::string strMenber(RaidMissionMst *mst, RaidRoomInfo *room);

private:
    char m_pad[0x3b8 - sizeof(GameScene)];
    int m_memberMax; // 0x3b8
};

std::string RaidFriendListScene::strMenber(RaidMissionMst *mst, RaidRoomInfo *room)
{
    std::string str = "";
    str = getText("RAID_ROOMSEARCHLIST_MENBER");

    int num = m_memberMax;
    if (mst) {
        int limit = mst->getMemberLimit();
        num = limit == 0 ? num : limit;
    }
    if (num == m_memberMax) {
        str += CommonUtils::IntToString(m_memberMax);
    } else {
        str += "<color=255:0:0>" + CommonUtils::IntToString(num) + "</color>";
    }

    ParamList::shared()->setValue("menber", CommonUtils::IntToString(room->getRoomMemberNum()));
    return str;
}
