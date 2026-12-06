#include <string>

#include "cocos2d.h"

class BannerLinkInfo : public cocos2d::CCObject
{
public:
    virtual ~BannerLinkInfo();

private:
    std::string m_bannerID;  // 0x18
    std::string m_name;      // 0x30
    std::string m_targetOS;  // 0x48
    std::string m_url;       // 0x60
    int m_dispOrder;         // 0x78
    std::string m_imgPath;   // 0x80
};

BannerLinkInfo::~BannerLinkInfo()
{
}
