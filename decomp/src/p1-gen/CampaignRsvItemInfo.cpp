#include <string>

#include "cocos2d.h"

class CampaignRsvItemInfo : public cocos2d::CCObject
{
public:
    virtual ~CampaignRsvItemInfo();

private:
    int m_itemType;       // 0x18
    std::string m_itemID; // 0x20
};

CampaignRsvItemInfo::~CampaignRsvItemInfo()
{
}
