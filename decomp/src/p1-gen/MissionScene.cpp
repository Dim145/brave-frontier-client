#include <string>

#include "cocos2d.h"

class CommonUtils
{
public:
    static std::string IntToString(int conv);
};

class EdgeAnime
{
public:
    void setIsVisible(bool visible);
    void runEdgeAction(cocos2d::CCAction *action);
};

class BattleUnit
{
public:
    EdgeAnime *getAnime();
    cocos2d::CCSize getAnimeSize();
    float getDefaultX();
    float getDefaultY();
};

class PlayerUnit : public BattleUnit
{
public:
    void touch(int type);
};

class BattleParty : public cocos2d::CCObject
{
public:
    virtual void entry();                                  // 0x28
    virtual void updateChild();                            // 0x30
    virtual void touchPlayer(BattleUnit *unit, int type);  // 0x38

    int getCount();
    BattleUnit *getBattleUnit(int index);
    BattleUnit *getBattleUnitWithPosition(int position);
};

class PlayerParty : public BattleParty
{
public:
    void setFocusTarget(BattleUnit *unit);
    void lockOn(BattleUnit *unit);
    void lockOff();
    void setTouchNaviVisible(bool visible);
};

class LayoutControl;

class BattleManager : public cocos2d::CCNode
{
public:
    virtual void setLayoutControl(LayoutControl *control);             // 0x228
    virtual bool isBattleEnd();                                        // 0x230
    virtual void checkBattleScript(BattleUnit *unit);                  // 0x238
    virtual bool isDropBattleCrystal();                                // 0x240
    virtual bool isDropHeartCrystal();                                 // 0x248
    virtual bool isDropMaterial();                                     // 0x250
    virtual bool isDropZel();                                          // 0x258
    virtual bool isDropKarma();                                        // 0x260
    virtual int getType();                                             // 0x268
    virtual void judgeAppearMimic();                                   // 0x270
    virtual bool isDropPlayer();                                       // 0x278
    virtual bool isDropEnemy();                                        // 0x280
    virtual void setPlayerStatusVisible(PlayerUnit *unit, bool flg);   // 0x288
    virtual void resetEnemyStatus();                                   // 0x290
    virtual void updateEnemyStatus();                                  // 0x298

    PlayerParty *getPlayerParty();
    BattleParty *getEnemyParty();
};

class MissionBattleManager : public BattleManager
{
public:
    void changeFlickNaviLayer(int layerId);
    void onFlickNavi(PlayerUnit *unit);
    void setUIVisible(bool visible);
    void setItemUseEnable(bool enable);
    void updateItemArea();
};

class BattleTreasure
{
public:
    void setTouchAnime();
    void openTreasureBox();
};

class BattleTreasureList
{
public:
    static BattleTreasureList *shared();
    int getCount();
    BattleTreasure *getObject(int index);
};

class BattleItem : public cocos2d::CCObject
{
public:
    void setTargetParty(BattleParty *party);
    void init(int type, cocos2d::CCRect rect);
};

class BattleItemCrystal : public BattleItem
{
public:
    BattleItemCrystal();

private:
    char m_pad[0x208 - sizeof(BattleItem)];
};

class BattleItemList
{
public:
    static BattleItemList *shared();
    void addObject(BattleItem *item);
    void getAll();
};

class SoundPlayer
{
public:
    static SoundPlayer *shared();
    void playLocalSe(std::string name);
};

class ScriptEngine
{
public:
    static ScriptEngine *shared();
    int getImgLayerID();
    void setExplicitSkipButton(bool flg);
};

class UserState
{
public:
    static UserState *shared();
    void setItemOrder(int order);
};

class UserInfo
{
public:
    static UserInfo *shared();
    std::string getTutoEventID();
};

class GameUtils
{
public:
    static void playEffectWithGroupID(int layerId, std::string groupID, cocos2d::CCRect rect, int zOrder, int tag);
};

class GameScene
{
public:
    virtual ~GameScene();
    void playOkSe();
    void pushSceneWithSceneID(int sceneID);

protected:
    char m_pad8[0x340 - 8];
};

class MissionScene : public GameScene
{
public:
    void setPartyAppear(BattleParty *party);
    virtual void scriptEvent(const std::string &event, const std::string &param);

private:
    MissionBattleManager *m_battleManager; // 0x340
    char m_pad348[0x36c - 0x348];
    int m_battleState;                     // 0x36c
    char m_pad370[0x388 - 0x370];
    int m_waitFrame;                       // 0x388
    char m_pad38c[0x3d8 - 0x38c];
    int m_tutoDropCount;                   // 0x3d8
    std::string m_scriptEvent;             // 0x3e0
    std::string m_scriptParam;             // 0x3f8
    int m_tutoDropFrame;                   // 0x410
    bool m_isTutoDrop;                     // 0x414
    char m_pad418[0x440 - 0x418];
    BattleUnit *m_targetUnit;              // 0x440
    char m_pad448[0x474 - 0x448];
    bool m_isTouchNavi;                    // 0x474
};

void MissionScene::setPartyAppear(BattleParty *party)
{
    for (int i = 0; i < party->getCount(); i++)
        party->getBattleUnit(i)->getAnime()->setIsVisible(true);

    for (int i = 0; i < party->getCount(); i++) {
        BattleUnit *unit = party->getBattleUnit(i);
        cocos2d::CCSize size = unit->getAnimeSize();
        cocos2d::CCRect rect(unit->getDefaultX() - size.width / 2, unit->getDefaultY() - size.height, size.width, size.height);
        std::string effectID = CommonUtils::IntToString(610);
        GameUtils::playEffectWithGroupID(2, effectID, rect, 0, 2000);
        cocos2d::CCAction *action = cocos2d::CCSequence::create(cocos2d::CCFadeIn::create(0.5f), NULL);
        unit->getAnime()->runEdgeAction(action);
    }
}

void MissionScene::scriptEvent(const std::string &event, const std::string &param)
{
    PlayerParty *playerParty = m_battleManager->getPlayerParty();
    BattleParty *enemyParty = m_battleManager->getEnemyParty();

    if (event == "tuto1_enemy_appear")
        setPartyAppear(m_battleManager->getEnemyParty());
    if (event == "tuto1_player_appear")
        setPartyAppear(m_battleManager->getPlayerParty());
    if (event == "tuto1_bat1_focus") {
        playerParty->setFocusTarget(enemyParty->getBattleUnit(0));
        m_battleManager->updateEnemyStatus();
    }
    if (event == "set_focus") {
        playerParty->setFocusTarget(enemyParty->getBattleUnit(0));
        m_battleManager->updateEnemyStatus();
    }
    if (event == "tuto1_bat2_target") {
        playerParty->lockOn(enemyParty->getBattleUnit(1));
        m_battleManager->updateEnemyStatus();
    }
    if (event == "tuto1_bat2_treasure") {
        SoundPlayer::shared()->playLocalSe("bf244_se_treasure_open.mp3");
        if (BattleTreasureList::shared()->getCount() != 0) {
            BattleTreasure *treasure = BattleTreasureList::shared()->getObject(0);
            if (treasure != NULL) {
                treasure->setTouchAnime();
                treasure->openTreasureBox();
            }
        }
        m_battleState = 13;
        m_waitFrame = 90;
    }
    if (event == "tuto6_bat1_target") {
        playerParty->lockOn(enemyParty->getBattleUnit(0));
        m_battleManager->updateEnemyStatus();
    }
    if (event == "tuto6_bat2_drop_crystal") {
        for (int i = 0; i < 15; i++) {
            BattleItemCrystal *item = new BattleItemCrystal();
            item->setTargetParty(m_battleManager->getPlayerParty());
            cocos2d::CCRect rect(134.0f, 130.0f, 32.0f, 32.0f);
            item->init(2, rect);
            BattleItemList::shared()->addObject(item);
        }
    }
    if (event == "tuto6_bat2_get_crystal")
        BattleItemList::shared()->getAll();
    if (event == "tuto6_bat2_on_flick_navi") {
        PlayerUnit *unit = (PlayerUnit *)m_battleManager->getPlayerParty()->getBattleUnitWithPosition(2);
        m_battleManager->changeFlickNaviLayer(ScriptEngine::shared()->getImgLayerID() + 1);
        m_battleManager->onFlickNavi(unit);
    }
    if (event == "tuto6_bat2_brave_burst") {
        ((PlayerUnit *)m_battleManager->getPlayerParty()->getBattleUnitWithPosition(2))->touch(1);
        m_battleManager->changeFlickNaviLayer(9);
        m_battleState = 5;
    }
    if (event == "battle_ui_on") {
        m_battleManager->setUIVisible(true);
        ScriptEngine::shared()->setExplicitSkipButton(false);
    }
    if (event == "battle_ui_off")
        m_battleManager->setUIVisible(false);
    if (event == "battle_party_off") {
        BattleParty *party = m_battleManager->getPlayerParty();
        for (int i = 0; i < party->getCount(); i++)
            party->getBattleUnit(i)->getAnime()->setIsVisible(false);
        party = m_battleManager->getEnemyParty();
        for (int i = 0; i < party->getCount(); i++)
            party->getBattleUnit(i)->getAnime()->setIsVisible(false);
    }
    if (event == "battle_party_on") {
        BattleParty *party = m_battleManager->getPlayerParty();
        for (int i = 0; i < party->getCount(); i++)
            party->getBattleUnit(i)->getAnime()->setIsVisible(true);
        party = m_battleManager->getEnemyParty();
        for (int i = 0; i < party->getCount(); i++)
            party->getBattleUnit(i)->getAnime()->setIsVisible(true);
    }
    if (event == "return_battle")
        m_battleState = 5;
    if (event == "next_battle")
        m_battleState = 26;
    if (event == "unit_middle_atk") {
        BattleUnit *unit = playerParty->getBattleUnitWithPosition(2);
        playerParty->touchPlayer(unit, 0);
        m_targetUnit = unit;
        m_battleState = 5;
    }
    if (event == "unit_top_atk") {
        BattleUnit *unit = playerParty->getBattleUnitWithPosition(0);
        playerParty->touchPlayer(unit, 0);
        m_targetUnit = unit;
        m_battleState = 5;
    }
    if (event == "unit_bottom_atk") {
        BattleUnit *unit = playerParty->getBattleUnitWithPosition(1);
        playerParty->touchPlayer(unit, 0);
        m_targetUnit = unit;
        m_battleState = 5;
    }
    if (event == "change_item_scene") {
        playOkSe();
        UserState::shared()->setItemOrder(0);
        pushSceneWithSceneID(234);
    }
    if (event == "remove_target")
        m_battleManager->getPlayerParty()->lockOff();
    if (event == "disp_touch_navi") {
        m_battleManager->getPlayerParty()->setTouchNaviVisible(true);
        m_isTouchNavi = true;
    }
    if (event == "not_item")
        m_battleManager->setItemUseEnable(false);
    if (event == "enable_item") {
        m_battleManager->setItemUseEnable(true);
        m_battleManager->updateItemArea();
    }

    m_scriptEvent = event;
    m_scriptParam = param;

    std::string tutoEventID = UserInfo::shared()->getTutoEventID();
    if (tutoEventID == "tuto_drop_heart" || tutoEventID == "tuto_drop_battle_crystal")
        m_isTutoDrop = false;
    m_tutoDropCount = 0;
    m_tutoDropFrame = 0;
}
