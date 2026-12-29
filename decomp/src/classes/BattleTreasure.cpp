// BattleTreasure: functions in the order of the library
#include "BattleTreasure.hpp"
#include "BattleItemList.hpp"
#include "BattleMimicInfo.hpp"
#include "BattleRewardList.hpp"
#include "BattleState.hpp"
#include "BattleTreasureItem.hpp"
#include "BattleTreasureList.hpp"
#include "CommonUtils.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeCgg.hpp"
#include "EdgeAnimeCgs.hpp"
#include "EdgeAnimeList.hpp"
#include "GameUtils.hpp"
#include "MissionTreasureBoxDropInfo.hpp"
#include "ParticleAnime.hpp"
#include "ParticleAnimeList.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include <string.h>
using namespace cocos2d;

BattleTreasure::BattleTreasure()
{
    m_160 = new cocos2d::CCMutableArray<BattleTreasureItem*>();
    m_168 = nullptr;
    m_170 = nullptr;
    m_178 = false;
    m_179 = false;
    m_180 = nullptr;
    m_1a0 = nullptr;
    m_1a8 = false;
    m_1ac = 0;
    m_1b0 = 0;
    autorelease();
}
BattleTreasure::~BattleTreasure()
{
    m_160->release();
    EdgeAnimeList::shared()->removeAnime(m_168);
    EdgeAnimeList::shared()->removeAnime(m_170);
    if (m_168) m_168->release();
    if (m_170) m_170->release();
    if (m_1a0) {
        m_1a0->setEnable(false);
        m_1a0->release();
    }
    if (m_180) m_180->release();
}
bool BattleTreasure::init() {
    m_178 = false;
    m_179 = false;
    return true;
}
void BattleTreasure::create(std::string data)
{
    m_188 = data;
    m_160->removeAllObjects();
    bool raid = BattleState::shared()->isPlayRaidMission();
    std::vector<std::string> list = CommonUtils::parseList(data, ",");
    float sum = 0.0f;
    for (size_t i = 0; list.size() > i; i++) {
        const char* s = list[i].c_str();
        BattleTreasureItem* item = new BattleTreasureItem();
        switch ((unsigned int)i) {
        case 0:
            m_15c = CommonUtils::StrToFloat(s);
            continue;
        case 4: {
            float f = CommonUtils::StrToFloat(strtok(const_cast<char*>(s), ":"));
            item->m_18 = SafeFloat(f);
            item->m_24 = 4;
            item->setName(strtok(nullptr, ":"));
            item->m_40 = SafeInt(CommonUtils::StrToInt(strtok(nullptr, ":")));
            break;
        }
        case 2: {
            float f = CommonUtils::StrToFloat(strtok(const_cast<char*>(s), ":"));
            item->m_18 = SafeFloat(f);
            item->m_24 = 2;
            item->m_40 = SafeInt(CommonUtils::StrToInt(strtok(nullptr, ":")));
            if (raid) {
                int n = (int)item->m_18.get();
                if (n >= 1) {
                    float v = (float)n;
                    sum += v;
                    item->m_18 = SafeFloat(0.0f);
                }
            }
            break;
        }
        case 3: {
            float f = CommonUtils::StrToFloat(strtok(const_cast<char*>(s), ":"));
            item->m_18 = SafeFloat(f);
            item->m_24 = 3;
            item->m_40 = SafeInt(CommonUtils::StrToInt(strtok(nullptr, ":")));
            if (raid) {
                int n = (int)item->m_18.get();
                float v = sum + (float)n;
                item->m_18 = SafeFloat(v);
            }
            break;
        }
        case 1: {
            float f = CommonUtils::StrToFloat(strtok(const_cast<char*>(s), ":"));
            item->m_18 = SafeFloat(f);
            item->m_24 = 1;
            item->m_40 = SafeInt(CommonUtils::StrToInt(strtok(nullptr, ":")));
            if (raid) {
                int n = (int)item->m_18.get();
                if (n >= 1) {
                    float v = (float)n;
                    sum += v;
                    item->m_18 = SafeFloat(0.0f);
                }
            }
            break;
        }
        default:
            break;
        }
        m_160->addObject(item);
    }
}
static inline void setTargetID(BattleTreasureItem* item, std::string id)
{
    item->m_28.assign(id.data(), id.size());
}
void BattleTreasure::create(MissionTreasureBoxDropInfo* info)
{
    m_1b0 = info->getGroupOrder();
    m_160->removeAllObjects();

    BattleTreasureItem* item = new BattleTreasureItem();
    item->m_24 = info->getTargetType();
    setTargetID(item, info->getTargetID());
    item->m_40 = SafeInt(info->getTargetNum());
    cocos2d::CCMutableArray<BattleTreasureItem*>* list = m_160;
    list->addObject(item);

    if (info->isMimic()) {
        BattleMimicInfo* mimic = new BattleMimicInfo();
        m_180 = mimic;
        std::vector<std::string> parts = CommonUtils::parseList(info->getMimicParams(), ":");
        mimic->setMonsterGroupID(parts[0]);
        if (parts.size() >= 2) {
            mimic->setDropUnitID(parts[3]);
            mimic->setDropUnitLevel(CommonUtils::StrToInt(parts[4]));
            mimic->setDropUnitType(CommonUtils::StrToInt(parts[5]));
            if (parts.size() >= 7) mimic->setDropExtraSkill(parts[6]);
        }
    }
}
void BattleTreasure::restartMission(float x, float y, MissionTreasureBoxDropInfo* info, int visible)
{
    create(info);
    m_168 = (EdgeAnime*)createTreasureAnime();
    m_168->setOpacity(255);
    if (m_168)
        m_168->retain();
    EdgeAnimeList::shared()->addAnime(m_168);
    BattleTreasureList::shared()->addObject(this);
    if (visible) {
        m_168->setIsVisible(false);
        m_178 = true;
    }
    m_168->setPosition(x, y);
}
long long BattleTreasure::createTreasureAnime()
{
    cocos2d::CCTexture2D* tex = CommonUtils::getTexture(CommonUtils::getResourcePath("treasure_box.png"));
    EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath("treasure_box_cgg.csv"));
    EdgeAnime* anime = new EdgeAnime();
    anime->init(2, tex, cgg, false);
    anime->setZorder(1000);
    EdgeAnimeCgs* wait = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath("treasure_box_wait_cgs.csv"));
    EdgeAnimeCgs* open = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath("treasure_box_open_cgs.csv"));
    EdgeAnimeCgs* vibe = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath("treasure_box_vibe_cgs.csv"));
    anime->addCgs(0, wait, 0);
    anime->addCgs(1, open, 1);
    anime->addCgs(2, vibe, 0);
    anime->setActiveCgs(0);
    if (m_180) anime->setActiveCgs(2);
    return (long long)anime;
}
bool BattleTreasure::isDrop() { return m_1a8; }
struct DirectorVtableView {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual float getSpeedFactor();
};
void BattleTreasure::dropTreasureBox(float x, float y)
{
    if (!m_168) {
        m_168 = reinterpret_cast<EdgeAnime*>(createTreasureAnime());
        m_168->setOpacity(0);
        if (m_168) m_168->retain();
        EdgeAnimeList::shared()->addAnime(m_168);
        BattleTreasureList::shared()->addObject(this);
        m_168->setPosition(x, y);
        float t = (float)(0.1 / reinterpret_cast<DirectorVtableView*>(cocos2d::CCDirector::sharedDirector())->getSpeedFactor());
        cocos2d::CCFiniteTimeAction* fade = cocos2d::CCFadeIn::create(t);
        cocos2d::CCFiniteTimeAction* move = cocos2d::CCMoveBy::create(t, cocos2d::CCPoint(0.0f, -16.0f));
        cocos2d::CCFiniteTimeAction* jump = cocos2d::CCJumpBy::create(t, cocos2d::CCPoint(2.0f, -2.0f), 4.0f, 1);
        cocos2d::CCFiniteTimeAction* s1 = cocos2d::CCSpawn::create(move, fade, nullptr);
        cocos2d::CCFiniteTimeAction* s2 = cocos2d::CCSpawn::create(jump, nullptr);
        cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(s1, s2, nullptr);
        m_168->runEdgeAction(seq);

        ParticleAnime* p = ParticleAnime::create(CommonUtils::getLocalPath("eff_page_509.plist"));
        p->setLayerID(2);
        p->setZorder(1000);
        p->setPosition(x, y);
        p->setAutoRemoveOnFinish(true);
        ParticleAnimeList::shared()->addAnime(p);
    }
}
void BattleTreasure::setMimicInfo(BattleMimicInfo* info) {
    m_180 = info;
    if (m_168) m_168->setActiveCgs(2);
}
BattleMimicInfo* BattleTreasure::getMimicInfo() { return m_180; }
using namespace cocos2d;
void BattleTreasure::openTreasureBox()
{
    if (!m_168->isRunnningActions() && !m_178) {
        m_1a0->setVisible(false);
        m_168->setZorder(0x3de);
        m_168->setActiveCgs(1);
        cocos2d::CCFiniteTimeAction* seq;
        if (m_180) {
            cocos2d::CCFiniteTimeAction* delay = cocos2d::CCDelayTime::create(0.5f);
            cocos2d::CCFiniteTimeAction* erase = cocos2d::CCCallFunc::create(this, callfunc_selector(BattleTreasure::eraseTreasureBox));
            seq = cocos2d::CCSequence::create(delay, erase, NULL);
        } else {
            cocos2d::CCFiniteTimeAction* delay0 = cocos2d::CCDelayTime::create(0.1f);
            cocos2d::CCFiniteTimeAction* drop = cocos2d::CCCallFunc::create(this, callfunc_selector(BattleTreasure::dropTreasureItem));
            cocos2d::CCFiniteTimeAction* delay1 = cocos2d::CCDelayTime::create(1.0f);
            cocos2d::CCFiniteTimeAction* fade = cocos2d::CCFadeOut::create(0.5f);
            cocos2d::CCFiniteTimeAction* erase = cocos2d::CCCallFunc::create(this, callfunc_selector(BattleTreasure::eraseTreasureBox));
            seq = cocos2d::CCSequence::create(delay0, drop, delay1, fade, erase, NULL);
        }
        m_168->runEdgeAction(seq);

        CCTexture2D* tex = CommonUtils::getTexture(CommonUtils::getResourcePath("treasure_box.png"));
        EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath("treasure_box_cgg.csv"));
        EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath("treasure_box_cover_cgs.csv"));

        m_170 = new EdgeAnime();
        m_170->init(2, tex, cgg, cgs, false);
        m_170->setZorder(0x3e0);
        m_170->setPosition(m_168->getAnimeX(), m_168->getAnimeY());
        if (m_170)
            m_170->retain();
        EdgeAnimeList::shared()->addAnime(m_170);

        cocos2d::CCFiniteTimeAction* d0 = cocos2d::CCDelayTime::create(0.1f);
        cocos2d::CCFiniteTimeAction* d1 = cocos2d::CCDelayTime::create(1.0f);
        cocos2d::CCFiniteTimeAction* fo = cocos2d::CCFadeOut::create(0.5f);
        cocos2d::CCFiniteTimeAction* seq2 = cocos2d::CCSequence::create(d0, d1, fo, NULL);
        m_170->runEdgeAction(seq2);

        ParticleAnime* particle = ParticleAnime::create(CommonUtils::getLocalPath("eff_page_510.plist"));
        particle->setLayerID(2);
        particle->setZorder(0x3df);
        float px = m_168->getAnimeX();
        particle->setPosition(px, m_168->getAnimeY() - 4.0f);
        particle->setAutoRemoveOnFinish(true);
        ParticleAnimeList::shared()->addAnime(particle);
        m_178 = true;
    }
}
static cocos2d::CCRect makeRect(BattleTreasure* self)
{
    cocos2d::CCSize size = self->m_168->getSize(0);
    float x = self->m_168->getAnimeX() + size.width * -0.5f;
    float y = self->m_168->getAnimeY() + -16.0f;
    return cocos2d::CCRect(x, y, size.width, size.height);
}
void BattleTreasure::dropTreasureItem()
{
    if (m_179 || m_180) return;
    if (m_160->count() == 0) return;
    BattleTreasureItem* item = m_160->getObjectAtIndex(0);
    if (!item) return;
    BattleParty* party = BattleState::shared()->getPlayerParty();
    cocos2d::CCRect rect = makeRect(this);
    switch (item->m_24) {
    case 3: {
        for (int i = 0; i < item->m_40.get(); i++) {
            bool hit = GameUtils::judgeBattlePercent(50.0f);
            BattleItemList* il = BattleItemList::shared();
            if (hit) {
                il->setBattleCrystal(2, cocos2d::CCRect(rect), party, false);
            } else {
                il->setHeartCrystal(2, cocos2d::CCRect(rect), party, false);
            }
        }
        break;
    }
    case 1: {
        int zel = item->m_40.get();
        BattleRewardList::shared()->incSendZel(zel);
        int n = zel / 20 + (zel % 20 != 0);
        int cnt = n < 50 ? n : 50;
        for (int i = 0; i < cnt; i++) {
            int amount = (i == cnt - 1) ? zel : 20;
            float sx = rect.origin.x + (float)GameUtils::getBattleRandom(-4, 4);
            float sy = rect.origin.y;
            BattleItemList::shared()->setZel(2, cocos2d::CCRect(sx, sy, rect.size.width, rect.size.height), amount, false);
            zel -= amount;
        }
        break;
    }
    case 2: {
        int karma = item->m_40.get();
        BattleRewardList::shared()->incSendKarma(karma);
        int n = karma / 20 + (karma % 20 != 0);
        int cnt = n < 50 ? n : 50;
        for (int i = 0; i < cnt; i++) {
            int amount = (i == cnt - 1) ? karma : 20;
            float sx = rect.origin.x + (float)GameUtils::getBattleRandom(-12, 12);
            float sy = rect.origin.y;
            BattleItemList::shared()->setKarma(2, cocos2d::CCRect(sx, sy, rect.size.width, rect.size.height), amount, false);
            karma -= amount;
        }
        break;
    }
    case 4: {
        for (int i = 0; i < item->m_40.get(); i++) {
            BattleItemList::shared()->setMaterial(2, rect, item->m_28);
        }
        break;
    }
    }
    m_179 = true;
}
void BattleTreasure::eraseTreasureBox() {
    m_168->setIsVisible(false);
    if (m_170) m_170->setIsVisible(false);
}
void BattleTreasure::actionEraseTreasureBox()
{
    if (m_168->getIsVisible()) {
        cocos2d::CCFadeOut* fade = cocos2d::CCFadeOut::create(0.5f);
        cocos2d::CCCallFunc* call = cocos2d::CCCallFunc::create(this, (cocos2d::SEL_CallFunc)&BattleTreasure::eraseTreasureBox);
        cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(fade, call, nullptr);
        m_168->runEdgeAction(seq);
    }
}
bool BattleTreasure::isEraseTreasureBox() {
    bool r = true;
    if (m_168) r = !m_168->getIsVisible();
    return r;
}
cocos2d::CCObject* BattleTreasure::drawingItem() {
    if (m_160->count() == 0) return nullptr;
    return m_160->getObjectAtIndex(0);
}
cocos2d::CCRect BattleTreasure::getDropRect()
{
    cocos2d::CCSize size = m_168->getSize(0);
    float x = m_168->getAnimeX() + size.width * -0.5f;
    float y = m_168->getAnimeY() - 16.0f;
    return cocos2d::CCRect(x, y, size.width, size.height);
}
void BattleTreasure::setTouchAnime()
{
    if (!m_178) {
        if (m_1a0) {
            m_1a0->setVisible(true);
        } else {
            float x = m_168->getAnimeX();
            float y = m_168->getAnimeY() - 24.0f;
            m_1a0 = (SuperAnimEx*)SuperAnimList::shared()->addAnime(2, CommonUtils::getLocalPath("Touch.sam"), x, y);
            m_1a0->setZorder((int)(y + 2000.0f));
            m_1a0->retain();
            if (BattleState::shared()->isAutoBattle())
                m_1a0->setVisible(false);
        }
    }
}
void BattleTreasure::setTouchAnimeVisible(bool a0) { if (m_1a0) m_1a0->setVisible(a0); }
bool BattleTreasure::isDropTreasureItem() { return m_179; }
bool BattleTreasure::isOpenTreasureBox() { return m_178; }
cocos2d::CCRect BattleTreasure::getTouchRect()
{
    cocos2d::CCSize size = m_168->getSize(0);
    float x = m_168->getAnimeX() + size.width * -0.5f;
    float y = m_168->getAnimeY() - size.height;
    return cocos2d::CCRect(x, y, size.width, size.height);
}
float BattleTreasure::getDropPer() { return m_15c; }
void BattleTreasure::setDropPer(float a0) { m_15c = a0; }
void BattleTreasure::stopAction() {  }
void BattleTreasure::reStartAction() {  }
float BattleTreasure::getSortY() {
    if (m_178 && m_180) return 0.0f;
    return m_168->getAnimeY();
}
void BattleTreasure::setZorder(int a0) { m_168->setZorder(a0); }
EdgeAnime* BattleTreasure::getTreasureAnime() { return m_168; }
std::string BattleTreasure::getStrParm() { return m_188; }
float BattleTreasure::getTreasureX() { return m_168->getAnimeX(); }
float BattleTreasure::getTreasureY() { return m_168->getAnimeY(); }
int BattleTreasure::getMaxZel()
{
    cocos2d::CCMutableArray<BattleTreasureItem*>* items = static_cast<cocos2d::CCMutableArray<BattleTreasureItem*>*>(m_160);
    int sum = 0;
    for (unsigned int i = 0; i < items->count(); i++) {
        BattleTreasureItem* item = items->getObjectAtIndex(i);
        if (item->m_24 == 1)
            sum += item->m_40.get();
    }
    return sum;
}
int BattleTreasure::getMaxKarma() {
    cocos2d::CCMutableArray<BattleTreasureItem*>* items = static_cast<cocos2d::CCMutableArray<BattleTreasureItem*>*>(m_160);
    int sum = 0;
    for (unsigned int i = 0; i < items->count(); i++) {
        BattleTreasureItem* item = items->getObjectAtIndex(i);
        if (item->m_24 == 2)
            sum += item->m_40.get();
    }
    return sum;
}
void BattleTreasure::judgeDrop() { m_1a8 = 1; }
void BattleTreasure::setDropFlg(bool a0) { m_1a8 = a0; }
void BattleTreasure::setItemJudgeParam(float a0) { m_1ac = a0; }
float BattleTreasure::getItemJudgeParam() { return m_1ac; }
int BattleTreasure::getGroupOrder() { return m_1b0; }
