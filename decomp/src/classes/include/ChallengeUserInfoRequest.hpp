#pragma once
// ChallengeUserInfoRequest: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ChallengeUserInfoRequest : public BaseRequest {
public:
    virtual void* getRequestID(); // 0x28
    virtual void* getEncodeKey(); // 0x40
    virtual void* getUrl(); // 0x48
    virtual void createBody(); // 0x60
    ChallengeUserInfoRequest();
    ~ChallengeUserInfoRequest();
    void setFrohunID(std::string);
    std::string getFrohunID();
    void setMissionID(std::string);
    std::string getMissionID();
    // members
    std::string m_20;
    std::string m_38;
};
