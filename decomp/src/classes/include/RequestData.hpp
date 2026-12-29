#pragma once
// RequestData: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RequestData : public cocos2d::CCObject {
public:
    virtual void* getRequestID() = 0; // 0x28
    virtual void create() = 0; // 0x30
    virtual std::string getSendData() = 0; // 0x38
    virtual void* getEncodeKey() = 0; // 0x40
    virtual void* getUrl() = 0; // 0x48
    virtual bool isAsync() = 0; // 0x50
    virtual void debugLog(char const*) = 0; // 0x58
    ~RequestData();
    // members
};
