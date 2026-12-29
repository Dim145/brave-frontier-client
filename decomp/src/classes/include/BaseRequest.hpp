#pragma once
// BaseRequest: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <RequestData.hpp>
class JsonGroup;
class JsonNode;
class BaseRequest : public RequestData {
public:
    virtual void create(); // 0x30
    virtual std::string getSendData(); // 0x38
    virtual void* getUrl(); // 0x48
    virtual bool isAsync(); // 0x50
    virtual void debugLog(char const*); // 0x58
    virtual void createBody() = 0; // 0x60
    BaseRequest();
    ~BaseRequest();
    JsonGroup* addGroup(char const*);
    void addGumiliveParams(JsonNode*);
    void createUserInfoTag();
    void createTutoUserInfoTag();
    void createDungeonEventUserInfoTag();
    void createSignalKeyTag();
    void createCampaignReceiptInfoTag();
    void createNewsGetInfoTag();
    void createVersionTag();
    void createVersionTag(bool);
    JsonGroup* replaceGroup(char const*);
    // members
    char _p15[0x3];
    void* m_18;
};
