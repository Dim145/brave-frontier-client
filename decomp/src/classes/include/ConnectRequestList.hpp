#pragma once
// ConnectRequestList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BaseRequest;
class ConnectRequestList : public cocos2d::CCObject {
public:
    virtual ~ConnectRequestList();
    static ConnectRequestList* shared();
    ConnectRequestList();
    void addObject(BaseRequest*);
    void addObject(BaseRequest*, bool);
    void removeAllObjects();
    void removeObject(BaseRequest*);
    int getCount();
    void* getObject(int);
    BaseRequest* getObjectRequestID(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
