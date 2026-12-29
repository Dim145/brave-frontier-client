#pragma once
// GetAchievementInfoRequest: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BaseRequest.hpp>
class GetAchievementInfoRequest : public BaseRequest {
public:
    virtual void* getRequestID(); // 0x28
    virtual void* getEncodeKey(); // 0x40
    virtual void* getUrl(); // 0x48
    virtual bool isAsync(); // 0x50
    virtual void createBody(); // 0x60
    GetAchievementInfoRequest();
    ~GetAchievementInfoRequest();
    // members
    int m_20;
    int m_24;
    int m_28;
};
