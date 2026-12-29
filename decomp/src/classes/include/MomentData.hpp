#pragma once
// MomentData: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FrontierGateMst;
class MissionMst;
class ReinforcementInfo;
class MomentData : public cocos2d::CCObject {
public:
    virtual ~MomentData();
    virtual FrontierGateMst* getFrontierGateMst() const; // 0x28
    virtual void setFrontierGateMst(FrontierGateMst*); // 0x30
    virtual bool getIsFGPlus() const; // 0x38
    virtual void setIsFGPlus(bool); // 0x40
    static MomentData* shared();
    MomentData();
    void clean();
    void cleanRein();
    DungeonMst* getDungeonMst();
    void setDungeonMst(DungeonMst*);
    MissionMst* getMissionMst();
    void setMissionMst(MissionMst*);
    int getAreaType();
    void setAreaType(int);
    void* getRein();
    void setRein(ReinforcementInfo*);
    void setMissionMst();
    // members
    char _p15[0x3];
    void* m_18;
    bool m_20;
    char _p21[0x7];
    void* m_28;
    void* m_30;
    int m_38;
    char _p3c[0x4];
    void* m_40;
};
