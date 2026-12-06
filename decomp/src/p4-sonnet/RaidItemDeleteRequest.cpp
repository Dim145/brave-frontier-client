#include <string>
#include "cocos2d.h"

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

private:
    void *m_pad; // 0x18
};

class RaidItemDeleteRequest : public BaseRequest
{
public:
    RaidItemDeleteRequest();
    virtual ~RaidItemDeleteRequest();
    virtual const char *getRequestID();
    virtual const char *getEncodeKey();
    virtual const char *getUrl();
    virtual void createBody();

private:
    std::string m_str; // 0x20
    int m_value;       // 0x38
};

RaidItemDeleteRequest::RaidItemDeleteRequest()
{
    m_str = "";
    m_value = 0;
}
