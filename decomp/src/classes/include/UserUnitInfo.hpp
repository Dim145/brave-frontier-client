#pragma once
// UserUnitInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <UserUnitSummonerInfoBase.hpp>
class ItemSphereSelectScene;
class UserUnitInfo : public UserUnitSummonerInfoBase {
public:
    virtual void* getTotalHp(); // 0x58
    virtual long long getTotalAtk(); // 0x60
    virtual long long getTotalDef(); // 0x68
    virtual long long getTotalHeal(); // 0x70
    virtual void updatePlayerUnit(); // 0x2a0
    UserUnitInfo();
    UserUnitInfo(std::string);
    ~UserUnitInfo();
    bool isMySummoner() const;
    std::string getUserID();
    void setUserID(std::string);
    std::string getUserDisID();
    void setUserDisID(std::string);
    int getExp();
    void setExp(int);
    int getTotalExp();
    void setTotalExp(int);
    long long getHp();
    void setHp(long long);
    int getSkillP();
    void setSkillP(int);
    int getSkillAccumu();
    void setSkillAccumu(int);
    int getElement();
    void setElement(int);
    int getReceiveDate();
    void setReceiveDate(int);
    std::string getLeaderSkillID();
    void setLeaderSkillID(std::string);
    bool isHaveSkill();
    bool isHaveUltimateSkillCommon();
    int getDeckElementNum();
    std::string getPartyUnitList();
    int getDeckNum();
    void removePlayerUnit();
    void updateUnitStatusInfo();
    void setPreliminaryPassiveList();
    std::string getFriendID();
    void setFriendID(std::string);
    ItemSphereSelectScene* changeEquipItem();
    void setWorkValue(int);
    int getWorkValue();
    int getLimitOverHp();
    void setLimitOverHp(int);
    int getLimitOverAtk();
    void setLimitOverAtk(int);
    int getLimitOverDef();
    void setLimitOverDef(int);
    int getLimitOverHeal();
    void setLimitOverHeal(int);
    void setExtCnt(int);
    int getExtCnt();
    void setNewFlg(int);
    int getNewFlg();
    void removeEquip();
    void removeEquip2();
    void removeEquipAll();
    void setFavorite(int);
    int getFavorite();
    int getUnitImgType();
    void setUnitImgType(int);
    int getFeBP();
    void setFeBP(int);
    int getFeUsedBP();
    void setFeUsedBP(int);
    int getFeMaxUsableBP();
    void setFeMaxUsableBP(int);
    void setDeckNum(int);
    void setDeckElementNum(int);
    void setPartyUnitList(std::vector<std::string, std::allocator<std::string > >);
    void setAddExtraPassiveSkillID(std::string);
    std::string getAddExtraPassiveSkillID();
    void setGuestFlg(bool);
    bool getGuestFlg();
    bool getUnitCacheClear();
    void setUnitCacheClear(bool);
    UserUnitInfo* clone();
    bool isMaxHp() const;
    bool isMaxAttk() const;
    bool isMaxDef() const;
    bool isMaxHeal() const;
    bool isDbbEligible();
    // members
    std::string m_2c8;
    std::string m_2e0;
    SafeInt m_2f8;
    SafeInt m_304;
    SafeInt m_310;
    SafeInt m_31c;
    int m_328;
    int m_32c;
    std::string m_330;
    SafeInt m_348;
    int m_354;
    int m_358;
    int m_35c;
    int m_360;
    SafeInt m_364;
    int m_370;
    int m_374;
    int m_378;
    int m_37c;
    int m_380;
    int m_384;
    std::string m_388;
    int m_3a0;
    int m_3a4;
    std::string m_3a8;
    void* m_3c0;
    void* m_3c8;
    char _p3d0[0x8];
    bool m_3d8;
    bool m_3d9;
};
