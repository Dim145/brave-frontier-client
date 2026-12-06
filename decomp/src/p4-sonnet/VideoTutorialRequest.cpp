#include "cocos2d.h"

class BaseRequest : public cocos2d::CCObject
{
public:
    virtual ~BaseRequest();
};

class VideoTutorialRequest : public BaseRequest
{
public:
    virtual ~VideoTutorialRequest();
};

VideoTutorialRequest::~VideoTutorialRequest()
{
}
