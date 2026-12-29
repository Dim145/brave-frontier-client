#pragma once
// FrontierGatePartyDeckInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FrontierGatePartyDeckInfo;
class FrontierGatePartyDeckInfoList : public cocos2d::CCObject {
public:
    static FrontierGatePartyDeckInfoList* shared();
    FrontierGatePartyDeckInfoList();
    ~FrontierGatePartyDeckInfoList();
    void removeAllObjects();
    void removeObject(FrontierGatePartyDeckInfo*);
    int getCount();
    void* getObject(int);
    void addObject(FrontierGatePartyDeckInfo*);
    void* getObjectID(std::string);
    void* getObjectDisp(int);
    void* getList();
    void setPercentHp();
    void percentHpRenewal();
    bool isDataInit();
    void* getFriendObject();
    void removeObjectWithFriend();
    void reviving();
    // members
    char _p15[0x3];
    void* m_18;
};
