#pragma once
// UserChatLogInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserChatLogInfo;
class UserChatLogInfoList : public cocos2d::CCObject {
public:
    static UserChatLogInfoList* shared();
    UserChatLogInfoList();
    ~UserChatLogInfoList();
    void addObject(UserChatLogInfo*);
    void removeAllObjects();
    void* getCount();
    void* getList();
    void* getListLogIdOrMore(int);
    void* getObject(int);
    UserChatLogInfo* getObjectWithKey(int);
    int getLastLogId();
    int getNotReadCnt(int);
    void checkNum();
    void sort();
    // members
    char _p15[0x3];
    void* m_18;
};
