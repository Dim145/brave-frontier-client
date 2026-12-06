#include <string>
#include "cocos2d.h"

class MissionRewardInfo : public cocos2d::CCObject
{
public:
    void setClearBonus(std::string clearBonus);

private:
    std::string m_clearBonus; // 0x18
};

void MissionRewardInfo::setClearBonus(std::string clearBonus)
{
    m_clearBonus = clearBonus;
}
