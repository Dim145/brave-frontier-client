#pragma once
// RaidMissionClientEventList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidMissionClientEvent;
class RaidMissionClientEventList : public cocos2d::CCObject {
public:
    static RaidMissionClientEventList* shared();
    RaidMissionClientEventList();
    ~RaidMissionClientEventList();
    void removeAllObjects();
    void clear();
    void removeObjects(std::string);
    void* getObjectWithEventID(int);
    int getCount();
    void* getObject(int);
    void addBossDamage(std::string);
    void* getNewEvent(int);
    void addBossRecover(std::string);
    void addUseItem(std::string);
    void addSharingBossBuff(std::string);
    void addSharingBossStatus(std::string);
    void setEventID(int);
    bool typeSharingCheck(RaidMissionClientEvent*);
    // members
    char _p15[0x3];
    void* m_18;
    int m_20;
};
