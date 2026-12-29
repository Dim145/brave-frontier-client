#pragma once
// RaidFriendRemoveRequest: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidFriendRemoveRequest : public BaseRequest {
public:
    virtual void* getRequestID(); // 0x28
    virtual void* getEncodeKey(); // 0x40
    virtual void* getUrl(); // 0x48
    virtual void createBody(); // 0x60
    RaidFriendRemoveRequest();
    ~RaidFriendRemoveRequest();
    void setParam(std::string, std::string);
    // members
    bool m_20;
    char _p21[0xf];
    void* m_30;
    bool m_38;
    char _p39[0xf];
    void* m_48;
};
