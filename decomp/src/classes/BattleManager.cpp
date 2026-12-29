// BattleManager: functions in the order of the library
#include "BattleManager.hpp"
#include "AutobattleRecordManager.hpp"
#include "AutobattleSettingsScene.hpp"
#include "BasePartyInfoList.hpp"
#include "BaseScene.hpp"
#include "BattleDropUnit.hpp"
#include "BattleEffectList.hpp"
#include "BattleItem.hpp"
#include "BattleItemList.hpp"
#include "BattleLog.hpp"
#include "BattleOverDriveCutinScene.hpp"
#include "BattleParty.hpp"
#include "BattleState.hpp"
#include "BattleTreasure.hpp"
#include "BattleTreasureList.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitDropMaterial.hpp"
#include "CommonUtils.hpp"
#include "CrashlyticsUtil.hpp"
#include "DamageList.hpp"
#include "DamageLogList.hpp"
#include "DefineMst.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeList.hpp"
#include "FieldParty.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GuildPusherCheckerScene.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "MissionBattleManager.hpp"
#include "MultiBattleUtils.hpp"
#include "ParticleAnimeList.hpp"
#include "PlayerParty.hpp"
#include "PlayerUnit.hpp"
#include "ReinforcementInfo.hpp"
#include "ReinforcementInfoList.hpp"
#include "SafeInt.hpp"
#include "SandbagBattleManager.hpp"
#include "SoundRequestList.hpp"
#include "SuperAnimList.hpp"
#include "UserConfigInfo.hpp"
#include "UserPartyInfo.hpp"
#include "UserPartyInfoList.hpp"
#include "UserState.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
#include "Utils.hpp"
#include <algorithm>
#include <math.h>
#include <sstream>
using namespace cocos2d;

cocos2d::CCRect BattleManager::getSubPartyPanelRect() const
{
    return m_3d8;
}
void BattleManager::setSubPartyPanelRect(cocos2d::CCRect rect)
{
    m_3d8 = rect;
}
BattleManager::BattleManager()
{
    m_160 = nullptr;
    BattleState::shared()->setBattleManager(this);
    m_398 = new cocos2d::CCMutableArray<BattleTreasure*>();
    m_454 = 0;
    m_364 = 0;
    m_2f4 = 0;
    m_2f0 = false;
    m_35c = false;
    m_381 = false;
    m_348 = false; m_349 = false;
    m_34a = false;
    m_2e8 = nullptr;
    memset(&m_390, 0, 8);
    m_3a8 = false;
    m_3a0 = nullptr;
    m_3d4 = false;
    memset(&m_168, 0, 16);
    BattleLog::shared()->clear();
    m_3d0 = 0;
    m_178 = nullptr;
    m_430 = false;
    m_438 = nullptr;
    m_440 = false;
    m_448 = nullptr;
    m_15c = false;
    m_450 = false;
    m_364 = 1;
    memset(&m_34c, 0, 16);
}
BattleManager::~BattleManager()
{
    m_168->release();
    m_3d4 = false;
    DamageList::shared()->removeAllObjects();
    BattleEffectList::shared()->removeAllObjects();
    ((cocos2d::CCObject*)m_398)->release();
    BattleState::shared()->setBattleManager(nullptr);
}
void BattleManager::setBattleScene(GameScene* a0) { m_160 = a0; }
std::string BattleManager::getLayoutFile() { return "layout_battle.csv"; }
void BattleManager::setLayoutControl(LayoutControl* a0) {
    std::string id(a0->getCustomID());
    float off = GameLayer::getOffsetY();
    if (off != 0.0f) {
        if (id.compare("reward_zel") == 0) {
            a0->setY(a0->getY() + off * 0.65);
        }
        if (id.compare("reward_unit") == 0) {
            a0->setY(a0->getY() + off * 0.65);
        }
        if (id.compare("reward_karma") == 0) {
            a0->setY(a0->getY() + off * 0.65);
        }
        if (id.compare("menu_btn") == 0) {
            a0->setY(a0->getY() + off * 0.65);
        }
    }
    m_160->getLayoutCacheList()->addObject(a0);
}
void BattleManager::initialize(GameScene* scene)
{
    m_160 = scene;
    cacheBatchNode(std::string("batch_damage"), std::string("battle_damage_font.png"), 2, 3000);
    cacheBatchNode(std::string("batch_recover"), std::string("battle_recover_font.png"), 2, 3000);
    cacheBatchNode(std::string("battle_ui_font"), std::string("battle_ui_font01.png"), 9, 0);
    cacheBatchNode(std::string("batch_shield"), std::string("battle_shield_font.png"), 2, 3000);

    std::stringstream ss1;
    std::stringstream ss2;

    if (BattleState::shared()->isPlayTrialMission()) {
        ss1 << "Trial UUIDs not supported";
        ss2 << "Trial UID UTID not supported";
    } else if (BattleState::shared()->isPlayRaidMission() || BattleState::shared()->isPlayMission()
               || BattleState::shared()->isPlayChallengeMission() || BattleState::shared()->isPlayAreana()) {
        int n = UserPartyInfoList::shared()->getCount();
        for (int i = 0; i < n; i++) {
            UserPartyInfo* p = UserPartyInfoList::shared()->getObject(i);
            if (p) {
                ss1 << p->getUserUnitID() << ", ";
            } else {
                ss1 << "NULL ";
            }
            if (Utils::unitMstExists(p)) {
                UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(p->getUserUnitID());
                if (u) {
                    ss2 << u->getUnitID() << " " << u->getUnitTypeID() << ", ";
                } else {
                    ss2 << "NULL ";
                }
            }
        }
        if (!BattleState::shared()->isPlayAreana()) {
            ss1 << "REINFORCE: " << UserState::shared()->getReinforcementUserID();
            if (!UserState::shared()->getReinforcementUserID().empty()) {
                ReinforcementInfo* r = ReinforcementInfoList::shared()->getObjectWithUserID(UserState::shared()->getReinforcementUserID());
                if (r) {
                    ss2 << "REINFORCE: " << r->getUnitID() << " " << r->getUnitTypeID();
                } else {
                    ss2 << "REINFORCE: NULL";
                }
            }
        }
    } else {
        ss1 << "Battle type UUIDs not supported";
        ss2 << "Battle type UID UTID not supported";
    }

    CrashlyticsUtil::crashlyticsCustomLog("BattleManager PLAYER TEAM UUIDs", ss1.str());
    CrashlyticsUtil::crashlyticsCustomLog("BattleManager TEAM UID UTID", ss2.str());
    initializeChild();
    m_160->setScrlEnable(true);
}
void BattleManager::cacheBatchNode(std::string name, std::string key, int a3, int a4) {
    cocos2d::CCSpriteBatchNode* node = m_160->getCacheBatchNode(name, std::string());
    if (!node) {
        node = new cocos2d::CCSpriteBatchNode();
        node->autorelease();
        node->initWithTexture(CommonUtils::getTextureForResource(key), 1);
        GameLayer::shared()->addChild(a3, a4, node);
        m_160->setCacheBatchNode(name, std::string(), node);
    }
}
void BattleManager::changeEnemyFocus() {
    if (m_170->isTargetSelect()) m_168->changeNextTarget();
}
long long BattleManager::setBackGround(cocos2d::CCTexture2D* a0, float a1, float a2, float a3) {
    GameSprite* s = GameSprite::init(a0);
    float h = ((cocos2d::CCNode*)s)->getScale() * 320.0f;
    s->setScale(h / s->getContentSize().width);
    if (a2 != 0.0f) {
        s->setWidth(a2);
    }
    if (a3 != 0.0f) {
        s->setHeight(a3);
    }
    GameLayer::shared()->addSprite(2, s, 0, (int)a1, 0);
    s->setScaleX(s->getScaleX());
    s->setScaleY(s->getScaleY());
    float y = s->getPositionY();
    float p = s->getContentSize().height * 0.0f;
    s->setPositionY(y + (p + p));
    return (long long)s;
}
extern bool FUNC_FIELD_AI;
extern bool FUNC_BB_CUTIN_SETTING;
void BattleManager::update()
{
    if (m_3a8) {
        BattleOverDriveCutinScene* s = new BattleOverDriveCutinScene();
        s->setParam((BattleUnit*)m_3a0);
        MultiBattleUtils::labelsAimePause();
        m_160->pushScene(s, false);
        m_3a8 = false;
    } else if (m_35c) {
        int push = 1;
        if (!isArena() && !isColosseumBattle() && FUNC_BB_CUTIN_SETTING && UserConfigInfo::shared()->getBbCutin() == 0) push = 0;
        if (push) m_160->pushSceneWithSceneID(0xec);
        m_35c = false;
    } else if (m_15c) {
        m_15c = false;
        m_160->pushSceneWithSceneID(0x15f99);
    } else {
        if (m_170->isDead()) {
            m_430 = false;
            m_438 = nullptr;
            updateEnemyStatus();
            int n = m_394 + 1;
            m_394 = n;
            if (n <= 9) {
                sort();
                m_168->update();
                BattleItemList::shared()->update();
                return;
            }
            if (BattleItemList::shared()->getMoveCount() >= 1) BattleItemList::shared()->getAll();
            m_394 = 0;
        } else {
            if (m_168->isDead()) {
                m_430 = false;
                m_438 = nullptr;
                int n = m_394 + 1;
                m_394 = n;
                if (n < 5) return;
                if (!BattleState::shared()->isPlayChallengeArena()) {
                    if (BattleItemList::shared()->getMoveCount() >= 1) BattleItemList::shared()->getAll();
                }
                m_394 = 0;
            }
        }
        sort();
        if (FUNC_FIELD_AI && m_178 && m_178->isFieldAIData() && BattleState::shared()->isFieldATMove())
            m_178->updateFieldAI();
        if (!(FUNC_FIELD_AI && m_178 && m_178->isFieldAIData() && BattleState::shared()->isFieldATMove() && m_178->isPrecedenceFrame())) {
            m_168->update();
            m_170->update();
        }
        checkTurn();
        if (FUNC_FIELD_AI && m_178 && m_178->isFieldAIData() && BattleState::shared()->isFieldATMove())
            checkFieldTurn();
        if (!isArena() && !isColosseumBattle() && FUNC_BB_CUTIN_SETTING && UserConfigInfo::shared()->getBbCutin() == 0)
            MultiBattleUtils::SkillCutinDel();
        DamageList::shared()->update();
        BattleItemList::shared()->update();
        BattleEffectList::shared()->update();
        updateChild();
        if (m_430 && m_438 && DamageList::shared()->getCount() <= 0) {
            if (m_438->getAliveCnt() != 0 || m_438->isDead()) {
                m_430 = false;
                m_438 = nullptr;
            }
        }
        if (m_440 && m_448 && DamageList::shared()->getCount() <= 0) {
            if (m_448->getAliveCnt() != 0 || m_448->isDead()) {
                m_440 = false;
                m_448 = nullptr;
            }
        }
        if (AutobattleRecordManager::shared()->getIsApenAutoBattleSettingsFromMenuOption() == 1) {
            AutobattleSettingsScene* s = new AutobattleSettingsScene();
            m_160->pushScene(s, false);
        }
        if (AutobattleRecordManager::shared()->getIsApenAutoBattleSettingsFromMenuOption() == 2) {
            if (isSandbag()) m_160->pushSceneWithSceneID(0x6a8);
            else m_160->pushSceneWithSceneID(0x41);
        }
        return;
    }
    if (BattleState::shared()->isSandbag()) {
        SandbagBattleManager* sb = (SandbagBattleManager*)BattleState::shared()->getSandbagBattleManager();
        if (sb && sb->isAutoBattleOn()) cocos2d::CCNode::pauseSchedulerAndActions();
    } else {
        MissionBattleManager* mb = (MissionBattleManager*)BattleState::shared()->getMissionBattleManager();
        if (mb && mb->isAutoBattleOn()) cocos2d::CCNode::pauseSchedulerAndActions();
    }
}
extern template class cocos2d::CCMutableArray<BattleUnit*>;
void BattleManager::sort() {
    cocos2d::CCMutableArray<BattleUnit*>* all = new cocos2d::CCMutableArray<BattleUnit*>();
    all->autorelease();
    all->addObjectsFromArray(m_168->getBattleUnitList());
    all->addObjectsFromArray(m_170->getBattleUnitList());
    std::vector<std::pair<float, BattleObject*> > v;
    for (unsigned i = 0; i < all->count(); i++) {
        BattleUnit* u = all->getObjectAtIndex(i);
        { float p = u->getSortY(); v.push_back(std::pair<float, BattleObject*>(p, (BattleObject*)u)); }
    }
    cocos2d::CCMutableArray<BattleItem*>* items = (cocos2d::CCMutableArray<BattleItem*>*)BattleItemList::shared()->getItemList();
    for (unsigned i = 0; i < items->count(); i++) {
        BattleItem* it = items->getObjectAtIndex(i);
        { float p = it->getSortY(); v.push_back(std::pair<float, BattleObject*>(p, (BattleObject*)it)); }
    }
    cocos2d::CCMutableArray<BattleTreasure*>* treasures = (cocos2d::CCMutableArray<BattleTreasure*>*)BattleTreasureList::shared()->getList();
    for (unsigned i = 0; i < treasures->count(); i++) {
        BattleTreasure* t = treasures->getObjectAtIndex(i);
        { float p = t->getSortY(); v.push_back(std::pair<float, BattleObject*>(p, (BattleObject*)t)); }
    }
    std::sort(v.begin(), v.end());
    if (v.begin() != v.end()) {
        int order = 1000;
        for (std::vector<std::pair<float, BattleObject*> >::iterator it = v.begin(); it != v.end(); ++it) {
            ((BattleUnit*)it->second)->setZorder(order);
            order++;
        }
    }
}
void BattleManager::checkTurn() {
    if (FUNC_FIELD_AI && m_178 && m_178->isFieldAIData()) {
        if (BattleState::shared()->isFieldATMove()) return;
    }
    BattleParty* p20;
    BattleParty* p21;
    int st;
    if (m_360 == 1) {
        p20 = m_168;
        p21 = m_170;
        st = 2;
    } else {
        p20 = m_170;
        p21 = m_168;
        if (BattleState::shared()->isPlayRaidMission()) BattleState::shared()->setRaidEnemyTurnTime(m_364);
        st = 1;
    }
    if (!p20->isEndTurn()) return;
    if (BattleState::shared()->isPlayGuildRaidMission()) {
        if (m_360 == 2) {
            if (BattleState::shared()->getWasBattleDisconnect()) {
                if (BattleState::shared()->isGuildRaidBossBattle()) {
                    GuildPusherCheckerScene* n = new GuildPusherCheckerScene(true);
                    m_160->pushScene(n, 0);
                    return;
                }
            }
        }
    }
    if (m_360 == 1) sparkDrawFlag(true);
    m_394 = m_394 + 1;
    if (m_394 < 5) return;
    bool ab = BattleState::shared()->isAutoBattle();
    int c = m_394;
    bool cond = ab ? (c < 0x28b) : (c < 0x12d);
    bool ct = p21->isChangeTurn();
    if (!ct && cond) return;
    if (BattleItemList::shared()->getMoveCount() >= 1) BattleItemList::shared()->getAll();
    if (BattleItemList::shared()->getCount() > 0 && cond) return;
    m_390 = m_390 + 1;
    if (BattleState::shared()->isAutoBattle()) {
        if (m_390 < 8) return;
    } else if (m_390 < 5) {
        return;
    }
    if (m_360 == 2) {
        if (p20->getAliveCnt() == 0) return;
    }
    if (Utils::forceEraseDeadUnits((cocos2d::CCObject*)p21)) {
        m_394 = 5;
        return;
    }
    if (Utils::forceGetAllBattleItems()) {
        m_394 = 5;
        return;
    }
    m_360 = st;
    m_390 = 0;
    m_394 = 0;
    if (m_168) m_168->turnSkillUsedListClear();
    if (m_170) m_170->turnSkillUsedListClear();
    if (m_168) m_168->passiveCounTerBuffKeyClear();
    if (m_170) m_170->passiveCounTerBuffKeyClear();
    p20->resetTurnHealCap();
    p20->exitTurn();
    p20->changeTurn();
    p21->changeTurn();
    if (!isArena()) {
        if (!isColosseumBattle()) {
            if (FUNC_BB_CUTIN_SETTING) MultiBattleUtils::init();
        }
    }
    m_364 = m_364 + 1;
    m_454 = m_454 + 1;
    if (DefineMst::shared()->getDBBCrystalValueIntervalTurn() >= 1 && DefineMst::shared()->getDBBCrystalValueIntervalTurnCrystal() >= 1) {
        if (m_364 % DefineMst::shared()->getDBBCrystalValueIntervalTurn() == 0) {
            m_168->incDbbGauge(DefineMst::shared()->getDBBCrystalValueIntervalTurnCrystal());
        }
    }
    p21->initTurn();
    if (p20->isPlayer()) {
        if (m_168->isDbbAbleUnitStartOverDrive()) {
            m_168->incDbbGauge(DefineMst::shared()->getDBBCrystalValueOverDriveCrystalRate());
        }
    }
    changeTurn();
    if (FUNC_FIELD_AI && m_360 == 2 && m_178 && m_178->isFieldAIData()) {
        m_178->initTurn();
        BattleState::shared()->setFieldATMove(true);
    }
}
void BattleManager::checkFieldTurn()
{

    if (m_178 && static_cast<FieldParty*>(m_178)->isFieldAIData() && BattleState::shared()->isFieldATMove() && static_cast<FieldParty*>(m_178)->isfieldAIEndTurn())
    {
        m_178->turnSkillUsedListClear();
        m_178->exitFieldTurn();
        m_178->changeTurnField();
        BattleState::shared()->setFieldATMove(false);
    }
}
int BattleManager::getTurnCnt() { return m_364; }
void BattleManager::fieldTurnSet() {
    if (m_178 && m_178->isFieldAIData()) {
        m_178->initTurn();
        BattleState::shared()->setFieldATMove(true);
    }
}
void BattleManager::checkMultiTurn() {  }
void BattleManager::setBattleResult(int v)
{
    m_368 = SafeInt(v);
}
void BattleManager::turnChangeWaitTimerReset() { m_390 = 0; }
bool BattleManager::isTurnEndwait() { return m_394 != 0 && m_390 < 1; }
bool BattleManager::isTurnChangeReady() { return m_390 > 0; }
int BattleManager::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    touchBeganChild(t, e);
    return 1;
}
void BattleManager::touchMoved(cocos2d::CCTouch* t, cocos2d::CCEvent* e) { touchMovedChild(t, e); }
void BattleManager::touchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e) { touchEndedChild(t, e); }
void BattleManager::touchLong(cocos2d::CCTouch* touch, cocos2d::CCEvent* event)
{
    m_348 = true;
    touchLongChild(touch, event);
}
PlayerParty* BattleManager::getPlayerParty() { return m_168; }
void BattleManager::setPlayerParty(PlayerParty* a0) { m_168 = a0; }
BattleParty* BattleManager::getEnemyParty() { return m_170; }
void BattleManager::setEnemyParty(EnemyParty* a0) { m_170 = (BattleParty*)a0; }
BattleParty* BattleManager::getFieldParty() {
    if (FUNC_FIELD_AI) return m_178;
    return nullptr;
}
int BattleManager::getNowTurn() { return m_360; }
void BattleManager::setNowTurn(int a0) { m_360 = a0; }
bool BattleManager::isBattleEnd() {
    m_3ac = 1;
    if (DamageList::shared()->getCount() > 0) return false;
    m_3ac = 2;
    bool ok = false;
    if (m_168->isDead()) {
        if (!BattleState::shared()->isPlayChallengeArena()) {
            if (BattleItemList::shared()->getCount() > 0) return false;
        }
        m_368 = SafeInt(2);
        ok = true;
    }
    m_3ac = 3;
    if (m_170 && m_170->isDead()) {
        m_3ac = 4;
        if (BattleItemList::shared()->getCount() > 0) return false;
        m_3ac = 5;
        m_368 = SafeInt(1);
        allowToCalculateAutoBattleQueue();
        ok = true;
    }
    if (ok) m_3ac = 0x6a; else m_3ac = 6;
    if (m_3d4) ok = true;
    return ok;
}
bool BattleManager::getBattleCompEnd() { return m_3d4; }
void BattleManager::initBattle() {
    DamageLogList::shared()->removeAllObjects();
    DamageList::shared()->removeAllObjects();
    ParticleAnimeList::shared()->removeAllAnime();
    m_380 = false;
    m_34a = false;
    m_454 = 1;
    m_360 = 1;
    m_364 = 1;
    m_34c = 0;
    m_350 = 0;
    m_354 = 0;
    m_358 = 0;
    m_35c = false;
    if (!isArena() && !isColosseumBattle() && FUNC_BB_CUTIN_SETTING) {
        MultiBattleUtils::init();
    }
    m_168->initBattle();
    m_170->initBattle();
    if (FUNC_FIELD_AI && m_178 && m_178->isFieldAIData()) {
        m_178->initBattle();
    }
    initBattleChild();
}
void BattleManager::exitBattle() {
    m_430 = false;
    m_438 = nullptr;
    BattleParty* p = (m_368.get() == 1) ? m_168 : m_170;
    p->exitTurn();
    DamageList::shared()->removeObjectsExcludeProcInc();
    m_168->exitBattle();
    m_170->exitBattle();
    m_380 = true;
    exitBattleChild();
}
void BattleManager::exitBattle(bool b) {
    m_430 = false;
    m_438 = nullptr;
    BattleParty* p = (m_368.get() == 1) ? m_168 : m_170;
    p->exitTurn();
    if (!b) {
        DamageList::shared()->removeObjectsExcludeProcInc();
    }
    m_168->exitBattle();
    m_170->exitBattle();
    m_380 = true;
    exitBattleChild();
}
bool BattleManager::isExitBattle() { return m_380; }
void BattleManager::sparkDrawFlag(bool a0) {  }
bool BattleManager::isArenaBattle() { return 0; }
bool BattleManager::isColosseumBattle() { return 0; }
void BattleManager::sparkDrawFlagCal(bool b) { sparkDrawFlag(b); }
void BattleManager::updateSparkDraw() {  }
void BattleManager::updateSparkDrawCal() { updateSparkDraw(); }
void BattleManager::removePlayerParty()
{
    m_168->release();
    m_168 = nullptr;
}
void BattleManager::removeEnemyParty(bool b) {
    if (m_170) {
        if (b) {
            for (int i = 0; i < m_170->getCount(); i++) {
                BattleUnit* u = m_170->getBattleUnit(i);
                if (u) {
                    EdgeAnime* a = u->getAnime();
                    if (a) a->setIsEnable(false);
                }
            }
        }
        m_170->release();
        m_170 = nullptr;
    }
}
void BattleManager::removeFieldAI() {  }
bool BattleManager::isPlayerAlive() { return !m_168->isDead(); }
bool BattleManager::isSubPlayerAlive() { return !m_168->isSubUnitDead(); }
bool BattleManager::isSubPlayerAvailableChange() {
    for (int i = 0; i < m_168->getReserveUnitCount(); i++) {
        PlayerUnit* u = m_168->getPlayerSubUnit(i);
        if (u && !u->isDead() && u->getRestChangeLimit() < 1) {
            return true;
        }
    }
    return false;
}
int BattleManager::friendUnitCount() {
    int n = 0;
    for (int i = 0; i < m_168->getCount(); i++) {
        BattleUnit* u = m_168->getPlayerUnit(i);
        if (u != nullptr) {
            if (u->isFriend() || u->isSubFriend()) n++;
        }
    }
    for (int i = 0; i < m_168->getReserveUnitCount(); i++) {
        BattleUnit* u = m_168->getPlayerSubUnit(i);
        if (u != nullptr) {
            if (u->isFriend() || u->isSubFriend()) n++;
        }
    }
    return n;
}
cocos2d::CCRect BattleManager::getFieldRect() { return m_180; }
cocos2d::CCRect BattleManager::getItemRect() { return m_1d8; }
cocos2d::CCRect BattleManager::getItemRectMinimum()
{
    return m_230;
}
cocos2d::CCRect BattleManager::getPartyPanelRect() { return m_288; }
bool BattleManager::isTurnInterval() {
    if (m_380 || m_360 != 1) return false;
    if (m_168->getCount() < 1) return true;
    int i = 0;
    do {
        BattleUnit* p = m_168->getBattlPlayer(i);
        if (p->isActionEnable()) {
            if (p->isStartAction()) return false;
            if (p->isEndAction()) return false;
            if (p->isReAction()) return false;
        }
        i++;
    } while (i < m_168->getCount());
    return true;
}
bool BattleManager::isActionEnable()
{
    if (m_380 || m_360 != 1)
        return false;
    if (m_168->getCount() < 1)
        return false;
    int i = 0;
    do
    {
        if (static_cast<PlayerParty*>(m_168)->getBattlPlayer(i)->isActionEnable())
            return true;
        i++;
    } while (i < m_168->getCount());
    return false;
}
bool BattleManager::isItemUse() {
    for (int i = 0; i < m_168->getCount(); i++) {
        if (m_168->getBattlPlayer(i)->isBeforeTurnUseItem()) return true;
    }
    return false;
}
bool BattleManager::isWaitActionCheck()
{
    if (m_380 || m_360 != 1)
        return false;
    if (!m_168)
        return true;
    if (m_168->getCount() < 1)
        return true;
    int i = 0;
    do
    {
        BattleUnit* u = static_cast<PlayerParty*>(m_168)->getBattlPlayer(i);
        if (!u)
            continue;
        if (!u->isActionEnable())
            continue;
        if (u->isReAction())
            return false;
        if (u->isEndAction())
            continue;
        if (u->isWaitAction())
            continue;
        return false;
    } while (++i < m_168->getCount());
    return true;
}
bool BattleManager::isPlayerErase() {
    for (int i = 0; i < m_168->getCount(); i++) {
        BattleUnit* u = m_168->getBattlPlayer(i);
        if (u && u->getHp() == 0 && !u->isDead()) return true;
    }
    return false;
}
void BattleManager::requestSkillCutin(BattleUnit* unit) {
    if (unit->isSkillCutin()) {
        if (!isArena() && !isColosseumBattle() && FUNC_BB_CUTIN_SETTING && !UserConfigInfo::shared()->getBbCutin()) {
            MultiBattleUtils::SkillCutinSet(unit, 6, false, true, true, -30);
        } else {
            m_35c = true;
            m_378 = unit;
        }
    } else {
        requesSkillNameDisp(unit);
    }
    m_34a = false;
}
void BattleManager::multiRequestSkillCutin(BattleUnit* a0) {  }
void* BattleManager::getSkillCutinUnit() { return m_378; }
void BattleManager::requestOverDriveCutin(BattleUnit* unit)
{
    m_3a8 = true;
    m_3a0 = unit;
}
bool BattleManager::getOverDriveCutinRequestFlg() { return m_3a8; }
void* BattleManager::getElementIcon(int e) {
    std::string name = "battle_elem";
    name += CommonUtils::IntToString(e);
    name += "_icon.png";
    return GameSprite::init(CommonUtils::getTextureForResource(name));
}
void* BattleManager::getElementBg(int e) {
    std::string name = "battle_elem";
    name += CommonUtils::IntToString(e);
    name += "_bg.png";
    return GameSprite::init(CommonUtils::getTextureForResource(name));
}
bool BattleManager::isStartBattle() {
    if (m_170 && m_170->isReady()) {
        return m_168->isReady();
    }
    return false;
}
void BattleManager::changePlayerUnitLayer(int layer)
{
    changeUnitLayer(layer, m_168);
}
void BattleManager::changeUnitLayer(int layer, BattleParty* party)
{
    for (int i = 0; i < party->getCount(); i++)
    {
        BattleUnit* u = party->getBattleUnit(i);
        u->getAnime()->changeLayer(layer);
        u->changeStateIconLayer(layer);
        u->updateStateIcon();
    }
}
void BattleManager::changeEnemyUnitLayer(int layer)
{
    changeUnitLayer(layer, m_170);
}
void BattleManager::changeUnitLayer(int a0, BattleUnit* a1) {
    a1->getAnime()->changeLayer(a0);
    a1->changeStateIconLayer(a0);
    a1->updateStateIcon();
}
void BattleManager::changeEnemyUnitDeadLayer(int layer) {
    if (m_170 == nullptr) return;
    if (m_170->getCount() < 1) return;
    int i = 0;
    do {
        BattleUnit* u = m_170->getBattleUnit(i);
        if (u != nullptr) {
            EdgeAnime* a = u->getDeadAnime();
            if (a != nullptr) a->changeLayer(layer);
        }
        i++;
    } while (i < m_170->getCount());
}
void BattleManager::updatePlayerPartyStatus() {
    for (int i = 0; i < m_168->getCount(); i++) {
        BattleUnit* u = m_168->getBattleUnit(i);
        u->updateHp();
        u->updateSkillGage();
    }
}
GameScene* BattleManager::getBattleScene() { return m_160; }
void BattleManager::pause()
{
    EdgeAnimeList::shared()->pauseAnime();
    GameLayer::shared()->pauseNodeActions();
    ParticleAnimeList::shared()->pause();
    BattleEffectList::shared()->pause();
    SuperAnimList::shared()->pause();
    SoundRequestList::shared()->pause();
}
void BattleManager::resume() {
    EdgeAnimeList::shared()->resumeAnime();
    GameLayer::shared()->resumeNodeActions();
    ParticleAnimeList::shared()->resume();
    BattleEffectList::shared()->resume();
    SuperAnimList::shared()->resume();
    SoundRequestList::shared()->resume();
    m_34a = false;
}
bool BattleManager::isTutoPlaying() { return 0; }
float BattleManager::getTutoDropHeartCrystalPer() { return 0.0f; }
float BattleManager::getTutoDropBattleCrystalPer() { return 0.0f; }
void* BattleManager::getTutoTarget() { return 0; }
void BattleManager::sparkLog(BattleUnit* a0) {  }
void BattleManager::setTurnCnt(int a0) { m_364 = a0; }
BattleParty* BattleManager::getAtkParty() { return m_360 == 2 ? m_170 : m_168; }
void BattleManager::addTreasureInfo(BattleTreasure* t)
{
    if (t)
        m_398->addObject(t);
}
void BattleManager::requesSkillNameDisp(BattleUnit* a0) {  }
bool BattleManager::isTargetEnable() { return 1; }
void BattleManager::setBgEffectOnTimer(int a0) {  }
void BattleManager::setBgEffectOffTimer(int a0) {  }
void BattleManager::offFlickNavi() {  }
void BattleManager::deadPlayerStatusVisible(PlayerUnit* a0) {  }
bool BattleManager::isReadySkillCutin() { return m_34a; }
bool BattleManager::isSkillCutin() { return m_35c; }
int BattleManager::getDebugState() { return m_3ac; }
void BattleManager::updateOverDriveBar() {  }
void BattleManager::checkBattleScript(BattleUnit* a0) {  }
int BattleManager::getColosseumStatus() { return m_3cc; }
void BattleManager::setColosseumStatus(int a0) { m_3cc = a0; }
int BattleManager::getColosseumResult() { return m_3d0; }
void BattleManager::setColosseumResult(int a0) { m_3d0 = a0; }
void BattleManager::setBattleCompEnd(bool a0) { m_3d4 = a0; }
bool BattleManager::isChallengeArena() { return 0; }
bool BattleManager::isSandbag() { return 0; }
void BattleManager::allowToCalculateAutoBattleQueue() {  }
void BattleManager::clearAutoBattlePlayerUnitQueued() {  }
void BattleManager::actualAutoBattlePlayerUnitQueuedFired() {  }
void BattleManager::setTurnCountSG(int a0) { m_454 = a0; }
int BattleManager::getTurnCountSG() { return m_454; }
int BattleManager::getCurrentTurnSG() {
    int n = m_454;
    return (int)floorf(n * 0.5f) + (n & 1);
}
bool BattleManager::isVortexArena() { return 0; }
int BattleManager::getPlayerDamage() const { return m_34c; }
int BattleManager::getPlayerHealth() const { return m_350; }
int BattleManager::getEnemyDamage() const { return m_354; }
int BattleManager::getEnemyHealth() const { return m_358; }
void BattleManager::setPlayerDamage(int a0) { m_34c = a0; }
void BattleManager::setPlayerHealth(int a0) { m_350 = a0; }
void BattleManager::setEnemyDamage(int a0) { m_354 = a0; }
void BattleManager::setEnemyHealth(int a0) { m_358 = a0; }
void* BattleManager::getDbbCutinUnit() { return m_168->getSelectedDbbUnit(); }
void BattleManager::requestDbbCutin() { m_15c = 1; }
void BattleManager::updateDbbGauge() {  }
std::string BattleManager::getActivatedDbbId() { return m_168->getActivatedDbbId(); }
void BattleManager::resetActivatedDbbId() {
    m_168->setActivatedDbbId(std::string());
}
bool BattleManager::isSelectDbbMode() { return m_450; }
void BattleManager::setIsSelectDbbMode(bool a0) { m_450 = a0; }
