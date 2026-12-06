#include <string>

#include "cocos2d.h"

class StringLabel;

class CommonUtils
{
public:
    static int getRandom(int min, int max);
};

class CampaignRsvItemInfo : public cocos2d::CCObject
{
public:
    CampaignRsvItemInfo();
    virtual ~CampaignRsvItemInfo();

    void setItemNum(int num);

private:
    int m_key;                   // 0x18
    std::string m_itemID;        // 0x20
    int m_dispOrder;             // 0x38
    int m_itemNum;               // 0x3c
    int m_useNum;                // 0x40
    StringLabel *m_itemNumLabel; // 0x48
};

CampaignRsvItemInfo::CampaignRsvItemInfo()
{
    m_key = CommonUtils::getRandom(1000000, 9000000);
    setItemNum(0);
    m_useNum = 0;
    m_itemNumLabel = NULL;
}

void CampaignRsvItemInfo::setItemNum(int num)
{
    m_itemNum = m_key + num;
}
