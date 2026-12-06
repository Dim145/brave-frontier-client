#include <string>

#include "cocos2d.h"

class MissionMst
{
public:
    std::string getAreaID();
};

class MissionMstList
{
public:
    static MissionMstList *shared();
    MissionMst *getObjectWithMissionID(std::string missionID);
};

class AreaMst
{
public:
    std::string getAreaName();
};

class AreaMstList
{
public:
    static AreaMstList *shared();
    AreaMst *getAreaMstWithAreaID(std::string areaID);
};

class SandbagBattleManager
{
public:
    virtual ~SandbagBattleManager();
    std::string getAreaName();

private:
    char m_pad8[0x468 - 8];
    std::string m_missionID; // 0x468
};

std::string SandbagBattleManager::getAreaName()
{
    MissionMst *mission = MissionMstList::shared()->getObjectWithMissionID(m_missionID);
    AreaMst *area = AreaMstList::shared()->getAreaMstWithAreaID(mission->getAreaID());
    return area->getAreaName();
}
