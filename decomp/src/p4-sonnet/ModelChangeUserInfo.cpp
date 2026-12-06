#include <string>
#include "cocos2d.h"

class ModelChangeUserInfo : public cocos2d::CCObject
{
public:
    void setAccountID(std::string accountID);

private:
    char m_pad[0x48 - 0x18];
    std::string m_accountID; // 0x48
};

void ModelChangeUserInfo::setAccountID(std::string accountID)
{
    m_accountID = accountID;
}
