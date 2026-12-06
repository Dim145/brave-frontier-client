#include <string>
#include <vector>

#include "cocos2d.h"

class CommonUtils
{
public:
    static int StrToInt(const std::string &str);
    static std::vector<std::string> parseList(const std::string &str, const std::string &delim);
};

class SaveData
{
public:
    static SaveData *shared();
    std::string decodeCASuspendData(std::string data);
};

// Vtable: that of CCNode, then the virtuals of BattleUnit (vtable.sh 10BattleUnit).
class BattleUnit : public cocos2d::CCNode
{
public:
    virtual void stopAction();              // 0x228
    virtual void reStartAction();           // 0x230
    virtual float getSortY();               // 0x238
    virtual void setZorder(int zOrder);     // 0x240
    virtual bool isEndAction();             // 0x248
    virtual bool isTargetSelect();          // 0x250
    virtual void initBattle();              // 0x258
    virtual void startBuffSet();            // 0x260
    virtual void exitBattle();              // 0x268
    virtual void decHp(int type, long long damage); // 0x270
    virtual void restartMission();          // 0x278

    void setHp(long long hp);
    void setNowSkillGage(int gage);
    void setNowExtraSkillGage(int gage);
    void setInsensitiveFlg(bool flg);
    void loadAiFlgs(std::string data);
    void loadAiExecute(std::string data);
    void loadAiEtc(std::string data);
    void loadPassiveLimitSuspendData(std::string data);
    void clearBadStateList();
    void loadBadState(int type, int turn);
    void clearBuffList();
    void loadBuff(int type, int value, int turn, std::string skillID, int buffType, bool isLeader);
};

class ChallengeArenaPlayerUnit : public BattleUnit
{
public:
    void setExtraPassiveHp(int hp);
};

class ChallengeArenaRivalUnit : public BattleUnit
{
public:
    void setExtraPassiveHp(long long hp);
};

class BattleParty : public cocos2d::CCObject
{
};

class PlayerParty : public BattleParty
{
};

class ChallengeArenaPlayerParty : public PlayerParty
{
public:
    ChallengeArenaPlayerUnit *getChallengeArenaPlayerUnit(std::string userUnitID);
};

class ChallengeArenaRivalParty : public BattleParty
{
public:
    ChallengeArenaRivalUnit *getChallengeArenaRivalUnit(std::string userUnitID);
};

class BattleManager : public cocos2d::CCNode
{
public:
    PlayerParty *getPlayerParty();
    BattleParty *getEnemyParty();
    void setNowTurn(int turn);
};

class ChallengeArenaBattleManager : public BattleManager
{
public:
    void setBattleTimer(int timer);
    void updateBattleTimer();
};

class GameScene
{
public:
    virtual ~GameScene();

protected:
    char m_pad8[0x338 - 8];
};

class ChallengeArenaBattleScene : public GameScene
{
public:
    void loadSaveData();
    void loadSuspendBadStateData(BattleUnit *unit, std::string data);
    void loadSuspendBuffData(BattleUnit *unit, std::string data);

private:
    ChallengeArenaBattleManager *m_battleManager; // 0x338
    char m_pad340[0x368 - 0x340];
    std::string m_suspendData;                    // 0x368
};

void ChallengeArenaBattleScene::loadSaveData()
{
    std::string data = SaveData::shared()->decodeCASuspendData(m_suspendData);
    std::vector<std::string> dataList = CommonUtils::parseList(data, "@");
    int battleTimer = CommonUtils::StrToInt(dataList[0]);
    m_battleManager->setBattleTimer(battleTimer);
    m_battleManager->updateBattleTimer();
    int nowTurn = CommonUtils::StrToInt(dataList[1]);
    m_battleManager->setNowTurn(nowTurn);

    std::vector<std::string> playerList = CommonUtils::parseList(dataList[2], "&");
    for (int i = 0; i < playerList.size(); i++) {
        std::vector<std::string> params = CommonUtils::parseList(playerList[i], "#");
        std::string userUnitID = params[0];
        ChallengeArenaPlayerUnit *unit =
            ((ChallengeArenaPlayerParty *)m_battleManager->getPlayerParty())->getChallengeArenaPlayerUnit(userUnitID);
        if (unit != NULL) {
            unit->setHp(CommonUtils::StrToInt(params[1]));
            unit->setExtraPassiveHp(CommonUtils::StrToInt(params[2]));
            unit->setNowSkillGage(CommonUtils::StrToInt(params[3]));
            loadSuspendBadStateData(unit, params[4]);
            loadSuspendBuffData(unit, params[5]);
            int index = 6;
            if (index < params.size())
                unit->setNowExtraSkillGage(CommonUtils::StrToInt(params[index++]));
            if (index < params.size())
                unit->loadAiEtc(params[index++]);
            if (index < params.size())
                unit->loadPassiveLimitSuspendData(params[index++]);
            unit->restartMission();
        }
    }

    std::vector<std::string> rivalList = CommonUtils::parseList(dataList[3], "&");
    for (int i = 0; i < rivalList.size(); i++) {
        std::vector<std::string> params = CommonUtils::parseList(rivalList[i], "#");
        ChallengeArenaRivalParty *party = (ChallengeArenaRivalParty *)m_battleManager->getEnemyParty();
        std::string userUnitID = params[0];
        ChallengeArenaRivalUnit *unit = party->getChallengeArenaRivalUnit(userUnitID);
        unit->setHp(CommonUtils::StrToInt(params[1]));
        unit->setExtraPassiveHp(CommonUtils::StrToInt(params[2]));
        loadSuspendBadStateData(unit, params[3]);
        loadSuspendBuffData(unit, params[4]);
        int index = 5;
        if (index < params.size())
            unit->setInsensitiveFlg(CommonUtils::StrToInt(params[index++]) != 0);
        if (index < params.size())
            unit->loadAiFlgs(params[index++]);
        if (index < params.size())
            unit->loadAiExecute(params[index++]);
        if (index < params.size())
            unit->loadAiEtc(params[index++]);
        if (index < params.size())
            unit->loadPassiveLimitSuspendData(params[index++]);
        if (index < params.size())
            unit->setNowSkillGage(CommonUtils::StrToInt(params[index++]));
        if (index < params.size())
            unit->setNowExtraSkillGage(CommonUtils::StrToInt(params[index++]));
        unit->restartMission();
    }
}

void ChallengeArenaBattleScene::loadSuspendBadStateData(BattleUnit *unit, std::string data)
{
    unit->clearBadStateList();
    if (data.find("%") != std::string::npos) {
        std::vector<std::string> list = CommonUtils::parseList(data, "$");
        for (int i = 0; i < list.size(); i++) {
            std::string item = list[i];
            std::vector<std::string> params = CommonUtils::parseList(item, "%");
            int type = CommonUtils::StrToInt(params[0]);
            int turn = CommonUtils::StrToInt(params[1]);
            int value = CommonUtils::StrToInt(params[2]);
            unit->loadBadState(type, turn);
        }
    }
}

void ChallengeArenaBattleScene::loadSuspendBuffData(BattleUnit *unit, std::string data)
{
    unit->clearBuffList();
    if (data.find("%") != std::string::npos) {
        std::vector<std::string> list = CommonUtils::parseList(data, "$");
        for (int i = 0; i < list.size(); i++) {
            std::string item = list[i];
            std::vector<std::string> params = CommonUtils::parseList(item, "%");
            int type = CommonUtils::StrToInt(params[0]);
            int value = CommonUtils::StrToInt(params[1]);
            int turn = CommonUtils::StrToInt(params[2]);
            std::string skillID = params[3];
            int buffType = CommonUtils::StrToInt(params[4]);
            bool isLeader = false;
            if (params.size() >= 6)
                isLeader = CommonUtils::StrToInt(params[5]) != 0;
            unit->loadBuff(type, value, turn, skillID, buffType, isLeader);
        }
    }
}
