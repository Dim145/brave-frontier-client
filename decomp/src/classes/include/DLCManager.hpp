#pragma once
// DLCManager: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AreaSPSelectScene;
class DungeonSPSelectScene2;
class DungeonSelectScene2;
class MissionScene;
class MonsterMst;
class DLCManager : public cocos2d::CCObject {
public:
    static DLCManager* shared();
    DLCManager();
    ~DLCManager();
    bool getIsFullIllsDlDLC();
    void setIsFullIllsDlDLC(bool);
    bool getIsSelectiveDLC();
    void setIsSelectiveDLC(bool);
    int getHasFinishedInitialDLC();
    void setHasFinishedInitialDLC(bool);
    int getIsMapDLC();
    void setIsMapDLC(bool);
    void getMapDLCList(std::vector<std::string, std::allocator<std::string > >&);
    std::string getMapDLCParam();
    void setMapDLCParam(std::string);
    bool hasDLCForArea(std::string);
    void getResourceForArea(std::string, std::vector<std::string, std::allocator<std::string > >&);
    void getResourceForDungeon(std::string, std::vector<std::string, std::allocator<std::string > >&);
    void getResourceForMission(std::string, std::vector<std::string, std::allocator<std::string > >&);
    void requestResourcesForVortexDungeons(DungeonSPSelectScene2*);
    void requestResourcesForVortexDungeons(AreaSPSelectScene*);
    void requestMonsterAttackEffectFiles(MonsterMst*, MissionScene*);
    void requestUnitFilesForMission(MissionScene*);
    void requestResourcesForActiveAreas(DungeonSelectScene2*);
    void requestResourcesForMission(MissionScene*);
    bool prepareDLCForActiveAreas();
    void updateListOfActiveAreasForDLC();
    void setActiveAreaOfRecentDLC();
    bool checkIfDLCExistForActiveAreas();
    void filterOutAreasWithoutDLC(cocos2d::CCMutableArray<AreaMst*>*);
    // members
    bool m_15;
    bool m_16;
    bool m_17;
    bool m_18;
    bool m_19;
    char _p1a[0x6];
    std::string m_20;
    void* m_38;
    void* m_40;
    void* m_48;
    void* m_50;
    void* m_58;
    void* m_60;
};
