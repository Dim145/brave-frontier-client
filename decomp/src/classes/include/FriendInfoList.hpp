#pragma once
// FriendInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FriendInfo;
class FriendInfoList : public cocos2d::CCObject {
public:
    static FriendInfoList* shared();
    FriendInfoList();
    ~FriendInfoList();
    void addObject(FriendInfo*);
    void removeAllObjects();
    int getCount();
    int getCountAgreeRec();
    int getCountAgreeOk();
    FriendInfo* getObject(int);
    void* getObjectWithUserID(std::string);
    void* getObjectWithUserID(std::string, int);
    int exist(std::string);
    bool existTypeOK(std::string);
    int typeCheck(std::string);
    void setObjectWithUserID(FriendInfo*);
    // members
    char _p15[0x3];
    void* m_18;
};
