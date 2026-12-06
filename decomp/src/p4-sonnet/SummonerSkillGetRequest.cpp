#include <string>
#include "cocos2d.h"

class JsonNode
{
public:
    void addParam(const char *key, std::string value);
};

class JsonGroup
{
public:
    JsonNode *addNode();
};

class CommonUtils
{
public:
    static std::string IntToString(int conv);
};

class BaseRequest : public cocos2d::CCObject
{
public:
    BaseRequest();
    virtual ~BaseRequest();
    virtual const char *getRequestID();
    virtual BaseRequest *create();
    virtual std::string getSendData();
    virtual const char *getEncodeKey();
    virtual const char *getUrl();
    virtual bool isAsync();
    virtual void debugLog(const char *s);
    virtual void createBody();

    void createUserInfoTag();
    void createSignalKeyTag();
    void createVersionTag();
    JsonGroup *addGroup(const char *name);

private:
    void *m_pad; // 0x18
};

class SummonerSkillGetRequest : public BaseRequest
{
public:
    virtual void createBody();

private:
    std::string m_skillID; // 0x20
    int m_count;           // 0x38
};

void SummonerSkillGetRequest::createBody()
{
    createUserInfoTag();
    createSignalKeyTag();
    createVersionTag();
    JsonNode *node = addGroup("LPx0yZhY")->addNode();
    std::string value = m_skillID + ":" + CommonUtils::IntToString(m_count);
    node->addParam("mgNdrCEe", value);
}
