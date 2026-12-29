// BattleUnitBuff: functions in the order of the library
#include "BattleUnitBuff.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitState.hpp"
#include "BuffDescList.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameSprite.hpp"
using namespace cocos2d;

BattleUnitBuff::BattleUnitBuff(BattleUnit* unit) : BattleUnitState() {
    autorelease();
    m_38 = 0;
    m_90 = 0;
    m_dc = -1;
    m_88 = -1;
    m_70 = "";
    m_68 = nullptr;
    m_20 = unit;
    m_b8 = -1;
    m_bc = false;
    m_c0 = 0;
    m_34 = false;
    m_c8 = nullptr;
    m_d0 = 0.0;
    m_8c = true;
    m_d8 = 0;
}
BattleUnitBuff::~BattleUnitBuff() {
    GameLayer::shared()->removeChild(static_cast<cocos2d::CCNode*>(m_68));
}
void BattleUnitBuff::update()
{
    if (m_68)
        GameLayer::shared()->reorderChid(m_18, 0x640, m_68);
}
void BattleUnitBuff::clearIcon()
{
    if (m_68)
        m_68->setVisible(false);
    m_68 = nullptr;
}
static inline void setCategoryDir(BattleUnitBuff* b) {
    b->m_90 = 1;
    if (b->getParam(1) < 0.0f) {
        b->m_90 = 2;
    }
}
int BattleUnitBuff::getBuffCategory() {
    int t = m_38;
    if ((unsigned)(t - 0x2e) <= 2u) {
        setCategoryDir(this);
    } else if ((unsigned)(t - 0x89) <= 2u) {
        setCategoryDir(this);
    } else if (m_90 == 0) {
        for (int i = 0; i < 217; i++) {
            if (t == BUFF_PARAM_TBL[i].id) {
                m_90 = BUFF_PARAM_TBL[i].v1;
                break;
            }
        }
    }
    return m_90;
}
float BattleUnitBuff::getParam(int idx) {
    if (m_a0.size() == 0) {
        if (m_48.find(",") != std::string::npos) {
            m_a0 = CommonUtils::parseList(m_48, std::string(","));
        } else {
            m_a0 = CommonUtils::parseList(m_48, std::string(":"));
        }
    }
    float r = 0.0f;
    if (m_a0.size() > idx) {
        r = CommonUtils::StrToFloat(m_a0[idx]);
    }
    return r;
}
bool BattleUnitBuff::isDebuff() {
    return getBuffCategory() == 2;
}
GameSprite* BattleUnitBuff::getIcon() {
    if (m_68 == nullptr) {
        m_68 = createIcon();
        update();
    }
    return static_cast<GameSprite*>(m_68);
}
int BattleUnitBuff::getIconIndex()
{
    if (m_88 >= 0) return m_88;
    int r;
    int id = m_38;
    unsigned a = id - 0xd;
    if (a <= 2) {
        int s = m_60;
        r = s * 3 + a % 3 + 9;
    } else {
        unsigned b = id - 0x11;
        if (b <= 2) {
            int s = m_60;
            r = s * 3 + b % 3 + 0x1b;
        } else {
            unsigned c = id - 0x2e;
            if (c <= 2) {
                if (getParam(1) < 0.0f) r = m_38 + 0x26;
                else r = id + 0x65;
            } else {
                unsigned d = id - 0x89;
                if (d <= 2) {
                    if (getParam(1) < 0.0f) r = m_38 - 0x35;
                    else r = id + 0x11;
                } else {
                    unsigned e = id - 0x1e;
                    if (e < 6) {
                        if (getParam(0) < 0.0f) r = -1;
                        else r = id + 0x18;
                    } else {
                        size_t idx = 0;
                        for (size_t j = 0; j < 0xd9; j++) {
                            if (id == BUFF_PARAM_TBL[j].id) { idx = j; break; }
                        }
                        r = BUFF_PARAM_TBL[idx].v2;
                    }
                }
            }
        }
    }
    m_88 = r;
    return r;
}
int BattleUnitBuff::getTableIndex()
{
    for (int i = 0; i != 0xd9; i++) {
        if (m_38 == BUFF_PARAM_TBL[i].id)
            return i;
    }
    return 0;
}
int BattleUnitBuff::getIconType() { return 1; }
int BattleUnitBuff::getBuffID() { return m_38; }
void BattleUnitBuff::setBuffID(int a0) { m_38 = a0; }
int BattleUnitBuff::getRestTurn() { return m_3c; }
void BattleUnitBuff::setRestTurn(int a0) { m_3c = a0; }
void BattleUnitBuff::decRestTurn(int)
{
    if (isDecTurnEnable()) {
        int n = m_3c - 1;
        if (n >= 0)
            m_3c = n;
    }
}
int BattleUnitBuff::getType() { return m_40; }
void BattleUnitBuff::setType(int a0) { m_40 = a0; }
std::string BattleUnitBuff::getParams() { return m_48; }
void BattleUnitBuff::setParams(std::string a0) { m_48 = a0; }
int BattleUnitBuff::getElement() { return m_60; }
void BattleUnitBuff::setElement(int a0) { m_60 = a0; }
void BattleUnitBuff::incParam(int idx, int v) {
    float cur = getParam(idx);
    long count = m_a0.size();
    if (static_cast<unsigned long>(idx) < static_cast<unsigned long>(count)) {
        m_a0[idx] = CommonUtils::IntToString(static_cast<int>(cur) + v);
    }
}
void BattleUnitBuff::setParam(int idx, int v) {
    long count = m_a0.size();
    if (static_cast<unsigned long>(idx) < static_cast<unsigned long>(count)) {
        m_a0[idx] = CommonUtils::IntToString(v);
    }
}
void BattleUnitBuff::buffParamsClean() {
    m_a0.clear();
}
void BattleUnitBuff::setClearEnable(bool a0) { m_8c = a0; }
bool BattleUnitBuff::getClearEnable() { return m_8c; }
std::string BattleUnitBuff::getDesc()
{
    int icon = getIconIndex();
    switch (m_38) {
    case 0x2710: case 0x2711: case 0x2712: case 0x2713:
    case 0x2714: case 0x2715: case 0x2716: case 0x2717:
    case 0x2904: case 0x2905: case 0x2936: case 0x2937: case 0x2938:
        return BuffDescList::shared()->getDescSg(icon);
    case 0x2718:
        return BuffDescList::shared()->getDescSg(15);
    default:
        return BuffDescList::shared()->getDesc(icon);
    }
}
std::string BattleUnitBuff::getShortDesc()
{
    int icon = getIconIndex();
    if (m_38 >= 10000 && m_38 < 10008) return BuffDescList::shared()->getShortDescSg(icon);
    if (m_38 == 10500) return BuffDescList::shared()->getShortDescSg(icon);
    if (m_38 == 10008) return BuffDescList::shared()->getShortDescSg(15);
    if ((m_38 >= 10101 && m_38 < 10115) || (m_38 >= 10301 && m_38 < 10407) ||
        m_38 == 10501 || m_38 == 10502 || m_38 == 10510 || (m_38 >= 10512 && m_38 < 10527) || (m_38 >= 10550 && m_38 < 10553) ||
        m_38 == 11001 || m_38 == 11002 || m_38 == 100553)
        return BuffDescList::shared()->getShortDescSg(icon);
    return BuffDescList::shared()->getShortDesc(icon);
}
bool BattleUnitBuff::isDispIcon() {
    if (!BattleUnitState::isDispIcon()) return false;
    if (m_20->getType() != 2) return getBuffDisplayType() != 2;
    bool a = true;
    if (!m_20->isMyTurn() && m_3c == 1 && isDecTurnEnable()) a = getBuffDisplayType() != 1;
    bool t = getBuffDisplayType() != 2;
    return a && t;
}
bool BattleUnitBuff::isUltimateSkill() { return getUltimateSkillFlg(); }
int BattleUnitBuff::getEvaluateValud() { return 0; }
void BattleUnitBuff::upDateMultiEnemyTime(double t)
{
    if (m_c0 >= 1 && m_d0 < t)
        m_d0 = t;
}
void BattleUnitBuff::setMultiEnemyTime(int a0) {  }
int BattleUnitBuff::getMultiEnemyLastTime()
{
    if (m_c0 == -1)
        return 1;
    return m_c0;
}
void BattleUnitBuff::setDbbSkillFlg(bool a0) { m_34 = a0; }
bool BattleUnitBuff::getDbbSkillFlg() { return m_34; }
int BattleUnitBuff::isDBBSkill() { return m_34; }
bool BattleUnitBuff::getUltimateSkillFlg() const { return m_bc; }
void BattleUnitBuff::setUltimateSkillFlg(bool a0) { m_bc = a0; }
int BattleUnitBuff::getPassiveIndex() const { return m_d8; }
void BattleUnitBuff::setPassiveIndex(int a0) { m_d8 = a0; }
