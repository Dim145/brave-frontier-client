// MonsterUnit: functions in the order of the library
#include "MonsterUnit.hpp"
#include "BattleGroupMst.hpp"
#include "BattleGroupMstList.hpp"
#include "BattleLog.hpp"
#include "BattleManager.hpp"
#include "BattleMonsterGroupPartsMst.hpp"
#include "BattleMonsterGroupPartsMstList.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitStatusCheck.hpp"
#include "BossMonsterInfo.hpp"
#include "CommonUtils.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeCgg.hpp"
#include "EdgeAnimeCgs.hpp"
#include "EdgeAnimeList.hpp"
#include "EnemyUnit.hpp"
#include "FGPlusNum.hpp"
#include "FrontierGateNum.hpp"
#include "GameUtils.hpp"
#include "GuardianCastedToMonsterMstList.hpp"
#include "GuildGuardianPartMst.hpp"
#include "GuildGuardianPartMstList.hpp"
#include "GuildRaidInfo.hpp"
#include "GuildRaidRoomGuardianPart.hpp"
#include "GuildRaidRoomGuardianPartList.hpp"
#include "MonsterMst.hpp"
#include "MonsterMstList.hpp"
#include "MonsterParty.hpp"
#include "RaidBossMst.hpp"
#include "RaidBossPartsMst.hpp"
#include "RaidBossPartsMstList.hpp"
#include "RaidInfo.hpp"
#include "RaidUtils.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UserState.hpp"
#include <cstring>
#include <string.h>
using namespace cocos2d;

MonsterUnit::MonsterUnit()
{
    m_be8 = false;
    m_bf0 = "";
    m_be0 = nullptr;
    m_bc8 = "";
    m_c08 = 0;
    m_c0c = false;
    m_c10 = -1;
    m_c14 = false;
}
MonsterUnit::~MonsterUnit()
{
}
std::string MonsterUnit::getMonsterID() { return m_bc8; }
void MonsterUnit::setMonsterID(std::string a0) { m_bc8 = a0; }
void MonsterUnit::initialize()
{
    initialize(true, std::string());
}
void MonsterUnit::initialize(bool enable)
{
    initialize(enable, std::string());
}
void MonsterUnit::initialize(bool flag, std::string anmName)
{
    if (BattleState::shared()->isPlayGuildRaidMission() && BattleState::shared()->isGuildRaidBossBattle())
        m_be0 = (MonsterMst*)GuardianCastedToMonsterMstList::shared()->getObject(m_bc8);
    else
        m_be0 = (MonsterMst*)MonsterMstList::shared()->getObject(m_bc8);

    if (BattleState::shared()->isPlayGuildRaidMission())
        GuildRaidInfo::shared()->addMonsterList(m_be0->getMonsterID());

    if (m_be0->getBadStateResists().empty()) {
        UnitMst* unitMst = UnitMstList::shared()->getObject(m_be0->getUnitID());
        if (unitMst)
            setBadStateResists(unitMst->getBadStateResists());
    } else {
        setBadStateResists(m_be0->getBadStateResists());
    }

    if (m_be0->getHpDispPos().empty()) {
        UnitMst* unitMst = UnitMstList::shared()->getObject(m_be0->getUnitID());
        if (unitMst)
            setStateIconPoint(unitMst->getHpDispPos());
    } else {
        setStateIconPoint(m_be0->getHpDispPos());
    }

    removeSkillList();

    if (m_be0->getMonsterSkillID().empty() || m_be0->getMonsterSkillID() == "0") {
        UnitMst* unitMst = UnitMstList::shared()->getObject(m_be0->getUnitID());
        if (unitMst)
            setUnitSkill(unitMst, unitMst->getSkillID(), m_be0->getSkillLevel());
    }

    if (BattleState::shared()->isPlayGuildRaidMission() && BattleState::shared()->isGuildRaidBossBattle())
        setGuildGuardianUnitSkill(m_be0);
    else
        setUnitSkill(m_be0);

    setDebuffResist(m_be0->getDebuffResist());
    setDamageResist(m_be0->getDamageResist());

    std::string sam = GameUtils::getMonsterAnmSAM(m_bc8);
    if (!sam.empty() && CommonUtils::existsLocalFile(sam)) {
        if (m_188)
            m_188->setIsEnable(false);
        m_188 = new EdgeAnime();
        std::string path = CommonUtils::getLocalPath(sam);
        m_188->initSam(2, path, 2);
    } else {
        CCTexture2D* tex;
        if (anmName != "") {
            tex = CommonUtils::getTextureForLocal(GameUtils::getMonsterAnmImage(anmName));
            if (!tex)
                tex = CommonUtils::getTextureForLocal(GameUtils::getMonsterAnmImage(m_bc8));
        } else {
            tex = CommonUtils::getTextureForLocal(GameUtils::getMonsterAnmImage(m_bc8));
        }
        EdgeAnimeCgg* cgg;
        if (anmName != "") {
            cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath(GameUtils::getMonsterCgg(anmName)));
            if (!cgg)
                cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath(GameUtils::getMonsterCgg(m_bc8)));
        } else {
            cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath(GameUtils::getMonsterCgg(m_bc8)));
        }
        if (m_188)
            m_188->setIsEnable(false);
        m_188 = new EdgeAnime();
        m_188->init(2, tex, cgg, true);
    }
    m_188->setIsFlipX(true);

    std::string name = "monster_anime id=";
    name += m_bc8;
    m_188->setName(name);
    m_188->setScale(UserState::shared()->getUnitScale());
    m_188->setZorder(1000);
    m_188->setOpacity(255);
    addCgs(1, 0);
    addCgs(2, getActionMoveType() == 2);
    addCgs(3, 1);
    addCgs(4, 1);
    m_188->setActiveCgs(1);
    setPosition(m_1a0, m_1a4);
    EdgeAnimeList::shared()->addAnime(m_188);

    float hpRate = 1.0f;
    float atkRate = 1.0f;
    float defRate = 1.0f;
    if (BattleState::shared()->isFrontierGate()) {
        hpRate = FrontierGateNum::shared()->getPowerUpRateHp();
        atkRate = FrontierGateNum::shared()->getPowerUpRateAtk();
        defRate = FrontierGateNum::shared()->getPowerUpRateDef();
    } else if (BattleState::shared()->isFGPlus()) {
        hpRate = FGPlusNum::shared()->getPowerUpRateHP();
        atkRate = FGPlusNum::shared()->getPowerUpRateATK();
        defRate = FGPlusNum::shared()->getPowerUpRateDEF();
    }
    setBaseHp(m_be0->getHp() * (double)hpRate);
    setBaseAtk(m_be0->getAtk() * (double)atkRate);
    setBaseDef(m_be0->getDef() * (double)defRate);
    setBaseHeal(0);

    if (flag) {
        if (BattleState::shared()->isPlayGuildRaidMission() && BattleState::shared()->isGuildRaidBossBattle())
            setHp(m_be0->getCurrentHp());
        else
            setHp(getMaxHp());
        setInsensitiveFlg(false);
        clearBadStateList();
        clearBuffList();
    }

    m_238 = 0;
    m_240 = 0;
    m_3a8 = getDefaultTargetTouchRect();

    if (BattleState::shared()->isPlayRaidMission()) {
        if (BattleState::shared()->isRaidBossBattle()) {
            std::string encId = RaidInfo::shared()->getBossEncID();
            RaidBossMst* bossMst = (RaidBossMst*)RaidUtils::getRaidBossMst(encId);
            std::string bossId = bossMst->getBossID();
            BossMonsterInfo::shared()->addChildMonster(this);
            m_360 = encId;
            m_378 = m_bc8;
            RaidBossPartsMst* part = (RaidBossPartsMst*)RaidBossPartsMstList::shared()->getObject(bossId, m_bc8);
            if (part) {
                std::string imgCgg = part->getImgCgg();
                std::string imgCgs = part->getImgCgs();
                m_398 = 0;
                if (imgCgg.find(".sam") != std::string::npos && imgCgs.find(".sam") != std::string::npos) {
                    m_398 = new EdgeAnime();
                    std::string path = CommonUtils::getLocalPath(imgCgg);
                    m_398->initSam(2, path, 2);
                    m_398->setIsFlipX(true);
                    m_398->setPosition(m_1a0, m_1a4);
                    m_398->setScale(UserState::shared()->getUnitScale());
                    m_398->setZorder(1000);
                    m_398->setOpacity(255);
                    m_398->setIsVisible(false);
                    EdgeAnimeList::shared()->addAnime(m_398);
                    addCgs(1, 0);
                } else {
                    CCTexture2D* tex = CommonUtils::getTextureForLocal(part->getImgAnime());
                    EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath(part->getImgCgg()));
                    EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getLocalPath(part->getImgCgs()));
                    m_398 = new EdgeAnime();
                    m_398->setIsFlipX(true);
                    m_398->init(2, tex, cgg, cgs, true);
                    m_398->setPosition(m_1a0, m_1a4);
                    m_398->setScale(UserState::shared()->getUnitScale());
                    m_398->setZorder(1000);
                    m_398->setOpacity(255);
                    m_398->setIsVisible(false);
                    EdgeAnimeList::shared()->addAnime(m_398);
                }
                m_390 = false;
                m_391 = false;
                if (part->getMainBodyFlg())
                    m_391 = true;
                else
                    m_390 = true;

                {
                    std::string targetArea = part->getTargetArea();
                    if (!targetArea.empty()) {
                        std::vector<std::string> list = CommonUtils::parseList(targetArea, ",");
                        int offX = (float)CommonUtils::StrToInt(list[0]);
                        int offY = (float)CommonUtils::StrToInt(list[1]);
                        int width = (float)CommonUtils::StrToInt(list[2]);
                        int height = (float)CommonUtils::StrToInt(list[3]);
                        CCSize size = getAnime()->getSize(1);
                        float x = getDefaultX() + size.width * -0.5f + offX;
                        float y = getDefaultY() - size.height + offY;
                        m_3a8 = CCRect(x, y, width, height);
                    }
                }
                if (m_391) {
                    float x = m_3a8.origin.x + m_3a8.size.width * 0.5f;
                    float y = m_3a8.origin.y - 16.0f;
                    SuperAnimEx* anime = (SuperAnimEx*)SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("TouchFinger.sam"), x, y, 0, 30);
                    anime->setVisible(false);
                    setTouchNaviAnime(anime);
                }
            }
        }
    } else if (BattleState::shared()->isPlayGuildRaidMission()) {
        if (BattleState::shared()->isGuildRaidBossBattle()) {
            std::string id = m_bc8.substr(m_bc8.find("G") + 1);
            GuildRaidRoomGuardianPart* roomPart = (GuildRaidRoomGuardianPart*)GuildRaidRoomGuardianPartList::shared()->getObject(CommonUtils::StrToInt(id));
            GuildGuardianPartMst* part = GuildGuardianPartMstList::shared()->getObject(roomPart->getGuardPartID());
            std::string bossId = GuildRaidInfo::shared()->getBossEncID();
            std::string groupId = CommonUtils::IntToString(part->getGuardGroupID());
            BossMonsterInfo::shared()->addChildMonster(this);
            m_360 = bossId;
            m_378 = m_bc8;
            if (part) {
                std::string imgCgg = part->getImgCgg();
                std::string imgCgs = part->getImgCgs();
                m_398 = 0;
                if (imgCgg.find(".sam") != std::string::npos && imgCgs.find(".sam") != std::string::npos) {
                    m_398 = new EdgeAnime();
                    std::string path = CommonUtils::getLocalPath(imgCgg);
                    m_398->initSam(2, path, 2);
                    m_398->setIsFlipX(true);
                    m_398->setPosition(m_1a0, m_1a4);
                    m_398->setScale(UserState::shared()->getUnitScale());
                    m_398->setZorder(1000);
                    m_398->setOpacity(255);
                    m_398->setIsVisible(false);
                    EdgeAnimeList::shared()->addAnime(m_398);
                    addCgs(1, 0);
                } else {
                    CCTexture2D* tex = CommonUtils::getTextureForLocal(part->getImgAnime());
                    EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath(part->getImgCgg()));
                    EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getLocalPath(part->getImgCgs()));
                    m_398 = new EdgeAnime();
                    m_398->setIsFlipX(true);
                    m_398->init(2, tex, cgg, cgs, true);
                    m_398->setPosition(m_1a0, m_1a4);
                    m_398->setScale(UserState::shared()->getUnitScale());
                    m_398->setZorder(1000);
                    m_398->setOpacity(255);
                    m_398->setIsVisible(false);
                    EdgeAnimeList::shared()->addAnime(m_398);
                }
                m_390 = false;
                m_391 = false;
                if (part->getMainBodyFlg())
                    m_391 = true;
                else
                    m_390 = true;

                {
                    std::string targetArea = part->getTargetArea();
                    if (!targetArea.empty()) {
                        std::vector<std::string> list = CommonUtils::parseList(targetArea, ",");
                        int offX = (float)CommonUtils::StrToInt(list[0]);
                        int offY = (float)CommonUtils::StrToInt(list[1]);
                        int width = (float)CommonUtils::StrToInt(list[2]);
                        int height = (float)CommonUtils::StrToInt(list[3]);
                        CCSize size = getAnime()->getSize(1);
                        float x = getDefaultX() + size.width * -0.5f + offX;
                        float y = getDefaultY() - size.height + offY;
                        m_3a8 = CCRect(x, y, width, height);
                    }
                }
                if (m_391) {
                    float x = m_3a8.origin.x + m_3a8.size.width * 0.5f;
                    float y = m_3a8.origin.y - 16.0f;
                    SuperAnimEx* anime = (SuperAnimEx*)SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("TouchFinger.sam"), x, y, 0, 30);
                    anime->setVisible(false);
                    setTouchNaviAnime(anime);
                }
            }
        }
    } else {
        setPartsEnemy();
    }
}
void MonsterUnit::setPartsEnemy()
{
    BattleGroupMst* group = BattleGroupMstList::shared()->getObjectWithMissionID(UserState::shared()->getLastMissionID(), BattleState::shared()->getBattleOrder());
    if (!group) {
        return;
    }
    BattleMonsterGroupPartsMst* parts = static_cast<BattleMonsterGroupPartsMst*>(BattleMonsterGroupPartsMstList::shared()->getObjectID(group->getBattleMonsterGroupID(), m_bc8));
    if (!parts) {
        return;
    }
    BossMonsterInfo::shared()->addChildMonster(this);
    cocos2d::CCTexture2D* tex = (cocos2d::CCTexture2D*)CommonUtils::getTextureForLocal(parts->getImgAnime());
    EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath(parts->getImgCgg()));
    EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getLocalPath(parts->getImgCgs()));
    m_398 = new EdgeAnime();
    m_398->setIsFlipX(true);
    m_398->init(2, tex, cgg, cgs, true);
    m_398->setPosition(m_1a0, m_1a4);
    m_398->setScale(UserState::shared()->getUnitScale());
    m_398->setZorder(1000);
    m_398->setOpacity(255);
    m_398->setIsVisible(false);
    EdgeAnimeList::shared()->addAnime(m_398);
    m_392 = false;
    m_393 = true;
    if (parts->getMainBodyFlg()) {
        m_392 = true;
        m_393 = false;
    }
    {
        std::string area = parts->getTargetArea();
        if (area.size() != 0) {
            std::vector<std::string> list = CommonUtils::parseList(area, ",");
            int a = CommonUtils::StrToInt(list[0]);
            int b = CommonUtils::StrToInt(list[1]);
            int c = CommonUtils::StrToInt(list[2]);
            int d = CommonUtils::StrToInt(list[3]);
            cocos2d::CCSize sz = getAnime()->getSize(1);
            float x = getDefaultX() + sz.width * -0.5f + a;
            float y = getDefaultY() - sz.height + b;
            cocos2d::CCRect rect(x, y, c, d);
            *reinterpret_cast<cocos2d::CCRect*>(&m_3a8) = rect;
        }
    }
    if (m_392) {
        float px = m_3a8.origin.x + m_3a8.size.width * 0.5f;
        float py = m_3a8.origin.y - 16.0f;
        SuperAnimEx* ta = static_cast<SuperAnimEx*>(SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("TouchFinger.sam"), px, py, 0, 30));
        ta->setVisible(false);
        setTouchNaviAnime(ta);
    }
}
void MonsterUnit::restartMission()
{
    BattleUnit::restartMission();
    m_188->stopEdgeActions();
    m_188->setOpacity(255);
    m_be8 = true;
    setPosition(m_1a8, m_1ac);
    setFieldHpBarVisible(true);
    changeAnime(1);
}
void MonsterUnit::endMoveBattlePosition()
{
    float x = m_1a8;
    float y = m_1ac;
    m_be8 = true;
    setPosition(x, y);
    setFieldHpBarVisible(true);
    changeAnime(1);
}
void MonsterUnit::moveBattlePosition() {
    cocos2d::CCPoint p = CommonUtils::convertPosition(cocos2d::CCPoint(m_1a8, m_1ac));
    cocos2d::CCCallFunc* cb = cocos2d::CCCallFunc::create(reinterpret_cast<cocos2d::CCObject*>(this), (void (cocos2d::CCObject::*)())&MonsterUnit::endMoveBattlePosition);
    int r = getActionMoveType();
    if (BattleUnit::isMimic()) {
        m_be8 = true;
        BattleUnit::setPosition(m_1a8, m_1ac);
        BattleUnit::setFieldHpBarVisible(true);
        BattleUnit::changeAnime(1);
    } else if (r == 1) {
        BattleUnit::changeAnime(2);
        float w = BattleUnit::getAnimeWidth();
        BattleUnit::setPosition(-(w + 8.0f), m_1ac);
        int n = getMoveSpeed();
        cocos2d::CCMoveTo* mv = cocos2d::CCMoveTo::create((double)n * 0.1 + 0.5, p);
        cocos2d::CCAction* sq = cocos2d::CCSequence::create(mv, cb, nullptr);
        m_188->runEdgeAction(sq);
    } else {
        m_188->setOpacity(0);
        cocos2d::CCFadeIn* fi = cocos2d::CCFadeIn::create(1.0f);
        cocos2d::CCAction* sq = cocos2d::CCSequence::create(fi, cb, nullptr);
        m_188->runEdgeAction(sq);
    }
}
bool MonsterUnit::isMoveBattlePosition() { return m_be8; }
void MonsterUnit::addCgs(int a, int b)
{
    if (m_188->m_168)
    {
        m_188->addCgs(a, b, -1);
        return;
    }
    std::string path = GameUtils::getMonsterCgs(m_be0->getMonsterID(), a);
    EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getLocalPath(path));
    m_188->addCgs(a, cgs, b);
}
void MonsterUnit::addBreakCgs() {  }
int MonsterUnit::getActionMoveType() {
    int r = m_be0->getActionMoveType();
    if (m_1bc == 1) {
        r = m_be0->getSkillMoveType();
    }
    if (r != 0) return r;
    UnitMst* u = UnitMstList::shared()->getObject(m_be0->getUnitID());
    if (u) return u->getAttackMoveType();
    return 0;
}
int MonsterUnit::getBackMoveType()
{
    int t = m_be0->getBackMoveType();
    if (t)
        return t;
    UnitMst* unit = UnitMstList::shared()->getObject(m_be0->getUnitID());
    if (unit)
        return unit->getBackMoveType();
    return 0;
}
int MonsterUnit::getMoveSpeed()
{
    int t = m_be0->getMoveSpeed();
    if (t)
        return t;
    UnitMst* unit = UnitMstList::shared()->getObject(m_be0->getUnitID());
    if (unit)
        return unit->getMoveSpeed();
    return 0;
}
std::string MonsterUnit::getDamageFrame()
{
    std::string f = m_be0->getDamageFrame();
    if (f.empty())
    {
        UnitMst* unit = UnitMstList::shared()->getObject(m_be0->getUnitID());
        if (unit)
            f = unit->getDamageFrame();
    }
    return f;
}
std::string MonsterUnit::getEffectFrame()
{
    std::string f = m_be0->getEffectFrame();
    if (f.empty())
    {
        UnitMst* unit = UnitMstList::shared()->getObject(m_be0->getUnitID());
        if (unit)
            f = unit->getEffectFrame();
    }
    return f;
}
std::string MonsterUnit::getSkillCutinImgPos()
{
    std::string ret(nullptr);
    UnitMst* m = UnitMstList::shared()->getObject(m_be0->getUnitID());
    if (m)
        ret = m->getSkillCutinImgPos(getUnitImgType());
    return ret;
}
std::string MonsterUnit::getUnitName() { return m_bf0; }
std::string MonsterUnit::getAiId()
{
    std::string ai = m_be0->getAiID();
    if (ai.empty())
    {
        UnitMst* unit = UnitMstList::shared()->getObject(m_be0->getUnitID());
        if (unit)
            ai = unit->getAiID();
    }
    return ai;
}
int MonsterUnit::getElement()
{
    if (m_3a0 - 1u < 6u) return m_3a0;
    return m_be0->getElement();
}
int MonsterUnit::getSex()
{
    UnitMst* u = UnitMstList::shared()->getObject(m_be0->getUnitID());
    if (!u) return 0;
    return u->getSex();
}
void MonsterUnit::initTurnChild() {
    EnemyUnit::initTurnChild();
    int cnt = m_be0->getMinActCnt();
    int i = m_be0->getMinActCnt();
    while (i < m_be0->getMaxActCnt()) {
        cnt += GameUtils::judgeBattlePercent(m_be0->getActRate());
        ++i;
    }
    m_1d4 = cnt;
}
int MonsterUnit::getDropCheckCnt()
{
    int cnt = m_be0->getDropCheckCnt();
    bool sandbag = BattleState::shared()->isSandbag();
    if (cnt == 0 && !sandbag) {
        UnitMst* mst = UnitMstList::shared()->getObject(m_be0->getUnitID());
        if (mst)
            cnt = mst->getDropCheckCnt();
    }
    return cnt;
}
std::string MonsterUnit::getMstID() { return m_be0->getMonsterID(); }
int MonsterUnit::getEnemyType() { return 1; }
long long MonsterUnit::getMaxHp() { return BattleUnit::getBaseHp(); }
long long MonsterUnit::getAtk() { return BattleUnit::getBaseAtk(); }
long long MonsterUnit::getDef() { return BattleUnit::getBaseDef(); }
long long MonsterUnit::getHeal() { return BattleUnit::getBaseHeal(); }
int MonsterUnit::getUnitTypeID() { return -4294967297; }
std::string MonsterUnit::getUnitID() { return m_be0->getUnitID(); }
cocos2d::CCPoint MonsterUnit::getHpBarPoint() {
    cocos2d::CCPoint o = getHpBarOffset();
    return cocos2d::CCPoint(m_1a0 + o.x, m_1a4 + o.y);
}
cocos2d::CCPoint MonsterUnit::getHpBarOffset() {
    std::string pos = m_be0->getHpDispPos();
    UnitMst* u = UnitMstList::shared()->getObject(m_be0->getUnitID());
    if (u) pos = u->getHpDispPos();
    std::string buf(pos.c_str());
    char* t1 = strtok(const_cast<char*>(buf.c_str()), ",");
    float x = CommonUtils::StrToFloat(t1);
    float y = CommonUtils::StrToFloat(strtok(nullptr, ","));
    return cocos2d::CCPoint(x, y);
}
bool MonsterUnit::isSkillCutin() { return 0; }
void MonsterUnit::setPassiveList() {
    BattleUnit::clearPassiveParam();
    setPassiveList(m_be0->getPassiveProcessID(), m_be0->getPassiveProcessParam());
}
void MonsterUnit::setPassiveList(std::string a, std::string b)
{
    if (a.empty())
        return;
    std::vector<std::string> keys = std::move(CommonUtils::parseList(a, "@ "));
    std::vector<std::string> vals = std::move(CommonUtils::parseList(b, "@ "));
    for (size_t i = 0; vals.size() > i; i++) {
        if (atoi(keys[i].c_str()) == 0x2b01) {
            m_428.clear();
            buffManipParser(vals[i], m_428);
            m_180 = true;
        }
        setPassiveParam(CommonUtils::StrToInt(keys[i]), vals[i], 0, std::string());
    }
}
bool MonsterUnit::isDropHeartCrystal() { return 1; }
bool MonsterUnit::isDropBattleCrystal() { return 1; }
bool MonsterUnit::isSkillFree() { return 1; }
void MonsterUnit::updateHp() {  }
void MonsterUnit::updateHpSubUnit() {  }
void MonsterUnit::setMonsterName(std::string a0) { m_bf0 = a0; }
std::string MonsterUnit::getMonsterName() { return m_bf0; }
MonsterMst* MonsterUnit::getMonsterMst() { return m_be0; }
cocos2d::CCPoint MonsterUnit::getMoveOffset() {
    cocos2d::CCPoint p(0.0f, 0.0f);
    UnitMst* u = UnitMstList::shared()->getObject(m_be0->getUnitID());
    if (u) {
        p = u->getMoveOffsetPoint();
    } else if (m_be0) {
        p = m_be0->getMoveOffsetPoint();
    } else {
        return p;
    }
    p.x = -p.x;
    return p;
}
cocos2d::CCRect MonsterUnit::getEffectDispRect() { return BattleUnit::getTargetTouchRect(); }
void MonsterUnit::setGroupOrder(int a0) { m_c08 = a0; }
int MonsterUnit::getGroupOrder() { return m_c08; }
float MonsterUnit::getSortY()
{
    if (BattleState::shared()->isRaidBossBattle()) {
        RaidBossMst* raidMst = RaidUtils::getRaidBossMst(RaidInfo::shared()->getBossEncID());
        RaidBossPartsMst* parts = (RaidBossPartsMst*)RaidBossPartsMstList::shared()->getObject(raidMst->getBossID(), m_bc8);
        if (parts) return parts->getZOrder();
        return BattleUnit::getSortY();
    }
    if (BattleState::shared()->isGuildRaidBossBattle()) {
        const char* base = m_bc8.data();
        long len = (long)m_bc8.size();
        const char* end = base + len;
        const char* p = end;
        if (len >= 1) {
            const char* q = base;
            long n = len;
            for (;;) {
                q = (const char*)memchr(q, 'G', n);
                if (!q) break;
                if (*q == 'G') { p = q; break; }
                q++;
                n = end - q;
                if (n <= 0) break;
            }
        }
        size_t pos = (p == end) ? 0 : (size_t)(p - base) + 1;
        std::string sub = m_bc8.substr(pos);
        GuildRaidRoomGuardianPartList* partList = GuildRaidRoomGuardianPartList::shared();
        GuildRaidRoomGuardianPart* part = (GuildRaidRoomGuardianPart*)partList->getObject(CommonUtils::StrToInt(sub));
        GuildGuardianPartMstList* mstList = GuildGuardianPartMstList::shared();
        int z = mstList->getObject(part->getGuardPartID())->getZOrder();
        return z;
    }
    if (!isPartsEnemy()) return BattleUnit::getSortY();
    BattleGroupMst* group = BattleGroupMstList::shared()->getObjectWithMissionID(
        UserState::shared()->getLastMissionID(), BattleState::shared()->getBattleOrder());
    if (!group) return BattleUnit::getSortY();
    BattleMonsterGroupPartsMst* mst = (BattleMonsterGroupPartsMst*)BattleMonsterGroupPartsMstList::shared()->getObjectID(
        group->getBattleMonsterGroupID(), m_bc8);
    if (mst) return mst->getZOrder();
    return BattleUnit::getSortY();
}
void MonsterUnit::setNameFlg(bool a0) { m_c0c = a0; }
bool MonsterUnit::getNameFlg() { return m_c0c; }
void MonsterUnit::onDead()
{
    if (m_be0)
    {
        BattleLog::shared()->setKoMonster(m_be0->getMonsterID());
        BattleLog::shared()->setKoElemMonster(m_be0->getElement());
        UnitMst* unit = UnitMstList::shared()->getObject(m_be0->getUnitID());
        if (unit)
            BattleLog::shared()->setKoUnit(unit->getUnitID());
    }
}
void MonsterUnit::setElement(int e)
{
    if (BattleState::shared()->isSandbag()) {
        m_3a0 = e;
        BattleState::shared()->getSandbagBattleManager()->resetEnemyStatus();
    }
}
cocos2d::CCPoint MonsterUnit::getTargetCursorDispOffset()
{
    std::string pos = m_be0->getCursorDispPos();
    if (!pos.empty())
    {
        std::vector<std::string> parts = CommonUtils::parseList(pos, ",");
        float x = CommonUtils::StrToInt(parts[0]);
        float y = CommonUtils::StrToInt(parts[1]);
        return cocos2d::CCPoint(x, y);
    }
    return cocos2d::CCPoint(0.0f, 0.0f);
}
int MonsterUnit::getMonsterIndex() { return m_c10; }
void MonsterUnit::setMonsterIndex(int a0) { m_c10 = a0; }
bool MonsterUnit::getReinforcementFlg() { return m_c14; }
void MonsterUnit::setReinforcementFlg(bool a0) { m_c14 = a0; }
void MonsterUnit::multiBreakInitialize(std::string a0) {  }
void MonsterUnit::setBreakCgsAnim(bool a0) { BattleUnit::changeAnime(5); }
void MonsterUnit::monsterBreakVibeEffect(bool a0, float a1, float a2, int a3) {  }
void MonsterUnit::setBreakEndAnim() { BattleUnit::changeAnime(1); }
bool MonsterUnit::isBreakDrawSetFlg() { return 0; }
void MonsterUnit::setBreakDrawSetFlg(bool a0) {  }
void MonsterUnit::multiBreakGageSet() {  }
void MonsterUnit::multiBreakGageVisible() {  }
void MonsterUnit::multiBreakGageUpdate() {  }
