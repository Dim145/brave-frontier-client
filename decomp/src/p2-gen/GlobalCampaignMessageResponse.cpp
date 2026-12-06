#include "cocos2d.h"

class BaseResponse : public cocos2d::CCObject
{
public:
    BaseResponse();
    virtual ~BaseResponse();
};

class GlobalCampaignMessageResponse : public BaseResponse
{
public:
    GlobalCampaignMessageResponse();
    virtual ~GlobalCampaignMessageResponse();

private:
    cocos2d::CCObject *m_message; // 0x18
};

GlobalCampaignMessageResponse::GlobalCampaignMessageResponse()
{
    m_message = NULL;
}
