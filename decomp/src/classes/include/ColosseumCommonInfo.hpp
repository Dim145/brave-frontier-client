#pragma once
// ColosseumCommonInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ColosseumPartySelectScene;
class UserUnitInfo;
class ColosseumCommonInfo : public cocos2d::CCObject {
public:
    virtual ~ColosseumCommonInfo();
    static ColosseumCommonInfo* shared();
    ColosseumCommonInfo();
    void clean();
    void setColosseumBattle(int);
    void unitSelectListClean();
    void setBattleStatus(int);
    bool isColosseumOpen();
    std::string getSelectClassID();
    void setSelectClassID(std::string);
    bool getTopArchiveCon();
    void setTopArchiveCon(bool);
    bool getOpenEffect();
    void setOpenEffect(bool);
    bool getDeckEditFlg();
    void setDeckEditFlg(bool);
    bool getColosseumInfoUp();
    void setColosseumInfoUp(bool);
    bool getMatchDeckUp();
    void setMatchDeckUp(bool);
    bool isColosseumBattle();
    bool isSelectUnit();
    std::string getUnitSelectList();
    ColosseumPartySelectScene* setUnitSelectList(cocos2d::CCMutableArray<UserUnitInfo*>*);
    void addUnitSelectList(std::string);
    bool unitSelectListCheck(std::string);
    void unitSelectUnjust();
    int getBattleStatus();
    std::string getTextCPB();
    void setTextCPB(std::string);
    std::string getTextRank();
    void setTextRank(std::string);
    bool unjustCheck();
    void classDeckDataSet(std::string);
    bool deckInitSet();
    class ColosseumFormationMst* getFormationMstPlater(int);
    void* getFormationMstEnemy(int);
    void setFormationResult();
    int getFormationResult();
    void setHaveCBP(int);
    int getHaveCBP();
    void setUseTicketNum(int);
    int getUseTicketNum();
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    bool m_31;
    bool m_32;
    bool m_33;
    bool m_34;
    bool m_35;
    char _p36[0x2];
    std::string m_38;
    int m_50;
    char _p54[0x4];
    std::string m_58;
    std::string m_70;
    double m_88;
    int m_90;
};
