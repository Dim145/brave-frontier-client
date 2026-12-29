#pragma once
// TrialMissionMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class TrialMissionMst : public cocos2d::CCObject {
public:
    TrialMissionMst();
    ~TrialMissionMst();
    void setMissionID(std::string);
    std::string getMissionID();
    void setMonsterID(std::string);
    std::string getMonsterID();
    void setFilePathID(std::string);
    std::string getFilePath();
    void setMessage(std::string);
    void parseMessage(std::string);
    std::string getMessage();
    std::string getMessageRandam();
    int getMaxReserveNum();
    int getRestTurnNum();
    int getRecoveryHpNum();
    int getRecoveryBbNum();
    int getMaxFriendNum();
    void setMessageFilePath(std::string);
    std::string getMessageFilePath();
    void setScript(std::string);
    std::string getScript();
    std::string getLsChangeWaveStr();
    void isLsChangeWave(int);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
    std::string m_60;
    std::string m_78;
    std::string m_90;
    int m_a8;
    int m_ac;
    int m_b0;
    int m_b4;
    std::string m_b8;
    int m_d0;
};
