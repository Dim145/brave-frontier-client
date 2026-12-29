// BattleScriptCmd: functions in the order of the library
#include "BattleScriptCmd.hpp"
#include "BattleManager.hpp"
#include "BattleParty.hpp"
#include "BattleScript.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitBadState.hpp"
#include "BattleUnitBadStateList.hpp"
#include "BattleUnitBuff.hpp"
#include "BattleUnitBuffList.hpp"
#include "CommonUtils.hpp"
#include "EdgeAnime.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "MissionBaseScene.hpp"
#include "MissionBattleManager.hpp"
#include "MissionScene.hpp"
#include "MonsterMst.hpp"
#include "MonsterParty.hpp"
#include "MonsterUnit.hpp"
#include "PlayerParty.hpp"
#include "PlayerUnit.hpp"
#include "ScriptEngine.hpp"
#include "ScrlLayer.hpp"
#include "SoundPlayer.hpp"
#include "StringLabelList.hpp"
#include "TextManager.hpp"
#include "TouchObject.hpp"
#include "UserFontSetting.hpp"
#include "UserState.hpp"
#include <cstring>
using namespace cocos2d;

BattleScriptCmd::BattleScriptCmd(BattleScript* script)
{
        m_3c = 0;
    m_40 = 0;
    m_48 = nullptr;
    memset(&m_60, 0, 16);
    m_58 = script;
    m_38 = true;
    m_39 = false;
    m_70 = 0;
}
BattleScriptCmd::~BattleScriptCmd() {
}
extern bool FUNC_FIELD_AI;
void BattleScriptCmd::init() {
    BattleManager* manager = BattleState::shared()->getBattleManager();
    m_50 = manager->getBattleScene();

    if (m_18 == 1) {
        std::string thumName = getCmdParam(0);
        std::string text = TextManager::shared()->getText(getCmdParam(1));
        int pos = CommonUtils::StrToInt(getCmdParam(2));
        if (pos == 0) pos = 15;

        GameSprite* window = (GameSprite*)GameSprite::init((CCTexture2D*)CommonUtils::getTextureForResource("tuto_navi_window.png"));
        window->setPosition(15.0f, 20.0f);
        window->setVisible(true);
        GameLayer::shared()->addChild(9, window);
        m_50->setCacheSprite("navi_window", "", window);

        GameSprite* thum = (GameSprite*)GameSprite::init((CCTexture2D*)CommonUtils::getTextureForLocal(thumName));
        thum->setPosition(20.5f, 90.5f);
        thum->setAnchorPoint(CCPoint(0, 0));
        thum->setVisible(true);
        GameLayer::shared()->addChild(9, thum);
        m_50->setCacheSprite("unit_thum", "", thum);

        UserFontSetting::shared()->setActiveFont("Arial Bold.ttf");
        float fontSize = pos;
        StringLabelList* label = (StringLabelList*)GraphicUtils::drawString(9, text, 112.5f, 29.0f, 195.0f, 56.0f, ccc3(255, 255, 255), 4, fontSize);
        m_50->setCacheStringLabelList("message", "", label);
        UserFontSetting::shared()->resetFont();
        m_38 = false;
    }
    if (m_18 == 2) {
        GameSprite* navi_window = (GameSprite*)m_50->getCacheSprite("navi_window", "");
        navi_window->setVisible(false);
        GameSprite* unit_thum = (GameSprite*)m_50->getCacheSprite("unit_thum", "");
        unit_thum->setVisible(false);
        StringLabelList* message = (StringLabelList*)m_50->getCacheStringLabelList("message", "");
        message->setIsVisible(false);
        m_38 = false;
    }
    if (m_18 == 3) {
        m_3c = CommonUtils::StrToInt(getCmdParam(0));
    }
    if (m_18 == 4) {
        m_58->setTouchFlg(false);
    }
    if (m_18 == 5) {
        std::string se = getCmdParam(0);
        int x = CommonUtils::StrToInt(getCmdParam(1));
        int y = CommonUtils::StrToInt(getCmdParam(2));
        int w = CommonUtils::StrToInt(getCmdParam(3));
        int h = CommonUtils::StrToInt(getCmdParam(4));
        if (m_58->getTargetUnit()) {
          if (w <= 0 && h <= 0) {
            BattleUnit* unit = (BattleUnit*)m_58->getTargetUnit();
            CCSize size = unit->getAnimeSize();
            x = unit->getX() + size.width * -0.5f;
            y = unit->getY() - size.height;
            w = size.width;
            h = size.height;
          }
        }
        CCRect rect(x, y, w, h);
        GameUtils::playEffectWithGroupID(9, se, rect, 0, 0);
        m_38 = false;
    }
    if (m_18 == 6 || m_18 == 11) {
        BattleUnit* unit = (BattleUnit*)m_58->getTargetUnit();
        if (!BattleState::shared()->isPlayRaidMission()) {
            unit->BodyDeadPartsDead(1);
        }
        std::string monsterId = getCmdParam(0);
        int x = CommonUtils::StrToInt(getCmdParam(1));
        int y = CommonUtils::StrToInt(getCmdParam(2));
        MonsterParty* party = (MonsterParty*)manager->getEnemyParty();
        bool flag = m_18 != 11;
        party->changeMonster((MonsterUnit*)unit, monsterId, flag);
        if (x != 0 || y != 0) {
            unit->setDefaultX(x);
            unit->setDefaultY(y);
            unit->setDefaultPosition();
        }
        manager->updateEnemyStatus();
        unit->updateTargetTouchRect();
        if (!BattleState::shared()->isPlayRaidMission()) {
            ((MonsterUnit*)unit)->setPartsEnemy();
        }
        if (FUNC_FIELD_AI) {
            BattleManager* battle = BattleState::shared()->getBattleManager();
            if (battle && battle->isMission()) {
                MissionBattleManager* mission = BattleState::shared()->getMissionBattleManager();
                if (mission) mission->entryFieldAI();
            }
        }
        m_38 = false;
    }
    if (m_18 == 7) {
        BattleParty* party = manager->getEnemyParty();
        BattleUnit* unit = (BattleUnit*)party->getBattleUnitWithMonsterID(getCmdParam(0));
        if (unit) unit->setInsensitiveFlg(true);
        m_38 = false;
    }
    if (m_18 == 8) {
        std::string bg = getCmdParam(0);
        BattleState::shared()->getBattleManager()->setBackGround((CCTexture2D*)CommonUtils::getTextureForLocal(bg), 0, 0, 0);
        BattleState::shared()->setChangeBgImg(bg);
        m_38 = false;
    }
    if (m_18 == 9) {
        std::string effect = getCmdParam(0);
        MissionScene* scene = (MissionScene*)((BattleManager*)BattleState::shared()->getMissionBattleManager())->getBattleScene();
        scene->changeBgEffectOnScript(effect);
        BattleState::shared()->setChangeBgEffect(effect);
        m_38 = false;
    }
    if (m_18 == 10) {
        std::string bgm = getCmdParam(0);
        MissionScene* scene = (MissionScene*)((BattleManager*)BattleState::shared()->getMissionBattleManager())->getBattleScene();
        scene->changeBgmOnScript(bgm);
        BattleState::shared()->setChangeBgm(bgm);
        m_38 = false;
    }
    if (m_18 == 12) {
        int type = CommonUtils::StrToInt(getCmdParam(1));
        m_40 = 1;
        m_48 = NULL;
        if (type == 1) {
            m_48 = (GameSprite*)GraphicUtils::fillRect(44, 0, 0, 320, 480, 0, 0, ccc3(0, 0, 0));
            fadeIn(m_48);
        }
    }
    if (m_18 == 13) {
        m_40 = 1;
        m_68 = 0;
        std::string bg = getCmdParam(0);
        std::string effect = getCmdParam(1);
        int type = CommonUtils::StrToInt(getCmdParam(2));
        BattleManager* battle = BattleState::shared()->getBattleManager();
        if (battle) {
            battle->resume();
            BattleParty* player = battle->getPlayerParty();
            if (player) {
                CCMutableArray<BattleUnit*>* list = (CCMutableArray<BattleUnit*>*)player->getMyUnitList();
                for (unsigned int i = 0; i < list->count(); i++) {
                    BattleUnit* unit = list->getObjectAtIndex(i);
                    if (unit) unit->setStockY(unit->getDefaultY());
                }
            }
            BattleParty* enemy = battle->getEnemyParty();
            if (enemy) {
                for (int i = 0; i < enemy->getCount(); i++) {
                    BattleUnit* unit = enemy->getBattleUnit(i);
                    if (unit && unit->getDefaultY() < 1.0f) {
                        unit->setEventZorderPosY((int)unit->getSortY() + 220);
                        EdgeAnime* anime = unit->getAnime();
                        if (anime) {
                            anime->reset();
                            anime->resumeAnime();
                        }
                    }
                }
            }
            battle->sort();
            int offset = type == 1 ? -220 : 220;
            battle->setBackGround((CCTexture2D*)CommonUtils::getTextureForLocal(bg), offset, 0, 0);
            MissionScene* scene = (MissionScene*)battle->getBattleScene();
            if (scene) {
                m_60 = (cocos2d::CCMutableArray<cocos2d::CCObject*>*)scene->getBgEffectList();
                scene->changeBgEffectOnScriptAdd(effect, offset);
            }
        }
        cocos2d::CCNode* layer = (cocos2d::CCNode*)GameLayer::shared()->getLayer(2);
        if (layer) {
            m_6c = layer->getPositionX();
            m_70 = layer->getPositionY();
        }
    }
    if (m_18 == 14) {
        std::string monsterId = getCmdParam(0);
        int num = CommonUtils::StrToInt(getCmdParam(1));
        int x = CommonUtils::StrToInt(getCmdParam(2)) / 2;
        int y = CommonUtils::StrToInt(getCmdParam(3)) / 2;
        int back = CommonUtils::StrToInt(getCmdParam(4));
        int noName = CommonUtils::StrToInt(getCmdParam(5));
        MissionBattleManager* mission = BattleState::shared()->getMissionBattleManager();
        if (mission) {
            MonsterParty* party = (MonsterParty*)mission->getMonsterParty();
            if (party) {
                int ix = (float)x;
                int iy = (float)y;
                float fx = ix;
                float fy = iy;
                if (!party->existUnit(fx, fy)) {
                    MonsterUnit* unit = (MonsterUnit*)party->entryReinforcement(monsterId, num, fx, fy, back != 0);
                    if (noName == 0 && unit) {
                        unit->setMonsterName(unit->getMonsterMst()->getMonsterName());
                        unit->setNameFlg(true);
                    }
                }
            }
            if (FUNC_FIELD_AI) {
                BattleManager* battle = BattleState::shared()->getBattleManager();
                if (battle && battle->isMission()) mission->entryFieldAI();
            }
        }
        m_38 = false;
    }
    if (m_18 == 15) {
        BattleParty* party = manager->getEnemyParty();
        BattleUnit* unit = (BattleUnit*)party->getBattleUnitWithMonsterID(getCmdParam(0));
        if (unit) {
            unit->setHp(0);
            if (getCmdParam(1) != "0") unit->setDeathAnimOff(true);
        }
        m_38 = false;
    }
    if (m_18 == 16) {
        BattleManager* battle = BattleState::shared()->getBattleManager();
        if (battle) battle->setBattleCompEnd(true);
        m_38 = false;
    }
    if (m_18 == 17) {
        BattleParty* party = manager->getEnemyParty();
        if (party->isMyTurn()) {
            BattleUnit* unit = (BattleUnit*)party->getBattleUnitWithMonsterID(getCmdParam(0));
            if (unit) unit->enemyEscape();
        }
        m_38 = false;
    }
    if (m_18 == 18) {
        m_40 = 1;
        m_68 = 0;
    }
    m_39 = true;
}
std::string BattleScriptCmd::getCmdParam(int i) {
    std::string sep = ",";
    std::vector<std::string> parts = CommonUtils::parseListWithQuotedStrings(m_20, sep);
    return parts[i];
}
void BattleScriptCmd::fadeIn(GameSprite* sprite) {
    std::string s = "0.8";
    float t = CommonUtils::StrToFloat(s.c_str());
    sprite->setOpacity(0);
    sprite->runAction(cocos2d::CCSequence::create(cocos2d::CCFadeIn::create(t), NULL));
}
void BattleScriptCmd::process()
{
    if (!m_39) {
        init();
    }
    if (m_18 == 3) {
        if (m_3c <= 0) {
            m_38 = false;
        } else {
            m_3c--;
        }
    } else if (m_18 == 4) {
        if (m_58->isTouch()) {
            m_38 = false;
        }
    }
    if (m_18 == 12) {
        switch (m_40) {
        case 1:
            if (!m_48 || m_48->getOpacity() == 255) {
                m_40 = 2;
                cocos2d::CCMutableArray<cocos2d::CCString*>* list = CommonUtils::getCsvListForLocal(getCmdParam(0));
                std::string text = "";
                for (unsigned int i = 0; i < list->count(); i++) {
                    cocos2d::CCString* s = list->getObjectAtIndex(i);
                    std::string piece = s->m_sString;
                    text += piece;
                }
                ScriptEngine::shared()->initEngine(46, 45, text);
                ScriptEngine::shared()->setGameScene(m_50);
            }
            break;
        case 2:
            if (ScriptEngine::shared()->isFinished()) {
                GameLayer::shared()->clear(45);
                GameLayer::shared()->clear(46);
                if (m_48) {
                    m_48->runAction(cocos2d::CCSequence::create(cocos2d::CCFadeOut::create(CommonUtils::StrToFloat(std::string("0.8").c_str())), nullptr));
                }
                m_40 = 3;
            }
            break;
        default:
            if (!m_48 || m_48->getOpacity() == 0) {
                m_38 = false;
            }
            break;
        }
    }
    if (m_18 == 13) {
        if (cmdBgMoveChange()) {
            BattleManager* bm = BattleState::shared()->getBattleManager();
            if (bm) {
                bm->pause();
            }
            m_38 = false;
        }
    }
    if (m_18 == 18) {
        if (cmdPlayerChange()) {
            m_38 = false;
        }
    }
}
void BattleScriptCmd::fadeOut(GameSprite* sprite) {
    std::string s = "0.8";
    float t = CommonUtils::StrToFloat(s.c_str());
    sprite->runAction(cocos2d::CCSequence::create(cocos2d::CCFadeOut::create(t), NULL));
}
bool BattleScriptCmd::cmdBgMoveChange() {
    if (m_18 != 13) return false;
    cocos2d::CCNode* layer = (cocos2d::CCNode*)GameLayer::shared()->getLayer(2);
    BattleManager* bm = BattleState::shared()->getBattleManager();
    int a = CommonUtils::StrToInt(getCmdParam(2));
    int b = CommonUtils::StrToInt(getCmdParam(3));

    switch (m_40) {
    case 1:
    case 3: {
        int d = CommonUtils::StrToInt(getCmdParam(4));
        if (d != 0) {
            int t = (m_68 * 255) / d;
            int c = (m_40 == 1) ? 255 - t : t;
            if (bm) {
                BattleParty* party = bm->getPlayerParty();
                if (party) {
                    cocos2d::CCMutableArray<BattleUnit*>* list = (cocos2d::CCMutableArray<BattleUnit*>*)party->getMyUnitList();
                    for (unsigned int i = 0; i < list->count(); i++) {
                        BattleUnit* u = list->getObjectAtIndex(i);
                        if (u) u->setOpacity((float)c);
                    }
                }
            }
            if (m_68 < d) {
                m_68 = m_68 + 1;
                return false;
            }
        }
        if (m_40 == 1) m_40 = 2;
        else if (m_40 == 3) m_40 = 4;
        m_68 = 0;
        return false;
    }
    case 2: {
        int e = CommonUtils::StrToInt(getCmdParam(5));
        int v = (m_68 * 220) / b;
        if (a == 0) v = -v;
        float s9 = (float)v;
        if (layer) layer->setPositionY(m_70 - s9);
        if (e != 0) {
            int r = m_68 % 4;
            int f = (r > 1) ? ((r + 1) % 2) : (r + 1);
            layer->setPositionX(m_6c + (float)(f * e) - (float)e);
            if (m_68 % 5 == 0) SoundPlayer::shared()->playLocalSe(std::string("bf214_se_tree3.mp3"));
        }
        if (bm) {
            BattleParty* party = bm->getPlayerParty();
            if (party) {
                cocos2d::CCMutableArray<BattleUnit*>* list = (cocos2d::CCMutableArray<BattleUnit*>*)party->getMyUnitList();
                for (unsigned int i = 0; i < list->count(); i++) {
                    BattleUnit* u = list->getObjectAtIndex(i);
                    if (u) {
                        u->setPosition(u->getDefaultX(), u->getStockY() - s9);
                        iconUpData(u);
                    }
                }
            }
        }
        if (m_68 < b) {
            m_68 = m_68 + 1;
            return false;
        }
        if (e != 0) {
            SoundPlayer::shared()->stopSe();
            if (e == 1) layer->setPositionX(m_6c);
        }
        m_40 = 3;
        m_68 = 0;
        return false;
    }
    default: break;
    }

    GameLayer::shared()->clearZorder(2, 0);
    std::string p0 = getCmdParam(0);
    std::string p1 = getCmdParam(1);
    if (layer) layer->setPositionY(m_70);
    if (bm) {
        bm->setBackGround(CommonUtils::getTextureForLocal(p0), 0.0f, 0.0f, 0.0f);
        MissionBaseScene* scene = (MissionBaseScene*)bm->getBattleScene();
        int g = (a == 1) ? -220 : 220;
        if (scene) {
            if (m_60 && (unsigned int)(m_60->count() - 1) < 9999u) {
                scene->delBgEffectList((cocos2d::CCMutableArray<SuperAnimEx*>*)m_60);
                m_60->removeAllObjects();
            }
            scene->addBgEffectPosY(g);
        }
        BattleState::shared()->setChangeBgImg(p0);
        BattleState::shared()->setChangeBgEffect(p1);

        BattleParty* party = bm->getPlayerParty();
        if (party) {
            cocos2d::CCMutableArray<BattleUnit*>* list = (cocos2d::CCMutableArray<BattleUnit*>*)party->getMyUnitList();
            if (list->count() != 0) {
                for (unsigned int i = 0; i < list->count(); i++) {
                    BattleUnit* u = list->getObjectAtIndex(i);
                    if (u) {
                        u->setDefaultPosition();
                        iconUpData(u);
                    }
                }
            }
            for (int i = 0; i < 6; i++) {
                cocos2d::CCRect r = party->getPositionRect(i);
                TouchObject::setTouchPoint(2, r.origin.x, r.origin.y, r.size.width, r.size.height, 0x258 + i);
            }
        }

        BattleManager* bm2 = BattleState::shared()->getBattleManager();
        if (bm2) {
            BattleParty* enemy = bm2->getEnemyParty();
            if (enemy) {
                for (int i = 0; i < enemy->getCount(); i++) {
                    BattleUnit* u = enemy->getBattleUnit(i);
                    if (u) {
                        u->setEventZorderPosY(0);
                        u->setDefaultY(u->getDefaultY() - (float)g);
                        u->setDefaultPosition();
                        u->updateTargetTouchRect();
                        cocos2d::CCRect r = u->getTargetTouchRect();
                        TouchObject::setTouchPoint(2, r.origin.x, r.origin.y, r.size.width, r.size.height, u->getPartyPosition() + 0x28a);
                        iconUpData(u);
                    }
                }
            }
        }
    }
    return true;
}
bool BattleScriptCmd::cmdPlayerChange() {
    MissionBattleManager* mbm = BattleState::shared()->getMissionBattleManager();
    int n = m_68 - 1;
    if (n >= 0) {
        m_68 = n;
        return false;
    }
    int next = 0;
    int ticks = 0;
    if (m_40 == 1) {
        if (mbm) {
            mbm->setNowTurn(1);
            PlayerParty* pp = mbm->getPlayerParty();
            if (pp) {
                for (int i = 0; i < pp->getCount(); i++) {
                    PlayerUnit* u = pp->getPlayerUnit(i);
                    if (u) mbm->setUnitPanelVisible(u, false);
                }
            }
            std::string g = getCmdParam(0);
            BattleState::shared()->setNormalMissionFixPt(std::string());
            pp->feElementBonusInit();
            UserState::shared()->setReinforcementGuestID(g);
            if (mbm->isMission()) pp->entryChange();
            for (int i = 0; i < pp->getCount(); i++) {
                PlayerUnit* u = pp->getPlayerUnit(i);
                if (u) {
                    mbm->refreshUnitPanel(u);
                    mbm->setUnitPanelVisible(u, true);
                    u->revive();
                    u->setNowSkillGage(0);
                    u->setNowExtraSkillGage(0);
                    u->getAnime()->setIsVisible(true);
                    u->setFeBonusClean();
                }
            }
            mbm->updateUnitPanelPosition();
            pp->updateUnitFrame();
            mbm->updateOverDriveBar();
            pp->update();
        }
        next = 2;
        ticks = 0x28;
    } else if (m_40 == 2) {
        PlayerParty* pp = mbm->getPlayerParty();
        if (pp) {
            for (int i = 0; i < pp->getCount(); i++) {
                PlayerUnit* u = pp->getPlayerUnit(i);
                if (u) u->getAnime()->setIsVisible(true);
            }
        }
        next = 3;
        ticks = 0x50;
    } else {
        mbm->updateItemArea();
        return true;
    }
    m_68 = ticks;
    m_40 = next;
    return false;
}
int BattleScriptCmd::getCmdID() { return m_18; }
void BattleScriptCmd::setCmdID(int a0) { m_18 = a0; }
void BattleScriptCmd::setCmdParams(std::string a0) { m_20 = a0; }
void BattleScriptCmd::setDisabled() { m_38 = false; }
bool BattleScriptCmd::isEnabled() { return m_38; }
void BattleScriptCmd::iconUpData(BattleUnit* unit)
{
    if (!unit)
        return;
    cocos2d::CCPoint point = unit->getStateIconPoint();
    BattleUnitBuffList* buffs = unit->getUnitBuffList();
    if (buffs) {
        cocos2d::CCMutableArray<BattleUnitBuff*>* list = buffs->getList();
        for (unsigned int i = 0; i < list->count(); i++) {
            BattleUnitBuff* buff = list->getObjectAtIndex(i);
            if (!buff)
                continue;
            GameSprite* icon = buff->getIcon();
            if (icon)
                icon->setPosition(point.x, point.y);
        }
    }
    BattleUnitBadStateList* bad = unit->getUnitBadSateList();
    if (bad) {
        cocos2d::CCMutableArray<BattleUnitBadState*>* list = bad->getList();
        for (unsigned int i = 0; i < list->count(); i++) {
            BattleUnitBadState* state = list->getObjectAtIndex(i);
            if (!state)
                continue;
            GameSprite* icon = state->getIcon();
            if (icon)
                icon->setPosition(point.x, point.y);
        }
    }
}
