#include <string>

#include "cocos2d.h"

class GachaBonusGateInfo : public cocos2d::CCObject
{
public:
    void setTimeLeft(int timeLeft);

private:
    std::string m_gachaId;    // 0x18
    std::string m_subGachaId; // 0x30
    int m_timeLeft;           // 0x48
};

void GachaBonusGateInfo::setTimeLeft(int timeLeft)
{
    m_timeLeft = timeLeft;
}
