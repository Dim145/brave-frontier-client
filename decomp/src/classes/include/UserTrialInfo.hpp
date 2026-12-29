#pragma once
// UserTrialInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DungeonMst;
class MissionMst;
class UserPartyDeck;
class UserUnitInfo;
class UserTrialInfo : public cocos2d::CCObject {
public:
    static UserTrialInfo* shared();
    UserTrialInfo();
    ~UserTrialInfo();
    void clear();
    int getUsefulDeckCost();
    void setMissionMst(MissionMst*);
    MissionMst* getMissionMst();
    void setDungeonMst(DungeonMst*);
    DungeonMst* getDungeonMst();
    bool getDeckEditFlg();
    void setDeckEditFlg(bool);
    void unitSelectListClean();
    void setUnitSelectList(cocos2d::CCMutableArray<UserUnitInfo*>*);
    void addUnitSelectList(std::string);
    void setUnitSelectListFromDeck(UserPartyDeck*);
    std::string getUnitSelectList();
    bool isSelectUnit();
    bool unitSelectListCheck(std::string);
    bool unjustCheck();
    void unitSelectUnjust();
    int deckInitSet();
    void setDeckInitFlg(bool);
    bool getDeckInitFlg();
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    bool m_28;
    char _p29[0x7];
    std::string m_30;
    bool m_48;
};
