// BattleUnitBuff: functions added later, a file of their own in the library
#include "BattleUnitBuff.hpp"
#include "CommonUtils.hpp"
#include "GameSprite.hpp"
using namespace cocos2d;

cocos2d::CCNode* BattleUnitBuff::createIcon() {
    cocos2d::CCTexture2D* tex;
    bool normal = true;
    if (m_38 == 100553) normal = false;
    if ((m_38 >= 10108 && m_38 < 10115) || (m_38 >= 10101 && m_38 < 10108) || !(m_38 < 11001 || m_38 >= 11003)) normal = false;
    if (m_38 >= 10301 && m_38 < 10553) normal = false;
    if (!(m_38 < 10000 || m_38 >= 10009)) normal = false;
    if (normal) {
        tex = (cocos2d::CCTexture2D*)CommonUtils::getTextureForResource("battle_buff_icon.png");
    } else {
        tex = (cocos2d::CCTexture2D*)CommonUtils::getTextureForResource("battle_buff_icon_sg.png");
    }
    int index;
    switch (m_38) {
    case 10000: m_88 = 0; index = m_88; break;
    case 10500: m_88 = static_cast<int>(getParam(0)) + 2; index = m_88; break;
    case 10001: m_88 = 1; index = m_88; break;
    case 10525: m_88 = 70; index = m_88; break;
    case 10510: m_88 = 42; index = m_88; break;
    case 10522: m_88 = 67; index = m_88; break;
    case 10523: m_88 = 68; index = m_88; break;
    case 10511: m_88 = 43; index = m_88; break;
    case 10524: m_88 = 69; index = m_88; break;
    case 10526: m_88 = 71; index = m_88; break;
    case 10004: m_88 = 10; index = m_88; break;
    case 10002: m_88 = static_cast<int>(getParam(2)) + 2; index = m_88; break;
    case 10003: m_88 = 9; index = m_88; break;
    case 10007: m_88 = 13; index = m_88; break;
    case 10005: m_88 = 11; index = m_88; break;
    case 10006: m_88 = 12; index = m_88; break;
    default: index = getIconIndex(); break;
    }
    if (index < 0) return nullptr;
    int cols = static_cast<int>(tex->getContentSize().width * 0.0625f);
    float x = (index % cols) * 16.0f;
    float y = (index / cols) * 16.0f;
    GameSprite* sprite = new GameSprite();
    sprite->initWithTexture(tex, cocos2d::CCRect(x, y, 16.0f, 16.0f));
    sprite->setVisible(false);
    return sprite;
}
float BattleUnitBuff::getParamSg(int idx)
{
    std::vector<std::string> parts = CommonUtils::parseList(m_48, std::string(","));
    return CommonUtils::StrToFloat(parts[idx]);
}
int BattleUnitBuff::getBuffDisplayType() {
    if (m_dc == -1) {
        m_dc = BUFF_PARAM_TBL[getTableIndex()].disp;
    }
    return m_dc;
}
