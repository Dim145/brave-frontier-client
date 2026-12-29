// DailyLoginScene: functions in the order of the library
#include "DailyLoginScene.hpp"
#include "BaseScene.hpp"
#include "BitmapLabel.hpp"
#include "CommonUtils.hpp"
#include "DailyLoginRequest.hpp"
#include "DailyLoginResultScene.hpp"
#include "DailyLoginRewardsMst.hpp"
#include "DailyLoginRewardsMstList.hpp"
#include "DailyLoginRewardsUserInfo.hpp"
#include "DungeonKeyMst.hpp"
#include "DungeonKeyMstList.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "HttpConnector.hpp"
#include "ItemMst.hpp"
#include "ItemMstList.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "MarketingMediator.hpp"
#include "MedalMst.hpp"
#include "MedalMstList.hpp"
#include "ScrlLayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "SummonTicketV2Mst.hpp"
#include "SummonTicketV2MstList.hpp"
#include "UnitSelectorGachaMst.hpp"
#include "UnitSelectorGachaMstList.hpp"
#include <cstring>
using namespace cocos2d;

DailyLoginScene::DailyLoginScene() : GameScene("DailyLoginScene") {
    m_340 = 0x1a;
    m_380 = nullptr;
    m_388 = nullptr;
    m_390 = nullptr;
    m_3a0 = -1;
    m_398 = nullptr;
    m_3d0 = false;
    m_3d4 = 0;
    m_3d8 = 0.98f;
    m_3dc = 300000.0f;
}
DailyLoginScene::~DailyLoginScene() {}
void DailyLoginScene::initConnect() { m_170 &= 4294963199; }
void DailyLoginScene::initSubHeader() {
    if (DailyLoginRewardsUserInfo::shared()->getUserCurrentCount() >= 1) {
        if (m_358 == 8 || m_358 == 1) {
            setSubHeader(getText("VIDEO_AD_ROULETTE"));
            return;
        }
    }
    setSubHeaderWithoutBtn(0x3a, getText("VIDEO_AD_ROULETTE"));
}
void DailyLoginScene::downloadFiles()
{
    std::vector<int> keys = DailyLoginRewardsMstList::shared()->getKeys();
    size_t n = keys.size();
    for (size_t i = 0; n > i; i++) {
        DailyLoginRewardsMst* m = DailyLoginRewardsMstList::shared()->getObject(keys[i]);
        if (!m) continue;
        if (m->getPresentType() == 6 || m->getPresentType() == 0xf) {
            std::string id = m->getTargetId();
            requestUnitFiles(id, true, true, true);
        }
        if (m->getPresentType() == 0x12) {
            requestSummonerWeaponFiles();
        }
        if (m->getPresentType() == 5 || m->getPresentType() == 4 || m->getPresentType() == 7) {
            std::string id = m->getTargetId();
            requestItemFiles(id);
        }
        if (m->getPresentType() == 9) {
            DungeonKeyMst* k = DungeonKeyMstList::shared()->getObject(m->getTargetId());
            if (k) {
                std::string dir = "/dungeon_key/";
                requestFile(dir, k->getThuImg());
            }
        }
        if (m->getPresentType() == 0x1f41) {
            for (int j = 0; j < SummonTicketV2MstList::shared()->getCount(); j++) {
                SummonTicketV2Mst* t = SummonTicketV2MstList::shared()->getObject(j);
                if (!t) continue;
                int r = 0;
                {
                    std::string tgt = m->getTargetId();
                    std::string sid = t->getSummonTicketV2Id();
                    r = tgt.compare(sid);
                }
                if (r != 0) continue;
                std::string dir = "/gacha/";
                requestFile(dir, t->getImage());
            }
        }
        if (m->getPresentType() == 0x1f45) {
            std::vector<std::string> gk = UnitSelectorGachaMstList::shared()->getKeys();
            size_t gn = gk.size();
            for (size_t j = 0; j < gn; j++) {
                UnitSelectorGachaMst* g = UnitSelectorGachaMstList::shared()->getObject(gk[j]);
                int r = 0;
                {
                    std::string tgt = m->getTargetId();
                    std::string tid = g->getTicketId();
                    r = tgt.compare(tid);
                }
                if (r != 0) continue;
                requestFile(g->getTicketImage());
            }
        }
        if (m->getPresentType() == 0xc) {
            MedalMst* med = MedalMstList::shared()->getObject(m->getTargetId());
            std::string dir = "/medal/";
            requestFile(dir, med->getThumImg());
        }
        if (m->getPresentType() == 0x1f44) {
            std::string name = cocos2d::CCString::createWithFormat("event_token_%04d_item_icon.png", CommonUtils::StrToInt(m->getTargetId()))->getCString();
            requestFile(name);
        }
        if (m->getPresentType() == 0x1f40) {
            {
                std::string name = "s_ticket_prize.png";
                requestFile(name);
            }
            {
                std::string name = "s_ticket.png";
                requestFile(name);
            }
            {
                std::string name = "ticket_thum.png";
                requestFile(name);
            }
        }
        if (m->getPresentType() == 8) {
            std::string name = "crystal_thum.png";
            requestFile(name);
        }
        if (m->getPresentType() == 3) {
            std::string name = "zell_thum.png";
            requestFile(name);
        }
        if (m->getPresentType() == 2) {
            std::string name = "friend_p_thum.png";
            requestFile(name);
        }
        if (m->getPresentType() == 0xd) {
            std::string name = "achievement_p_thum.png";
            requestFile(name);
        }
        if (m->getPresentType() == 0xb) {
            std::string name = "karma_thum.png";
            requestFile(name);
        }
        if (m->getPresentType() == 0x10) {
            std::string name = "colosseum_battle_pt_thum.png";
            requestFile(name);
        }
        if (m->getPresentType() == 0x1f42) {
            std::string name = "guild_token_icon_present.png";
            requestFile(name);
        }
    }
}
void DailyLoginScene::loadFiles() { m_170 &= 4294950911; }
void DailyLoginScene::initialize() {
    setMainWindow();
    setTickerMessage(std::string("DAILY_SPIN_TICKER_MESSAE"));
}
void DailyLoginScene::setMainWindow()
{
    m_23c = false;
    loadLayout("layout_daily_login.csv");
    setupSpinWheel();
    setupSpinWheelRewards();
    {
        std::string s = getText("DAILY_SPIN_LIMIT_LABEL");
        s += CommonUtils::IntToString(DailyLoginRewardsUserInfo::shared()->getUserCurrentCount());
        s += "/";
        s += CommonUtils::IntToString(DailyLoginRewardsUserInfo::shared()->getUserLimitCount());
        m_398 = GraphicUtils::drawString(m_340, s.c_str(), 235.0f, 125.0f, 200.0f, 100.0f, GameScene::getSystemColor("WHITE_LABEL"), 1, 12);
    }
    {
        std::string d = getText("DAILY_SPIN_DAYS_LABEL");
        d += CommonUtils::IntToString(DailyLoginRewardsUserInfo::shared()->getCurrentDay());
        m_3a8 = GraphicUtils::drawString(m_340, d.c_str(), 25.0f, 125.0f, 200.0f, 100.0f, GameScene::getSystemColor("WHITE_LABEL"), 1, 12);
        m_3a8->setZorder(101);
    }
    GameSprite* sA = GameSprite::init(CommonUtils::getTextureForResource("Daily-Free-Spin_A.png"));
    GameSprite* sB = GameSprite::init(CommonUtils::getTextureForResource("Daily-Free-Spin_B.png"));
    float x = m_380->getPositionX();
    x -= sA->getWidth() / 2;
    float y = m_380->getPositionY() + m_380->getHeight() / 2;
    m_388 = SpriteButton::initForChangeSprite(m_340, x, y, 0x44d, sA, sB, 0x66);
    GameSprite* sC = GameSprite::init(CommonUtils::getTextureForResource("Bonus-Ad-Spin_A.png"));
    GameSprite* sD = GameSprite::init(CommonUtils::getTextureForResource("Bonus-Ad-Spin_B.png"));
    float x2 = m_380->getPositionX();
    x2 -= sC->getWidth() / 2;
    float y2 = m_380->getPositionY() + m_380->getHeight() / 2;
    m_390 = SpriteButton::initForChangeSprite(m_340, x2, y2, 0x44e, sC, sD, 0x66);
    int cnt = DailyLoginRewardsUserInfo::shared()->getUserCurrentCount();
    bool gt0 = cnt > 0;
    bool lt1 = cnt < 1;
    int op1 = lt1 ? 255 : 0;
    int op2 = lt1 ? 0 : 255;
    m_388->setIsEnable(lt1);
    m_388->setOpacity(op1);
    m_390->setIsEnable(gt0);
    m_390->setOpacity(op2);
    {
        std::string s = "";
        if (!DailyLoginRewardsUserInfo::shared()->getDay().empty()) {
            s += DailyLoginRewardsUserInfo::shared()->getDay();
        }
        s += GameScene::getText(DailyLoginRewardsUserInfo::shared()->getMessage());
        m_3b0 = GraphicUtils::drawString(m_340, s.c_str(), 60.0f, 350.0f, 200.0f, 100.0f, GameScene::getSystemColor("WHITE_LABEL"), 5, 12);
    }
    m_358 = 1;
}
void DailyLoginScene::setupSpinWheel() {
    m_3b8.clear();
    GameSprite* base = GameSprite::init(CommonUtils::getTextureForResource(std::string("Daily-Login-Slot-Machine_BASE.png")));
    base->setPosition(160.0f, 240.0f);
    base->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
    GameSprite* top = GameSprite::init(CommonUtils::getTextureForResource(std::string("Daily-Login-Slot-Machine_TOP.png")));
    top->setPosition(160.0f, 240.0f);
    top->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
    GameLayer::shared()->addChild(m_340, base);
    GameLayer::shared()->addChild(m_340, 0x64, top);
}
void DailyLoginScene::setupSpinWheelRewards() {
    int id = DailyLoginRewardsUserInfo::shared()->getId();
    DailyLoginRewardsMst* cur = (DailyLoginRewardsMst*)DailyLoginRewardsMstList::shared()->getObject(id);
    DailyLoginRewardsMst* nxt = (DailyLoginRewardsMst*)DailyLoginRewardsMstList::shared()->getObject(DailyLoginRewardsUserInfo::shared()->getNextRewardId());
    if (nxt) {
        if (cur->getGroupType() != nxt->getGroupType()) cur = nxt;
    }
    m_380 = GameSprite::init(CommonUtils::getTextureForResource(std::string("Daily-Login-Slot-Machine_WHEEL.png")));
    m_380->setPosition(160.0f, 240.0f);
    m_380->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
    GameLayer::shared()->addChild(m_340, 0x63, m_380);
    float sw = m_380->getContentSize().width;
    float sh = m_380->getContentSize().height;
    m_3a0 = id;
    std::vector<DailyLoginRewardsMst*> rewards = DailyLoginRewardsMstList::shared()->getRewardGroupViaGroupType(cur->getGroupType());
        float hw = sw * 0.5f;
        float hh = sh * 0.5f;
        for (size_t i = 0; i < rewards.size(); i++) {
            DailyLoginRewardsMst* m = rewards.at(i);
            if (!m) continue;
            int pres = m->getPresentType();
            void* thumbV = getThumbnail(pres, m->getTargetId());
            BitmapLabel* lbl = nullptr;
            if (m->getTargetCount() >= 2) {
                int p2 = m->getPresentType();
                std::string cl = getCountLabel(p2, m->getTargetId(), m->getTargetCount());
                lbl = (BitmapLabel*)GameUtils::getBitmapLabel(cl);
                lbl->setPosition(0.0f, 0.0f);
                lbl->setScale(0.65f);
            }
            if (thumbV) {
                GameSprite* th = (GameSprite*)thumbV;
                th->setScale(0.7f);
                th->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
                float tx = th->getPositionX();
                float ty = th->getPositionY();
                float ax = 0.0f;
                float ay = 0.0f;
                float ag = 0.0f;
                if (lbl) {
                    lbl->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
                    ax = hw + lbl->getPositionX();
                    ay = lbl->getPositionY() - hh;
                }
                switch ((int)i) {
                    case 1: ag = 60.0f; break;
                    case 2: ag = 120.0f; break;
                    case 3: ag = 180.0f; break;
                    case 4: ag = 240.0f; break;
                    case 5: ag = 300.0f; break;
                }
                float r12 = ty - hh;
                float r13 = hw + tx;
                int id2 = m->getId();
                m_3b8.insert(std::pair<int, float>(id2, ag));
                float nag = -ag;
                cocos2d::CCPoint rp = cocos2d::ccpRotateByAngle(cocos2d::CCPoint(r13, r12 - 65.0f), cocos2d::CCPoint(r13, r12), ag * -0.0174532925f);
                th->setPosition(rp.x, rp.y);
                th->setRotation(nag);
                if (lbl) {
                    cocos2d::CCPoint rq = cocos2d::ccpRotateByAngle(cocos2d::CCPoint(ax, ay - 45.0f), cocos2d::CCPoint(ax, ay), ag * -0.0174532925f);
                    lbl->setPosition(rq.x, rq.y);
                    lbl->setRotation(nag);
                    if (m_380) m_380->addChild(lbl);
                }
                if (m_380) m_380->addChild(th);
            }
        }
}
void DailyLoginScene::setLayoutControl(LayoutControl* a0) { m_208->addObject(a0); }
static inline void setupMask(LayoutCacheList* list, const int& tag, const float& width, const float& height)
{
    LayoutCache* c = list->getObject("background_mask");
    float off = GameLayer::getOffsetY();
    float x = c->getX();
    float y = c->getY() + off;
    float w = width;
    float h = height - (off + off);
    GameScene::setMask(GameLayer::shared()->getNextMaskTag(), tag - 1, x, y, w, h, cocos2d::ccColor3B(), -1);
}
void DailyLoginScene::onSceneVisible()
{
    GameScene::onSceneVisible();
    m_23c = false;
    loadLayout("layout_daily_login.csv");
    slideOutFooter();
    setupMask(m_208, m_340, m_338, m_33c);
    setFooterMask();
    setTickerVisible(false);
    ScrlLayer* l = GameLayer::shared()->getLayer(7);
    if (l)
        l->lockScrl();
    l = GameLayer::shared()->getLayer(8);
    if (l)
        l->lockScrl();
}
void DailyLoginScene::onSceneInvisible() {
    GameScene::onSceneInvisible();
    removeFooterMask();
    setTickerVisible(true);
    GameLayer::shared()->clear(m_340);
    ScrlLayer* l = GameLayer::shared()->getLayer(7);
    if (l)
        l->unlockScrl();
    l = GameLayer::shared()->getLayer(8);
    if (l)
        l->unlockScrl();
}
void DailyLoginScene::updateEvent()
{
    switch (m_358) {
    case 1: {
        int cur = DailyLoginRewardsUserInfo::shared()->getUserCurrentCount();
        if (cur < DailyLoginRewardsUserInfo::shared()->getUserLimitCount())
            break;
        if (!m_3d0) {
            m_358 = 7;
            break;
        }
        m_358 = 1;
        m_390->setIsEnable(false);
        break;
    }
    case 2:
        if (!m_168->isFinished())
            break;
        m_170 |= 0x1000;
        {
            DailyLoginRequest* req = new DailyLoginRequest();
            accessPhp(req);
        }
        m_358 = 3;
        break;
    case 3:
        if (!m_168->isFinished())
            break;
        m_358 = 5;
        m_3d4 = m_3dc;
        break;
    case 5:
        wheelSpin();
        break;
    case 6: {
        int cur = DailyLoginRewardsUserInfo::shared()->getUserCurrentCount();
        bool gt0 = cur > 0;
        int op1 = cur < 1 ? 0xff : 0;
        int op2 = cur < 1 ? 0 : 0xff;
        m_388->setIsEnable(cur < 1);
        m_388->setOpacity(op1);
        m_390->setIsEnable(gt0);
        m_390->setOpacity(op2);
        DailyLoginResultScene* r = new DailyLoginResultScene();
        int a = m_340;
        r->m_338 = a + 1;
        r->m_33c = a + 2;
        r->m_340 = a + 3;
        pushScene(r, false);
        m_358 = 8;
        break;
    }
    case 7:
        changeSceneWithSceneID(getLastHomeSceneID(), false);
        m_358 = 0xb;
        break;
    case 8: {
        std::string s = getText("DAILY_SPIN_LIMIT_LABEL");
        s += CommonUtils::IntToString(DailyLoginRewardsUserInfo::shared()->getUserCurrentCount());
        s += "/";
        s += CommonUtils::IntToString(DailyLoginRewardsUserInfo::shared()->getUserLimitCount());
        m_398->changeString(s, false);
        std::string t;
        if (DailyLoginRewardsUserInfo::shared()->getDay().length() > 0)
            t += DailyLoginRewardsUserInfo::shared()->getDay();
        t += getText(DailyLoginRewardsUserInfo::shared()->getMessage());
        m_3b0->changeString(t, false);
        std::string u;
        u = getText("DAILY_SPIN_DAYS_LABEL");
        u += CommonUtils::IntToString(DailyLoginRewardsUserInfo::shared()->getCurrentDay());
        if (DailyLoginRewardsUserInfo::shared()->getDay().length() == 0)
            u = "";
        m_3a8->changeString(u, false);
        m_358 = 9;
        break;
    }
    case 9:
        if (m_380) {
            GameLayer::shared()->removeChild(m_380);
            m_380 = nullptr;
        }
        m_358 = 0xa;
        break;
    case 10:
        setupSpinWheelRewards();
        m_358 = 1;
        break;
    }
}
class DirectorAccess : public cocos2d::CCDirector {
public:
    float getDeltaTime() { return m_fDeltaTime; }
};
static inline float wrapAngle(float a) { return a < 0.0f ? a + 360.0f : a; }
static inline bool inWindow(float v, float rot, float loOff, float hiOff) {
    float lo = v + loOff;
    float hi = v + hiOff;
    lo = wrapAngle(lo);
    float w = wrapAngle(hi - lo);
    float d = wrapAngle(rot - lo);
    return d < w;
}
static inline float ringSpeed(float v, float v180, float rot, float k) {
    float w = wrapAngle(v);
    float a = wrapAngle(v180 - w);
    float b = wrapAngle(rot - w);
    return b < a ? 18000.0f : k;
}
void DailyLoginScene::wheelSpin()
{
    int id = DailyLoginRewardsUserInfo::shared()->getId();
    float& node = m_3b8[id];
    if (m_380 == nullptr) return;
    if (m_3d4 <= 20000.0f) {
        float v = node;
        float rot = m_380->getRotation();
        float v180 = v + 180.0f;
        if (inWindow(v, rot, -5.0f, 5.0f) && m_3d4 <= 10000.0f) {
            m_3d4 = m_3d4 * 0.8;
            if (m_3d4 < 1000.0f) m_3d4 = 0.0f;
        } else if (inWindow(v, rot, -25.0f, 25.0f)) {
            m_3d4 = m_3d4 * 0.8;
            if (m_3d4 < 1000.0f) m_3d4 = 0.0f;
        } else if (inWindow(v, rot, -30.0f, 30.0f)) {
            if (m_3d4 > 2500.0f) m_3d4 = m_3d4 * 0.95;
        } else if (inWindow(v, rot, -40.0f, 40.0f)) {
            m_3d4 = ringSpeed(v, v180, rot, 4000.0f);
        } else if (inWindow(v, rot, -60.0f, 60.0f)) {
            m_3d4 = ringSpeed(v, v180, rot, 6000.0f);
        } else if (inWindow(v, rot, -80.0f, 80.0f)) {
            m_3d4 = ringSpeed(v, v180, rot, 8000.0f);
        } else if (inWindow(v, rot, -100.0f, 100.0f)) {
            m_3d4 = ringSpeed(v, v180, rot, 10000.0f);
        } else if (inWindow(v, rot, -120.0f, 120.0f)) {
            m_3d4 = ringSpeed(v, v180, rot, 12000.0f);
        } else if (inWindow(v, rot, -140.0f, 140.0f)) {
            m_3d4 = ringSpeed(v, v180, rot, 14000.0f);
        } else if (inWindow(v, 20000.0f, -160.0f, 160.0f)) {
            m_3d4 = ringSpeed(v, v180, rot, 16000.0f);
        } else {
            float lo = wrapAngle(v - 180.0f);
            float a = wrapAngle((v + 180.0f) - lo);
            float b = wrapAngle(rot - lo);
            if (b < a) m_3d4 = 18000.0f;
        }
    } else {
        m_3d4 = m_3d4 * m_3d8;
    }
    float step = m_3d4 / (float)(m_380->getWidth() / 2);
    float rot2 = m_380->getRotation();
    float s9 = (rot2 < 0.0f || rot2 > 360.0f) ? 0.0f : rot2;
    m_380->setRotation(s9 + step * static_cast<DirectorAccess*>(cocos2d::CCDirector::sharedDirector())->getDeltaTime());
    if (m_3d4 <= 0.0f) m_358 = 6;
}
bool DailyLoginScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    if (isTouchObject(-2000, t)) {
        if (m_358 == 1)
            changeSceneWithSceneID(getLastHomeSceneID(), false);
    }
    return true;
}
void DailyLoginScene::touchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* ev) {
    if (m_358 == 5 && m_380) {
        m_358 = 6;
        int id = DailyLoginRewardsUserInfo::shared()->getId();
        float r = m_3b8[id];
        m_380->setRotation(r);
    }
    if (isTouchObject(0x44d, touch)) {
        if (m_358 == 1)
            m_358 = 2;
    }
    if (isTouchObject(0x44e, touch)) {
        if (m_358 == 1) {
            if (MarketingMediator::shared()->isAdAvailable()) {
                MarketingMediator::shared()->invokeAd(0x7d0, this);
            } else {
                changeNoticeScene(getText("DAILYLOGIN_SPIN_NO_ADS_AVAILABLE"));
            }
        }
    }
}
void DailyLoginScene::wheelStopCallback() { m_358 = 6; }
void DailyLoginScene::setWinWidth(float a0) { m_338 = a0; }
void DailyLoginScene::setWinHeight(float a0) { m_33c = a0; }
GameSprite* DailyLoginScene::getThumbnail(int type, std::string key)
{
    std::string name;
    switch (type) {
    case 2: name = "friend_p_thum.png"; break;
    case 3: name = "zell_thum.png"; break;
    case 4:
    case 5:
    case 7:
        return GameUtils::getItemThumbnail(key);
    case 6: {
        std::string unit = GameUtils::getUnitListThumDef(key);
        return GameSprite::init(CommonUtils::getTextureForLocal(unit));
    }
    case 8: name = "crystal_thum.png"; break;
    case 9:
        return GameUtils::getDungeonKeyThumbnail(key);
    case 10:
    case 14:
    case 15:
        break;
    case 11: name = "karma_thum.png"; break;
    case 12: {
        MedalMst* m = MedalMstList::shared()->getObject(key);
        name = m ? m->getThumImg() : std::string();
        break;
    }
    case 13: name = "achievement_p_thum.png"; break;
    case 16: name = "colosseum_battle_pt_thum.png"; break;
    case 8000: name = "ticket_thum.png"; break;
    case 8001:
        for (int i = 0; i < SummonTicketV2MstList::shared()->getCount(); i++) {
            SummonTicketV2Mst* t = SummonTicketV2MstList::shared()->getObject(i);
            if (!t) continue;
            if (key.compare(t->getSummonTicketV2Id()) == 0) {
                name = t->getImage();
                break;
            }
        }
        break;
    case 8004:
        name = cocos2d::CCString::createWithFormat("event_token_%04d_item_icon.png", CommonUtils::StrToInt(key))->getCString();
        break;
    case 8005: {
        std::vector<std::string> keys = UnitSelectorGachaMstList::shared()->getKeys();
        size_t cnt = keys.size();
        for (size_t i = 0; cnt > i; i++) {
            UnitSelectorGachaMst* g = UnitSelectorGachaMstList::shared()->getObject(keys[i]);
            if (!g) continue;
            if (key.compare(g->getTicketId()) == 0) {
                name = g->getTicketImage();
                break;
            }
        }
        break;
    }
    case 8002: name = "guild_token_icon_present.png"; break;
    }
    return GameSprite::init(CommonUtils::getTextureForResource(name));
}
GameSprite* DailyLoginScene::getFrame(int id, std::string key)
{
    std::string frame;
    switch (id) {
        case 2:
        case 3:
        case 12:
        case 13:
            frame = "item_frame_0.png";
            break;
        case 4:
        case 5:
        case 7: {
            ItemMst* item = ItemMstList::shared()->getObject(key);
            if (item) {
                frame = "item_frame_" + CommonUtils::IntToString(item->getItemType()) + ".png";
            }
            break;
        }
        default:
            frame = "";
            break;
    }
    if (frame.length() > 0) {
        return GameSprite::init(CommonUtils::getTextureForResource(frame));
    }
    return nullptr;
}
std::string DailyLoginScene::getName(int id, std::string key)
{
    std::string result = "";
    switch (id) {
    case 2:
        result = getText("FRIEND_POINT_CAP") + getText("PT");
        break;
    case 3:
        result = getText("ZEL");
        break;
    case 4:
    case 5:
    case 7: {
        ItemMst* item = ItemMstList::shared()->getObject(key);
        result = item->getItemName();
        break;
    }
    }
    return result;
}
std::string DailyLoginScene::getCountLabel(int id, std::string, int n)
{
    std::string result = "";
    if (n >= 2) {
        switch (id) {
            case 3:
                result = CommonUtils::IntToString(n) + getText("ZEL_UNIT");
                break;
            case 2:
                result = CommonUtils::IntToString(n) + getText("FRIEND_POINT_GIFT_UNIT");
                break;
            default:
                result = "x" + CommonUtils::IntToString(n);
                break;
        }
    }
    return result;
}
bool DailyLoginScene::isBetween(float x, float lo, float hi)
{
    if (x < 0.0f) x += 360.0f;
    float a = lo - x;
    if (a < 0.0f) a += 360.0f;
    float b = hi - x;
    if (b < 0.0f) b += 360.0f;
    return b < a;
}
void DailyLoginScene::completeViewVideoAds(int a, int b)
{
    switch (a) {
        case 1:
            m_358 = 2;
            break;
        case 0:
            m_358 = 1;
            changeNoticeScene(getText("DAILYSPIN_VIDEO_ADS_ERROR"));
            break;
        default:
            changeNoticeScene(getText("DAILYSPIN_VIDEO_ADS_UNKNOWN_ERROR"));
            break;
    }
}
void DailyLoginScene::setEnteredFromShortcut(bool a0) { m_3d0 = a0; }
