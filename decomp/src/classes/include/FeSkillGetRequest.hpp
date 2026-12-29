#pragma once
// FeSkillGetRequest: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FeSkillGetRequest : public BaseRequest {
public:
    virtual void* getRequestID(); // 0x28
    virtual void* getEncodeKey(); // 0x40
    virtual void* getUrl(); // 0x48
    virtual void createBody(); // 0x60
    FeSkillGetRequest();
    ~FeSkillGetRequest();
    void setParam(std::string, std::string, std::string);
    // members
    bool m_20;
    char _p21[0xf];
    void* m_30;
    bool m_38;
    char _p39[0xf];
    void* m_48;
    bool m_50;
    char _p51[0xf];
    void* m_60;
};
