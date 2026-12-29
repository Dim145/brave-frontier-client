#pragma once
// UserUnitInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitInfo;
class UserUnitInfoList : public cocos2d::CCNode {
public:
    static UserUnitInfoList* shared();
    static UserUnitInfoList* sharedOriginal();
    UserUnitInfoList();
    ~UserUnitInfoList();
    int getCount();
    cocos2d::CCMutableArray<UserUnitInfo*>* get();
    cocos2d::CCMutableArray<UserUnitInfo*>* getWithSummoner();
    cocos2d::CCMutableArray<UserUnitInfo*>* getParty();
    cocos2d::CCMutableArray<UserUnitInfo*>* getPartyWithSummoner();
    cocos2d::CCMutableArray<UserUnitInfo*>* getNotParty();
    cocos2d::CCMutableArray<UserUnitInfo*>* getNotPartyWithSummoner();
    int getCountWithUnitID(std::string);
    int existEqpSphere(std::string);
    std::string getUserUnitIDEqpFrame(std::string);
    void addObject(UserUnitInfo*);
    void removeAllObjects();
    void removeObject(UserUnitInfo*);
    void removeObjectWithUserUnitID(std::string);
    UserUnitInfo* getObjectWithUserUnitID(std::string);
    void* getObjectWithFriendID(std::string);
    void* getObjectWithUnitID(std::string);
    bool exist(std::string);
    void setFavorite();
    void updateSphereEquipList();
    std::vector<std::string> getAllKeys();
    std::vector<std::string> getAllKeysWithSummoner();
    void unitCacheClearOff();
    void updateSummonerMst();
    // members
    char _p15c[0x4];
    void* m_160;
    void* m_168;
    void* m_170;
};
