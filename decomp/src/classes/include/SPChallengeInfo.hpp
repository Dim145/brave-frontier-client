#pragma once
// SPChallengeInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SPChallengeItemMst;
class SPChallengeResReward;
class SPChallengeInfo : public cocos2d::CCObject {
public:
    static SPChallengeInfo* shared();
    SPChallengeInfo();
    void responseClean();
    ~SPChallengeInfo();
    void selectItemSetClean();
    void rewPtRemoveAllObjects();
    void rewPgRemoveAllObjects();
    std::string getSPChlngID();
    void setSPChlngID(std::string);
    SPChallengeItemMst* getSelectItemSet();
    void setSelectItemSet(SPChallengeItemMst*);
    int getStartScore();
    void setStartScore(int);
    void* getResScore();
    void setResScore(long long);
    std::string getResNote();
    void setResNote(std::string);
    int getResProgress();
    void setResProgress(int);
    void getBattleDataSet();
    void setResWinScore(int);
    void setResDeadScore(int);
    void setResSparkScore(int);
    void setResOverKillScore(int);
    void setResMultiKillScore(int);
    void setResWeakAtkScore(int);
    int getResWinScore();
    int getResDeadScore();
    int getResSparkScore();
    int getResOverKillScore();
    int getResMultiKillScore();
    int getResWeakAtkScore();
    std::string getResGradeID();
    void setResGradeID(std::string);
    int getResGetZel();
    void setResGetZel(int);
    int getResGetKarma();
    void setResGetKarma(int);
    void rewPtAddObject(SPChallengeResReward*);
    void* rewPtGetObject(int);
    void* rewPtGetList();
    std::string getSetID();
    void setSetID(std::string);
    void rewPgAddObject(SPChallengeResReward*);
    void* rewPgGetObject(int);
    void* rewPgGetList();
    // members
    char _p15[0x3];
    std::string m_18;
    void* m_30;
    int m_38;
    char _p3c[0x4];
    void* m_40;
    std::string m_48;
    int m_60;
    int m_64;
    int m_68;
    int m_6c;
    int m_70;
    int m_74;
    int m_78;
    char _p7c[0x4];
    std::string m_80;
    int m_98;
    int m_9c;
    std::string m_a0;
    void* m_b8;
    void* m_c0;
};
