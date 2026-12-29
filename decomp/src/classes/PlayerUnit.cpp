// PlayerUnit: functions in the order of the library
#include "PlayerUnit.hpp"
#include "ArenaBattleLog.hpp"
#include "ArenaUnit.hpp"
#include "BattleLog.hpp"
#include "BattleManager.hpp"
#include "BattleParty.hpp"
#include "BattlePassiveParam.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitBadStateList.hpp"
#include "BattleUnitBuffList.hpp"
#include "BattleUnitPassive.hpp"
#include "BattleUnitSkill.hpp"
#include "ChallengeBattleResultList.hpp"
#include "CommonUtils.hpp"
#include "CrashlyticsUtil.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeCgg.hpp"
#include "EdgeAnimeCgs.hpp"
#include "EdgeAnimeList.hpp"
#include "FriendInfo.hpp"
#include "FriendInfoList.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GuestUnitMst.hpp"
#include "GuestUnitMstList.hpp"
#include "MissionInfo.hpp"
#include "MissionMst.hpp"
#include "MissionMstList.hpp"
#include "NpcUnitParse.hpp"
#include "PlayerParty.hpp"
#include "ReinforcementInfo.hpp"
#include "SoundPlayer.hpp"
#include "StringLabel.hpp"
#include "SummonerImageMst.hpp"
#include "SummonerReinforcementInfo.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "TrialMissionMst.hpp"
#include "TrialMissionMstList.hpp"
#include "UnitCgsMst.hpp"
#include "UnitCgsMstList.hpp"
#include "UnitMst.hpp"
#include "UserConfigInfo.hpp"
#include "UserDebugInfo.hpp"
#include "UserPartyInfo.hpp"
#include "UserState.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
#include <cstring>
#include <new>
#include <string.h>
using namespace cocos2d;

void* PlayerUnit::getFGPlusUnitInfo() const { return m_e50; }
void PlayerUnit::setFGPlusUnitInfo(FGPlusPartyDeckInfo* a0) { m_e50 = a0; }
__attribute__((always_inline)) PlayerUnit::PlayerUnit() {
    m_a8c = 1;
    m_e00 = nullptr;
    m_d78 = false;
    m_334 = false;
    memset(&m_2f0, 0, 2);
    m_e5c = false;
    m_e58 = 0;
    m_188 = nullptr;
    m_d70 = nullptr;
    m_e60 = 0;
    m_424 = false;
    m_410 = nullptr;
    m_e5e = false;
    m_e50 = nullptr;
    memset(&m_d80, 0, 16);
    memset(&m_df0, 0, 16);
    memset(&m_e20, 0, 16);
    memset(&m_e30, 0, 16);
    memset(&m_e40, 0, 16);
    memset(&m_d60, 0, 16);
    memset(&m_e08, 0, 24);
}
PlayerUnit::~PlayerUnit() {
    if (m_df0[0]) {
        m_df0[0]->release();
    }
}
void PlayerUnit::initialize(UserPartyInfo* party, bool limit) {
    UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(party->getUserUnitID());
    if (limit) {
        initializeBaseStatusLimit(u, true, true, true, 0);
    } else {
        initializeBaseStatus(u, true, true, true, 0);
    }
    initAnime();
    initUIAnim();
    m_198 = 1;
    m_2f1 = false;
    setSelectSkill(nullptr);
    setUnitImgType(u->getUnitImgType());
}
void PlayerUnit::initializeStatusLimit(UserUnitInfo* info)
{
    BattleUnit::initializeBaseStatusLimit((UserUnitInfoBase*)info, true, true, true, 0);
}
void PlayerUnit::initializeStatus(UserUnitInfo* m) {
    initializeBaseStatus((UserUnitInfoBase*)m, true, true, true, 0);
}
void PlayerUnit::initUIAnim() {
    m_e30[0] = static_cast<SuperAnimEx*>(SuperAnimList::shared()->addAnime(9, CommonUtils::getLocalPath(std::string("BattleAttBetterIcon.sam"))));
    m_e30[0]->setZorder(100);
    m_e30[1] = static_cast<SuperAnimEx*>(SuperAnimList::shared()->addAnime(9, CommonUtils::getLocalPath(std::string("BattleAttWorseIcon.sam"))));
    m_e30[1]->setZorder(100);
    if (m_e30[0]) {
        m_e30[0]->setVisible(false);
    }
    if (m_e30[1]) {
        m_e30[1]->setVisible(false);
    }
}
void PlayerUnit::initialize(UserUnitInfo* info)
{
    initializeBaseStatus(info, true, true, true, 0);
    initAnime();
    initUIAnim();
    m_198 = 1;
    m_2f1 = false;
    setUnitImgType(info->getUnitImgType());
}
void PlayerUnit::initializeMyUnitFriend(UserUnitInfo* info) {
    initializeBaseStatus(info, true, true, true, 0);
    initAnime();
    initUIAnim();
    BattleUnit::m_198 = 1;
    m_2f1 = true;
    setUnitImgType(info->getUnitImgType());
}
void PlayerUnit::initialize(FriendInfo* info)
{
    initializeStatus(info);
    initAnime();
    initUIAnim();
    BattleUnit::m_198 = 1;
    m_2f1 = false;
    setUnitImgType(info->getUnitImgType());
}
void PlayerUnit::initializeStatus(FriendInfo* info)
{
    initializeBaseStatus(info, true, true, true, 0);
    m_a90 = "friebd_" + info->getUserID();
    m_334 = true;
}
void PlayerUnit::initialize(GuestUnitMst* guest)
{
    initializeBaseStatus(guest, true, true, true, 0);
    m_334 = false;
    initAnime();
    initUIAnim();
    BattleUnit::m_198 = 1;
    m_2f1 = false;
    setUnitImgType(1);
}
void PlayerUnit::initializeStatus(GuestUnitMst* m) {
    initializeBaseStatus((UserUnitInfoBase*)m, true, true, true, 0);
    m_334 = false;
}
void PlayerUnit::initializeReinforcement(ReinforcementInfo* info) {
    initializeStatus(info);
    initAnime();
    initUIAnim();
    m_198 = 1;
    m_df0[0] = (GameSprite*)info;
    info->retain();
    m_2f1 = true;
    m_e58 = GameUtils::getBattleRandom(1, 100000);
    BattleUnit::setUnitImgType(info->getUnitImgType());
}
void PlayerUnit::initializeStatus(ReinforcementInfo* info)
{
    initializeBaseStatus(info, true, true, true, 0);
    setIsReinforcement(true);
    if (FriendInfoList::shared()->existTypeOK(info->getUserID())) {
        m_334 = true;
    }
}
void PlayerUnit::initializeSummonerReinforcement(SummonerReinforcementInfo* a1) {
    initializeStatusSummoner(a1);
    bool r = FriendInfoList::shared()->existTypeOK(a1->getUserID());
    if (r) m_334 = true;
}
void PlayerUnit::initializeStatusSummoner(SummonerReinforcementInfo* info)
{
    initializeSummonerStatus(info, true, true, true);
    setIsReinforcement(true);
    setUserUnitID(m_418->getSummonerImgID() + "_rein");
    bool known = FriendInfoList::shared()->existTypeOK(info->getUserID());
    if (known)
        m_334 = true;
}
void PlayerUnit::initializeNpc(NpcUnitParse* npc)
{
    initializeBaseStatus(npc, true, true, true, 0);
    m_334 = false;
    initAnime();
    BattleUnit::m_198 = 1;
    m_2f1 = false;
    int img = 1;
    if (npc) {
        int t = npc->getUnitImgType();
        img = (t != 0) ? t : 1;
    }
    setUnitImgType(img);
}
void PlayerUnit::initializeStatus(NpcUnitParse* m) {
    initializeBaseStatus((UserUnitInfoBase*)m, true, true, true, 0);
    m_334 = false;
}
void PlayerUnit::clearSkill() {
    removeSkillList();
    memset(&m_220, 0, 24);
    m_200 = SafeInt(0);
    m_20c = SafeInt(0);
    m_218 = 0;
    setOverDriveFlg(false);
    m_248 = nullptr;
}
void PlayerUnit::initParam()
{
    BattleUnit::initParam();
    m_d78 = false;
}
void PlayerUnit::restartMission() { BattleUnit::restartMission(); }
void PlayerUnit::offElemMatchIcon() {
    if (m_e30[0]) {
        m_e30[0]->setVisible(false);
    }
    if (m_e30[1]) {
        m_e30[1]->setVisible(false);
    }
}
void PlayerUnit::unitDataClear()
{
    setHp(0);
    initParam();
    updateStateIcon();
    changeState(9);
    m_1e8->clear();
    m_1f8->clear();
    setFieldHpBarVisible(false);
    if (m_188) {
        m_188->pauseAnime();
        m_188->setIsEnable(false);
        EdgeAnimeList::shared()->removeAnime(m_188);
        m_188 = nullptr;
    }
}
void PlayerUnit::edgeAnimeRemove() {
    if (m_188) {
        m_188->pauseAnime();
        m_188->setIsEnable(false);
        EdgeAnimeList::shared()->removeAnime(m_188);
        m_188 = nullptr;
    }
}
void PlayerUnit::unitChangeInit() {
    m_1e8->clear();
    m_1f8->clear();
    BattleUnit::updateRedTargetMark();
    BattleUnit::setFeBonusClean();
    if (BattleUnit::isStartOverDrive()) {
        BattleUnit::endOverDrive();
    }
    cocos2d::CCMutableArray<BattlePassiveParam*>* list = BattleUnit::getUnitPassive()->getListSpExs();
    for (unsigned int i = 0; i < list->count(); ++i) {
        BattlePassiveParam* p = list->getObjectAtIndex(i);
        int id = p->getProcID();
        int r = p->getPassiveIndex();
        if (id == 0x37) BattleUnit::setPassiveLimitDataEnalabel(0x37, r);
    }
    int v = 3;
    MissionMst* m = MissionMstList::shared()->getObjectWithMissionID(UserState::shared()->getLastMissionID());
    if (m) {
        TrialMissionMst* t = TrialMissionMstList::shared()->getObject(m->getMissionID());
        if (t) v = t->getRestTurnNum();
    }
    m_e60 = v;
}
void PlayerUnit::setRestChangeLimit(int a0) { m_e60 = a0; }
void PlayerUnit::initAnime()
{
    if (m_188)
        m_188->setIsEnable(false);
    m_188 = new EdgeAnime();
    std::string samPath = GameUtils::getUnitAnmSAM(m_410->getUnitID());
    if (CommonUtils::existsLocalFile(samPath))
    {
        std::string local = CommonUtils::getLocalPath(samPath);
        m_188->initSam(2, local, 2);
    }
    else
    {
        cocos2d::CCTexture2D* tex = CommonUtils::getTextureForLocal(GameUtils::getUnitAnmImage(m_410->getUnitID()));
        EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath(m_410->getAnmCgg()));
        m_188->init(2, tex, cgg, true);
    }
    m_188->setScale(UserState::shared()->getUnitScale());
    m_188->setName("player_unit_id=" + m_410->getUnitID());
    addCgs(1, 0);
    int moveType = getActionMoveType();
    addCgs(2, moveType == 2);
    addCgs(3, 1);
    addCgs(4, 1);
    m_188->setActiveCgs(1);
    m_188->setZorder(1000);
    setPosition(m_1a0, m_1a4);
    setZorder((int)(m_1a4 / 10.0f));
    EdgeAnimeList::shared()->addAnime(m_188);
    changeAnime(1);
    m_3a8 = getDefaultTargetTouchRect();
}
void PlayerUnit::addCgs(int animeId, int arg2)
{
    if (m_410 == nullptr) {
        CrashlyticsUtil::crashlyticsCustomLog("unitMst null in PlayerUnit::addCgs", "no value");
    }
    if (m_188->m_168) {
        m_188->addCgs(animeId, arg2, -1);
        return;
    }
    UnitCgsMst* mst = UnitCgsMstList::shared()->getObject(m_410->getUnitID(), animeId);
    if (mst == nullptr) {
        CrashlyticsUtil::crashlyticsCustomLog("UnitCgsMst null in PlayerUnit::addCgs unit id", m_410->getUnitID());
        CrashlyticsUtil::crashlyticsCustomLog("UnitCgsMst null in PlayerUnit::addCgs anime_id", CommonUtils::IntToString(animeId));
    }
    EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getLocalPath(mst->getAnmCgs()));
    m_188->addCgs(animeId, cgs, arg2);
}
void* PlayerUnit::getUnitMst() { return m_410; }
void PlayerUnit::setUnitMst(UnitMst* a0) { m_410 = a0; }
bool PlayerUnit::isTouchFlg() { return m_d78; }
void PlayerUnit::touch(int t)
{
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm->isStartBattle()) {
        BattleParty* enemy = bm->getEnemyParty();
        if (enemy && !enemy->isDead() && !m_d78) {
            if (isMyTurn()) {
                BattleManager* bm2 = BattleState::shared()->getBattleManager();
                bm2->clearAutoBattlePlayerUnitQueued();
                if (t != 0) {
                    if (t == 3) {
                        if (m_1e0 < 1) {
                        } else {
                            bm2->offFlickNavi();
                            return;
                        }
                    }
                } else {
                    if (isControllUnit()) {
                        SoundPlayer::shared()->playLocalSe("bf300_se_action.mp3");
                    }
                }
                m_1bc = t;
                cancelReserveSkill();
                bm2->offFlickNavi();
            }
            m_d78 = true;
        }
    }
}
void PlayerUnit::touchAnime() {  }
void PlayerUnit::updateChild()
{
    bool escape = getMyParty()->isEscape();
    EdgeAnime* anime = getAnime();
    if (escape) {
        anime->setIsFlipX(true);
    } else if (anime) {
        getAnime()->setIsFlipX(false);
    }
}
std::string PlayerUnit::getUnitID()
{
    if (m_410)
        return m_410->getUnitID();
    return nullptr;
}
std::string PlayerUnit::getUnitBattleThumName() {
    return GameUtils::getUnitIllsImage(getUnitID(), std::string("battle"), BattleUnit::getUnitImgType());
}
std::string PlayerUnit::getUnitThumName() {
    return GameUtils::getUnitListThum(getUnitID(), BattleUnit::getUnitImgType(), BattleUnit::isDbbEligible());
}
int PlayerUnit::getActionMoveType()
{
    int r = m_410->getAttackMoveType();
    if (m_1bc == 1) {
        r = m_410->getSkillMoveType();
    }
    if (m_1bc == 5) {
        r = 3;
    }
    if (m_1bc == 0x3e9) {
        r = 0x65;
    }
    return r;
}
int PlayerUnit::getBackMoveType() { return m_410->getBackMoveType(); }
int PlayerUnit::getMoveSpeed() { return m_410->getMoveSpeed(); }
bool PlayerUnit::isMyTurn()
{
    return BattleState::shared()->getPlayerParty()->isMyTurn();
}
void PlayerUnit::checkCmdInput()
{
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm->isArena()) {
        return autoCmdInput();
    }
    if (UserDebugInfo::shared()->getAgeingFlg() && bm->isStartBattle() && isMyTurn() && !isStartAction()) {
        if (isUseSkill()) {
            BattleUnitSkill* sk = isUseExtraSkill() ? getBattleUnitExtraSkill() : getBattleUnitSkill();
            setSelectSkill(sk);
            m_1bc = 1;
        } else {
            m_1bc = 0;
        }
        m_d78 = true;
    }
    if (BattleState::shared()->isAutoBattle() && bm->isStartBattle() && isMyTurn()) {
        if (!isStartAction()) {
            int n = m_358 - 1;
            if (n >= 0) {
                m_358 = n;
                return;
            }
            if (bm->isSkillCutin())
                return;
            bool ultimate = false;
            bool extra = false;
            bool skill = false;
            if (UserConfigInfo::shared()->getAutoSBb())
                ultimate = isUseUltimateSkill();
            if (UserConfigInfo::shared()->getAutoSBb())
                extra = isUseExtraSkill();
            if (UserConfigInfo::shared()->getAutoBb())
                skill = isUseSkill();
            if (ultimate) {
                setSelectSkill(getBattleUnitUltimateSkill());
                m_1bc = 1;
            } else if (extra) {
                setSelectSkill(getBattleUnitExtraSkill());
                m_1bc = 1;
            } else if (skill) {
                setSelectSkill(getBattleUnitSkill());
                m_1bc = 1;
            } else {
                m_1bc = 0;
            }
            m_d78 = true;
        }
    }
    if (m_1d4 > m_1d8 && m_1d8 >= 1) {
        int n = m_358 - 1;
        if (n >= 0) {
            m_358 = n;
            return;
        }
        m_1bc = 0;
        setTargetList();
        return changeState(2);
    }
    if (m_1e0 >= 1) {
        if (!m_d78)
            return;
        setTargetList();
        if (m_1c8->count())
            changeState(2);
    } else {
        if (!m_d78)
            return;
        setTargetList();
        if (m_1c8->count())
            changeState(2);
        bm->startAction();
    }
    updateSkillGage();
    return updateUnitFrame();
}
void PlayerUnit::multiAutoInput() {  }
void PlayerUnit::initDeadChild() {
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (BattleState::shared()->isPlayChallengeMission()) {
        ChallengeBattleResultList::shared()->incDeadCnt(BattleState::shared()->getBattleOrder(), 1);
    }
    if (BattleState::shared()->isPlayRaidMission()) {
        MissionInfo::shared()->incUnitDeadCnt(1);
    }
    if (BattleState::shared()->isPlayGuildRaidMission()) {
        MissionInfo::shared()->incUnitDeadCnt(1);
    }
    if (bm->isArena()) {
        ArenaUnit::dead(this);
    } else {
        updateUnitFrame();
    }
}
void PlayerUnit::setTargetList() { setTargetList(0); }
void PlayerUnit::setTargetList(bool a0) {
    m_1c8->removeAllObjects();
    PlayerParty* p = (PlayerParty*)BattleState::shared()->getPlayerParty();
    BattleUnit* t = static_cast<BattleUnit*>(p->getTarget(reinterpret_cast<BattleUnit*>(this)));
    if (!t) {
        m_d78 = false;
        return BattleUnit::changeState(7);
    }
    if (!t->isTargetSelect()) return;
    cocos2d::CCMutableArray<cocos2d::CCObject*>* list = (cocos2d::CCMutableArray<cocos2d::CCObject*>*)m_1c8;
    BattleUnit* t2 = static_cast<BattleUnit*>(p->getTarget(reinterpret_cast<BattleUnit*>(this)));
    list->addObject(reinterpret_cast<cocos2d::CCObject*>(t2));
}
void PlayerUnit::initTurnChild() {
    m_d78 = false;
    updateSkillGage();
    updateUnitFrame();
}
void PlayerUnit::exitTurnChild() {
    if (m_e30[0]) m_e30[0]->setVisible(false);
    if (m_e30[1]) m_e30[1]->setVisible(false);
    updateUnitFrame();
    return updateSkillGage();
}
void PlayerUnit::exitAction() {
    BattleUnit::exitAction();
    updateUnitFrame();
    updateSkillGage();
    m_d78 = false;
}
BattleParty* PlayerUnit::getMyParty() {
    return BattleState::shared()->getPlayerParty();
}
BattleParty* PlayerUnit::getOtherParty() {
    return BattleState::shared()->getEnemyParty();
}
cocos2d::CCPoint PlayerUnit::getTargetedMovePosition()
{
    cocos2d::CCSize sz = getAnimeSize();
    float x = getX() + sz.width * -0.5f;
    float y = getY();
    return cocos2d::CCPoint(x, y);
}
std::string PlayerUnit::getDamageFrame() {
    if (m_410) return m_410->getDamageFrame();
    return "";
}
std::string PlayerUnit::getEffectFrame() { return m_410->getEffectFrame(); }
std::string PlayerUnit::getSkillCutinImgPos()
{
    std::string s = m_410->getSkillCutinImgPos(getUnitImgType());
    return s.c_str();
}
std::string PlayerUnit::getUnitName()
{
    if (isGuest()) {
        GuestUnitMst* g = GuestUnitMstList::shared()->getObjectID(getGuestID());
        if (g) {
            return g->getGuestName();
        }
    }
    return m_410->getUnitName();
}
int PlayerUnit::getType() { return 1; }
void PlayerUnit::updateHp()
{
    ArenaUnit::updateHp(this);
}
void PlayerUnit::updateHp(bool flag)
{
    ArenaUnit::updateHp(this, flag);
}
static inline ArenaUnit* arenaOf(PlayerUnit* p) {
    return &static_cast<ArenaUnit&>(*p);
}
void PlayerUnit::updateHpSubUnit() {
    arenaOf(this)->updateHp(this, false);
}
void PlayerUnit::refreshSkillGageVisible(bool visible)
{
    ArenaUnit::refreshSkillGageVisible(this, visible);
}
int PlayerUnit::getElement() {
    int e = m_3a0;
    if ((unsigned int)(e - 1) < 6u) return e;
    return m_410->getElement();
}
int PlayerUnit::getSex() { return m_410->getSex(); }
void PlayerUnit::setSkillRestTurnLabel(StringLabel* label)
{
    m_d80[0] = (GameSprite*)label;
    updateSkillGage();
}
void PlayerUnit::updateSkillGage() {
    arenaOf(this)->updateSkillGage(this);
}
void PlayerUnit::updateSkillGage(bool b) {
    arenaOf(this)->updateSkillGage(this, b);
}
void PlayerUnit::decSkillGageEffect() {
    arenaOf(this)->decSkillGageEffect(this);
}
static inline bool deadNow(PlayerUnit* u, bool alive) { return u->isDead() && !alive; }
void PlayerUnit::updateUnitFrame()
{
    if (isReserve() && !isReserveStatusDisp()) return;
    if (!m_d60[0]) return;
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm->isBattleEnd() && !isDead()) {
        m_d60[0]->setVisible(false);
        m_d70->setVisible(false);
        return;
    }
    int alive = isBehaviorFlg() && getHp() > 0;
    if (deadNow(this, alive)) {
        if (m_df0[1]) m_df0[1]->setVisible(true);
        if (m_e00) m_e00->setVisible(true);
        if (m_d60[0]) m_d60[0]->setVisible(false);
        if (m_d60[1]) m_d60[1]->setVisible(true);
        if (m_d70) m_d70->setVisible(true);
        if (m_e20[0]) m_e20[0]->setVisible(false);
        if (m_e20[1]) m_e20[1]->setVisible(false);
        if (m_e30[0]) m_e30[0]->setVisible(false);
        if (m_e30[1]) m_e30[1]->setVisible(false);
        return;
    }
    bool w21 = !isReserve();
    if (!isActionEnable()) {
        if (isMyTurn()) {
            if (getHp() >= 1) {
                m_d60[0]->setVisible(w21);
                m_d60[1]->setVisible(false);
            }
        } else {
            m_d60[0]->setVisible(false);
            m_d60[1]->setVisible(w21);
        }
        m_d70->setVisible(w21);
        return;
    }
    if (!bm->isStartBattle() || m_e5c) {
        m_d60[0]->setVisible(false);
        m_d70->setVisible(false);
        return;
    }
    if (bm->isTurnChangeReady()) {
        m_d60[0]->setVisible(false);
        m_d60[1]->setVisible(w21);
        return;
    }
    if (!isMyTurn()) {
        m_d60[0]->setVisible(false);
        m_d60[1]->setVisible(w21);
        m_d70->setVisible(w21);
        return;
    }
    if (isAction() || isEndAction()) {
        m_d60[0]->setVisible(w21);
        m_d70->setVisible(w21);
    } else {
        if (!isStartAction()) {
            m_d60[0]->setVisible(false);
            m_d70->setVisible(false);
        }
        m_d60[1]->setVisible(false);
    }
    if (m_1bc == 5) {
        m_d60[0]->setVisible(false);
        m_d70->setVisible(false);
    }
}
void PlayerUnit::multiUpdateUnitFrame(BattleManager* a0) {  }
void PlayerUnit::initBattle()
{
    BattleUnit::initBattle();
    m_e5c = false;
    updateUnitFrame();
    updateHp();
    updateChild();
}
void PlayerUnit::exitBattle() {
    BattleUnit::exitBattle();
    m_1f8->clear();
    m_1e8->clear();
    m_e5c = true;
    m_d78 = false;
    updateUnitFrame();
    updateStateIcon();
    m_400->offFlickNavi();
}
void PlayerUnit::setStatusPanelRect(cocos2d::CCRect r) {
    m_d90 = r;
}
cocos2d::CCRect PlayerUnit::getStatusPanelRect() {
    return m_d90;
}
int PlayerUnit::getDropCheckCnt() { return m_410->getDropCheckCnt(); }
std::string PlayerUnit::getMstID() { return m_410->getUnitID(); }
void PlayerUnit::setUnitTypeID(int a0) { m_420 = a0; }
int PlayerUnit::getUnitTypeID() { return m_420; }
long long PlayerUnit::getMaxHp()
{
    long long d = (long long)GameUtils::getUnitHp(getBaseHp(), m_420);
    d += getAddHp();
    return d + getExtHp();
}
long long PlayerUnit::getAtk()
{
    long long d = (long long)GameUtils::getUnitAtk(getBaseAtk(), m_420);
    d += getAddAtk();
    return d + getExtAtk();
}
long long PlayerUnit::getDef() {
    long long d = (long long)GameUtils::getUnitDef(getBaseDef(), m_420);
    d += getAddDef();
    return d + getExtDef();
}
long long PlayerUnit::getHeal()
{
    long long d = (long long)GameUtils::getUnitHeal(getBaseHeal(), m_420);
    d += getAddHeal();
    return d + getExtHeal();
}
void PlayerUnit::setUnitOffFrame(GameSprite* a0) { m_d60[0] = a0; }
void* PlayerUnit::getUnitOffFrame() { return m_d60[0]; }
void PlayerUnit::setTurnOffFrame(GameSprite* a0) { m_d60[1] = a0; }
void* PlayerUnit::getTurnOffFrame() { return m_d60[1]; }
void PlayerUnit::setMultiUnitWaitFrame(GameSprite* a0) { m_d80[1] = a0; }
void PlayerUnit::isMultiUnitWaitFrameVisible() { if (m_d80[1]) m_d80[1]->isVisible(); }
void* PlayerUnit::getMultiUnitWaitFrame() { return m_d80[1]; }
void PlayerUnit::MultiWaitTimeOff() {  }
void PlayerUnit::setSkillReserveEffect() {  }
void PlayerUnit::deleteSkillReserveEffect() {
    GameScene* scene = BattleState::shared()->getBattleManager()->getBattleScene();
    std::string mask = "reserve_mask";
    mask += CommonUtils::IntToString(getPartyIndex());
    scene->removeMask(mask);
    updateSkillGage();
}
cocos2d::CCPoint PlayerUnit::getHpBarPoint() {
    return cocos2d::CCPoint(0.0f, 0.0f);
}
void* PlayerUnit::getReinforcementInfo() { return m_df0[0]; }
bool PlayerUnit::isSkillCutin() { return 1; }
void PlayerUnit::setDeadSprite(GameSprite* a0) { m_df0[1] = a0; }
GameSprite* PlayerUnit::getDeadSprite() {
    isDead();
    return m_df0[1];
}
void PlayerUnit::setDeadMaskSprite(GameSprite* a0) { m_e00 = a0; }
GameSprite* PlayerUnit::getDeadMaskSprite() { return m_e00; }
void PlayerUnit::setMultiChangeSprite1(GameSprite* a0) { m_e08[0] = a0; }
void* PlayerUnit::getMultiChangeSprite1() { return m_e08[0]; }
void PlayerUnit::setMultiChangeSprite2(GameSprite* a0) { m_e08[1] = a0; }
void* PlayerUnit::getMultiChangeSprite2() { return m_e08[1]; }
void PlayerUnit::setMultiChangeNgLabel(StringLabelList* a0) { m_e08[2] = a0; }
void* PlayerUnit::getMultiChangeNgLabel() { return m_e08[2]; }
void PlayerUnit::revive() { revive(100); }
void PlayerUnit::revive(int hp)
{
    BattleManager* mgr = BattleState::shared()->getBattleManager();
    BattleUnit::revive(hp, true);
    if (!mgr->isArena())
    {
        if (m_df0[1])
            m_df0[1]->setVisible(false);
        if (m_e00)
            m_e00->setVisible(false);
        if (m_d60[0])
            m_d60[0]->setVisible(false);
    }
    mgr->setPlayerStatusVisible(this, true);
    updateUnitFrame();
    updateHp();
    m_d78 = false;
}
void PlayerUnit::continueRevive()
{
    setFeBonusClean();
    revive(100);
    fullSkillGage();
    fullExtraSkillGage();
    updateSkillGage();
}
void PlayerUnit::multiSubRevive(int a1) {
    BattleManager* bm = BattleState::shared()->getBattleManager();
    if (bm) {
        BattleUnit::reviveWithHp(a1, true);
        if (m_df0[1]) m_df0[1]->setVisible(false);
        if (m_e00) m_e00->setVisible(false);
        if (m_d60[0]) m_d60[0]->setVisible(false);
        bm->setPlayerStatusVisible(this, true);
        updateUnitFrame();
        updateHp();
        m_d78 = false;
        return BattleUnit::setMultiResultFlg(false);
    }
}
bool PlayerUnit::isDropHeartCrystal() {
    return BattleState::shared()->getBattleManager()->isArena();
}
bool PlayerUnit::isDropBattleCrystal() {
    return BattleState::shared()->getBattleManager()->isArena();
}
std::string PlayerUnit::getAiId() { return m_410->getAiID(); }
bool PlayerUnit::isSkillFree() { return 0; }
void PlayerUnit::decHp(int value, long long n)
{
    BattleUnit::decHp(value, n);
    ArenaUnit::vibeThum();
}
void PlayerUnit::setElemMatchIcon(int e)
{
    if (m_e30[0]) {
        m_e30[0]->setVisible(false);
    }
    if (m_e30[1]) {
        m_e30[1]->setVisible(false);
    }
    if (!BattleState::shared()->getBattleManager()->isArena() && !isDead() && m_d60[0]) {
        float x = m_d60[0]->getPositionX() + 19.0f;
        float y = m_d60[0]->getPositionY() + 40.0f;
        m_e30[0]->setPosition(x, y);
        m_e30[1]->setPosition(x, y);
        if (m_e30[0]) {
            m_e30[0]->setVisible(false);
        }
        if (m_e30[1]) {
            m_e30[1]->setVisible(false);
        }
        if (m_e30[0] && isStrongElement(getElement(), e)) {
            m_e30[0]->setVisible(true);
            m_e30[0]->setPosition(x, y);
        }
        if (m_e30[1] && isWeakElement(getElement(), e)) {
            m_e30[1]->setVisible(true);
            m_e30[1]->setPosition(x, y);
        }
    }
}
void PlayerUnit::updateStateIcon() {
    BattleUnit::updateStateIcon();
    arenaOf(this)->updateStateEffect(this);
}
void PlayerUnit::updateFeBonusAnim() {  }
void PlayerUnit::changePosition(float x, float y) {
    setX(x);
    setY(y);
    setDefaultX(x);
    setDefaultY(y);
    updateStateIcon();
    *reinterpret_cast<cocos2d::CCRect*>(&m_3a8) = getDefaultTargetTouchRect();
}
void PlayerUnit::setUnitOffFrameVisible(bool a0) { if (m_d60[0]) m_d60[0]->setVisible(a0); }
void PlayerUnit::setTurnOffFrameVisible(bool a0) { if (m_d60[1]) m_d60[1]->setVisible(a0); }
void PlayerUnit::setMultiUnitWaitFrameVisible(bool a0) { if (m_d80[1]) m_d80[1]->setVisible(a0); }
void PlayerUnit::setMultiUnitWaitFrameRectPercent(int a0) {  }
void PlayerUnit::multiStockAction() {  }
bool PlayerUnit::multitMyPartyWaitStateCheck()
{
    if (!isPlayerUnit())
        return true;
    if (getHp() < 1)
        return true;
    BattleParty* party = getMyParty();
    if (!party)
        return true;
    for (int i = 0; i < party->getCount(); ++i) {
        BattleUnit* u = party->getBattleUnit(i);
        if (!u)
            continue;
        bool proceed;
        {
            std::string a = u->getUserDisID();
            std::string b = getUserDisID();
            proceed = (a == b);
            if (proceed) {
                std::string c = u->getUserUnitDisID();
                std::string d = getUserUnitDisID();
                proceed = (c != d);
            }
        }
        if (!proceed)
            continue;
        if (u->getHp() < 1)
            continue;
        if (u->isMultiBreakMode())
            continue;
        if (u->isMultiStateMyUnitWaitCheck()) {
            changeState(14);
            setMultiWait(u->getMultiWait());
            return false;
        }
        if (u->isMultiStateWait())
            continue;
        changeState(7);
        return false;
    }
    return true;
}
void PlayerUnit::readySkill() {
    BattleUnit::readySkill();
    BattleLog::shared()->incSkillUseCnt(1);
    if (m_238) {
        if (m_238->isNormal()) {
            BattleLog::shared()->incBBUseCnt(1);
        } else if (m_238->isExtra()) {
            BattleLog::shared()->incSBBUseCnt(1);
        } else if (m_238->isUltimate()) {
            BattleLog::shared()->incUBBUseCnt(1);
        }
    }
    if (BattleState::shared()->isPlayAreana()) {
        if (m_238) {
            bool extra = m_238->isExtra();
            if (extra) {
                ArenaBattleLog::shared()->incExtraSkillUseCnt(1);
            } else {
                ArenaBattleLog::shared()->incSkillUseCnt(1);
            }
        }
    }
    if (m_238 && m_238->isUltimate()) {
        getMyParty()->incOverDriveGageLimit(getOverDriveIncCost());
    }
}
void PlayerUnit::recoverParalysis() {
    if (m_1d4 == m_1d8) {
        if (m_d60[0]) m_d60[0]->setVisible(true);
        return BattleUnit::changeState(7);
    }
    BattleUnit::recoverParalysis();
    if (m_d60[0]) return m_d60[0]->setVisible(false);
}
cocos2d::CCPoint PlayerUnit::getMoveOffset() { return m_410->getMoveOffsetPoint(); }
std::string PlayerUnit::getAtkStartVoiceFile()
{
    std::string r = "";
    if (!isSummonerFlg()) {
        if (GameUtils::getBattleRandom(0, 1) == 0)
            r = m_410->getAtkStartVoiceFile1();
        else
            r = m_410->getAtkStartVoiceFile2();
    }
    return r;
}
std::string PlayerUnit::getAtkVoiceFile()
{
    std::string r = "";
    if (!isSummonerFlg()) {
        if (GameUtils::getBattleRandom(0, 1) == 0)
            r = m_410->getAtkVoiceFile1();
        else
            r = m_410->getAtkVoiceFile2();
    }
    return r;
}
std::string PlayerUnit::getBbCutinVoiceFile() { return m_410->getBbCutinVoiceFile(); }
std::string PlayerUnit::getBbVoiceFile() { return m_410->getBbVoiceFile(); }
std::string PlayerUnit::getDamageVoiceFile() { return m_410->getDamageVoiceFile(); }
void PlayerUnit::setElemIcon(GameSprite* a0) { m_e20[0] = a0; }
GameSprite* PlayerUnit::getElemIcon() { return m_e20[0]; }
void PlayerUnit::setElemIconVisible(bool a0) { if (m_e20[0]) m_e20[0]->setVisible(a0); }
int PlayerUnit::getRestChangeLimit() { return m_e60; }
void PlayerUnit::decRestChangeLimit() {
    m_e60 = m_e60 - 1 < 0 ? 0 : m_e60 - 1;
}
void PlayerUnit::setElemOffIcon(GameSprite* a0) { m_d70 = a0; }
GameSprite* PlayerUnit::getElemOffIcon() { return m_d70; }
void PlayerUnit::setElemOffIconVisible(bool a0) { if (m_d70) m_d70->setVisible(a0); }
void PlayerUnit::setCampUnitInfo(CampaignMissionPartyDeckInfo* a0) { m_e40[0] = a0; }
void* PlayerUnit::getCampUnitInfo() { return m_e40[0]; }
void PlayerUnit::setFroGateUnitInfo(FrontierGatePartyDeckInfo* a0) { m_e40[1] = a0; }
void* PlayerUnit::getFroGateUnitInfo() { return m_e40[1]; }
int PlayerUnit::getOverDriveUpAtk() { return m_410->getOverDriveUpAtk(); }
int PlayerUnit::getOverDriveUpDef() { return m_410->getOverDriveUpDef(); }
int PlayerUnit::getOverDriveUpHeal() { return m_410->getOverDriveUpHeal(); }
int PlayerUnit::getOverDriveIncCost() { return m_410->getOverDriveIncCost(); }
cocos2d::CCPoint PlayerUnit::getTargetCursorDispOffset()
{
    std::string pos = m_410->getCursorDispPos();
    if (!pos.empty())
    {
        std::vector<std::string> parts = CommonUtils::parseList(pos, ",");
        float x = CommonUtils::StrToInt(parts[0]);
        float y = CommonUtils::StrToInt(parts[1]);
        return cocos2d::CCPoint(x, y);
    }
    return cocos2d::CCPoint(0.0f, 0.0f);
}
cocos2d::CCPoint PlayerUnit::getTargetCursorDispPos() {
    BattleParty* party = getMyParty();
    cocos2d::CCRect rect = party->getPositionRect(getPartyPosition());
    int x = rect.origin.x + rect.size.width * 0.5f;
    int y = rect.origin.y + rect.size.height * 0.5f;
    cocos2d::CCPoint off = getTargetCursorDispOffset();
    return cocos2d::CCPoint(off.x + x, off.y + y);
}
void PlayerUnit::updateUnitStatus() {
    arenaOf(this)->updateUnitStatus(this);
}
void PlayerUnit::copyNpcParams(NpcUnitParse* p) {
    arenaOf(this)->copyNpcParams(this, p, false, false);
}
void PlayerUnit::arenaDeadInfoDel(BattleUnit* a0) { ArenaUnit::deadInfoDel(a0); }
void PlayerUnit::multitTargetListReservationSet() { setTargetList(0); }
bool PlayerUnit::isControllUnit() { return 1; }
void* PlayerUnit::createMenuUnit()
{
    PlayerUnit* u = new (::operator new(sizeof(PlayerUnit))) PlayerUnit();
    copyMenuUnit(u);
    return u;
}
bool PlayerUnit::isReserve()
{
    return ((PlayerParty*)getMyParty())->isReserve(this);
}
bool PlayerUnit::isReserveStatusDisp()
{
    return ((PlayerParty*)getMyParty())->isReserveStatusDisp();
}
bool PlayerUnit::getIsTouch() { return m_d78; }
void PlayerUnit::multiMbbSkillGageDraw() { ArenaUnit::multiMbbSkillGageDraw(); }
