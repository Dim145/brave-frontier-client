#include "cocos2d.h"

class RaidRoomUserInfo : public cocos2d::CCObject
{
public:
    void setActiveStatus(int activeStatus);

private:
    char m_pad18[0xb4 - 0x18];
    int m_activeStatus; // 0xb4
};

void RaidRoomUserInfo::setActiveStatus(int activeStatus)
{
    m_activeStatus = activeStatus;
}
