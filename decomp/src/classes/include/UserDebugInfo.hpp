#pragma once
// UserDebugInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserDebugInfo : public cocos2d::CCObject {
public:
    static UserDebugInfo* shared();
    UserDebugInfo();
    ~UserDebugInfo();
    bool getTutoDebugFlg();
    bool isDebugMode();
    void setTutoDebugFlg(bool);
    int getTutoChaterID();
    void setTutoChapterID(int);
    void setTutoAllPlayFlg(bool);
    bool getTutoAllPlayFlg();
    bool getArenaTutoDebugFlg();
    void setArenaTutoDebugFlg(bool);
    bool getAgeingFlg();
    void setAgeingFlg(bool);
    bool getUnitBattleCheckFlg();
    void setUnitBattleCheckFlg(bool);
    void setDebugMode(bool);
    bool isDebugMode(int);
    bool getIsColoAgeing();
    void setIsColoAgeing(bool);
    bool getIsColoAuto();
    void setIsColoAuto(bool);
    // members
    char _p15[0x3];
    bool m_18;
    char _p19[0x3];
    int m_1c;
    bool m_20;
    bool m_21;
    bool m_22;
    bool m_23;
    bool m_24;
    bool m_25;
};
