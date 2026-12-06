#include "cocos2d.h"

class BaseRequest : public cocos2d::CCObject
{
public:
    virtual ~BaseRequest();
};

class GuildInfoRequest : public BaseRequest
{
public:
    virtual const char *getRequestID();
};

const char *GuildInfoRequest::getRequestID()
{
    return "138ba8d4";
}
