#pragma once
// MissionRepeatConfigInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class MissionRepeatConfigInfo : public cocos2d::CCObject {
public:
    static MissionRepeatConfigInfo* shared();
    MissionRepeatConfigInfo();
    void initFlgs();
    ~MissionRepeatConfigInfo();
    void init();
    void setAutoRepeatFlg(bool);
    bool getAutoRepeatFlg();
    void setRepeatCount(int);
    int getRepeatCount();
    void incQuestGameOverCount();
    int getQuestClearCount();
    void decRestRepeatCount();
    int getRestRepeatCount();
    bool getUseDiaFlg();
    void setAutoRecoverStaminaFlg(bool);
    bool getAutoRecoverStaminaFlg();
    void setAutoContinueFlg(bool);
    bool getAutoContinueFlg();
    void setMaxUseDiaCount(int);
    int getMaxUseDiaCount();
    void decRestUseDiaCount();
    int getRestUseDiaCount();
    void setNewUnitDetailDispFlg(bool);
    bool getNewUnitDetailDispFlg();
    void setAutoRestartFlg(bool);
    bool getAutoRestartFlg();
    void setReinforcementFlg(bool);
    bool getReinforcementFlg();
    void setReinforcementFilterFlg(bool);
    bool getReinforcementFilterFlg();
    void setAnimeDispFlg(bool);
    bool getAnimeDispFlg();
    void setTimeLimitQuestFlg(bool);
    bool getTimeLimitQuestFlg();
    // members
    bool m_15;
    char _p16[0x2];
    double m_18;
    int m_20;
    short m_24;
    char _p26[0x2];
    void* m_28;
    int m_30;
    short m_34;
};
