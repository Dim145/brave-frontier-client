// MissionBattleManager: functions added later, a file of their own in the library
#include "MissionBattleManager.hpp"
#include "ArenaUnit.hpp"
#include "AutobattleRecordManager.hpp"
#include "BattleManager.hpp"
#include "BattleParty.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitSkill.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GraphicUtils.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "PlayerParty.hpp"
#include "PlayerUnit.hpp"
#include "StringLabel.hpp"
#include "StringLabelList.hpp"
#include "TextManager.hpp"
#include "UnitSkillMst.hpp"
#include "UnitSkillMstList.hpp"
#include "UserConfigInfo.hpp"
#include "UserUnitDbbInfo.hpp"
#include "UserUnitDbbInfoList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
using namespace cocos2d;

struct AutoBattleEntry {
    int position;
    int priority;
    int action;
    bool noExtra;
    bool noHeal;
    char pad[2];
};
struct AutoBattleTable { AutoBattleEntry entries[1][6]; };
#define ENTRIES (reinterpret_cast<AutoBattleTable*>(AutobattleRecordManager::shared())->entries)
#define BASE_PARTY (*reinterpret_cast<BattleParty**>(&m_168))
#define PARTY static_cast<PlayerParty*>(BASE_PARTY)
static inline PlayerUnit* findUnit(BattleParty* const& party, const int& position) {
    for (int i = 0; i < party->getCount(); i++) {
        if (static_cast<PlayerParty*>(party)->getPlayerUnit(i)->getPartyPosition() == position)
            return static_cast<PlayerParty*>(party)->getPlayerUnit(i);
    }
    return nullptr;
}
#define ATTACK(action) \
    if (stealth == alive) callback->m_20 = 2; else callback->m_20 = action
#define SELECT(getter) \
    if (stealth != alive || unit->isSkillTargetAllOrRandom(unit->getter(), false)) { \
        skill = unit->getter(); \
        callback->m_20 = 1; \
        m_34a = true; \
    } else { \
        callback->m_20 = 2; \
    }
void MissionBattleManager::updateAutoBattle() {
    m_590->setVisible(m_588);
    m_598->setVisible(m_588);
    bool superBB = UserConfigInfo::shared()->isSuperBBPriority();
    bool autoBB = UserConfigInfo::shared()->isAutoBB();
    bool heal = UserConfigInfo::shared()->isHealPriority();
    bool overdrive = UserConfigInfo::shared()->isOverdriveUltimateBBPriority();
    bool lowHp = false;
    bool healer = false;
    if (heal) {
        for (int i = 0; i < BASE_PARTY->getCount(); i++) {
            PlayerUnit* unit = PARTY->getPlayerUnit(i);
            if (!healer) healer = unit->getActionType() == 5;
            if (unit && unit->isMyTurn() && !unit->isStartAction() && unit->isActionEnable() && !unit->getIsTouch() && unit->getHp() <= unit->getBaseHp() / 2) {
                lowHp = true;
                break;
            }
        }
    }
    BattleParty* enemy = getEnemyParty();
    int stealth = enemy->getStealthUnitCount();
    int alive = enemy->getAliveCnt();
    MissionBattleManager::UnitActCallback* callback = nullptr;
    {
        int scheme = AutobattleRecordManager::shared()->getActualAutoBattleScheme();
        AutoBattleEntry* ordered[6];
        int count = 0;
        std::vector<AutoBattleEntry*> rest;
        for (int i = 0; i < 6; i++) {
            int priority = ENTRIES[scheme][i].priority;
            if (priority == 0 || !AutobattleRecordManager::shared()->getIsAutobattleRecordOn()) {
                AutoBattleEntry* entry = &ENTRIES[scheme][i];
                rest.push_back(entry);
            } else {
                ordered[priority - 1] = &ENTRIES[scheme][i];
                count++;
            }
        }
        while (rest.size() > 0) {
            int n = rand() % rest.size();
            ordered[count++] = rest[n];
            rest.erase(rest.begin() + n);
        }
        for (int i = 0; i < 6; i++) {
            AutoBattleEntry* entry = ordered[i];
            if (entry->action != 0 && AutobattleRecordManager::shared()->getIsAutobattleRecordOn()) {
                PlayerUnit* unit = findUnit(BASE_PARTY, entry->position);
                if (unit && unit->isMyTurn() && !unit->isStartAction() && unit->isActionEnable() && !unit->getIsTouch()) {
                    callback = new MissionBattleManager::UnitActCallback();
                    callback->autorelease();
                    callback->m_18 = unit;
                    callback->m_20 = 0;
                    BattleUnitSkill* skill = nullptr;
                    switch (entry->action) {
                        case 3:
                            if (entry->noExtra) {
                                if (unit->isUseSkill()) {
                                    SELECT(getBattleUnitSkill);
                                } else {
                                    ATTACK(0);
                                }
                            } else {
                                if (unit->isUseExtraSkill()) {
                                    SELECT(getBattleUnitExtraSkill);
                                } else if (unit->isUseSkill()) {
                                    SELECT(getBattleUnitSkill);
                                } else {
                                    ATTACK(0);
                                }
                            }
                            break;
                        case 4:
                            if (entry->noExtra) {
                                if (unit->isUseExtraSkill()) {
                                    SELECT(getBattleUnitExtraSkill);
                                } else {
                                    ATTACK(0);
                                }
                            } else {
                                if (unit->isUseExtraSkill()) {
                                    SELECT(getBattleUnitExtraSkill);
                                } else if (unit->isUseSkill()) {
                                    SELECT(getBattleUnitSkill);
                                } else {
                                    ATTACK(0);
                                }
                            }
                            break;
                        case 5: case 6:
                            if (!healer && (BASE_PARTY->isStartOverDrive() || BASE_PARTY->isFullOverDriveGage())) {
                                if (BASE_PARTY->isEnableOverDrive() && BASE_PARTY->isFullOverDriveGage() && unit->isHaveUltimateSkill() && !BASE_PARTY->isActionTypeOverDrive()) {
                                    ATTACK(5);
                                } else {
                                    if (unit->isHaveUltimateSkill()) {
                                        if (unit->isUseUltimateSkill()) {
                                            SELECT(getBattleUnitUltimateSkill);
                                        } else if (BASE_PARTY->isStartOverDrive() && unit->isUseExtraSkill()) {
                                            SELECT(getBattleUnitExtraSkill);
                                        } else if (BASE_PARTY->isStartOverDrive() && unit->isUseSkill()) {
                                            SELECT(getBattleUnitSkill);
                                        } else {
                                            ATTACK(0);
                                        }
                                    } else {
                                        if (unit->isHaveExtraSkill()) {
                                            if (unit->isUseExtraSkill()) {
                                                SELECT(getBattleUnitExtraSkill);
                                            } else if (unit->isUseSkill()) {
                                                SELECT(getBattleUnitSkill);
                                            } else {
                                                ATTACK(0);
                                            }
                                        } else if (unit->isUseSkill()) {
                                            SELECT(getBattleUnitSkill);
                                        } else {
                                            ATTACK(0);
                                        }
                                    }
                                }
                            } else {
                                if (!superBB) {
                                    if (unit->isUseExtraSkill()) {
                                        SELECT(getBattleUnitExtraSkill);
                                    } else if (unit->isUseSkill()) {
                                        SELECT(getBattleUnitSkill);
                                    }
                                } else {
                                    if (unit->isHaveExtraSkill()) {
                                        if (unit->isUseExtraSkill()) {
                                            SELECT(getBattleUnitExtraSkill);
                                        } else {
                                            ATTACK(0);
                                        }
                                    } else {
                                        if (unit->isUseSkill()) {
                                            SELECT(getBattleUnitSkill);
                                        } else {
                                            ATTACK(0);
                                        }
                                    }
                                }
                            }
                            break;
                        case 7:
                            ATTACK(3);
                            break;
                        default:
                            ATTACK(0);
                            break;
                    }
                    if (entry->noHeal && !lowHp && callback->m_20 == 1) {
                        UnitSkillMst* mst = UnitSkillMstList::shared()->getObject(skill->getSkillID());
                        if (!mst) callback->m_20 = 0;
                        if (mst->getSkillType() == 2) {
                            callback->m_20 = 0;
                            m_34a = false;
                            skill = nullptr;
                        }
                    }
                    if (skill && callback->m_20 == 1) unit->setSelectSkill(skill);
                    break;
                }
            } else {
                PlayerUnit* unit = findUnit(BASE_PARTY, entry->position);
                if (unit && unit->isMyTurn() && !unit->isStartAction() && unit->isActionEnable() && !unit->getIsTouch()) {
                    callback = new MissionBattleManager::UnitActCallback();
                    callback->autorelease();
                    callback->m_18 = unit;
                    callback->m_20 = 0;
                    BattleUnitSkill* skill = nullptr;
                    if (!autoBB) {
                        ATTACK(0);
                    } else {
                        if (overdrive && !healer && (BASE_PARTY->isStartOverDrive() || BASE_PARTY->isFullOverDriveGage())) {
                            if (BASE_PARTY->isEnableOverDrive() && BASE_PARTY->isFullOverDriveGage() && unit->isHaveUltimateSkill() && !BASE_PARTY->isActionTypeOverDrive()) {
                                ATTACK(5);
                            } else {
                                if (unit->isHaveUltimateSkill()) {
                                    if (unit->isUseUltimateSkill()) {
                                        SELECT(getBattleUnitUltimateSkill);
                                    } else if (BASE_PARTY->isStartOverDrive() && unit->isUseExtraSkill()) {
                                        SELECT(getBattleUnitExtraSkill);
                                    } else if (BASE_PARTY->isStartOverDrive() && unit->isUseSkill()) {
                                        SELECT(getBattleUnitSkill);
                                    } else {
                                        ATTACK(0);
                                    }
                                } else {
                                    if (unit->isHaveExtraSkill()) {
                                        if (unit->isUseExtraSkill()) {
                                            SELECT(getBattleUnitExtraSkill);
                                        } else if (unit->isUseSkill()) {
                                            SELECT(getBattleUnitSkill);
                                        } else {
                                            ATTACK(0);
                                        }
                                    } else if (unit->isUseSkill()) {
                                        SELECT(getBattleUnitSkill);
                                    } else {
                                        ATTACK(0);
                                    }
                                }
                            }
                        } else {
                            if (!superBB) {
                                if (unit->isUseExtraSkill()) {
                                    SELECT(getBattleUnitExtraSkill);
                                } else if (unit->isUseSkill()) {
                                    SELECT(getBattleUnitSkill);
                                } else {
                                    ATTACK(0);
                                }
                            } else {
                                if (unit->isHaveExtraSkill()) {
                                    if (unit->isUseExtraSkill()) {
                                        SELECT(getBattleUnitExtraSkill);
                                    } else {
                                        ATTACK(0);
                                    }
                                } else {
                                    if (unit->isUseSkill()) {
                                        SELECT(getBattleUnitSkill);
                                    } else {
                                        ATTACK(0);
                                    }
                                }
                            }
                        }
                        if (heal && !lowHp && callback->m_20 == 1) {
                            UnitSkillMst* mst = UnitSkillMstList::shared()->getObject(skill->getSkillID());
                            if (!mst) callback->m_20 = 0;
                            if (mst->getSkillType() == 2) {
                                callback->m_20 = 0;
                                m_34a = false;
                                skill = nullptr;
                            }
                        }
                        if (skill && callback->m_20 == 1) unit->setSelectSkill(skill);
                    }
                    break;
                }
            }
        }
    }
    if (callback && !m_5d8) {
        m_5e0 = false;
        m_5d8 = callback;
        callback->retain();
        CCCallFuncND* func = CCCallFuncND::create(this, callfuncND_selector(MissionBattleManager::actionCallBack), m_5d8);
        CCArray* actions = CCArray::create();
        float wait;
        if (AutobattleRecordManager::shared()->getIsAutobattleRecordOn()) {
            wait = CommonUtils::getRandomForFloat(AutobattleRecordManager::shared()->getMinRandomTime() / 1000.0f, AutobattleRecordManager::shared()->getMaxRandomTime() / 1000.0f);
        } else {
            wait = CommonUtils::getRandomForFloat(0.0f, 0.3f);
        }
        actions->addObject(CCDelayTime::create(wait));
        actions->addObject(func);
        runAction(CCSequence::create(actions));
        CCDirector::sharedDirector()->getActionManager()->resumeTarget(this);
        actions->removeAllObjects();
    } else if (m_5d8 && m_5e0) {
        m_5e0 = false;
        CCCallFuncND* func = CCCallFuncND::create(this, callfuncND_selector(MissionBattleManager::actionCallBack), m_5d8);
        CCArray* actions = CCArray::create();
        actions->addObject(CCDelayTime::create(CommonUtils::getRandomForFloat(0.0f, 0.005f)));
        actions->addObject(func);
        runAction(CCSequence::create(actions));
        CCDirector::sharedDirector()->getActionManager()->resumeTarget(this);
        actions->removeAllObjects();
    }
}
void MissionBattleManager::overlayEventSkillEffects()
{
    LayoutCache* base = m_160->getLayoutCacheList()->getObject("frame1");
    for (int i = 0; i < 6; i++) {
        std::string key = "frame";
        key += CommonUtils::IntToString(i + 1);
        LayoutCache* cache = m_160->getLayoutCacheList()->getObject(key);
        BattleUnit* unit = m_168->getBattleUnitWithPosition(i);
        if (unit && unit->isPlayerUnit()) {
            std::string uid = unit->getUserUnitID();
            std::string posText = CommonUtils::IntToString(unit->getPartyPosition());
            StringLabel* label1 = m_160->getCacheStringLabel(posText, "unit_name_pos");
            StringLabel* label2 = m_160->getCacheStringLabel(posText, "event_skill_label_pos");
            if (unit->isEventSkillActive()) {
                LayoutCache* unitName = m_160->getLayoutCacheList()->getObject("unit_name");
                float cX = cache->getX();
                float uX = unitName->getX();
                float bX = base->getX();
                float cY = cache->getY();
                float uY = unitName->getY();
                float bY = base->getY();
                if (label2 == nullptr) {
                    float dy = 0.0f;
                    dy += uY - bY;
                    float px = cX + (uX - bX);
                    float py = cY + dy;
                    label2 = GameScene::setStringLabel(9, "Event Skill Active", px, py, ccc3(255, 0, 0), 1, unitName->getFontSize(), 15);
                    m_160->setCacheStringLabel(posText, "event_skill_label_pos", label2);
                }
                CCFadeIn* fi1 = CCFadeIn::create(2.0f);
                CCRepeatForever* r1 = CCRepeatForever::create(CCSequence::createWithTwoActions(CCFadeOut::create(2.0f), fi1));
                label1->stopAllActions();
                label1->runAction(r1);
                CCFadeIn* fi2 = CCFadeIn::create(2.0f);
                CCRepeatForever* r2 = CCRepeatForever::create(CCSequence::createWithTwoActions(fi2, CCFadeOut::create(2.0f)));
                label2->stopAllActions();
                label2->runAction(r2);
            } else {
                if (label2 && label2->numberOfRunningActions()) {
                    label2->stopAllActions();
                    label1->setOpacity(0);
                }
                if (label1 && label1->numberOfRunningActions()) {
                    label1->stopAllActions();
                    label1->setOpacity(255);
                }
            }
        }
    }
}
extern bool FUNC_BATTLE_SPEED;
void MissionBattleManager::sgToggleAutoBattle()
{
    bool on = m_588;
    m_5a0 = on;
    m_588 = !on;
    m_590->setVisible(!on);
    m_598->setIsVisible(m_588);
    m_458 = nullptr;
    bool speed = FUNC_BATTLE_SPEED;
    LayoutCacheList* list = m_160->getLayoutCacheList();
    LayoutCache* btn;
    if (speed) {
        btn = list->getObject("autobattle_btn");
    } else {
        btn = list->getObject("speedbattle_btn");
    }
    m_598->stopAllActions();
    if (m_588 && AutobattleRecordManager::shared()->getIsAutobattleRecordOn()) {
        StringLabelList* lbl = m_598;
        float y = btn->getY() + 130.0f;
        float off = GameLayer::getOffsetY();
        lbl->setBaseY(y + off * 0.5f + 0.0f);
        for (int i = 0; i < 6; i++) {
            AutobattleRecordManager* rec = AutobattleRecordManager::shared();
            int scheme = AutobattleRecordManager::shared()->getActualAutoBattleScheme();
            int a = rec->m_0[scheme][i].a;
            int b = rec->m_0[scheme][i].b;
            int c = rec->m_0[scheme][i].c;
            std::string name = AutobattleRecordManager::getShortActionName(c);
            cocos2d::CCString* s = b != 0 ? cocos2d::CCString::createWithFormat("%d\n%s", b, name.c_str())
                                          : cocos2d::CCString::createWithFormat(" \n%s", name.c_str());
            m_5a8[a]->setVisible(true);
            m_5a8[a]->setString(s->getCString());
        }
    } else {
        m_598->setBaseY(btn->getY() + 10.0f);
        for (int i = 0; i < 6; i++) {
            m_5a8[i]->setVisible(false);
        }
    }
    m_598->updatePosition();
    cocos2d::CCFiniteTimeAction* d1 = cocos2d::CCDelayTime::create(0.7f);
    cocos2d::CCFiniteTimeAction* f1 = cocos2d::CCFadeOut::create(0.3f);
    cocos2d::CCFiniteTimeAction* d2 = cocos2d::CCDelayTime::create(0.2f);
    cocos2d::CCFiniteTimeAction* f2 = cocos2d::CCFadeIn::create(0.3f);
    cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(d1, f1, d2, f2, NULL);
    m_598->runStringAction(cocos2d::CCRepeatForever::create((cocos2d::CCActionInterval*)seq));
}
bool MissionBattleManager::getAutoBattleEnableState() { return m_588; }
static inline void refreshLabelNode(cocos2d::CCNode* node) {
    if (node) {
        bool exists = GameLayer::shared()->containsChild(11, node);
        GameLayer* layer = GameLayer::shared();
        if (exists) layer->reEntry(11, node);
        else layer->addChild(11, node);
    }
}
void MissionBattleManager::refreshAutoBattleLabels() {
    if (m_590) {
        bool exists = GameLayer::shared()->containsChild(11, m_590);
        GameLayer* layer = GameLayer::shared();
        if (exists) layer->reEntry(11, m_590);
        else layer->addChild(11, m_590);
    }
    if (m_598) {
        bool exists = GameLayer::shared()->containsChild(11, m_598);
        GameLayer* layer = GameLayer::shared();
        if (exists) layer->reEntry(11, m_598);
        else layer->addChild(11, m_598);
    }
    refreshLabelNode(m_5a8[0]);
    refreshLabelNode(m_5a8[1]);
    refreshLabelNode(m_5a8[2]);
    refreshLabelNode(m_5a8[3]);
    refreshLabelNode(m_5a8[4]);
    refreshLabelNode(m_5a8[5]);
}
void MissionBattleManager::setSkillDbbInfo(int tag, float, BattleUnit* unit) {
    GraphicUtils::drawSystemWindow(tag, 15.0f, 25.0f, 290.0f, 200.0f);
    GameSprite* icon = GameSprite::init(CommonUtils::getTextureForResource("battle_ui_dual_brave_burst_skill_label.png"));
    icon->setPosition(15.0f, 25.0f);
    GameLayer::shared()->addChild(tag, icon);
    std::string caption = TextManager::shared()->getText("BATTLE_DBB_SELECT_ELEMENT_DUAL_BRAVE_BURST_CAPTION");
    GraphicUtils::drawString(tag, caption, 26.5f, 38.5f, GameScene::getSystemColor("GOLD_LABEL"), 1, 10);
    GraphicUtils::fillRect(tag, 26.5f, 50.5f, 260.0f, 1.0f, GameScene::getSystemColor("GOLD_LABEL"));
    std::string edbb = MissionBattleManager::getEdbbDescription(unit);
    StringLabelList* label = GraphicUtils::drawString(tag, TextManager::shared()->getText(edbb), 26.5f, 51.5f, 260.0f, 16.5f, GameScene::getSystemColor("WHITE_LABEL"), 1, 8);
    int h = label->getStringHeight();
    std::string caption2 = TextManager::shared()->getText("BATTLE_DBB_SELECT_DUAL_BRAVE_BURST_CAPTION");
    float y = (h + 13) + 13.0f;
    y += 38.5f;
    GraphicUtils::drawString(tag, caption2, 26.5f, y, GameScene::getSystemColor("INFO_LABEL"), 1, 10);
    y += 12.0f;
    GraphicUtils::fillRect(tag, 26.5f, y, 260.0f, 1.0f, GameScene::getSystemColor("GOLD_LABEL"));
    std::string skill = unit->getBattleUnitDbbSkills()->getSkillName();
    GraphicUtils::drawString(tag, skill, 26.5f, y, GameScene::getSystemColor("WHITE_LABEL"), 1, 16);
    std::string desc = unit->getBattleUnitDbbSkills()->getDescription();
    y += 19.5f;
    GraphicUtils::drawString(tag, desc, 26.5f, y, 260.0f, 16.5f, GameScene::getSystemColor("WHITE_LABEL"), 1, 8);
}
static inline bool isPair(int e, int e2, int a, int b)
{
    return (e == a && e2 == b) || (e == b && e2 == a);
}
std::string MissionBattleManager::getEdbbDescription(BattleUnit* unit)
{
    std::string desc = "";
    if (unit->isDbbFused()) {
        UserUnitDbbInfo* dbb = UserUnitDbbInfoList::shared()->objectForKey(unit->getUserUnitID());
        if (dbb) {
            int e = unit->getElement();
            UserUnitInfo* uui = UserUnitInfoList::sharedOriginal()->getObjectWithUserUnitID(dbb->getDbbBondedUserUnitId());
            if (uui) {
                int e2 = uui->getElement();
                if (e == e2) {
                    switch (e) {
                    case 1: desc = "EDBB_NAME_TITLE_AND_DESC_BLAZE"; break;
                    case 2: desc = "EDBB_NAME_TITLE_AND_DESC_TSUNAMI"; break;
                    case 3: desc = "EDBB_NAME_TITLE_AND_DESC_TREMOR"; break;
                    case 4: desc = "EDBB_NAME_TITLE_AND_DESC_PLASMA"; break;
                    case 5: desc = "EDBB_NAME_TITLE_AND_DESC_AURORA"; break;
                    case 6: desc = "EDBB_NAME_TITLE_AND_DESC_ABYSS"; break;
                    }
                } else if (isPair(e, e2, 2, 6)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_MIASMA";
                } else if (isPair(e, e2, 5, 6)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_TWILIGHT";
                } else if (isPair(e, e2, 1, 5)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_NOVA";
                } else if (isPair(e, e2, 3, 5)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_PRISM";
                } else if (isPair(e, e2, 4, 5)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_RADIANCE";
                } else if (isPair(e, e2, 2, 5)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_MIST";
                } else if (isPair(e, e2, 2, 3)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_QUAGMIRE";
                } else if (isPair(e, e2, 3, 4)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_ERUPTION";
                } else if (isPair(e, e2, 1, 4)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_BLAST";
                } else if (isPair(e, e2, 1, 2)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_STEAM";
                } else if (isPair(e, e2, 1, 6)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_PYRE";
                } else if (isPair(e, e2, 1, 3)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_MAGMA";
                } else if (isPair(e, e2, 3, 6)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_OBSIDIAN";
                } else if (isPair(e, e2, 2, 4)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_TEMPEST";
                } else if (isPair(e, e2, 4, 6)) {
                    desc = "EDBB_NAME_TITLE_AND_DESC_CYCLONE";
                }
            }
        }
    }
    return desc;
}
void MissionBattleManager::setUnitPanel_SG(PlayerUnit* unit, LayoutCache* cache, std::string key) {
    cocos2d::CCSpriteBatchNode* batch = m_160->getCacheBatchNode(std::string("ui_batch_sg"), std::string());
    ArenaUnit* arena = &static_cast<ArenaUnit&>(*unit);
    if (!arena->getAmnesiaIcon()) {
        float x = arena->getThum()->getPositionX() + 62.0f;
        float y = arena->getThum()->getPositionY();
        GameSprite* s = GameScene::setSprite(batch, x, y, cocos2d::CCRect(305.0f, 0.0f, 50.0f, 50.0f));
        s->setScale(s->getScale() * 1.5f);
        s->setAnchorPoint(cocos2d::CCPoint(1.0f, 1.0f));
        arena->setAmnesiaIcon(s);
        arena->setAmnesiaIconVisible(false);
    }
    if (!arena->getMartyrIcon()) {
        GameSprite* s = GameSprite::init(CommonUtils::getTextureForResource(std::string("battle_buff_icon_sg_DOOM.png")));
        float x = arena->getThum()->getPositionX() + 7.0f;
        float y = arena->getThum()->getPositionY() + 12.0f;
        s->setPosition(x, y);
        s->setScale(s->getScale());
        s->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        arena->setMartyrIcon(s);
        arena->setMartyrIconVisible(false);
        GameLayer::shared()->addChild(9, 60, s);
    }
    if (!arena->getEnnuiIcon()) {
        float x = arena->getThum()->getPositionX() + 62.0f;
        float y = arena->getThum()->getPositionY() + 69.0f;
        GameSprite* s = GameScene::setSprite(batch, x, y, cocos2d::CCRect(305.0f, 50.0f, 50.0f, 50.0f));
        s->setScale(s->getScale() * 1.5f);
        s->setAnchorPoint(cocos2d::CCPoint(1.0f, 0.0f));
        arena->setEnnuiIcon(s);
        arena->setEnnuiIconVisible(false);
    }
    std::string k = getUnitCacheKey(unit);
    StringLabel* label = m_160->getCacheStringLabel(k, std::string("dbb_shard_turn_label"));
    if (!label) {
        float x = arena->getThum()->getPositionX();
        x += arena->getThum()->getWidth() / 2;
        float y = arena->getThum()->getPositionY();
        y += arena->getThum()->getHeight() / 2;
        label = GameScene::setStringLabel(9, std::string("0"), x, y, cocos2d::ccc3(255, 255, 255), 4, 30, 60);
        label->setPositionX(label->getX());
        m_160->setCacheStringLabel(k, std::string("dbb_shard_turn_label"), label);
    }
    m_160->setCacheStringLabel(key, std::string("dbb_shard_turn_label_pos"), label);
    label->setVisible(false);
}
