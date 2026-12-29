// MissionBattleManager: functions in the order of the library
#include "MissionBattleManager.hpp"
#include "AreaMst.hpp"
#include "AreaMstList.hpp"
#include "ArenaUnit.hpp"
#include "AutobattleSettingsScene.hpp"
#include "BasePartyInfoList.hpp"
#include "BaseScene.hpp"
#include "BattleItemMenuIcon.hpp"
#include "BattleLog.hpp"
#include "BattleManager.hpp"
#include "BattleMimicInfo.hpp"
#include "BattleParty.hpp"
#include "BattleRewardList.hpp"
#include "BattleState.hpp"
#include "BattleUnit.hpp"
#include "BattleUnitSkill.hpp"
#include "BattleUseItemLogList.hpp"
#include "BitmapLabel.hpp"
#include "BitmapLabelEx.hpp"
#include "CampaignInfo.hpp"
#include "CampaignMapPointMst.hpp"
#include "CampaignMapPointMstList.hpp"
#include "CampaignMissionMst.hpp"
#include "CampaignMissionPartyDeckInfo.hpp"
#include "CampaignMissionPartyDeckInfoList.hpp"
#include "ChallengeArenaBattleInfo.hpp"
#include "ChallengeBattleResultList.hpp"
#include "ChallengeMisUserInfoList.hpp"
#include "ChallengeMisUserInfoObj.hpp"
#include "CommonUtils.hpp"
#include "DbbMst.hpp"
#include "DbbMstList.hpp"
#include "EdgeAnime.hpp"
#include "EdgeAnimeCgg.hpp"
#include "EdgeAnimeCgs.hpp"
#include "EdgeAnimeList.hpp"
#include "EnemyParty.hpp"
#include "ExcludedDungonMissionMstList.hpp"
#include "FGPlusComInfo.hpp"
#include "FieldAIMstList.hpp"
#include "FriendInfo.hpp"
#include "FrontierGateComInfo.hpp"
#include "GameDirector.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "GuildMapPointMst.hpp"
#include "GuildRaidBattleGuardianPart.hpp"
#include "GuildRaidBattleGuardianPartList.hpp"
#include "GuildRaidInfo.hpp"
#include "GuildUtils.hpp"
#include "ItemMst.hpp"
#include "ItemMstList.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "MissionBreakInfo.hpp"
#include "MissionMst.hpp"
#include "MissionMstList.hpp"
#include "MissionRepeatConfigInfo.hpp"
#include "MissionScene.hpp"
#include "MissionSuspendData.hpp"
#include "MonsterParty.hpp"
#include "MonsterUnit.hpp"
#include "PlayerParty.hpp"
#include "PlayerUnit.hpp"
#include "ProgressBar.hpp"
#include "RaidInfo.hpp"
#include "RaidMapPointMst.hpp"
#include "RaidRoomMissionInfo.hpp"
#include "RaidRoomUserInfo.hpp"
#include "RaidRoomUserInfoList.hpp"
#include "RaidUtils.hpp"
#include "SPChallengeInfo.hpp"
#include "SaveUtils.hpp"
#include "ScrlLayer.hpp"
#include "ScrlObject.hpp"
#include "ScrlObjectList.hpp"
#include "SoundPlayer.hpp"
#include "SpriteButton.hpp"
#include "StringLabel.hpp"
#include "StringLabelList.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "TextManager.hpp"
#include "TouchObject.hpp"
#include "TrialMissionMst.hpp"
#include "TrialMissionMstList.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UnitSkillLevelMst.hpp"
#include "UnitSkillLevelMstList.hpp"
#include "UserChatLogInfo.hpp"
#include "UserChatLogInfoList.hpp"
#include "UserConfigInfo.hpp"
#include "UserDebugInfo.hpp"
#include "UserEquipItemInfo.hpp"
#include "UserFontSetting.hpp"
#include "UserInfo.hpp"
#include "UserPartyInfo.hpp"
#include "UserPartyInfoList.hpp"
#include "UserState.hpp"
#include "UserTrialFriendInfo.hpp"
#include "UserTrialFriendInfoList.hpp"
#include "UserTrialPartyDeckList.hpp"
#include "UserUnitDbbInfo.hpp"
#include "UserUnitDbbInfoList.hpp"
#include "UserUnitInfo.hpp"
#include "UserUnitInfoList.hpp"
#include <CCObject.h>
#include <cstdio>
#include <cstring>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <utility>
#undef CCDictionary
using namespace cocos2d;

MissionBattleManager::MissionBattleManager()
    : m_858(this)
{
    m_4a8 = new cocos2d::CCMutableArray<BattleMimicInfo*>();
    m_4b0 = false;
    m_6a1 = false;
    m_4e8 = nullptr;
    m_4f8 = nullptr;
    m_508 = nullptr;
    m_518 = nullptr;
    m_4c8 = nullptr;
    m_608 = nullptr;
    m_610 = nullptr;
    m_640 = true;
    m_641 = false;
    m_558 = nullptr;
    m_618 = false;
    m_644 = 0;
    m_648 = nullptr;
    m_650 = 0;
    m_654 = false;
    m_660 = -1;
    m_668 = -1;
    m_588 = false;
    m_690 = 0;
    m_698 = nullptr;
    m_570 = nullptr;
    m_6c0 = nullptr;
    m_6a8 = nullptr;
    m_6b0 = nullptr;
    m_600 = 1;
    m_5a0 = false;
    m_828 = false;
    memset(&m_5e8, 0, 0x18);
    BattleUseItemLogList::shared()->removeAllObjects();
    m_818 = nullptr;
    m_820 = nullptr;
    m_458 = nullptr;
    m_708 = nullptr;
    for (int i = 0; i < 7; i++) m_6c8[i] = nullptr;
    m_700 = false;
    m_780 = false;
    for (int i = 0; i < 2; i++) m_758[i] = nullptr;
    m_768 = nullptr;
    m_770 = nullptr;
    m_788 = nullptr;
    m_790 = nullptr;
    m_798 = nullptr;
    m_7a0 = nullptr;
    m_7a8 = nullptr;
    m_7b0 = nullptr;
    m_7b8 = nullptr;
    m_7c0 = nullptr;
    m_7c8 = nullptr;
    m_7d0 = nullptr;
    m_7d8 = nullptr;
    m_7e0 = nullptr;
    m_7e8 = nullptr;
    m_7f0 = nullptr;
    m_7f8 = nullptr;
    m_800 = nullptr;
    m_808 = false;
    m_710 = false;
    m_711 = false;
    m_568 = nullptr;
    m_5a8[0] = nullptr;
    m_5a8[1] = nullptr;
    m_5a8[2] = nullptr;
    m_5a8[3] = nullptr;
    m_5a8[4] = nullptr;
    m_5a8[5] = nullptr;
    m_5a8[6] = nullptr;
    m_718 = nullptr;
    m_720 = nullptr;
    m_728 = 0;
    m_72c = 0;
    m_730 = nullptr;
    m_738 = nullptr;
    m_740 = 0;
    m_744 = 0;
    m_810 = new cocos2d::CCDictionary();
    m_848 = 0;
    m_590 = nullptr;
    m_598 = nullptr;
    m_830 = nullptr;
    m_838 = nullptr;
    m_840 = false;
    m_850 = -1;
}
extern bool FUNC_FIELD_AI;
static inline void releaseObject(void* p)
{
    if (p) {
        static_cast<cocos2d::CCObject*>(p)->release();
    }
}
MissionBattleManager::~MissionBattleManager()
{
    static_cast<cocos2d::CCObject*>(m_4a8)->release();
    static_cast<cocos2d::CCDictionary*>(m_810)->removeAllObjects();
    static_cast<cocos2d::CCObject*>(m_810)->release();
    releaseObject(m_4c8);
    releaseObject(m_608);
    releaseObject(m_170);
    releaseObject(m_758[0]);
    releaseObject(m_758[1]);
    if (FUNC_FIELD_AI) {
        releaseObject(m_178);
    }
    releaseObject(m_818);
    releaseObject(m_820);
    releaseObject(m_6b0);
    releaseObject(m_698);
    releaseObject(m_6a8);
    releaseObject(m_838);
    releaseObject(m_830);
    releaseObject(m_590);
    releaseObject(m_598);
    releaseObject(m_5a8[0]);
    releaseObject(m_5a8[1]);
    releaseObject(m_5a8[2]);
    releaseObject(m_5a8[3]);
    releaseObject(m_5a8[4]);
    releaseObject(m_5a8[5]);
}
namespace cocos2d { namespace extension {
class CCScale9Sprite : public CCNode {
public:
    static CCScale9Sprite* createWithSpriteFrame(CCSpriteFrame*, CCRect);
};
} }
extern bool FUNC_BATTLE_SPEED;
extern bool FUNC_AUTOBATTLE;
extern bool FUNC_DISP_BATTLE_BUFF;
extern bool FUNC_POUSE_BATTLE;
#define BASE_PARTY (*reinterpret_cast<BattleParty**>(&m_168))
void MissionBattleManager::initializeChild() {
    m_4a0 = nullptr;
    m_460 = UserState::shared()->getLastMissionID();
    UserPartyInfoList::shared()->sort();
    BattleRewardList::shared()->removeAllObjects();
    BattleState::shared()->setAutoBattleFlg(false);
    if (isEnableAutoBattle()) {
        UserConfigInfo::shared()->getAutoOptionDispFlg();
    }
    m_700 = false;
    BASE_PARTY = new PlayerParty();
    if (BattleState::shared()->isPlayTrialMission()) {
        MissionScene* scene = (MissionScene*)m_160;
        if (scene && scene->isRestart()) {
            scene->parseSuspendData(MissionBreakInfo::shared()->getMissionBreakInfo());
            std::string info = MissionSuspendData::shared()->getTrialMissionInfo();
            if (info.find("#") != std::string::npos) {
                std::vector<std::string> list = CommonUtils::parseList(info, "#");
                int deck = CommonUtils::StrToInt(list[0]);
                UserTrialPartyDeckList::shared()->setActiveDeckNum(deck);
                ((PlayerParty*)BASE_PARTY)->entryTrial(deck);
            } else {
                ((PlayerParty*)BASE_PARTY)->entryTrial();
            }
        } else {
            ((PlayerParty*)BASE_PARTY)->entryTrial();
        }
        int deckCnt = UserTrialPartyDeckList::shared()->getCount();
        for (int i = 0; i < deckCnt; i++) {
            BasePartyInfoList* deck = (BasePartyInfoList*)UserTrialPartyDeckList::shared()->getObjectAtIndex(i);
            for (int j = 0; j < deck->getCount(); j++) {
                UserPartyInfo* p = deck->getObject(j);
                UserUnitInfo* u = UserUnitInfoList::shared()->getObjectWithUserUnitID(p->getUserUnitID());
                if (u->isHaveUltimateSkillCommon()) {
                    setOverDriveBarDispFlg(true);
                }
            }
        }
        int friendCnt = UserTrialFriendInfoList::shared()->getCount();
        for (int i = 0; i < friendCnt; i++) {
            if (UserTrialFriendInfoList::shared()->getObjectAtIndex(i)->getFriendInfo()->isHaveUltimateSkillCommon()) {
                setOverDriveBarDispFlg(true);
            }
        }
    } else if (BattleState::shared()->isPlayNewTrial()) {
        MissionScene* scene = (MissionScene*)m_160;
        if (scene && scene->isRestart()) {
            scene->parseSuspendData(MissionBreakInfo::shared()->getMissionBreakInfo());
            std::string info = MissionSuspendData::shared()->getTrialMissionInfo();
            if (info.find("#") != std::string::npos) {
                std::vector<std::string> list = CommonUtils::parseList(info, "#");
                ((PlayerParty*)BASE_PARTY)->entryNewTrial();
            } else {
                ((PlayerParty*)BASE_PARTY)->entryNewTrial();
            }
        } else {
            ((PlayerParty*)BASE_PARTY)->entryNewTrial();
        }
        if (((BattleParty*)BASE_PARTY)->isEnableOverDrive()) {
            setOverDriveBarDispFlg(true);
        }
        for (int i = 0; i < ((BattleParty*)BASE_PARTY)->getReserveUnitCount(); i++) {
            cocos2d::CCMutableArray<BattleUnit*>* list =
                (cocos2d::CCMutableArray<BattleUnit*>*)((BattleParty*)BASE_PARTY)->getReserveBattleUnitList();
            BattleUnit* u = list->getObjectAtIndex(i);
            if (u->isHaveUltimateSkill()) {
                setOverDriveBarDispFlg(true);
            }
        }
    } else if (BattleState::shared()->isPlayCampaignMission()) {
        ((PlayerParty*)BASE_PARTY)->entryCampaign();
        if (CampaignInfo::shared()->getBattleType() == 2) {
            int cnt = CampaignMissionPartyDeckInfoList::shared()->getCount();
            for (int i = 0; i < cnt; i++) {
                CampaignMissionPartyDeckInfo* d = (CampaignMissionPartyDeckInfo*)CampaignMissionPartyDeckInfoList::shared()->getObjectIndex(i);
                if (GameUtils::isHaveUltimateSkill(d->getUnitID(), d->getExtraSkillID(), d->getExtraSkillLv())) {
                    setOverDriveBarDispFlg(true);
                }
            }
        } else {
            if (((BattleParty*)BASE_PARTY)->isEnableOverDrive()) {
                setOverDriveBarDispFlg(true);
            }
        }
    } else if (BattleState::shared()->isPlayRaidMission()) {
        ((PlayerParty*)BASE_PARTY)->entryRaid();
        if (((BattleParty*)BASE_PARTY)->isEnableOverDrive()) {
            setOverDriveBarDispFlg(true);
        }
        m_740 = UserChatLogInfoList::shared()->getLastLogId();
    } else if (BattleState::shared()->isPlayGuildRaidMission()) {
        ((PlayerParty*)BASE_PARTY)->entryGuildRaid();
        if (((BattleParty*)BASE_PARTY)->isEnableOverDrive()) {
            setOverDriveBarDispFlg(true);
        }
        m_740 = UserChatLogInfoList::shared()->getLastLogId();
    } else {
        if (BattleState::shared()->isFrontierGate()) {
            ((PlayerParty*)BASE_PARTY)->entryFroGate();
        } else if (BattleState::shared()->isFGPlus()) {
            ((PlayerParty*)BASE_PARTY)->entryFGPlus();
        } else if (BattleState::shared()->isEp3TrialMode()) {
            ((PlayerParty*)BASE_PARTY)->entryEp3Trial();
        } else {
            ((PlayerParty*)BASE_PARTY)->entry();
        }
        if (((BattleParty*)BASE_PARTY)->isEnableOverDrive()) {
            setOverDriveBarDispFlg(true);
        }
    }
    cocos2d::CCSpriteBatchNode* frameBatch = new cocos2d::CCSpriteBatchNode();
    frameBatch->autorelease();
    frameBatch->initWithTexture(m_160->getTextureForResource("battle_ui.png"), 1);
    GameLayer::shared()->addChild(9, 0x28, frameBatch);
    m_160->setCacheBatchNode("frame_batch", "", frameBatch);
    cocos2d::CCSpriteBatchNode* uiBatch2 = new cocos2d::CCSpriteBatchNode();
    uiBatch2->autorelease();
    uiBatch2->initWithTexture(m_160->getTextureForResource("battle_ui.png"), 1);
    GameLayer::shared()->addChild(9, 0xb, uiBatch2);
    cocos2d::CCSpriteBatchNode* uiBatch = new cocos2d::CCSpriteBatchNode();
    uiBatch->autorelease();
    uiBatch->initWithTexture(m_160->getTextureForResource("battle_ui.png"), 1);
    GameLayer::shared()->addChild(9, 0xf, uiBatch);
    m_160->setCacheBatchNode("ui_batch", "", uiBatch);
    cocos2d::CCSpriteBatchNode* elemBatch = new cocos2d::CCSpriteBatchNode();
    elemBatch->autorelease();
    elemBatch->initWithTexture(m_160->getTextureForResource("attribute_mark.png"), 1);
    m_160->setCacheBatchNode("elem_batch", "", elemBatch);
    GameLayer::shared()->addChild(9, 0xf, elemBatch);
    cocos2d::CCSpriteBatchNode* fontBatch = m_160->getCacheBatchNode("battle_ui_font", "");
    GameLayer::shared()->reorderChid(9, 0xf, fontBatch);
    m_160->setCacheBatchNode("font_batch", "", fontBatch);
    cocos2d::CCSpriteBatchNode* fontInfoBatch = new cocos2d::CCSpriteBatchNode();
    fontInfoBatch->autorelease();
    fontInfoBatch->initWithTexture(m_160->getTextureForResource("battle_ui_font01.png"), 1);
    m_160->setCacheBatchNode("font_info_batch", "", fontInfoBatch);
    GameLayer::shared()->addChild(3, 0x1068, fontInfoBatch);
    cocos2d::CCSpriteBatchNode* infoBatch = new cocos2d::CCSpriteBatchNode();
    infoBatch->autorelease();
    infoBatch->initWithTexture(m_160->getTextureForResource("battle_ui.png"), 1);
    m_160->setCacheBatchNode("info_batch", "", infoBatch);
    GameLayer::shared()->addChild(3, 0x1004, infoBatch);
    cocos2d::CCSpriteBatchNode* bbBgBatch = cocos2d::CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource("BattleBraveBarstBg.png"), 0x1d);
    GameLayer::shared()->addChild(9, 0xd, bbBgBatch);
    m_160->setCacheBatchNode("bb_bg_batch", "", bbBgBatch);
    cocos2d::CCSpriteBatchNode* bbBarBatch = cocos2d::CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource("BattleBraveBarstBar.png"), 0x1d);
    GameLayer::shared()->addChild(9, 0x12, bbBarBatch);
    m_160->setCacheBatchNode("bb_bar_batch", "", bbBarBatch);
    cocos2d::CCSpriteBatchNode* sbbBgBatch = cocos2d::CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource("BattleSuperBraveBarstBg.png"), 0x1d);
    GameLayer::shared()->addChild(9, 0xd, sbbBgBatch);
    m_160->setCacheBatchNode("sbb_bg_batch", "", sbbBgBatch);
    cocos2d::CCSpriteBatchNode* sbbBarBatch = cocos2d::CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource("BattleSuperBraveBarstBar.png"), 0x1d);
    GameLayer::shared()->addChild(9, 0x12, sbbBarBatch);
    m_160->setCacheBatchNode("sbb_bar_batch", "", sbbBarBatch);
    cocos2d::CCSpriteBatchNode* ubbBgBatch = cocos2d::CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource("BattleUltimateBraveBarstBg.png"), 0x1d);
    GameLayer::shared()->addChild(9, 0xd, ubbBgBatch);
    m_160->setCacheBatchNode("ubb_bg_batch", "", ubbBgBatch);
    cocos2d::CCSpriteBatchNode* ubbBarBatch = cocos2d::CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource("BattleUltimateBraveBarstBar.png"), 0x1d);
    GameLayer::shared()->addChild(9, 0x12, ubbBarBatch);
    m_160->setCacheBatchNode("ubb_bar_batch", "", ubbBarBatch);
    cocos2d::CCSpriteBatchNode* ovdBgBatch = cocos2d::CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForLocal("BattleOverDriveBg.png"), 0x1d);
    GameLayer::shared()->addChild(9, 0xd, ovdBgBatch);
    m_160->setCacheBatchNode("ovd_bg_batch", "", ovdBgBatch);
    cocos2d::CCSpriteBatchNode* sparkBatch = new cocos2d::CCSpriteBatchNode();
    sparkBatch->autorelease();
    sparkBatch->initWithTexture(m_160->getTextureForResource("training_spark.png"), 1);
    m_160->setCacheBatchNode("spark_cnt_batch", "", sparkBatch);
    GameLayer::shared()->addChild(3, 0x1004, sparkBatch);
    cocos2d::CCSpriteBatchNode* criticalBatch = new cocos2d::CCSpriteBatchNode();
    criticalBatch->autorelease();
    criticalBatch->initWithTexture(m_160->getTextureForResource("training_critical.png"), 1);
    m_160->setCacheBatchNode("critical_cnt_batch", "", criticalBatch);
    GameLayer::shared()->addChild(3, 0x1004, criticalBatch);
    cocos2d::CCSpriteBatchNode* sgBatch = new cocos2d::CCSpriteBatchNode();
    sgBatch->autorelease();
    sgBatch->initWithTexture(m_160->getTextureForResource("battle_ui_sg.png"), 1);
    GameLayer::shared()->addChild(9, 0xf, sgBatch);
    m_160->setCacheBatchNode("ui_batch_sg", "", sgBatch);
    LayoutCache* focus = m_160->getLayoutCacheList()->getObject("enemy_change_focus");
    m_578 = GameSprite::init(m_160->getTextureForResource("battle_ui.png"), cocos2d::CCRect(1.0f, 120.0f, 320.0f, 60.0f));
    GameLayer::shared()->addChild(3, 0xdac, m_578);
    float focusOff = 0.0f;
    m_578->setPosition(focus->getX(), focus->getY() - 3.0f + focusOff);
    m_578->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
    TouchObject::setTouchPoint(9, focus->getX(), focus->getY(), focus->getWidth(), focus->getHeight(), 400);
    m_788 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("BraveBurstSlideMotion.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getLocalPath("BraveBurstSlideMotionAdd.sam"));
    m_788->setVisible(false);
    m_790 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("SuperBraveBurstSlideMotion.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getLocalPath("SuperBraveBurstSlideMotionAdd.sam"));
    m_790->setVisible(false);
    m_7a0 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("OverDriveSlideMotion3.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getLocalPath("OverDriveSlideMotionAdd3.sam"));
    m_7a0->setVisible(false);
    m_7a8 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("OverDriveSlideMotion2.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getLocalPath("OverDriveSlideMotionAdd2.sam"));
    m_7a8->setVisible(false);
    m_7b0 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("OverDriveSlideMotion1.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getLocalPath("OverDriveSlideMotionAdd1.sam"));
    m_7b0->setVisible(false);
    m_7b8 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("UltimateBraveBurstSlideMotion.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getLocalPath("UltimateBraveBurstSlideMotionAdd.sam"));
    m_7b8->setVisible(false);
    m_798 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("GuardSlideMotion.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getLocalPath("GuardSlideMotionAdd.sam"));
    m_798->setVisible(false);
    m_7e0 = SuperAnimList::shared()->addAnime(10, CommonUtils::getResourcePath("DualBraveBurstSlideMotion.sam"), 0.0f, 0.0f);
    m_7e0->setVisible(false);
    m_7d0 = SuperAnimList::shared()->addAnime(10, CommonUtils::getResourcePath("BondedBraveBurstSlideMotion.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getResourcePath("BondedBraveBurstSlideMotionAdd.sam"));
    m_7d0->setVisible(false);
    m_7d8 = SuperAnimList::shared()->addAnime(10, CommonUtils::getResourcePath("BondedSuperBraveBurstSlideMotion.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getResourcePath("BondedSuperBraveBurstSlideMotionAdd.sam"));
    m_7d8->setVisible(false);
    m_7e8 = SuperAnimList::shared()->addAnime(10, CommonUtils::getResourcePath("BondedBraveBurstNonUBBSlideMotion.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getResourcePath("BondedBraveBurstNonUBBSlideMotionAdd.sam"));
    m_7e8->setVisible(false);
    m_7f0 = SuperAnimList::shared()->addAnime(10, CommonUtils::getResourcePath("BondedSuperBraveBurstNonUBBSlideMotion.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getResourcePath("BondedSuperBraveBurstNonUBBSlideMotionAdd.sam"));
    m_7f0->setVisible(false);
    m_7f8 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("SuperBraveBurstOnlySlideMotion.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getLocalPath("SuperBraveBurstOnlySlideMotionAdd.sam"));
    m_7f8->setVisible(false);
    m_800 = SuperAnimList::shared()->addAnime(10, CommonUtils::getLocalPath("OverDriveSlideMotion4.sam"), 0.0f, 0.0f, 0, 30, CommonUtils::getLocalPath("OverDriveSlideMotionAdd4.sam"));
    m_800->setVisible(false);
    for (int i = 0; i < 6; i++) {
        std::string key = "frame";
        key += CommonUtils::IntToString(i + 1);
        LayoutCache* frame = m_160->getLayoutCacheList()->getObject(key);
        float frameOff = 0.0f;
        m_160->setSprite(uiBatch2, frame->getX(), frame->getY() + frameOff, cocos2d::CCRect(1.0f, 292.0f, 160.0f, 58.0f));
        BattleUnit* unit = ((BattleParty*)BASE_PARTY)->getBattleUnitWithPosition(i);
        if (unit) {
            setUnitPanel((PlayerUnit*)unit);
        } else {
            setUnitPanelNothing(i);
        }
    }
    if (BattleState::shared()->isPlayNewTrial()) {
        MissionMst* mission = MissionMstList::shared()->getObjectWithMissionID(UserState::shared()->getLastMissionID());
        if (mission) {
            TrialMissionMst* trial = TrialMissionMstList::shared()->getObject(mission->getMissionID());
            if (trial) {
                trial->getMaxReserveNum();
                trial->getMaxFriendNum();
            }
        }
    }
    LayoutCache* hpGage = m_160->getLayoutCacheList()->getObject("enemy_hp_gage");
    m_4c8 = new ProgressBar();
    cocos2d::CCTexture2D* hpGageTex = m_160->getTextureForResource("battle_ui.png");
    { GameSprite* gs = GameSprite::init(hpGageTex, cocos2d::CCRect(1.0f, 254.0f, 298.0f, 7.0f)); m_4c8->setBase(gs); }
    { GameSprite* gs = GameSprite::init(hpGageTex, cocos2d::CCRect(1.0f, 263.0f, 298.0f, 7.0f)); m_4c8->setBar(gs); }
    m_4c8->setSize(hpGage->getWidth(), hpGage->getHeight());
    float hpGageOff = 0.0f;
    m_4c8->setPosition(hpGage->getX(), hpGage->getY() - 1.0f + hpGageOff);
    m_4c8->setPercent(0.0f);
    m_4c8->addLayer(3, 0xdac);
    LayoutCache* shieldGage = m_160->getLayoutCacheList()->getObject("enemy_shield_hp_gage");
    m_818 = new ProgressBar();
    { cocos2d::CCTexture2D* tex = m_160->getTextureForResource("battle_ui.png"); GameSprite* gs = GameSprite::init(tex, cocos2d::CCRect(1.0f, 254.0f, 298.0f, 7.0f)); m_818->setBase(gs); }
    { cocos2d::CCTexture2D* tex = m_160->getTextureForResource("battle_ui_sg.png"); GameSprite* gs = GameSprite::init(tex, cocos2d::CCRect(1.0f, 263.0f, 298.0f, 7.0f)); m_818->setBar(gs); }
    m_818->setSize(shieldGage->getWidth(), shieldGage->getHeight());
    float shieldGageOff = 0.0f;
    m_818->setPosition(shieldGage->getX(), shieldGage->getY() - 1.0f + shieldGageOff);
    m_818->setPercent(0.0f);
    m_818->addLayer(3, 0xdac);
    LayoutCache* screenGage = m_160->getLayoutCacheList()->getObject("enemy_screen_hp_gage");
    m_820 = new ProgressBar();
    { cocos2d::CCTexture2D* tex = m_160->getTextureForResource("battle_ui.png"); GameSprite* gs = GameSprite::init(tex, cocos2d::CCRect(1.0f, 254.0f, 298.0f, 7.0f)); m_820->setBase(gs); }
    { cocos2d::CCTexture2D* tex = m_160->getTextureForResource("battle_ui_sg.png"); GameSprite* gs = GameSprite::init(tex, cocos2d::CCRect(1.0f, 263.0f, 298.0f, 7.0f)); m_820->setBar(gs); }
    m_820->setSize(screenGage->getWidth(), screenGage->getHeight());
    float screenGageOff = 0.0f;
    m_820->setPosition(screenGage->getX(), screenGage->getY() - 1.0f + screenGageOff);
    m_820->setPercent(0.0f);
    m_820->addLayer(3, 0xdac);
    LayoutCache* name = m_160->getLayoutCacheList()->getObject("enemy_name");
    float nameOff = 0.0f;
    m_4d8 = m_160->setStringLabel(3, "", name->getX() + name->getWidth() * 0.5f + 1.0f,
        name->getY() + name->getHeight() * 0.5f + 1.0f + nameOff, cocos2d::ccBLACK, 5, name->getFontSize(), 0xe10);
    m_4d0 = m_160->setStringLabel(3, "", name->getX() + name->getWidth() * 0.5f,
        name->getY() + name->getHeight() * 0.5f + nameOff, cocos2d::ccWHITE, 5, name->getFontSize(), 0xe10);
    LayoutCache* change = m_160->getLayoutCacheList()->getObject("enemy_change_focus");
    TouchObject::setTouchPoint(9, change->getX(), change->getY(), change->getWidth(), change->getHeight(), 400);
    if (GameLayer::getOffsetY() != 0.0f) {
        GameSprite* header = GameSprite::init(CommonUtils::getTextureForResource("battle_header_ip5.png"));
        float headerOff = 0.0f;
        header->setPosition(0.0f, GameLayer::getOffsetY() + headerOff);
        GameLayer::shared()->addChild(3, 0xfd2, header);
    }
    if (getType() == 1) {
        GameSprite* lockMark = GameSprite::init(CommonUtils::getTextureForResource("battle_target_mark.png"));
        (lockMark)->setVisible(false);
        ((PlayerParty*)BASE_PARTY)->setLockMark(lockMark);
        GameLayer::shared()->addChild(3, 0x7d0, lockMark);
        bool dispZel = isDispGetZel();
        bool dispKarma = isDispGetKarma();
        bool dispUnit = isDispGetUnit();
        if (BattleState::shared()->isPlayChallengeMission()) {
            LayoutCache* zel = m_160->getLayoutCacheList()->getObject("reward_zel");
            float zelX = zel->getX() + 122.0f;
            float zelY = zel->getY();
            m_530 = GameSprite::init(infoBatch->getTexture(), cocos2d::CCRect(254.0f, 77.0f, 79.0f, 19.0f));
            infoBatch->addChild(m_530);
            m_530->setPosition(zelX + zel->getWidth() * 0.5f, zelY + zel->getHeight() * 0.5f);
            m_530->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            m_528 = BitmapLabelEx::create(zelX + 20.0f, zelY + 3.0f, "0", fontInfoBatch, 0.8f, "battle_ui_font01.fnt", cocos2d::CCPoint(0.0f, 1.0f));
            GameLayer::shared()->addChild(3, m_528);
            updateChallengeHighScore();
            LayoutCache* karma = m_160->getLayoutCacheList()->getObject("reward_zel");
            float karmaX = karma->getX();
            float karmaY = karma->getY();
            m_520 = GameSprite::init(infoBatch->getTexture(), cocos2d::CCRect(254.0f, 59.0f, 79.0f, 19.0f));
            infoBatch->addChild(m_520);
            m_520->setPosition(karmaX + karma->getWidth() * 0.5f, karmaY + karma->getHeight() * 0.5f);
            m_520->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            m_518 = BitmapLabelEx::create(karmaX + 20.0f, karmaY + 3.0f, "0", fontInfoBatch, 0.8f, "battle_ui_font01.fnt", cocos2d::CCPoint(0.0f, 1.0f));
            GameLayer::shared()->addChild(3, m_518);
            m_678 = ChallengeBattleResultList::shared()->getTotalScore();
            if (m_678 != m_660) {
                updateChallengeScoreLabel();
                m_660 = m_678;
            }
            dispZel = false;
            dispKarma = false;
            dispUnit = false;
        }
        if (BattleState::shared()->isPlayRaidMission()) {
            int restTime = RaidRoomMissionInfo::shared()->getRestTime();
            RaidUtils::questTimeSet(m_160, 3, 188, 2, restTime);
            RaidUtils::questTimeCount(m_160, restTime);
            m_690 = restTime;
        UserDebugInfo::shared()->isDebugMode();
        GameSprite* numSprite = GameSprite::init(CommonUtils::getTextureForResource("raid_battle_number.png"));
        numSprite->setPosition(128.0f, 2.0f);
        GameLayer::shared()->addChild(3, numSprite);
        GameSprite* slash = GameSprite::init(CommonUtils::getTextureForResource("campaign_time_number_slash.png"));
        slash->setPosition(162.0f, 6.0f);
        GameLayer::shared()->addChild(3, slash);
        BitmapLabel* maxLabel = BitmapLabel::init(CommonUtils::IntToString(((MissionScene*)m_160)->getMaxBattleCnt()).c_str(), "campaign_time_number.fnt");
        maxLabel->setPosition(170.0f, 6.0f);
        maxLabel->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
        GameLayer::shared()->addChild(3, maxLabel);
        BitmapLabel* cntLabel = BitmapLabel::init("1", "campaign_time_number.fnt");
        cntLabel->setPosition(160.0f, 6.0f);
        cntLabel->setAnchorPoint(cocos2d::CCPoint(1.0f, 1.0f));
        GameLayer::shared()->addChild(3, cntLabel);
        m_160->setCacheBitmapLabel("raid_battle_cnt", "", cntLabel);
        RaidUtils::userInfoDraw(m_160, 5, 0, 0);
        TouchObject::setTouchPoint(5, 0.0f, 0.0f, 122.0f, 20.0f, 0x3f9);
        m_6c0 = SpriteButton::initForChangeSprite(3, 4.0f, 4.0f, 0x3fa,
            m_160->getTextureForResource("raid_unit_name_off_btn1.png"),
            m_160->getTextureForResource("raid_unit_name_off_btn2.png"));
        m_6c0->setTouchRect(0.0f, 0.0f, 28.0f, 28.0f);
        if (BattleState::shared()->getRaidPartyInfoDispFlg()) {
            slideInRaidPartyInfoLayer(0.0f);
        } else {
            slideOutRaidPartyInfoLayer(0.0f);
        }
            dispZel = false;
            dispKarma = false;
            dispUnit = false;
        }
        if (BattleState::shared()->isPlayGuildRaidMission()) {
        UserDebugInfo::shared()->isDebugMode();
        GameSprite* numSprite = GameSprite::init(CommonUtils::getTextureForResource("raid_battle_number.png"));
        numSprite->setPosition(128.0f, 2.0f);
        GameLayer::shared()->addChild(3, numSprite);
        GameSprite* slash = GameSprite::init(CommonUtils::getTextureForResource("campaign_time_number_slash.png"));
        slash->setPosition(162.0f, 6.0f);
        GameLayer::shared()->addChild(3, slash);
        BitmapLabel* maxLabel = BitmapLabel::init(CommonUtils::IntToString(((MissionScene*)m_160)->getMaxBattleCnt()).c_str(), "campaign_time_number.fnt");
        maxLabel->setPosition(170.0f, 6.0f);
        maxLabel->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
        GameLayer::shared()->addChild(3, maxLabel);
        BitmapLabel* cntLabel = BitmapLabel::init("1", "campaign_time_number.fnt");
        cntLabel->setPosition(160.0f, 6.0f);
        cntLabel->setAnchorPoint(cocos2d::CCPoint(1.0f, 1.0f));
        GameLayer::shared()->addChild(3, cntLabel);
        m_160->setCacheBitmapLabel("raid_battle_cnt", "", cntLabel);
            dispZel = false;
            dispKarma = false;
            dispUnit = false;
        }
        if (BattleState::shared()->isPlayCampaignMission()) {
            dispZel = false;
            dispKarma = false;
            dispUnit = false;
        }
        if (dispZel) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("reward_zel");
            m_4f0 = GameSprite::init(infoBatch->getTexture(), cocos2d::CCRect(162.0f, 59.0f, 79.0f, 17.0f));
            infoBatch->addChild(m_4f0);
            m_4f0->setPosition(lc->getX() + lc->getWidth() * 0.5f, lc->getY() + lc->getHeight() * 0.5f);
            m_4f0->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            m_4e8 = BitmapLabelEx::create(lc->getX() + 20.0f, lc->getY() + 3.0f, "0", fontInfoBatch, 0.8f, "battle_ui_font01.fnt", cocos2d::CCPoint(0.0f, 1.0f));
            GameLayer::shared()->addChild(3, m_4e8);
            if (UserDebugInfo::shared()->isDebugMode(0)) {
                TouchObject::setTouchPoint(9, lc->getX(), lc->getY(), lc->getWidth(), lc->getHeight(), 0x846);
                TouchObject::setTouchPoint(9, lc->getX(), lc->getY() + 40.0f, 20.0f, 20.0f, 0x848);
            }
            if (UserDebugInfo::shared()->isDebugMode(0) || BattleState::shared()->isPlayNewTrial()) {
                m_4e8->setVisible(false);
                m_4f0->setVisible(false);
            }
            updateRewardZel();
        }
        if (dispKarma) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("reward_karma");
            m_500 = GameSprite::init(infoBatch->getTexture(), cocos2d::CCRect(162.0f, 77.0f, 79.0f, 17.0f));
            infoBatch->addChild(m_500);
            m_500->setPosition(lc->getX() + lc->getWidth() * 0.5f, lc->getY() + lc->getHeight() * 0.5f);
            m_500->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            m_4f8 = BitmapLabelEx::create(lc->getX() + 20.0f, lc->getY() + 3.0f, "0", fontInfoBatch, 0.8f, "battle_ui_font01.fnt", cocos2d::CCPoint(0.0f, 1.0f));
            GameLayer::shared()->addChild(3, m_4f8);
            UserDebugInfo::shared()->isDebugMode();
            if (BattleState::shared()->isPlayNewTrial()) {
                m_4f8->setVisible(false);
                m_500->setVisible(false);
            }
            updateRewardKarma();
        }
        if (dispUnit) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("reward_unit");
            m_510 = GameSprite::init(infoBatch->getTexture(), cocos2d::CCRect(162.0f, 95.0f, 50.0f, 17.0f));
            infoBatch->addChild(m_510);
            m_510->setPosition(lc->getX() + lc->getWidth() * 0.5f, lc->getY() + lc->getHeight() * 0.5f);
            m_510->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            m_508 = BitmapLabelEx::create(lc->getX() + 18.0f, lc->getY() + 3.0f, "0", fontInfoBatch, 0.8f, "battle_ui_font01.fnt", cocos2d::CCPoint(0.0f, 1.0f));
            GameLayer::shared()->addChild(3, m_508);
            UserDebugInfo::shared()->isDebugMode();
            updateRewardUnit();
        }
    }
    {
        if (!isTutoPlaying() && isDispSparkAndCritical() && !BattleState::shared()->isPlayTrialMission() && !BattleState::shared()->isPlayRaidMission()
            && !BattleState::shared()->isPlayGuildRaidMission() && !BattleState::shared()->isPlayCampaignMission()) {
            m_710 = true;
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("reward_zel");
            float lcX = lc->getX();
            float lcY = lc->getY();
            float sparkX = lcX + 5.0f;
            float sparkY = lcY + 22.0f;
            m_718 = GameSprite::init(sparkBatch->getTexture());
            m_730 = GameSprite::init(criticalBatch->getTexture());
            sparkBatch->addChild(m_718);
            criticalBatch->addChild(m_730);
            m_718->setPosition(sparkX, sparkY);
            m_730->setPosition(sparkX + 80.0f, sparkY);
            m_718->setOpacity(0);
            m_730->setOpacity(0);
            float sparkW = sparkX + m_718->getWidth() + 5.0f;
            float critW = sparkX + m_730->getWidth() + 85.0f;
            float labelY = sparkY + 1.0f;
            m_720 = BitmapLabelEx::create(sparkW, labelY, "0", fontInfoBatch, 0.6f, "battle_ui_font01.fnt", cocos2d::CCPoint(0.0f, 1.0f));
            m_738 = BitmapLabelEx::create(critW, labelY, "0", fontInfoBatch, 0.6f, "battle_ui_font01.fnt", cocos2d::CCPoint(0.0f, 1.0f));
            GameLayer::shared()->addChild(3, m_720);
            GameLayer::shared()->addChild(3, m_738);
            m_720->setOpacity(0);
            m_738->setOpacity(0);
            m_720->setVisible(false);
            m_738->setVisible(false);
            m_720->updateStatus();
            m_738->updateStatus();
            updateSparkCount();
        }
        if (isDispMenuBtn()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("menu_btn");
            m_560 = SpriteButton::initForChangeSprite(3, lc->getX() + -8.0f, lc->getY(), 0x3e8,
                m_160->getTextureForResource("battle_menu_btn1.png"),
                m_160->getTextureForResource("battle_menu_btn2.png"), 0x1004);
            m_620 = m_560->getButtonY();
            if (isTutoPlaying()) {
                m_560->setIsEnable(false);
            }
            m_560->setIsVisible(false);
            m_560->setIsEnable(false);
        }
        if (BattleState::shared()->isPlayNewTrial()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("reward_zel");
            m_568 = SpriteButton::initForChangeSprite(3, lc->getX() + -15.0f, lc->getY() + -15.0f, 0x40c,
                m_160->getTextureForResource("trial2_chenge_btn1.png"),
                m_160->getTextureForResource("trial2_chenge_btn2.png"), 0x1004);
            m_62c = m_568->getButtonX();
        }
        LayoutCache* turnLc = m_160->getLayoutCacheList()->getObject("turn_label");
        float turnOff = 0.0f;
        m_830 = GraphicUtils::drawStringSingleLineFixLineSpace(3, "", turnLc->getX(), turnLc->getY() + turnOff, cocos2d::ccWHITE, 4, turnLc->getFontSize());
        m_830->retain();
        {
            char* flg = (char*)SaveUtils::loadUserDefaults("TURN_LABEL_MENU_FLG");
            bool visible;
            if (flg && *flg) {
                visible = strcmp(flg, "true") == 0;
            } else {
                SaveUtils::saveUserDefaults("TURN_LABEL_MENU_FLG", "true");
                visible = true;
            }
            m_830->setIsVisible(visible);
        }
        LayoutCache* hpLc = m_160->getLayoutCacheList()->getObject("hp_label");
        m_838 = GraphicUtils::drawStringSingleLineFixLineSpace(3, "", hpLc->getX(), hpLc->getY(), cocos2d::ccWHITE, 4, hpLc->getFontSize());
        m_838->changeZOrder(0xdad);
        m_838->retain();
        {
            char* flg = (char*)SaveUtils::loadUserDefaults("SHOW_HP_MENU_FLG");
            bool visible;
            if (flg && *flg) {
                visible = strcmp(flg, "true") == 0;
            } else {
                SaveUtils::saveUserDefaults("SHOW_HP_MENU_FLG", "true");
                visible = true;
            }
            m_838->setIsVisible(visible);
        }
        LayoutCache* subLc = m_160->getLayoutCacheList()->getObject("menu_btn");
        m_6c8[6] = SpriteButton::initForChangeSprite(3, subLc->getX() + -8.0f, subLc->getY() + -3.0f + subLc->getHeight() + 10.0f, 0x40b,
            m_160->getTextureForResource("sub_sss_r_btn1.png"),
            m_160->getTextureForResource("sub_sss_r_btn_going_end_label1.png"),
            m_160->getTextureForResource("sub_sss_r_btn2.png"),
            m_160->getTextureForResource("sub_sss_r_btn_going_end_label2.png"));
        if (FUNC_POUSE_BATTLE) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("auto_btn");
            float px = lc->getX();
            float py = lc->getY();
            GameSprite* pause = GameSprite::init(CommonUtils::getTextureForResource("sub_ss_btn1.png"));
            pause->setPosition(px - (pause->getWidth() + 10.0f), py);
            pause->setTag(0x402);
            pause->setVisible(false);
            GameLayer::shared()->getLayer(3)->addChild(pause, 0x1004);
            m_160->setCacheSprite("pauseButton", "pause", pause);
        }
        if (m_780) {
            cocos2d::CCTexture2D* odTex = m_160->getTextureForResource("battle_ui.png");
            LayoutCache* barLc = m_160->getLayoutCacheList()->getObject("overdrive_bar");
            m_758[0] = new ProgressBar();
            { GameSprite* gs = GameSprite::init(odTex, cocos2d::CCRect(1.0f, 499.0f, 298.0f, 5.0f)); m_758[0]->setBase(gs); }
            GameSprite* odBar = GameSprite::init(odTex, cocos2d::CCRect(1.0f, 492.0f, 298.0f, 5.0f));
            m_758[0]->setBar(odBar);
            m_758[0]->setBar(odBar);
            m_758[0]->setSize(barLc->getWidth(), barLc->getHeight());
            m_758[0]->setPosition(barLc->getX(), barLc->getY());
            m_758[0]->setPercent(0.0f);
            m_758[0]->addLayer(9, 0xdac);
            m_758[1] = new ProgressBar();
            { GameSprite* gs = GameSprite::init(odTex, cocos2d::CCRect(1.0f, 499.0f, 298.0f, 5.0f)); m_758[1]->setBase(gs); }
            GameSprite* grayBar = GameSprite::init(odTex, cocos2d::CCRect(1.0f, 668.0f, 298.0f, 5.0f));
            m_758[1]->setBar(grayBar);
            m_758[1]->setBar(grayBar);
            m_758[1]->setSize(barLc->getWidth(), barLc->getHeight());
            m_758[1]->setPosition(barLc->getX(), barLc->getY());
            m_758[1]->setPercent(0.0f);
            m_758[1]->addLayer(9, 0xdac);
            m_758[1]->setIsVisible(false);
            LayoutCache* frameLc = m_160->getLayoutCacheList()->getObject("overdrive_frame");
            m_778 = GameSprite::init(odTex, cocos2d::CCRect(1.0f, 506.0f, 309.0f, 9.0f));
            m_778->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            m_778->setPosition(frameLc->getX(), frameLc->getY());
            GameLayer::shared()->addChild(9, 0xdac, m_778);
            LayoutCache* frameLc2 = m_160->getLayoutCacheList()->getObject("overdrive_frame");
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath("BattleOverDriveBar_cgg.csv"));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getLocalPath("BattleOverDriveBar_cgs.csv"));
            cocos2d::CCTexture2D* barTex = CommonUtils::getTextureForLocal("BattleOverDriveBar.png");
            m_7c0 = new EdgeAnime();
            m_7c0->init(9, barTex, cgg, cgs, false);
            m_7c0->setPosition(frameLc2->getX() + -6.0f, frameLc2->getY() + -5.0f);
            m_7c0->setZorder(0xdac);
            m_7c0->setIsVisible(false);
            EdgeAnimeList::shared()->addAnime(m_7c0);
            LayoutCache* odLabelLc = m_160->getLayoutCacheList()->getObject("overdrive_label");
            m_768 = GameSprite::init(odTex, cocos2d::CCRect(148.0f, 480.0f, 98.0f, 11.0f));
            m_768->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            m_768->setPosition(odLabelLc->getX(), odLabelLc->getY());
            GameLayer::shared()->addChild(9, 0xdad, m_768);
            m_770 = GameSprite::init(odTex, cocos2d::CCRect(0.0f, 657.0f, 98.0f, 11.0f));
            m_770->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            m_770->setPosition(odLabelLc->getX(), odLabelLc->getY());
            m_770->setVisible(false);
            GameLayer::shared()->addChild(9, 0xdad, m_770);
            EdgeAnimeCgg* wordCgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath("BattleOverDriveBarWord_cgg.csv"));
            EdgeAnimeCgs* wordCgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getLocalPath("BattleOverDriveBarWord_cgs.csv"));
            cocos2d::CCTexture2D* wordTex = CommonUtils::getTextureForLocal("BattleOverDriveBarWord.png");
            m_7c8 = new EdgeAnime();
            m_7c8->init(9, wordTex, wordCgg, wordCgs, false);
            m_7c8->setPosition(odLabelLc->getX(), odLabelLc->getY());
            m_7c8->setZorder(0xdad);
            m_7c8->setIsVisible(false);
            m_7c8->setScaleX(m_7c8->getScaleX());
            m_7c8->setScaleY(m_7c8->getScaleY());
            EdgeAnimeList::shared()->addAnime(m_7c8);
        }
        if (BattleState::shared()->isPlayRaidMission()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("menu_btn");
            float rx = lc->getX() + 2.0f;
            float retreatOff = 0.0f;
            m_570 = SpriteButton::initForChangeSprite(3, rx + retreatOff, lc->getY() + 26.0f, 0x3f7,
                m_160->getTextureForResource("raid_battle_retreat_btn_1.png"),
                m_160->getTextureForResource("raid_battle_retreat_btn_2.png"), 0x1004);
            m_624 = m_570->getButtonX();
            GameLayer::shared()->setPosition(0x22, CommonUtils::getScreenWidth(), 0.0f);
            cocos2d::CCTexture2D* tabTex = CommonUtils::getTextureForResource("raid_battle_talk_tab_open.png");
            m_698 = GameSprite::init(tabTex);
            m_698->retain();
            m_628 = -24.0f;
            m_698->setPosition(-24.0f, 0.0f);
            GameLayer::shared()->addChild(0x22, 0x3e8, m_698);
            RaidInfo::shared()->setTalkTabOpenSprite(m_698);
            TouchObject::setTouchPoint(3, CommonUtils::getScreenWidth() + -32.0f, 140.0f, 32.0f, 80.0f, 0x3f8);
            m_6a8 = GameUtils::getCntBadgeIconRed(0);
            m_6a8->retain();
            GameLayer::shared()->addChild(0x22, 0x3ed, m_6a8);
            m_6b0 = GameUtils::getCntBadgeLabel(0);
            m_6b0->retain();
            GameLayer::shared()->addChild(0x22, 0x3ed, m_6b0);
            GameUtils::setCntBadge(0x22, -54.0f, 196.0f, 49.0f, 49.0f, m_6a8, m_6b0);
            updateTalkCnt();
        }
        if (BattleState::shared()->isPlayGuildRaidMission()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("menu_btn");
            float rx = lc->getX() + 2.0f;
            float retreatOff = 0.0f;
            m_570 = SpriteButton::initForChangeSprite(3, rx + retreatOff, lc->getY() + 26.0f, 0x3f7,
                m_160->getTextureForResource("raid_battle_retreat_btn_1.png"),
                m_160->getTextureForResource("raid_battle_retreat_btn_2.png"), 0x1004);
            m_624 = m_570->getButtonX();
        }
        float offsetY = GameLayer::getOffsetY();
        float ratio = offsetY / -44.0f;
        LayoutCache* itemArea = m_160->getLayoutCacheList()->getObject("item_area");
        {
            float ax = itemArea->getX();
            float ay = itemArea->getY();
            float aw = itemArea->getWidth();
            float ah = itemArea->getHeight();
            float fillOff = 0.0f;
            GraphicUtils::fillRect(9, ax, ay, aw, ah - GameLayer::getOffsetY() + fillOff, cocos2d::ccBLACK);
        }
        GameSprite* footerBase;
        if (offsetY != 0.0f) {
            footerBase = GameSprite::initWithSize(CommonUtils::getTextureForResource("battle_footer_base_ip5.png"), 320.0f, ratio * 98.5f);
            footerBase->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            float bx = itemArea->getX();
            float baseOff = 0.0f;
            float by = itemArea->getY() + 5.0f;
            footerBase->setPosition(bx, ratio * 15.0 + by + baseOff);
        } else {
            footerBase = new GameSprite();
            footerBase->initWithTexture(uiBatch->getTexture(), cocos2d::CCRect(19.0f, 426.0f, 54.0f, 20.0f));
        }
        GameLayer::shared()->addChild(0xa, 0, footerBase);
        cocos2d::CCTexture2D* footerTex = CommonUtils::getTextureForResource("battle_ui.png");
        if (offsetY != 0.0f) {
            m_748 = GameSprite::initWithSize(CommonUtils::getTextureForResource("battle_footer_frame_ip5.png"), 320.0f, 113.5f);
        } else {
            m_748 = GameSprite::init(footerTex, cocos2d::CCRect(1.0f, 355.0f, 320.0f, 69.0f));
        }
        m_748->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
        {
            float frameOff = 0.0f;
            m_748->setPosition(itemArea->getX(), itemArea->getY() + 4.0f + frameOff);
        }
        GameLayer::shared()->addChild(0xa, 6, m_748);
        LayoutCache* minArea = m_160->getLayoutCacheList()->getObject("item_area_minimum");
        if (offsetY != 0.0f) {
            m_750 = GameSprite::init((cocos2d::CCTexture2D*)nullptr);
            cocos2d::CCSpriteFrame* sf = cocos2d::CCSpriteFrame::createWithTexture(CommonUtils::getTextureForResource("battle_footer_frame_ip5.png"), cocos2d::CCRectZero);
            cocos2d::extension::CCScale9Sprite* s9 = cocos2d::extension::CCScale9Sprite::createWithSpriteFrame(sf, cocos2d::CCRect(11.0f, 26.0f, 298.0f, 80.0f));
            s9->setContentSize(cocos2d::CCSize(320.0f, 61.0f - offsetY));
            s9->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            m_750->addChild(s9);
            m_750->setPosition(minArea->getX(), minArea->getY());
            GameLayer::shared()->addChild(0xa, 6, m_750);
        } else {
            m_750 = GameSprite::init(footerTex, cocos2d::CCRect(1.0f, 531.0f, 320.0f, 61.0f));
            m_750->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            m_750->setPosition(minArea->getX(), minArea->getY());
            GameLayer::shared()->addChild(0xa, 6, m_750);
        }
        m_608 = new ScrlObjectList();
        m_608->setPageScrlFlg(true);
        m_608->setListDispWidth(310.0f);
        m_608->setListDispHeight(74.0f);
        m_608->setListPosition(6.0f, offsetY != 0.0f ? (float)(ratio * 15.0 + 412.0 + ratio * 16.0f) : 412.0f);
        m_608->setObjWidth(62.0f);
        m_608->setObjHeight(74.0f);
        m_608->setLoop(false);
        ((DbbInterfaceController*)&m_858)->initialise(m_608, m_750, m_748, footerBase, m_780);
        if (!getPlayerParty()->isDbbFusedUnitAvailable()) {
            m_858.m_c0->setVisible(false);
            m_858.m_68->setVisible(false);
            for (int i = 0; i < 10; i++) {
                m_858.m_70[i]->setVisible(false);
                m_858.m_c8[i]->setVisible(false);
            }
            m_858.m_11d = false;
        }
        float autoOff = 20.0f;
        for (int i = 0; i < 5; i++) {
            UserEquipItemInfo* item = GameUtils::getBattleEquipItemInfo(i);
            if (item) {
                addUserBattleItem(item->getItemID(), item->getItemNum(), item->getDispOrder(), false);
            } else {
                addUserBattleItem("", 0, 0, false);
            }
        }
        m_608->addLayer(0xa);
        updateItemIconList();
        {
            LayoutCache* field = m_160->getLayoutCacheList()->getObject("field_area");
            field->setSize(cocos2d::CCSize(field->getWidth(), field->getHeight()));
            m_180 = cocos2d::CCRect(field->getX(), field->getY(), field->getWidth(), field->getHeight());
        }
        {
            LayoutCache* area = m_160->getLayoutCacheList()->getObject("item_area");
            float areaX = area->getX();
            float areaOff = 0.0f;
            float areaY = area->getY() + areaOff;
            float areaW = area->getWidth();
            m_1d8 = cocos2d::CCRect(areaX, areaY, areaW, area->getHeight() - GameLayer::getOffsetY());
        }
        {
            LayoutCache* area = m_160->getLayoutCacheList()->getObject("item_area_minimum");
            float areaX = area->getX();
            float areaOff = 0.0f;
            float areaY = area->getY() + areaOff;
            float areaW = area->getWidth();
            m_230 = cocos2d::CCRect(areaX, areaY, areaW, area->getHeight() - GameLayer::getOffsetY());
        }
        {
            LayoutCache* area = m_160->getLayoutCacheList()->getObject("party_panel_area");
            float areaX = area->getX();
            float areaOff = 0.0f;
            float areaY = area->getY() + areaOff;
            float areaW = area->getWidth();
            m_288 = cocos2d::CCRect(areaX, areaY, areaW, area->getHeight());
            float ax = area->getX();
            float ay = area->getY() + areaOff;
            float aw = area->getWidth();
            GraphicUtils::fillRect(9, ax, ay, aw, area->getHeight(), 0, cocos2d::ccBLACK);
        }
        {
            LayoutCache* area = m_160->getLayoutCacheList()->getObject("subparty_panel_area");
            float areaX = area->getX();
            float areaOff = 0.0f;
            float areaY = area->getY() + areaOff;
            float areaW = area->getWidth();
            m_3d8 = cocos2d::CCRect(areaX, areaY, areaW, area->getHeight());
        }
        {
            LayoutCache* field = m_160->getLayoutCacheList()->getObject("field_area");
            float fy = field->getY();
            float textOff = 0.0f;
            float y = fy + field->getHeight() + -15.0f + textOff;
            m_2e0 = GraphicUtils::fillRect(0x13, 0.0f, y, m_160->getScreenWidth(), 15.0f, cocos2d::ccBLACK);
            m_2e8 = StringLabel::init("", m_160->getScreenWidth(), y + 7.5f, cocos2d::ccWHITE, 4, 0xc);
        }
        GameLayer::shared()->addChild(0x13, m_2e8);
        m_2e8->setVisible(false);
        m_2e0->setVisible(false);
        setBackGround();
        m_630 = GraphicUtils::fillRect(0xa, m_1d8.origin.x, m_1d8.origin.y, m_1d8.size.width, m_1d8.size.height, 0x78, 0x14, cocos2d::ccBLACK);
        m_638 = GraphicUtils::fillRect(0xa, m_230.origin.x, m_230.origin.y, m_230.size.width, m_230.size.height, 0x78, 0x14, cocos2d::ccBLACK);
        ((DbbInterfaceController*)&m_858)->initialiseItemMask(m_638, m_630);
        checkBattleSpeedButton();
        m_5a0 = false;
        LayoutCache* autoLc;
        if (FUNC_BATTLE_SPEED) {
            if (BattleState::shared()->isPlayRaidMission() || BattleState::shared()->isPlayGuildRaidMission()) {
                autoLc = m_160->getLayoutCacheList()->getObject("speedbattle_btn");
            } else {
                autoLc = m_160->getLayoutCacheList()->getObject("autobattle_btn");
            }
        } else {
            autoLc = m_160->getLayoutCacheList()->getObject("speedbattle_btn");
        }
        if (BattleState::shared()->isPlayRaidMission() || BattleState::shared()->isPlayGuildRaidMission()) {
            autoOff = 60.0f;
        }
        m_580 = SpriteButton::initForChangeSprite(3, autoLc->getX() - autoOff, autoLc->getY(), 0x849,
            m_160->getTextureForResource("battle_auto_btn1.png"),
            m_160->getTextureForResource("battle_auto_btn2.png"), 0x1004);
        m_580->setBitmalLabelScale(0.8f);
        {
            cocos2d::CCRect panel = getPartyPanelRect();
            m_590 = GraphicUtils::fillRect(0xb, panel.origin.x, panel.origin.y, panel.size.width, 480.0f - panel.origin.y - GameLayer::getOffsetY(), cocos2d::ccBLACK);
            m_590->retain();
            m_590->setOpacity(0x50);
                        m_598 = GraphicUtils::drawString(0xb, TextManager::shared()->getText("AUTO_BATTLE_TEXT"), 0.0f, autoLc->getY() + 10.0f, 320.0f, 240.0f, cocos2d::ccWHITE, 5, 0x22);
            m_598->retain();
            LayoutCache* frame1 = m_160->getLayoutCacheList()->getObject("frame1");
            LayoutCache* unitFace = m_160->getLayoutCacheList()->getObject("unit_face");
            float lineOff = 0.0f;
            for (int i = 0; i < 6; i++) {
                std::string key = "frame";
                key += CommonUtils::IntToString(i + 1);
                LayoutCache* frame = m_160->getLayoutCacheList()->getObject(key);
                float x = frame->getX() + (unitFace->getX() - frame1->getX());
                float y = frame->getY() + (unitFace->getY() - frame1->getY()) + 2.0f + lineOff;
                cocos2d::CCLabelTTF* label = cocos2d::CCLabelTTF::create("", "Arial Bold.ttf", 20.0f, cocos2d::CCSizeZero, cocos2d::kCCTextAlignmentCenter, cocos2d::kCCVerticalTextAlignmentCenter);
                label->cocos2d::CCNode::setPosition(CommonUtils::convertPosition(x + unitFace->getWidth() * 0.5f, y));
                label->setAnchorPoint(cocos2d::CCPoint(0.5f, 1.0f));
                GameLayer::shared()->addChild(0xb, label);
                label->setVisible(false);
                m_5a8[i] = label;
                label->retain();
            }
            cocos2d::CCActionInterval* blink = (cocos2d::CCActionInterval*)cocos2d::CCSequence::create(cocos2d::CCDelayTime::create(0.7f), cocos2d::CCFadeOut::create(0.3f), cocos2d::CCDelayTime::create(0.2f), cocos2d::CCFadeIn::create(0.3f), nullptr);
            m_598->runStringAction(cocos2d::CCRepeatForever::create(blink));
            m_598->setIsVisible(false);
            m_590->setVisible(false);
            m_588 = false;
            if (isTutoPlaying()) {
                m_580->setIsEnable(false);
            }
            if (!FUNC_AUTOBATTLE) {
                m_580->setIsEnable(false);
            }
        }
        if (FUNC_DISP_BATTLE_BUFF) {
            for (int i = 0; i < 6; i++) {
                cocos2d::CCRect r = ((BattleParty*)BASE_PARTY)->getPositionRect(i);
                TouchObject::setTouchPoint(2, r.origin.x, r.origin.y, r.size.width, r.size.height, 600 + i);
            }
        }
        m_6b8 = RaidRoomMissionInfo::shared()->getRestTime();
        m_688 = (long long)CommonUtils::getNowUnitxTime();
        if (m_6c8[6]) {
            bool repeat = MissionRepeatConfigInfo::shared()->getAutoRepeatFlg();
            static_cast<SpriteButton*>(m_6c8[6])->setIsVisible(repeat);
        }
        updateOverDriveBar();
    }
}
void MissionBattleManager::setAutoOptionButtonDispFlg(bool flg)
{
    if (!isEnableAutoBattle()) {
        m_700 = false;
        return;
    }
    if (!UserConfigInfo::shared()->getAutoOptionDispFlg()) {
        m_700 = false;
        return;
    }
    m_700 = flg;
}
void MissionBattleManager::setUnitPanelNothing(int i) {
    std::string name = "frame";
    name.append(CommonUtils::IntToString(i + 1));
    LayoutCache* c = static_cast<LayoutCache*>(static_cast<LayoutCacheList*>(m_160->getLayoutCacheList())->getObject(name));
    setUnitPanelNothing(i, c, true);
}
void MissionBattleManager::setUnitPanel(PlayerUnit* unit) {
    int pos = unit->getPartyPosition();
    std::string key = "frame";
    key += CommonUtils::IntToString(pos + 1);
    LayoutCacheList* list = m_160->getLayoutCacheList();
    LayoutCache* cache = list->getObject(key);
    setUnitPanel(unit, cache);
}
void MissionBattleManager::updateChallengeHighScore()
{
    if (m_528 == nullptr) {
        return;
    }
    long long score = getChallengeHighScore();
    if (m_668 == score) {
        return;
    }
    std::string text = "";
    text.append(CommonUtils::stringFormatLong(score, 7));
    m_528->updateString(std::string(text.c_str()));
    m_668 = score;
}
void MissionBattleManager::updateChallengeScore()
{
    m_678 = ChallengeBattleResultList::shared()->getTotalScore();
    if (m_678 != m_660) {
        updateChallengeScoreLabel();
        m_660 = m_678;
    }
}
void MissionBattleManager::drawRaidUserInfo()
{
    RaidUtils::userInfoDraw(m_160, 5, 0, 0);
}
void MissionBattleManager::initRaidPartyInfo()
{
    if (BattleState::shared()->getRaidPartyInfoDispFlg())
        slideInRaidPartyInfoLayer(0.0f);
    else
        slideOutRaidPartyInfoLayer(0.0f);
}
void MissionBattleManager::updateRewardZel()
{
    if (m_4e8 && static_cast<BitmapLabelEx*>(m_4e8)->isVisible()) {
        int zel = BattleRewardList::shared()->getZel();
        std::string text = "X";
        text += CommonUtils::stringFormat(zel, 5);
        static_cast<BitmapLabelEx*>(m_4e8)->updateString(text.c_str());
    }
}
void MissionBattleManager::updateRewardKarma()
{
    if (m_4f8 && static_cast<BitmapLabelEx*>(m_4f8)->isVisible()) {
        int karma = BattleRewardList::shared()->getKarma();
        std::string text = "X";
        text += CommonUtils::stringFormat(karma, 5);
        static_cast<BitmapLabelEx*>(m_4f8)->updateString(text.c_str());
    }
}
void MissionBattleManager::updateRewardUnit()
{
    if (m_508) {
        int count = BattleRewardList::shared()->getUnitCount();
        std::string text = "X";
        text += CommonUtils::stringFormat(count, 2);
        ((BitmapLabelEx*)m_508)->updateString(text.c_str());
    }
}
void MissionBattleManager::updateSparkCount()
{
    if (!isTurnInterval() && m_710) {
        if (m_720) {
            std::string s = CommonUtils::stringFormat(BattleLog::shared()->getTurnSparkCnt(), 1);
            m_720->updateString(s.c_str());
        }
        if (m_738 && m_168) {
            std::string s = CommonUtils::stringFormat(m_168->getTurnCriticalStock(), 1);
            m_738->updateString(s.c_str());
        }
    }
}
void MissionBattleManager::updateTalkCnt() {
    if (BattleState::shared()->isPlayRaidMission() && BattleState::shared()->isPlayGuildRaidMission()) {
        int n = UserChatLogInfoList::shared()->getNotReadCnt(RaidInfo::shared()->getLatestLogId());
        if (n > 99) {
            n = 99;
        }
        bool visible = false;
        if (n != 0) {
            cocos2d::CCLabelBMFont* label = static_cast<cocos2d::CCLabelBMFont*>(m_6b0);
            std::string s = CommonUtils::IntToString(n);
            label->setString(s.c_str());
            visible = true;
        }
        m_6b0->setVisible(visible);
        m_6a8->setVisible(visible);
    }
}
void MissionBattleManager::DbbInterfaceController::initialise(ScrlObjectList* list, GameSprite* a, GameSprite* b, GameSprite* c, bool flag)
{
    m_8 = list;
    m_10 = a;
    m_18 = b;
    m_20 = c;
    cocos2d::CCArray* children;
    if (flag)
        children = a->getChildren();
    else
        children = b->getChildren();
    if (children)
        m_60 = static_cast<cocos2d::CCNode*>(children->objectAtIndex(0))->getContentSize().height;
    else if (flag)
        m_60 = a->getContentSize().height;
    else
        m_60 = b->getContentSize().height;
    float y = 0.0f;
    if (!UserInfo::shared()->isTutoPlaying())
        y = m_60;
    offsetItemBarY(y);

    cocos2d::CCSpriteBatchNode* batch = m_0->getBattleScene()->getCacheBatchNode(std::string("ui_batch_sg"), std::string());
    LayoutCache* lcMin = m_0->getBattleScene()->getLayoutCacheList()->getObject(std::string("item_area_minimum"));
    LayoutCache* lcArea = m_0->getBattleScene()->getLayoutCacheList()->getObject(std::string("item_area"));
    m_28 = GameSprite::init(CommonUtils::getTextureForResource(std::string("DBB_bg.png")));

    float oy = 0.0f;
    if (flag)
        m_28->setPosition(lcMin->getX(), lcMin->getY());
    else
        m_28->setPosition(lcArea->getX(), oy + (lcArea->getY() + 4.0f));
    m_28->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
    GameLayer::shared()->addChild(9, 1, m_28);
    m_38 = SpriteButton::initForChangeSprite(9, 0.0f, 0.0f, 0x84f, batch, cocos2d::CCRect(1.0f, 125.0f, 50.0f, 50.0f), cocos2d::CCRect(51.0f, 125.0f, 50.0f, 50.0f));
    SpriteButton* s38 = m_38;
    float bx = 0.0f;
    bx += s38->getContentSize().width * 0.25f;
    float by = 425.0f - GameLayer::getOffsetY() * 0.5f;
    s38->updatePosition(bx, by);
    initDbbBar();
    m_30 = SpriteButton::initForChangeSprite(9, 0.0f, 0.0f, 0x850, batch, cocos2d::CCRect(101.0f, 125.0f, 50.0f, 50.0f), cocos2d::CCRect(151.0f, 125.0f, 50.0f, 50.0f));
    float ax = 0.0f;
    m_30->updatePosition(ax + ((float)m_0->getBattleScene()->getScreenWidth() + m_30->getContentSize().width * -1.25f), 425.0f - GameLayer::getOffsetY() * 0.5f);
    m_40 = SpriteButton::initForChangeSprite(10, 0.0f, 0.0f, 0x851,
        m_0->getBattleScene()->getTextureForResource(std::string("item_hide_btn1.png")),
        m_0->getBattleScene()->getTextureForResource(std::string("item_hide_btn2.png")), 0x1004);
    float off = 0.0f;
    if (flag)
        off = m_40->getContentSize().height * 0.5f;
    float ny = m_28->getPositionY();
    float yy = ny + m_28->getContentSize().height - off;
    m_40->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
    m_40->updatePosition(0.0f, yy);
    m_40->setIsVisible(false);
    m_40->setIsEnable(false);
    if (m_0->isTutoPlaying()) {
        m_28->setVisible(false);
        m_30->setIsVisible(false);
        m_38->setIsVisible(false);
    }
}
void MissionBattleManager::DbbInterfaceController::disableHideEntireDbbBar(bool b) {
    m_c0->setVisible(b);
    m_68->setVisible(b);
    for (unsigned int i = 0; i < 10; i++) {
        m_70[i]->setVisible(b);
        m_c8[i]->setVisible(b);
    }
    m_11d = b;
    if (b)
        m_0->updateDbbGauge();
}
void MissionBattleManager::addUserBattleItem(std::string id, int a, int b, bool c)
{
    ItemMst* mst = ItemMstList::shared()->getObject(id);
    if (mst) {
        BattleItemMenuIcon* icon = new BattleItemMenuIcon();
        icon->setItemID(id);
        icon->setItemNum(a);
        icon->setDispOrder(b);
        icon->setObjTag(b + 500);
        icon->setThumZorder(7);
        icon->setNameZorder(9);
        icon->setLabelOffset(GameLayer::getOffsetY() / -44.0f * 13.0f);
        if (!id.empty()) {
            cocos2d::CCSpriteBatchNode* batch = m_160->getCacheBatchNode(std::string("ui_batch"), std::string());
            GameSprite* sprite = new GameSprite();
            cocos2d::CCTexture2D* tex = batch->getTexture();

            sprite->initWithTexture(tex, cocos2d::CCRect(19.0f, 426.0f, 54.0f, 20.0f));
            GameLayer::shared()->addChild(10, sprite);
            sprite->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.0f));
            icon->setStandSprite(sprite);
        }
        m_608->addObject(icon);
        if (c)
            m_608->addLayer(10);
        m_608->update();
    }
}
void MissionBattleManager::updateItemArrow() {  }
void MissionBattleManager::updateItemIconList()
{
    for (int i = 0; i < m_608->getCount(); i++) {
        BattleItemMenuIcon* icon = static_cast<BattleItemMenuIcon*>(m_608->getObject(i));
        UserEquipItemInfo* info = GameUtils::getBattleEquipItemInfo(icon->getDispOrder());
        if (info != nullptr) {
            icon->setItemNum(info->getItemNum());
            icon->updateItemNum();
            bool enabled = isEnableItem(info->getItemID());
            icon->setThumMaskVisible(!enabled);
        }
    }
}
void MissionBattleManager::setTickerVisible(bool v)
{
    m_2e8->setVisible(v);
    m_2e0->setVisible(v);
}
void MissionBattleManager::DbbInterfaceController::initialiseItemMask(GameSprite* a, GameSprite* b)
{
    m_50 = a;
    m_58 = b;
    a->setPositionY(a->getPositionY() + m_60);
    m_58->setPositionY(m_58->getPositionY() + m_60);
}
void MissionBattleManager::checkBattleSpeedButton()
{
    if (!FUNC_BATTLE_SPEED) {
        return;
    }
    void* mission = MissionMstList::shared()->getObjectWithMissionID(m_460);
    if (BattleState::shared()->isPlayRaidMission()) {
        return;
    }
    bool guild = BattleState::shared()->isPlayGuildRaidMission();
    if (!mission || guild) {
        return;
    }
    void* excluded = ExcludedDungonMissionMstList::shared()->getObjectWithMissionID(m_460);
    if (excluded) {
        return;
    }
    int speed = UserConfigInfo::shared()->getBattleSpeed();
    int n = 1;
    if (speed >= 1 && speed <= 3) {
        n = isTutoPlaying() ? 1 : speed;
    }
    m_600 = n;
    m_5e8 = initBattleSpeedBtn(1);
    m_5f0 = initBattleSpeedBtn(2);
    m_5f8 = initBattleSpeedBtn(3);
    refreshBattleSpeedBtn();
    if (isTutoPlaying()) {
        m_5e8->setIsVisible(false);
        m_5f0->setIsVisible(false);
        m_5f8->setIsVisible(false);
    }
}
void MissionBattleManager::updateAutoBattleBtn() {  }
void MissionBattleManager::updateQuestRepeatBtn() {
    if (m_6c8[6]) {
        bool flg = MissionRepeatConfigInfo::shared()->getAutoRepeatFlg();
        static_cast<SpriteButton*>(m_6c8[6])->setIsVisible(flg);
    }
}
void MissionBattleManager::setGlowElemUnits()
{
    BattleParty* party = BattleState::shared()->getPlayerParty();
    for (int i = 0; i < 6; i++) {
        PlayerUnit* unit = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(i));
        if (!unit) {
            setUnitPanelNothing(i);
            continue;
        }
        int omniLvl = 0;
        int omniElem = 0;
        if (party) {
            omniLvl = party->getOmniPardigmElementLvl();
            omniElem = party->getOmniPardigmElement();
        }
        UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(unit->getUserUnitID());
        if (omniLvl >= 1 && omniElem >= 1 && info && info->getElement() == omniElem && !unit->isFriend()) {
            unit->setEnableGlowElemIcon(true);
            setGlowIcon(unit);
        }
    }
}
void MissionBattleManager::setGlowIcon(PlayerUnit* u) {
    if (!u->getElemIcon())
        return;
    int pos = u->getPartyPosition();
    std::string name = "frame";
    name.append(CommonUtils::IntToString(pos + 1));
    LayoutCache* c1 = static_cast<LayoutCache*>(static_cast<LayoutCacheList*>(m_160->getLayoutCacheList())->getObject(name));
    LayoutCache* c2 = static_cast<LayoutCache*>(static_cast<LayoutCacheList*>(m_160->getLayoutCacheList())->getObject("frame1"));
    LayoutCache* c3 = static_cast<LayoutCache*>(static_cast<LayoutCacheList*>(m_160->getLayoutCacheList())->getObject("unit_elem"));
    float x1 = c1->getX();
    float x3 = c3->getX();
    float x2 = c2->getX();
    float y1 = c1->getY();
    float y3 = c3->getY();
    float y2 = c2->getY();
    if (u->getEnableGlowElemIcon()) {
        float px = x1 + (x3 - x2) + 7.0f;
        float py = 0.0f;
        py += y1 + (y3 - y2) + 7.0f;
        if (u->getGlowElemIcon())
            u->getGlowElemIcon()->remove();
        SuperAnimEx* g = static_cast<SuperAnimEx*>(SuperAnimList::shared()->addAnime(9, CommonUtils::getLocalPath("paradigm_glow.sam"), px, py));
        g->setZorder(100);
        u->setGlowElemIcon(g);
        u->setGlowElemIconVisible(true);
    }
}
void MissionBattleManager::updateRaidBattleCnt(int cnt) {
    std::string s = CommonUtils::IntToString(cnt);
    cocos2d::CCLabelBMFont* label = reinterpret_cast<cocos2d::CCLabelBMFont*>(
        reinterpret_cast<GameScene*>(m_160)->getCacheBitmapLabel(std::string("raid_battle_cnt"), std::string()));
    if (label) {
        label->setString(s.c_str());
    }
}
void MissionBattleManager::disableUnitPanel(PlayerUnit* a0) {
    std::string idx = CommonUtils::IntToString(a0->getPartyPosition());
    std::string key = getUnitCacheKey(a0);
    GameSprite* s;
    s = m_160->getCacheSprite(std::string("unit_panel_frame"), idx);
    s->setVisible(false);
    s = m_160->getCacheSprite(std::string("panel_nothing"), idx);
    s->setVisible(false);
    s = m_160->getCacheSprite(std::string("panel_mask"), idx);
    s->setVisible(false);
    s = m_160->getCacheSprite(std::string("panel_off_frame"), idx);
    if (s) s->setVisible(false);
    s = m_160->getCacheSprite(std::string("unit_panel_frame_DBB"), idx);
    if (s) s->setVisible(false);
    ArenaUnit* arena = &static_cast<ArenaUnit&>(*a0);
    arena->getThum()->setVisible(false);
    a0->setElemIconVisible(false);
    a0->setElemOffIconVisible(false);
    a0->setGlowElemIconVisible(false);
    arena->getHpGage()->setIsVisible(false);
    arena->getSkillGageBase()->setVisible(false);
    arena->getSkillLabelSprite()->setVisible(false);
    arena->setSkillUIVisible(false);
    a0->getDeadSprite()->setVisible(false);
    a0->getDeadMaskSprite()->setVisible(false);
    a0->setUnitOffFrameVisible(false);
    a0->setTurnOffFrameVisible(false);
    cocos2d::CCNode* l;
    l = m_160->getCacheStringLabel(key, std::string("unit_name"));
    l->setVisible(false);
    l = m_160->getCacheBitmapLabelEx(key, std::string("hp_num"));
    l->setVisible(false);
    s = m_160->getCacheSprite(key, std::string("st_base"));
    s->setVisible(false);
    GameSprite* s3 = nullptr;
    if (a0->getIsLeader()) {
        s3 = m_160->getCacheSprite(std::string("leaderUnit"), std::string("LFicon"));
    } else if (a0->isFriend()) {
        s3 = m_160->getCacheSprite(std::string("friendUnit"), std::string("LFicon"));
    }
    if (s3) {
        s3->setVisible(false);
        s3->setOpacity(0);
    }
    l = m_160->getCacheStringLabel(key, std::string("dbb_shard_turn_label"));
    l->setVisible(false);
}
std::string MissionBattleManager::getUnitCacheKey(PlayerUnit* unit) {
    std::string key = unit->getUserUnitID() + "_" + CommonUtils::IntToString(unit->m_uID);
    if (unit->isGuest()) {
        key = "g_" + unit->getGuestID();
    }
    return key;
}
void MissionBattleManager::setUnitPanelVisible(bool visible)
{
    PlayerUnit* u0 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(0));
    setUnitPanelVisible(u0, 0, u0 != nullptr && visible);
    PlayerUnit* u1 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(1));
    setUnitPanelVisible(u1, 1, u1 != nullptr && visible);
    PlayerUnit* u2 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(2));
    setUnitPanelVisible(u2, 2, u2 != nullptr && visible);
    PlayerUnit* u3 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(3));
    setUnitPanelVisible(u3, 3, u3 != nullptr && visible);
    PlayerUnit* u4 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(4));
    setUnitPanelVisible(u4, 4, u4 != nullptr && visible);
    PlayerUnit* u5 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(5));
    setUnitPanelVisible(u5, 5, u5 != nullptr && visible);
}
__attribute__((always_inline)) static inline GameSprite* findPanelSprite(GameScene* const& scene, const char* name, const std::string& key)
{
    return scene->getCacheSprite(name, key);
}
static inline bool existPanelNothing(GameScene* const& scene, int idx)
{
    const std::string& num = CommonUtils::IntToString(idx);
    return scene->getCacheSprite("panel_nothing", num) != nullptr;
}
void MissionBattleManager::setUnitPanelVisible(PlayerUnit* u, int idx, bool v)
{
    std::string key = CommonUtils::IntToString(idx);
    setUnitPanelNothingVisible(idx, !v);
    if (!existPanelNothing(m_160, idx))
        setUnitPanelNothing(idx);
    findPanelSprite(m_160, "panel_nothing", key)->setVisible(!v);
    findPanelSprite(m_160, "panel_mask", key)->setVisible(!v);
    GameSprite* frame = findPanelSprite(m_160, "panel_off_frame", key);
    if (frame != nullptr)
        frame->setVisible(!v);
    if (u != nullptr)
        setUnitPanelUIVisible(u, v);
}
void MissionBattleManager::setUnitPanelVisible(PlayerUnit* unit, bool visible)
{
    setUnitPanelVisible(unit, unit->getPartyPosition(), visible);
}
static inline void* findPanelNothing(GameScene* const& scene, int id)
{
    std::string name = CommonUtils::IntToString(id);
    return scene->getCacheSprite(std::string("panel_nothing"), name);
}
void MissionBattleManager::setUnitPanelNothingVisible(int id, bool visible)
{
    std::string idA = CommonUtils::IntToString(id);
    auto s1 = findPanelNothing(m_160, id);
    if (s1 == nullptr)
        setUnitPanelNothing(id);
    auto s2 = static_cast<cocos2d::CCNode*>(m_160->getCacheSprite(std::string("panel_nothing"), idA));
    s2->setVisible(visible);
    auto s3 = static_cast<cocos2d::CCNode*>(m_160->getCacheSprite(std::string("panel_mask"), idA));
    s3->setVisible(visible);
    auto s4 = static_cast<cocos2d::CCNode*>(m_160->getCacheSprite(std::string("panel_off_frame"), idA));
    if (s4 != nullptr)
        s4->setVisible(visible);
}
bool MissionBattleManager::existUnitPanelNothing(int id)
{
    std::string key = CommonUtils::IntToString(id);
    void* s = m_160->getCacheSprite(std::string("panel_nothing"), key);
    return s != nullptr;
}
void MissionBattleManager::setUnitPanelUIVisible(PlayerUnit* unit, bool visible)
{
    std::string key = getUnitCacheKey(unit);
    std::string pos = CommonUtils::IntToString(reinterpret_cast<BattleUnit*>(unit)->getPartyPosition());
    if (visible) {
        if (getPlayerParty()->getLockTarget())
            unit->setElemMatchIcon(getPlayerParty()->getLockTarget()->getElement());
    } else {
        unit->offElemMatchIcon();
    }
    ArenaUnit& arena = *unit;
    arena.getThum()->setVisible(visible);
    unit->setElemIconVisible(visible);
    unit->setGlowElemIconVisible(visible);
    if (!visible)
        unit->setElemOffIconVisible(false);
    arena.getHpGage()->setIsVisible(visible);
    arena.getSkillGage()->setIsVisible(visible);
    arena.getSkillGageBase()->setVisible(visible);
    arena.getSkillLabelSprite()->setVisible(visible);
    bool dead = reinterpret_cast<BattleUnit*>(unit)->isDead();
    CCSprite* deadSprite = (cocos2d::CCSprite*)unit->getDeadSprite();
    if (dead && visible) {
        deadSprite->setVisible(true);
        unit->getDeadMaskSprite()->setVisible(true);
        unit->setUnitOffFrameVisible(false);
        unit->setTurnOffFrameVisible(true);
        arena.getExtraSkillLabelSprite()->setVisible(true);
        unit->setElemIconVisible(false);
        unit->setGlowElemIconVisible(false);
        unit->setElemOffIconVisible(true);
    } else {
        deadSprite->setVisible(false);
        unit->getDeadMaskSprite()->setVisible(false);
        unit->setUnitOffFrameVisible(false);
        unit->setTurnOffFrameVisible(false);
        arena.getExtraSkillLabelSprite()->setVisible(false);
    }
    CCSprite* mask = unit->getDeadMaskSprite();
    if (mask) {
        mask->setOpacity(100);
        mask->stopAllActions();
    }
    CCNode* label = m_160->getCacheStringLabel(key, "unit_name");
    if (!label)
        label = m_160->getCacheStringLabel(pos, "unit_name_pos");
    label->setVisible(visible);
    CCNode* hp = arena.getHpLabel();
    if (!hp)
        hp = m_160->getCacheBitmapLabelEx(pos, "hp_num_pos");
    hp->setVisible(visible);
    CCNode* base = m_160->getCacheSprite(key, "st_base");
    if (!base)
        base = m_160->getCacheSprite(pos, "st_base_pos");
    base->setVisible(visible);
    CCSprite* icon = NULL;
    if (reinterpret_cast<BattleUnit*>(unit)->getIsLeader())
        icon = m_160->getCacheSprite("leaderUnit", "LFicon");
    else if (reinterpret_cast<BattleUnit*>(unit)->isFriend())
        icon = m_160->getCacheSprite("friendUnit", "LFicon");
    if (icon) {
        icon->setVisible(visible);
        if (visible)
            icon->setOpacity(255);
        else
            icon->setOpacity(0);
    }
    unit->updateHp(visible);
    unit->refreshSkillGageVisible(visible);
    if (!visible)
        arena.getBgRed()->setVisible(false);
    CCNode* dbb = m_160->getCacheStringLabel(key, "dbb_shard_turn_label");
    if (dbb)
        dbb->setVisible(false);
}
void MissionBattleManager::setSubUnitPanelVisible(int a0, bool a1, bool a2) {
    std::string key = m_160->getCacheString(std::string("sub_unit_panel_party_pos"), CommonUtils::IntToString(a0));
    PlayerUnit* unit = (PlayerUnit*)m_168->getReserveBattleUnitWithPosition(CommonUtils::StrToInt(key));
    if (!unit) {
        unit = (PlayerUnit*)m_168->getBattleUnitWithPosition(CommonUtils::StrToInt(key));
    }
    if (unit) {
        setSubUnitPanelVisible(unit, a0, a1, a2);
    }
}
void MissionBattleManager::setSubUnitPanelVisible(PlayerUnit* unit, int idx, bool visible, bool flag) {
    std::string key = CommonUtils::IntToString(idx);
    std::string frameKey = "sub_frame";
    frameKey += CommonUtils::IntToString(idx + 1);
    LayoutCacheList* list = getBattleScene()->getLayoutCacheList();
    bool hide = !visible && flag;
    LayoutCache* lc = list->getObject(frameKey);
    setSubUnitPanelNothingVisible(idx, lc, hide);

    GameSprite* frame = m_160->getCacheSprite(std::string("sub_unit_panel_frame"), key);
    bool show = visible || flag;
    if (frame) {
        frame->setVisible(show);
    }
    GameSprite* dbb = m_160->getCacheSprite(std::string("sub_unit_panel_frame_DBB"), key);
    if (dbb) {
        if (unit && unit->getDbbBondedUserUnitId().length() > 0) {
            frame->setVisible(false);
        }
        dbb->setVisible(show);
    }

    GameSprite* mask = m_160->getCacheSprite(std::string("sub_panel_mask"), key);
    if (mask) {
        mask->setVisible(hide);
    }
    GameSprite* off = m_160->getCacheSprite(std::string("sub_panel_off_frame"), key);
    if (off) {
        off->setVisible(false);
    }
    if (unit) {
        setUnitPanelUIVisible(unit, visible);
        ArenaUnit* arena = &static_cast<ArenaUnit&>(*unit);
        GameSprite* icon = arena->getSummonNotImage();
        icon->setVisible(false);
        StringLabelList* label = arena->getSummonLimitLabel();
        label->setIsVisible(false);
        if (visible) {
            bool canChange = unit->getRestChangeLimit() > 0;
            icon->setVisible(canChange);
            label->setIsVisible(canChange);
            if (unit->isDead()) {
                icon->setVisible(false);
                label->setIsVisible(false);
            }
        }
    }
}
void MissionBattleManager::setSubUnitPanelVisible(PlayerUnit* unit, bool a, bool b)
{
    std::string key = m_160->getCacheString(std::string("sub_unit_panel_disp_idx"), CommonUtils::IntToString(unit->getPartyPosition()));
    if (!key.empty())
        setSubUnitPanelVisible(unit, CommonUtils::StrToInt(key), a, b);
}
static inline bool hasNothing(GameScene* const& g, int idx) {
    std::string k2 = CommonUtils::IntToString(idx);
    return g->getCacheSprite("sub_panel_nothing", k2) != nullptr;
}
void MissionBattleManager::setSubUnitPanelNothingVisible(int idx, LayoutCache* cache, bool visible)
{
    std::string key = CommonUtils::IntToString(idx);
    if (!hasNothing(m_160, idx)) {
        setSubUnitPanelNothing(idx, cache, visible);
    }
    GameSprite* b = m_160->getCacheSprite("sub_panel_nothing", key);
    b->setVisible(visible);
    GameSprite* c = m_160->getCacheSprite("sub_panel_mask", key);
    if (c != nullptr) {
        c->setVisible(visible);
    }
    GameSprite* d = m_160->getCacheSprite("sub_panel_off_frame", key);
    if (d != nullptr) {
        d->setVisible(visible);
    }
}
bool MissionBattleManager::existSubUnitPanelNothing(int i)
{
    std::string key = CommonUtils::IntToString(i);
    return m_160->getCacheSprite(std::string("sub_panel_nothing"), key) != nullptr;
}
void MissionBattleManager::setSubUnitPanelNothing(int a0, LayoutCache* a1, bool a2) {
    cocos2d::CCSpriteBatchNode* batch = m_160->getCacheBatchNode(std::string("frame_batch"), std::string());
    std::string idx = CommonUtils::IntToString(a0);
    GameSprite* sprite = m_160->getCacheSprite(std::string("sub_panel_nothing"), idx);
    if (!sprite) {
        sprite = GameSprite::init(CommonUtils::getTextureForResource(std::string("battle_nothing.png")));
        sprite->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        sprite->setScale(0.5f);
        float x = a1->getX() + a1->getWidth() * 0.5f;
        float y = a1->getY() + a1->getHeight() * 0.5f;
        sprite->setPosition(x, y);
        GameLayer::shared()->addChild(9, 15, sprite);
    }
    m_160->setCacheSprite(std::string("sub_panel_nothing"), idx, sprite);
    sprite->setVisible(a2);

    GameSprite* mask = m_160->getCacheSprite(std::string("sub_panel_mask"), idx);
    if (!mask) {
        float x = a1->getX();
        float y = a1->getY() + 0.0f;
        mask = GameScene::setSprite(batch, x, y, cocos2d::CCRect(1.0f, 61.0f, 160.0f, 58.0f));
        m_160->setCacheSprite(std::string("sub_panel_mask"), idx, mask);
    }
    mask->setVisible(a2);

    GameSprite* frame = m_160->getCacheSprite(std::string("sub_panel_off_frame"), idx);
    if (!frame) {
        float x = a1->getX();
        float y = a1->getY() + 0.0f;
        frame = GameScene::setSprite(batch, x, y, 15, cocos2d::CCRect(163.0f, 295.0f, 160.0f, 58.0f));
        m_160->setCacheSprite(std::string("sub_panel_off_frame"), idx, frame);
    }
    frame->setVisible(a2);
}
bool MissionBattleManager::existUnitPanel(int id) {
    std::string idStr = CommonUtils::IntToString(id);
    return reinterpret_cast<GameScene*>(m_160)->getCacheSprite(std::string("unit_panel_frame"), idStr) != nullptr;
}
bool MissionBattleManager::existSubUnitPanel(int a0) {
    std::string idx = CommonUtils::IntToString(a0);
    return m_160->getCacheSprite(std::string("sub_unit_panel_frame"), idx) != nullptr;
}
void MissionBattleManager::setUnitPanelNothing(int a0, LayoutCache* a1, bool a2) {
    cocos2d::CCSpriteBatchNode* batch = m_160->getCacheBatchNode(std::string("frame_batch"), std::string());
    std::string idx = CommonUtils::IntToString(a0);
    GameSprite* sprite = m_160->getCacheSprite(std::string("panel_nothing"), idx);
    if (!sprite) {
        sprite = GameSprite::init(CommonUtils::getTextureForResource(std::string("battle_nothing.png")));
        sprite->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        sprite->setScale(0.5f);
        float x = a1->getX() + a1->getWidth() * 0.5f;
        float y = 0.0f;
        y += a1->getY() + a1->getHeight() * 0.5f;
        sprite->setPosition(x, y);
        GameLayer::shared()->addChild(9, 15, sprite);
    }
    m_160->setCacheSprite(std::string("panel_nothing"), idx, sprite);
    sprite->setVisible(a2);

    GameSprite* mask = m_160->getCacheSprite(std::string("panel_mask"), idx);
    if (!mask) {
        float x = a1->getX();
        float y = a1->getY() + 0.0f;
        mask = GameScene::setSprite(batch, x, y, cocos2d::CCRect(1.0f, 61.0f, 160.0f, 58.0f));
    }
    m_160->setCacheSprite(std::string("panel_mask"), idx, mask);
    mask->setVisible(a2);

    GameSprite* frame = m_160->getCacheSprite(std::string("panel_off_frame"), idx);
    if (!frame) {
        float x = a1->getX();
        float y = a1->getY() + 0.0f;
        frame = GameScene::setSprite(batch, x, y, 15, cocos2d::CCRect(163.0f, 295.0f, 160.0f, 58.0f));
    }
    m_160->setCacheSprite(std::string("panel_off_frame"), idx, frame);
    frame->setVisible(a2);
}
void MissionBattleManager::setUnitPanel(PlayerUnit* unit, LayoutCache* layout) {
    int pos = unit->getPartyPosition();
    LayoutCache* base = m_160->getLayoutCacheList()->getObject("frame1");
    cocos2d::CCSpriteBatchNode* frameBatch = m_160->getCacheBatchNode(std::string("frame_batch"), std::string());
    cocos2d::CCSpriteBatchNode* uiBatch = m_160->getCacheBatchNode(std::string("ui_batch"), std::string());
    cocos2d::CCSpriteBatchNode* bbBarBatch = m_160->getCacheBatchNode(std::string("bb_bar_batch"), std::string());
    cocos2d::CCSpriteBatchNode* bbBgBatch = m_160->getCacheBatchNode(std::string("bb_bg_batch"), std::string());
    cocos2d::CCSpriteBatchNode* sbbBarBatch = m_160->getCacheBatchNode(std::string("sbb_bar_batch"), std::string());
    cocos2d::CCSpriteBatchNode* sbbBgBatch = m_160->getCacheBatchNode(std::string("sbb_bg_batch"), std::string());
    cocos2d::CCSpriteBatchNode* ubbBarBatch = m_160->getCacheBatchNode(std::string("ubb_bar_batch"), std::string());
    cocos2d::CCSpriteBatchNode* ubbBgBatch = m_160->getCacheBatchNode(std::string("ubb_bg_batch"), std::string());
    cocos2d::CCSpriteBatchNode* ovdBgBatch = m_160->getCacheBatchNode(std::string("ovd_bg_batch"), std::string());
    cocos2d::CCSpriteBatchNode* fontBatch = m_160->getCacheBatchNode(std::string("font_batch"), std::string());
    cocos2d::CCSpriteBatchNode* uiSgBatch = m_160->getCacheBatchNode(std::string("ui_batch_sg"), std::string());

    std::string idx = CommonUtils::IntToString(pos);
    std::string key = getUnitCacheKey(unit);
    unit->isGuest();

        unit->setStatusPanelRect(cocos2d::CCRect(layout->getX(), layout->getY(), layout->getWidth(), layout->getHeight()));

        {
            std::string frameName = "unit_panel_frame";
            GameSprite* sprite = m_160->getCacheSprite(frameName, idx);
            if (!sprite) {
                float x = layout->getX();
                float y = layout->getY() + 0.0f;
                sprite = GameScene::setSprite(frameBatch, x, y, 0, cocos2d::CCRect(1.0f, 1.0f, 160.0f, 58.0f));
                TouchObject::setTouchPoint(9, layout->getX(), layout->getY() + 0.0f, layout->getWidth(), layout->getHeight(), pos + 100);
                m_160->setCacheSprite(frameName, idx, sprite);
            }
        }
        {
            std::string dbbName = "unit_panel_frame_DBB";
            GameSprite* sprite = m_160->getCacheSprite(dbbName, idx);
            if (!sprite) {
                float x = layout->getX();
                float y = layout->getY() + 0.0f;
                sprite = GameScene::setSprite(uiSgBatch, x, y, 0, cocos2d::CCRect(1.0f, 1.0f, 160.0f, 58.0f));
                m_160->setCacheSprite(dbbName, idx, sprite);
            }
            if (!unit->getDbbBondedUserUnitId().empty()) {
                GameSprite* frame = m_160->getCacheSprite(std::string("unit_panel_frame"), idx);
                if (frame) {
                    frame->setVisible(false);
                }
            }
        }
        {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("attack_area");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            TouchObject::setTouchPoint(9, x, y, lc->getWidth(), lc->getHeight(), pos + 200);
        }
        {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("skill_area");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            TouchObject::setTouchPoint(9, x, y, lc->getWidth(), lc->getHeight(), pos + 300);
        }

        GameSprite* stBase = m_160->getCacheSprite(key, std::string("st_base"));
        if (!stBase) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("status_base");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            stBase = GameScene::setSprite(uiBatch, x, y, cocos2d::CCRect(218.0f, 1.0f, 95.0f, 38.0f));
            m_160->setCacheSprite(key, std::string("st_base"), stBase);
        }
        m_160->setCacheSprite(idx, std::string("st_base_pos"), stBase);

        StringLabel* nameLabel = m_160->getCacheStringLabel(key, std::string("unit_name"));
        if (!nameLabel) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_name");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            nameLabel = GameScene::setStringLabel(9, unit->getUnitName().c_str(), x, y, cocos2d::ccc3(255, 255, 255), 1, lc->getFontSize(), 15);
            m_160->setCacheStringLabel(key, std::string("unit_name"), nameLabel);
        }
        m_160->setCacheStringLabel(idx, std::string("unit_name_pos"), nameLabel);

        ArenaUnit* arena = &static_cast<ArenaUnit&>(*unit);
        if (!arena->getBgRed()) {
            float x = layout->getX();
            float y = layout->getY();
            float w = layout->getWidth();
            float h = layout->getHeight();
            GameSprite* sprite = (GameSprite*)GraphicUtils::fillRect(9, x, y, w, h, 200, 13, cocos2d::ccc3(255, 0, 0));
            sprite->setVisible(false);
            arena->setBgRed(sprite);
        }

        if (!unit->getUnitOffFrame()) {
            float x = layout->getX();
            float y = layout->getY() + 0.0f;
            GameSprite* sprite = GameScene::setSprite(frameBatch, x, y, 5, cocos2d::CCRect(1.0f, 61.0f, 160.0f, 58.0f));
            sprite->setVisible(false);
            unit->setUnitOffFrame(sprite);
        }
        if (!unit->getTurnOffFrame()) {
            float x = layout->getX();
            float y = layout->getY() + 0.0f;
            GameSprite* sprite = GameScene::setSprite(frameBatch, x, y, 10, cocos2d::CCRect(163.0f, 295.0f, 160.0f, 58.0f));
            sprite->setVisible(false);
            unit->setTurnOffFrame(sprite);
        }
        if (!unit->getDeadMaskSprite()) {
            float x = layout->getX();
            float y = layout->getY() + 0.0f;
            float w = layout->getWidth();
            float h = layout->getHeight();
            GameSprite* sprite = (GameSprite*)GraphicUtils::fillRect(9, x, y, w, h, 100, 19, cocos2d::ccc3(0, 0, 0));
            sprite->setVisible(false);
            unit->setDeadMaskSprite(sprite);
        }
        if (!unit->getDeadSprite()) {
            GameSprite* sprite = GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource(std::string("battle_dead.png")));
            sprite->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            float x = layout->getX() + layout->getWidth() * 0.5f;
            float y = layout->getY() + layout->getHeight() * 0.5f + 0.0f;
            sprite->setPosition(x, y);
            sprite->setVisible(false);
            GameLayer::shared()->addChild(9, 20, sprite);
            unit->setDeadSprite(sprite);
        }
        if (!unit->getTouchNaviAnime()) {
            float x = layout->getX() + 32.0f;
            float y = layout->getY() + 16.0f + 0.0f;
            unit->createTouchNaviAnime(9, x, y, 30);
            ((cocos2d::CCNode*)unit->getTouchNaviAnime())->setVisible(false);
        }
        if (!arena->getThum()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_face");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) - 2.0f + 0.0f;
            cocos2d::CCTexture2D* tex = BaseScene::getTextureForLocal(unit->getUnitBattleThumName());
            GameSprite* sprite = GameSprite::init(tex);
            arena->setThum(sprite);
            BaseScene::addSprite(9, sprite, (int)x, (int)y, 14);
            m_160->setCacheSprite(key, std::string("thum"), sprite);
            m_160->setCacheSprite(idx, std::string("thum_pos"), sprite);
            if (unit->getIsLeader()) {
                GameSprite* icon = m_160->getCacheSprite(std::string("leaderUnit"), std::string("LFicon"));
                if (!icon) {
                    icon = GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource(std::string("battle_leader_icon.png")));
                    GameLayer::shared()->addChild(9, 15, icon);
                    m_160->setCacheSprite(std::string("leaderUnit"), std::string("LFicon"), icon);
                }
                if (icon) {
                    icon->setPosition(x + 45.0f, y + 39.0f + 0.0f);
                }
            } else if (unit->isFriend() || unit->isGuestFriend()) {
                GameSprite* icon = m_160->getCacheSprite(std::string("friendUnit"), std::string("LFicon"));
                if (!icon) {
                    icon = GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource(std::string("battle_friend_icon.png")));
                    GameLayer::shared()->addChild(9, 15, icon);
                    m_160->setCacheSprite(std::string("friendUnit"), std::string("LFicon"), icon);
                }
                if (icon) {
                    icon->setPosition(x + 45.0f, y + 39.0f + 0.0f);
                }
            }
        }

        BitmapLabelEx* hpLabel = m_160->getCacheBitmapLabelEx(key, std::string("hp_num"));
        if (!hpLabel) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_hp");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            hpLabel = BitmapLabelEx::create(x, y, std::string("0"), fontBatch, 0.8f, std::string("battle_ui_font01.fnt"), cocos2d::CCPoint(0.0f, 1.0f));
            m_160->setCacheBitmapLabelEx(key, std::string("hp_num"), hpLabel);
        }
        arena->setHpLabel(hpLabel);
        m_160->setCacheBitmapLabelEx(idx, std::string("hp_num_pos"), hpLabel);

        if (!arena->getHpGage()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_hp_gage");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            arena->setHpGage(m_160, uiBatch, x, y, lc->getWidth(), lc->getHeight());
        }
        {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_shield_gage");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            arena->setHpGaugeShield(m_160, uiSgBatch, x, y, lc->getWidth(), lc->getHeight(), false);
            unit->updateHp();
        }
        {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_screen_gage");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            arena->setHpGaugeScreen(m_160, uiSgBatch, x, y, lc->getWidth(), lc->getHeight(), false);
            unit->updateHp();
        }
        if (!arena->getSkillGage()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_bb_gage");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            arena->setSkillGage(m_160, uiBatch, x, y, lc->getWidth(), lc->getHeight(), false);
        }
        if (!arena->getSkillLabelSprite()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_bb_gage");
            float x = layout->getX() + (lc->getX() - base->getX()) - 2.0f;
            float y = layout->getY() + (lc->getY() - base->getY()) - 7.0f + 0.0f;
            GameSprite* sprite = GameScene::setSprite(uiBatch, x, y, cocos2d::CCRect(149.0f, 430.0f, 57.0f, 7.0f));
            arena->setSkillLabelSprite(sprite);
        }
        if (!arena->getExtraSkillLabelSprite()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_bb_gage");
            float x = layout->getX() + (lc->getX() - base->getX()) - 2.0f;
            float y = layout->getY() + (lc->getY() - base->getY()) - 7.0f + 0.0f;
            GameSprite* sprite = GameScene::setSprite(uiBatch, x, y, cocos2d::CCRect(149.0f, 438.0f, 85.0f, 7.0f));
            sprite->setVisible(false);
            arena->setExtraSkillLabelSprite(sprite);
        }
        if (!arena->getUltimateSkillLabelSprite()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_bb_gage");
            float x = layout->getX() + (lc->getX() - base->getX()) - 2.0f;
            float y = layout->getY() + (lc->getY() - base->getY()) - 7.0f + 0.0f;
            GameSprite* sprite = GameScene::setSprite(uiBatch, x, y, cocos2d::CCRect(149.0f, 463.0f, 93.0f, 7.0f));
            sprite->setVisible(false);
            arena->setUltimateSkillLabelSprite(sprite);
        }
        if (!arena->getCurseIcon()) {
            GameSprite* sprite = GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource(std::string("battle_bad_curse.png")));
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_bb_gage");
            float x = layout->getX() + (lc->getX() - base->getX()) + lc->getWidth() * 0.5f;
            float y = layout->getY() + (lc->getY() - base->getY()) + lc->getHeight() * 0.5f + 0.0f;
            sprite->setPosition(x, y);
            arena->setCurseIcon(sprite);
            arena->setCurseIconVisible(false);
            GameLayer::shared()->addChild(9, 15, sprite);
        }
        if (!arena->getParalysisAnime()) {
            SuperAnimEx* anime = (SuperAnimEx*)SuperAnimList::shared()->addAnime(9, CommonUtils::getLocalPath(std::string("BattleBadParalysis.sam")), 0.0f, 0.0f, 0, 50);
            anime->setVisible(false);
            arena->setParalysisAnime(anime);
        }
        if (!arena->getDoomIcon()) {
            GameSprite* sprite = GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource(std::string("battle_buff_icon_sg_DOOM.png")));
            float x = arena->getThum()->getPositionX() + 7.0f;
            float y = arena->getThum()->getPositionY() + 12.0f;
            sprite->setPosition(x, y);
            sprite->setScale(sprite->getScale());
            arena->setDoomIcon(sprite);
            arena->setDoomIconVisible(false);
            GameLayer::shared()->addChild(9, 60, sprite);
        }
        if (!arena->getSkillBgAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleBraveBarstBg_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleBraveBarstBg_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, bbBgBatch, cgg, cgs);
            anime->setIsVisible(false);
            anime->setScale(anime->getScale());
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setSkillBgAnime(anime);
        }
        if (!arena->getExtraSkillBgAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleSuperBraveBarstBg_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleSuperBraveBarstBg_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, sbbBgBatch, cgg, cgs);
            anime->setIsVisible(false);
            anime->setScale(anime->getScale());
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setExtraSkillBgAnime(anime);
        }
        if (!arena->getUltimateSkillBgAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleUltimateBraveBarstBg_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleUltimateBraveBarstBg_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, ubbBgBatch, cgg, cgs);
            anime->setIsVisible(false);
            anime->setScale(anime->getScale());
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setUltimateSkillBgAnime(anime);
        }
        if (!arena->getOverDriveBgAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath(std::string("BattleOverDriveBg_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getLocalPath(std::string("BattleOverDriveBg_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, ovdBgBatch, cgg, cgs);
            anime->setIsVisible(false);
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setOverDriveBgAnime(anime);
        }
        if (!arena->getSkillBarAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleBraveBarstBar_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleBraveBarstBar_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, bbBarBatch, cgg, cgs);
            anime->setIsVisible(false);
            anime->setScale(anime->getScale());
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setSkillBarAnime(anime);
        }
        if (!arena->getExtraSkillBarAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleSuperBraveBarstBar_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleSuperBraveBarstBar_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, sbbBarBatch, cgg, cgs);
            anime->setIsVisible(false);
            anime->setScale(anime->getScale());
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setExtraSkillBarAnime(anime);
        }
        if (!arena->getUltimateSkillBarAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleUltimateBraveBarstBar_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleUltimateBraveBarstBar_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, ubbBarBatch, cgg, cgs);
            anime->setIsVisible(false);
            anime->setScale(anime->getScale());
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setUltimateSkillBarAnime(anime);
        }

        GameSprite* skillBase = m_160->getCacheSprite(key, std::string("skill_base"));
        if (!skillBase) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("skill_base");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            skillBase = GameScene::setSprite(uiBatch, x, y, cocos2d::CCRect(218.0f, 39.0f, 95.0f, 15.0f));
            m_160->setCacheSprite(key, std::string("skill_base"), skillBase);
        }
        arena->setSkillGageBase(skillBase);
        m_160->setCacheSprite(idx, std::string("skill_base_pos"), skillBase);

        if (!unit->getElemIcon()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_elem");
            float x = layout->getX() + (lc->getX() - base->getX()) + 7.0f;
            float y = layout->getY() + (lc->getY() - base->getY()) + 7.0f + 0.0f;
            float u = (unit->getElement() * 27 + 10) * 0.5f;
            GameSprite* icon = GameScene::setSprite(frameBatch, x, y, 20, cocos2d::CCRect(u, 459.0f, 14.0f, 14.0f));
            icon->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            unit->setElemIcon(icon);
            GameSprite* offIcon = GameScene::setSprite(frameBatch, x, y, 20, cocos2d::CCRect(u, 474.0f, 14.0f, 14.0f));
            offIcon->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            offIcon->setVisible(false);
            unit->setElemOffIcon(offIcon);
        }
        if (!arena->getSummonLimitLabel()) {
            GameSprite* sprite = GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource(std::string("trial2_flame_unit_re_summoned.png")));
            float x = arena->getThum()->getPositionX();
            float y = arena->getThum()->getPositionY();
            sprite->setPosition(x - 4.0f, y);
            arena->setSummonNotImage(sprite);
            ((GameSprite*)arena->getSummonNotImage())->setVisible(false);
            GameLayer::shared()->addChild(9, 101, sprite);
            StringLabelList* label = (StringLabelList*)GraphicUtils::drawString(9, std::string(), x, y + 20.0f, cocos2d::ccc3(255, 255, 255), 1, 12);
            label->setZorder(102);
            arena->setSummonLimitLabel(label);
            arena->getSummonLimitLabel()->setIsVisible(false);
        }

        if (!arena->getImminentDoomLabel()) {
            StringLabelList* label = (StringLabelList*)GraphicUtils::drawString(9, std::string(), 0.0f, 0.0f, cocos2d::ccc3(255, 255, 255), 1, 15);
            label->setZorder(102);
            label->setVisible(false);
            float x = arena->getThum()->getPositionX() + 15.0f;
            float y = arena->getThum()->getPositionY() + 3.0f;
            label->setPosition(x, y);
            arena->setImminentDoomLabel(label);
        }
        setUnitPanel_SG(unit, layout, idx);
        unit->updateSkillGage();
}
void MissionBattleManager::setSubUnitPanel(PlayerUnit* unit, int pos, LayoutCache* layout, bool visible) {
    LayoutCache* base = m_160->getLayoutCacheList()->getObject("frame1");
    cocos2d::CCSpriteBatchNode* frameBatch = m_160->getCacheBatchNode(std::string("frame_batch"), std::string());
    cocos2d::CCSpriteBatchNode* uiBatch = m_160->getCacheBatchNode(std::string("ui_batch"), std::string());
    cocos2d::CCSpriteBatchNode* bbBarBatch = m_160->getCacheBatchNode(std::string("bb_bar_batch"), std::string());
    cocos2d::CCSpriteBatchNode* bbBgBatch = m_160->getCacheBatchNode(std::string("bb_bg_batch"), std::string());
    cocos2d::CCSpriteBatchNode* sbbBarBatch = m_160->getCacheBatchNode(std::string("sbb_bar_batch"), std::string());
    cocos2d::CCSpriteBatchNode* sbbBgBatch = m_160->getCacheBatchNode(std::string("sbb_bg_batch"), std::string());
    cocos2d::CCSpriteBatchNode* ubbBarBatch = m_160->getCacheBatchNode(std::string("ubb_bar_batch"), std::string());
    cocos2d::CCSpriteBatchNode* ubbBgBatch = m_160->getCacheBatchNode(std::string("ubb_bg_batch"), std::string());
    cocos2d::CCSpriteBatchNode* ovdBgBatch = m_160->getCacheBatchNode(std::string("ovd_bg_batch"), std::string());
    cocos2d::CCSpriteBatchNode* fontBatch = m_160->getCacheBatchNode(std::string("font_batch"), std::string());
    cocos2d::CCSpriteBatchNode* uiSgBatch = m_160->getCacheBatchNode(std::string("ui_batch_sg"), std::string());

    std::string idx = CommonUtils::IntToString(pos);
    setSubUnitPanelNothing(pos, layout, visible);

    {
        std::string frameName = "sub_unit_panel_frame";
        GameSprite* sprite = (GameSprite*)m_160->getCacheSprite(frameName, idx);
        if (!sprite) {
            float x = layout->getX();
            float y = layout->getY();
            sprite = GameScene::setSprite(frameBatch, x, y, 0, cocos2d::CCRect(1.0f, 1.0f, 160.0f, 58.0f));
            TouchObject::setTouchPoint(9, layout->getX(), layout->getY(), layout->getWidth(), layout->getHeight(), pos + 150);
        }
        m_160->setCacheSprite(std::string("sub_unit_panel_frame"), idx, sprite);
        sprite->setVisible(visible);
    }

    if (unit) {
        {
            std::string dbbName = "sub_unit_panel_frame_DBB";
            GameSprite* sprite = (GameSprite*)m_160->getCacheSprite(dbbName, idx);
            if (!sprite) {
                float x = layout->getX();
                float y = layout->getY();
                sprite = GameScene::setSprite(uiSgBatch, x, y, 0, cocos2d::CCRect(1.0f, 1.0f, 160.0f, 58.0f));
                m_160->setCacheSprite(dbbName, idx, sprite);
            }
            if (!unit->getDbbBondedUserUnitId().empty()) {
                GameSprite* frame = (GameSprite*)m_160->getCacheSprite(std::string("sub_unit_panel_frame"), idx);
                if (frame) {
                    frame->setVisible(false);
                }
            }
        }

        std::string key = getUnitCacheKey(unit);
        GameSprite* stBase = (GameSprite*)m_160->getCacheSprite(key, std::string("st_base"));
        if (!stBase) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("status_base");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY());
            stBase = GameScene::setSprite(uiBatch, x, y, cocos2d::CCRect(218.0f, 1.0f, 95.0f, 38.0f));
            m_160->setCacheSprite(key, std::string("st_base"), stBase);
        }
        m_160->setCacheSprite(idx, std::string("sub_st_base_pos"), stBase);
        stBase->setVisible(visible);

        StringLabel* nameLabel = m_160->getCacheStringLabel(key, std::string("unit_name"));
        if (!nameLabel) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_name");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY());
            nameLabel = GameScene::setStringLabel(9, unit->getUnitName().c_str(), x, y, cocos2d::ccc3(255, 255, 255), 1, lc->getFontSize(), 15);
            m_160->setCacheStringLabel(key, std::string("unit_name"), nameLabel);
        }
        m_160->setCacheStringLabel(idx, std::string("sub_unit_name_pos"), nameLabel);
        nameLabel->setVisible(visible);

        unit->setStatusPanelRect(cocos2d::CCRect(layout->getX(), layout->getY() + 0.0f, layout->getWidth(), layout->getHeight()));

        ArenaUnit* arena = &static_cast<ArenaUnit&>(*unit);
        if (!arena->getBgRed()) {
            float x = layout->getX();
            float y = layout->getY() + 0.0f;
            float w = layout->getWidth();
            float h = layout->getHeight();
            GameSprite* sprite = (GameSprite*)GraphicUtils::fillRect(9, x, y, w, h, 200, 13, cocos2d::ccc3(255, 0, 0));
            sprite->setVisible(false);
            arena->setBgRed(sprite);
            ((GameSprite*)arena->getBgRed())->setVisible(visible);
        }

        if (!unit->getUnitOffFrame()) {
            float x = layout->getX();
            float y = layout->getY() + 0.0f;
            GameSprite* sprite = GameScene::setSprite(frameBatch, x, y, 5, cocos2d::CCRect(1.0f, 61.0f, 160.0f, 58.0f));
            sprite->setVisible(false);
            unit->setUnitOffFrame(sprite);
        }
        if (!unit->getTurnOffFrame()) {
            float x = layout->getX();
            float y = layout->getY() + 0.0f;
            GameSprite* sprite = GameScene::setSprite(frameBatch, x, y, 10, cocos2d::CCRect(163.0f, 295.0f, 160.0f, 58.0f));
            sprite->setVisible(false);
            unit->setTurnOffFrame(sprite);
        }
        if (!unit->getDeadMaskSprite()) {
            float x = layout->getX();
            float y = layout->getY() + 0.0f;
            float w = layout->getWidth();
            float h = layout->getHeight();
            GameSprite* sprite = (GameSprite*)GraphicUtils::fillRect(9, x, y, w, h, 100, 19, cocos2d::ccc3(0, 0, 0));
            sprite->setVisible(false);
            unit->setDeadMaskSprite(sprite);
        }
        if (!unit->getDeadSprite()) {
            GameSprite* sprite = GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource(std::string("battle_dead.png")));
            sprite->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            float x = layout->getX() + layout->getWidth() * 0.5f;
            float y = layout->getY() + layout->getHeight() * 0.5f + 0.0f;
            sprite->setPosition(x, y);
            sprite->setVisible(false);
            GameLayer::shared()->addChild(9, 20, sprite);
            unit->setDeadSprite(sprite);
        }
        if (!unit->getTouchNaviAnime()) {
            float x = layout->getX() + 32.0f;
            float y = layout->getY() + 16.0f + 0.0f;
            unit->createTouchNaviAnime(10, x, y, 30);
            ((cocos2d::CCNode*)unit->getTouchNaviAnime())->setVisible(false);
        }
        if (!arena->getThum()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_face");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) - 2.0f + 0.0f;
            cocos2d::CCTexture2D* tex = BaseScene::getTextureForLocal(unit->getUnitBattleThumName());
            GameSprite* sprite = GameSprite::init(tex);
            arena->setThum(sprite);
            BaseScene::addSprite(9, sprite, (int)x, (int)y, 14);
            m_160->setCacheSprite(key, std::string("sub_thum"), sprite);
            m_160->setCacheSprite(idx, std::string("sub_thum_pos"), sprite);
            sprite->setVisible(visible);
        }

        BitmapLabelEx* hpLabel = (BitmapLabelEx*)m_160->getCacheBitmapLabelEx(key, std::string("hp_num"));
        if (!hpLabel) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_hp");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            hpLabel = BitmapLabelEx::create(x, y, std::string("0"), fontBatch, 0.8f, std::string("battle_ui_font01.fnt"), cocos2d::CCPoint(0.0f, 1.0f));
            m_160->setCacheBitmapLabelEx(key, std::string("hp_num"), hpLabel);
        }
        arena->setHpLabel(hpLabel);
        hpLabel->setVisible(visible);
        m_160->setCacheBitmapLabelEx(idx, std::string("sub_hp_num_pos"), hpLabel);

        if (!arena->getHpGage()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_hp_gage");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            arena->setHpGage(m_160, uiBatch, x, y, lc->getWidth(), lc->getHeight());
            unit->updateHp(visible);
        }
        {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_shield_gage");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            arena->setHpGaugeShield(m_160, uiSgBatch, x, y, lc->getWidth(), lc->getHeight(), false);
            unit->updateHp();
        }
        {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_screen_gage");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            arena->setHpGaugeScreen(m_160, uiSgBatch, x, y, lc->getWidth(), lc->getHeight(), false);
            unit->updateHp();
        }
        if (!arena->getSkillGage()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_bb_gage");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            arena->setSkillGage(m_160, uiBatch, x, y, lc->getWidth(), lc->getHeight(), false);
        }
        if (!arena->getSkillLabelSprite()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_bb_gage");
            float x = layout->getX() + (lc->getX() - base->getX()) - 2.0f;
            float y = layout->getY() + (lc->getY() - base->getY()) - 7.0f + 0.0f;
            GameSprite* sprite = GameScene::setSprite(uiBatch, x, y, cocos2d::CCRect(149.0f, 430.0f, 57.0f, 7.0f));
            sprite->setVisible(visible);
            arena->setSkillLabelSprite(sprite);
        }
        if (!arena->getExtraSkillLabelSprite()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_bb_gage");
            float x = layout->getX() + (lc->getX() - base->getX()) - 2.0f;
            float y = layout->getY() + (lc->getY() - base->getY()) - 7.0f + 0.0f;
            GameSprite* sprite = GameScene::setSprite(uiBatch, x, y, cocos2d::CCRect(149.0f, 438.0f, 85.0f, 7.0f));
            sprite->setVisible(false);
            arena->setExtraSkillLabelSprite(sprite);
        }
        if (!arena->getUltimateSkillLabelSprite()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_bb_gage");
            float x = layout->getX() + (lc->getX() - base->getX()) - 2.0f;
            float y = layout->getY() + (lc->getY() - base->getY()) - 7.0f + 0.0f;
            GameSprite* sprite = GameScene::setSprite(uiBatch, x, y, cocos2d::CCRect(149.0f, 463.0f, 93.0f, 7.0f));
            sprite->setVisible(false);
            arena->setUltimateSkillLabelSprite(sprite);
        }
        if (!arena->getCurseIcon()) {
            GameSprite* sprite = GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource(std::string("battle_bad_curse.png")));
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_bb_gage");
            float x = layout->getX() + (lc->getX() - base->getX()) + lc->getWidth() * 0.5f;
            float y = layout->getY() + (lc->getY() - base->getY()) + lc->getHeight() * 0.5f + 0.0f;
            sprite->setPosition(x, y);
            arena->setCurseIcon(sprite);
            arena->setCurseIconVisible(false);
            GameLayer::shared()->addChild(9, 15, sprite);
        }
        if (!arena->getParalysisAnime()) {
            SuperAnimEx* anime = (SuperAnimEx*)SuperAnimList::shared()->addAnime(9, CommonUtils::getLocalPath(std::string("BattleBadParalysis.sam")), 0.0f, 0.0f, 0, 50);
            anime->setVisible(false);
            arena->setParalysisAnime(anime);
        }
        if (!arena->getSkillBgAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleBraveBarstBg_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleBraveBarstBg_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, bbBgBatch, cgg, cgs);
            anime->setIsVisible(false);
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setSkillBgAnime(anime);
        }
        if (!arena->getExtraSkillBgAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleSuperBraveBarstBg_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleSuperBraveBarstBg_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, sbbBgBatch, cgg, cgs);
            anime->setIsVisible(false);
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setExtraSkillBgAnime(anime);
        }
        if (!arena->getUltimateSkillBgAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleUltimateBraveBarstBg_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleUltimateBraveBarstBg_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, ubbBgBatch, cgg, cgs);
            anime->setIsVisible(false);
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setUltimateSkillBgAnime(anime);
        }
        if (!arena->getOverDriveBgAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getLocalPath(std::string("BattleOverDriveBg_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getLocalPath(std::string("BattleOverDriveBg_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, ovdBgBatch, cgg, cgs);
            anime->setIsVisible(false);
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setOverDriveBgAnime(anime);
        }
        if (!arena->getSkillBarAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleBraveBarstBar_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleBraveBarstBar_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, bbBarBatch, cgg, cgs);
            anime->setIsVisible(false);
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setSkillBarAnime(anime);
        }
        if (!arena->getExtraSkillBarAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleSuperBraveBarstBar_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleSuperBraveBarstBar_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, sbbBarBatch, cgg, cgs);
            anime->setIsVisible(false);
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setExtraSkillBarAnime(anime);
        }
        if (!arena->getUltimateSkillBarAnime()) {
            EdgeAnimeCgg* cgg = EdgeAnimeCgg::cggWithFile(CommonUtils::getResourcePath(std::string("BattleUltimateBraveBarstBar_cgg.csv")));
            EdgeAnimeCgs* cgs = EdgeAnimeCgs::cgsWithFile(CommonUtils::getResourcePath(std::string("BattleUltimateBraveBarstBar_cgs.csv")));
            EdgeAnime* anime = new EdgeAnime();
            anime->init(9, ubbBarBatch, cgg, cgs);
            anime->setIsVisible(false);
            EdgeAnimeList::shared()->addAnime(anime);
            arena->setUltimateSkillBarAnime(anime);
        }

        GameSprite* skillBase = (GameSprite*)m_160->getCacheSprite(key, std::string("skill_base"));
        if (!skillBase) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("skill_base");
            float x = layout->getX() + (lc->getX() - base->getX());
            float y = layout->getY() + (lc->getY() - base->getY()) + 0.0f;
            skillBase = GameScene::setSprite(uiBatch, x, y, cocos2d::CCRect(218.0f, 39.0f, 95.0f, 15.0f));
            m_160->setCacheSprite(key, std::string("skill_base"), skillBase);
        }
        arena->setSkillGageBase(skillBase);
        arena->getSkillGageBase()->setVisible(visible);
        m_160->setCacheSprite(idx, std::string("sub_skill_base_pos"), skillBase);

        if (!unit->getElemIcon()) {
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("unit_elem");
            float x = layout->getX() + (lc->getX() - base->getX()) + 7.0f;
            float y = layout->getY() + (lc->getY() - base->getY()) + 7.0f + 0.0f;
            float u = (unit->getElement() * 27 + 10) * 0.5f;
            GameSprite* icon = GameScene::setSprite(frameBatch, x, y, 20, cocos2d::CCRect(u, 459.0f, 14.0f, 14.0f));
            icon->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            unit->setElemIcon(icon);
            icon->setVisible(false);
            GameSprite* offIcon = GameScene::setSprite(frameBatch, x, y, 20, cocos2d::CCRect(u, 474.0f, 14.0f, 14.0f));
            offIcon->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            unit->setElemOffIcon(offIcon);
            offIcon->setVisible(false);
        }
        if (!arena->getSummonLimitLabel()) {
            GameSprite* sprite = GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource(std::string("trial2_flame_unit_re_summoned.png")));
            float x = arena->getThum()->getPositionX();
            float y = arena->getThum()->getPositionY();
            sprite->setPosition(x - 4.0f, y);
            arena->setSummonNotImage(sprite);
            ((GameSprite*)arena->getSummonNotImage())->setVisible(false);
            GameLayer::shared()->addChild(9, 101, sprite);
            StringLabelList* label = (StringLabelList*)GraphicUtils::drawString(9, std::string(), x, y + 20.0f, cocos2d::ccc3(255, 255, 255), 1, 12);
            label->setZorder(102);
            arena->setSummonLimitLabel(label);
            arena->getSummonLimitLabel()->setIsVisible(false);
        }

        StringLabel* shardLabel = m_160->getCacheStringLabel(key, std::string("dbb_shard_turn_label"));
        if (!shardLabel) {
            float x = arena->getThum()->getPositionX() + arena->getThum()->getWidth() / 2;
            float y = arena->getThum()->getPositionY() + arena->getThum()->getHeight() / 2;
            shardLabel = GameScene::setStringLabel(9, std::string("0"), x, y, cocos2d::ccc3(255, 255, 255), 4, 30, 60);
            shardLabel->setPositionX(shardLabel->getX());
            m_160->setCacheStringLabel(key, std::string("dbb_shard_turn_label"), shardLabel);
        }
        m_160->setCacheStringLabel(idx, std::string("sub_dbb_shard_turn_label_pos"), shardLabel);
        shardLabel->setVisible(visible);
        unit->updateSkillGage(visible);
    }
}
void MissionBattleManager::setBackGround() {
    std::string img;
    if (BattleState::shared()->isPlayRaidMission()) {
        img = RaidInfo::shared()->getMapPoint()->getBattleImg();
    } else if (BattleState::shared()->isPlayGuildRaidMission()) {
        img = GuildRaidInfo::shared()->getMapPoint()->getBattleImg();
    } else if (BattleState::shared()->isPlayCampaignMission()) {
        std::string missionId = CampaignInfo::shared()->getMissionMst()->getMissionID();
        int point = BattleState::shared()->getCampaignPointNum();
        CampaignMapPointMstList* list = CampaignMapPointMstList::shared();
        CampaignMapPointMst* mapPoint = (CampaignMapPointMst*)list->getObjectID(missionId, point);
        img = mapPoint->getBattleImg();
    } else {
        img = GameUtils::getMissionBattleImage(UserState::shared()->getLastMissionID());
    }
    BattleManager::setBackGround(CommonUtils::getTextureForLocal(img), 0, 0, 0);
}
void MissionBattleManager::setItemArrowLeftVisible(bool a0) {  }
void MissionBattleManager::setItemArrowRightVisible(bool a0) {  }
void MissionBattleManager::setAutoOptionButton() {
    bool minimum = m_780;
    LayoutCacheList* list = (LayoutCacheList*)m_160->getLayoutCacheList();
    LayoutCache* area;
    if (minimum) {
        area = (LayoutCache*)list->getObject(std::string("item_area_minimum"));
    } else {
        area = (LayoutCache*)list->getObject(std::string("item_area"));
    }
    int x = area->getX();
    int y = area->getY();
    int w = area->getWidth();
    int h = area->getHeight();
    GameSprite* back = (GameSprite*)GraphicUtils::fillRect(10, x, y, w, h, 24, cocos2d::_ccColor3B());
    back->setOpacity(127);
    m_160->setCacheSprite(std::string("auto_option"), std::string("option_frame"), back);

    int q = w / 4;
    int cy = y + h / 2;
    float fy = cy;
    int px = x + q - 20;
    int step = q + 20;
    for (int i = 0; i < 3; i++, px += step) {
        std::string labelB;
        std::string labelA;
        if (i == 0) {
            labelB = "sub_ss_option_btn_bb_label2.png";
            labelA = "sub_ss_option_btn_bb_label1.png";
        }
        if (i == 1) {
            labelB = "sub_ss_option_btn_sbb_label2.png";
            labelA = "sub_ss_option_btn_sbb_label1.png";
        }
        if (i == 2) {
            labelB = "sub_ss_option_btn_chest_label2.png";
            labelA = "sub_ss_option_btn_chest_label1.png";
        }

        GameSprite* a = (GameSprite*)GameSprite::init(BaseScene::getTextureForResource(std::string("sub_ss_option_btn1.png")));
        GameLayer::shared()->getLayer(10)->addChild(a, 25);
        a->setPosition((float)px, fy);
        a->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        a->setTag(i + 1021);
        a->setVisible(false);

        GameSprite* b = (GameSprite*)GameSprite::init(BaseScene::getTextureForResource(labelB));
        GameLayer::shared()->getLayer(10)->addChild(b, 25);
        b->setPosition((float)px, fy);
        b->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        b->setVisible(false);

        GameSprite* c = (GameSprite*)GameSprite::init(BaseScene::getTextureForResource(std::string("sub_ss_option_btn2.png")));
        GameLayer::shared()->getLayer(10)->addChild(c, 25);
        c->setPosition((float)px, fy);
        c->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        c->setTag(i + 1021);
        c->setVisible(false);

        GameSprite* d = (GameSprite*)GameSprite::init(BaseScene::getTextureForResource(labelA));
        GameLayer::shared()->getLayer(10)->addChild(d, 25);
        d->setPosition((float)px, fy);
        d->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        d->setVisible(false);

        m_160->setCacheSprite(std::string("auto_option"), "option_on_" + CommonUtils::IntToString(i), a);
        m_160->setCacheSprite(std::string("auto_option"), "label_on_" + CommonUtils::IntToString(i), b);
        m_160->setCacheSprite(std::string("auto_option"), "option_off_" + CommonUtils::IntToString(i), c);
        m_160->setCacheSprite(std::string("auto_option"), "label_off_" + CommonUtils::IntToString(i), d);
    }
}
cocos2d::CCNode* MissionBattleManager::getAutoOptionButtonSprite(int id, bool on)
{
    GameScene* scene = m_160;
    if (on)
        return scene->getCacheSprite("auto_option", "option_on_" + CommonUtils::IntToString(id));
    return scene->getCacheSprite("auto_option", "option_off_" + CommonUtils::IntToString(id));
}
cocos2d::CCNode* MissionBattleManager::getAutoOptionButtonLabel(int id, bool on)
{
    GameScene* scene = m_160;
    if (on)
        return scene->getCacheSprite("auto_option", "label_on_" + CommonUtils::IntToString(id));
    return scene->getCacheSprite("auto_option", "label_off_" + CommonUtils::IntToString(id));
}
void MissionBattleManager::updateAutoOptionButton() { updateAutoOptionButton(0); }
void MissionBattleManager::updateAutoOptionButton(bool enable) {
    cocos2d::CCNode* frame = m_160->getCacheSprite("auto_option", "option_frame");
    if (frame) {
        frame->setVisible(m_700 && enable);
    }
    for (int i = 0; i != 3; i++) {
        cocos2d::CCNode* s1 = getAutoOptionButtonSprite(i, true);
        cocos2d::CCNode* s2 = getAutoOptionButtonSprite(i, false);
        cocos2d::CCNode* l1 = getAutoOptionButtonLabel(i, true);
        cocos2d::CCNode* l2 = getAutoOptionButtonLabel(i, false);
        if (!s1 || !s2 || !l1 || !l2) {
            continue;
        }
        if (!m_700) {
            s1->setVisible(false);
            s2->setVisible(false);
            l1->setVisible(false);
            l2->setVisible(false);
            continue;
        }
        int cfg;
        switch (i) {
        case 0:
            cfg = UserConfigInfo::shared()->getAutoBb();
            break;
        case 1:
            cfg = UserConfigInfo::shared()->getAutoSBb();
            break;
        case 2:
            cfg = UserConfigInfo::shared()->getAutoOpenTreasure();
            break;
        default:
            cfg = 1;
            break;
        }
        if (cfg) {
            s1->setVisible(true);
            l1->setVisible(true);
            s2->setVisible(false);
            l2->setVisible(false);
            continue;
        }
        s1->setVisible(false);
        l1->setVisible(false);
        s2->setVisible(true);
        l2->setVisible(true);
    }
}
bool MissionBattleManager::getAutoOptionButtonDispFlg() { return m_700; }
void MissionBattleManager::touchAutoOptionButton(int type)
{
    switch (type) {
    case 0:
        if (UserConfigInfo::shared()->getAutoBb()) {
            m_160->playCancelSe();
            UserConfigInfo::shared()->setAutoBb(0);
        } else {
            m_160->playOkSe();
            UserConfigInfo::shared()->setAutoBb(1);
        }
        break;
    case 2:
        if (UserConfigInfo::shared()->getAutoOpenTreasure()) {
            m_160->playCancelSe();
            UserConfigInfo::shared()->setAutoOpenTreasure(0);
        } else {
            m_160->playOkSe();
            UserConfigInfo::shared()->setAutoOpenTreasure(1);
        }
        break;
    case 1:
        if (UserConfigInfo::shared()->getAutoSBb()) {
            m_160->playCancelSe();
            UserConfigInfo::shared()->setAutoSBb(0);
        } else {
            m_160->playOkSe();
            UserConfigInfo::shared()->setAutoSBb(1);
        }
        break;
    }
}
void MissionBattleManager::initBattleChild()
{
    m_2f0 = false;
    m_618 = false;
    setEnemyStatusVisible(true);
    GameLayer::shared()->clear(0x23);
    for (int i = 0; i < m_170->getCount(); i++) {
        BattleUnit* u = m_170->getBattleUnit(i);
        cocos2d::CCRect r = u->getTargetTouchRect();
        TouchObject::setTouchPoint(2, r.origin.x, r.origin.y, r.size.width, r.size.height, i + 650);
    }
    if (static_cast<EnemyParty*>(m_170)->isFirstAttack())
        setNowTurn(2);
    updateItemArea();
    overlayEventSkillEffects();
    setGlowElemUnits();
}
void MissionBattleManager::setEnemyStatusVisible(bool v)
{
    BattleUnit* u = m_168->getHpDispEnemyUnit();
    if (u) {
        if (u->isShielded()) {
            m_818->setIsVisible(true);
            m_4c8->setIsVisible(false);
        }
        if (u->isScreened()) {
            m_820->setIsVisible(true);
            m_4c8->setIsVisible(false);
        } else {
            m_4c8->setIsVisible(true);
            m_818->setIsVisible(false);
            m_820->setIsVisible(false);
        }
    } else {
        m_4c8->setIsVisible(true);
        m_818->setIsVisible(false);
        m_820->setIsVisible(false);
    }
    m_4d0->setVisible(v);
    m_4d8->setVisible(v);
    if (m_610) {
        m_610->setVisible(false);
    }
}
void MissionBattleManager::updateItemArea() {
    m_630->setVisible(false);
    m_638->setVisible(false);
    m_858.m_30->setOpacity(255);
    m_858.m_38->setOpacity(255);
    cocos2d::CCNode* obj;
    if (m_780) {
        m_748->setVisible(false);
        m_750->setVisible(true);
        obj = m_638;
    } else {
        m_748->setVisible(true);
        m_750->setVisible(false);
        obj = m_630;
    }
    if (BattleState::shared()->isAutoBattle()) {
        obj->setVisible(true);
        m_858.m_30->setOpacity(80);
        m_858.m_38->setOpacity(80);
    }
    if (isStartBattle() && !isTurnInterval()) {
        obj->setVisible(true);
        m_858.m_30->setOpacity(80);
        m_858.m_38->setOpacity(80);
    }
    if (!m_640) {
        obj->setVisible(true);
        m_858.m_38->setOpacity(80);
    }
    if (!m_168->isMyTurn()) {
        m_630->setVisible(true);
        m_638->setVisible(false);
    }
    updateItemIconList();
}
void MissionBattleManager::exitBattleChild()
{
    updateEnemyStatus();
    updateItemArea();
    {
        std::string s = "";
        m_4d0->changeString(s.c_str());
        m_4d8->changeString(s.c_str());
    }
    m_644 = 0;
    m_648 = nullptr;
    GameLayer::shared()->clear(0xd);
    if (BattleState::shared()->isPlayChallengeMission())
        ChallengeBattleResultList::shared()->incTurnCnt(BattleState::shared()->getBattleOrder(), 1);
    if (BattleState::shared()->isPlayChallengeArena())
        ChallengeArenaBattleInfo::shared()->increaseTurnCnt(1);
    BattleLog* log = BattleLog::shared();
    int turn = getTurnCnt();
    int t = turn - 1u;
    t = t < 0 ? turn : t;
    log->setClearTurnInfo((t >> 1) + 1, static_cast<MissionScene*>(m_160)->isLastBattle());
}
void MissionBattleManager::changeEnemyName(std::string name)
{
    m_4d0->changeString(name.c_str());
    m_4d8->changeString(name.c_str());
}
void MissionBattleManager::clearSkillInfo()
{
    m_644 = 0;
    m_648 = nullptr;
    GameLayer::shared()->clear(13);
}
int MissionBattleManager::getPlayerTurnCnt()
{
    int t = getTurnCnt();
    int k = t - 1u;
    if (k < 0)
        k = t;
    return (k >> 1) + 1;
}
bool MissionBattleManager::isLastBattle() { return static_cast<MissionScene*>(m_160)->isLastBattle(); }
#define LAYOUT(n) ((LayoutCacheList*)m_160->getLayoutCacheList())->getObject(n)
void MissionBattleManager::updateUnitPanelPosition() {
    LayoutCache* base = (LayoutCache*)LAYOUT("frame1");
    float offY = 0;
    for (int i = 0; i < 6; i++) {
        std::string frameName = "frame";
        frameName += CommonUtils::IntToString(i + 1);
        LayoutCache* layout = (LayoutCache*)LAYOUT(frameName);
        PlayerUnit* unit = (PlayerUnit*)m_168->getBattleUnitWithPosition(i);
        if (!unit) continue;
        unit->setStatusPanelRect(cocos2d::CCRect(layout->getX(), layout->getY() + offY, layout->getWidth(), layout->getHeight()));
        std::string key = getUnitCacheKey(unit);
        std::string idx = CommonUtils::IntToString(unit->getPartyPosition());
        GameSprite* s = (GameSprite*)m_160->getCacheSprite("unit_panel_frame", idx);
        if (s) s->setVisible(true);
        if (!unit->getDbbBondedUserUnitId().empty()) {
            s->setVisible(false);
            s = (GameSprite*)m_160->getCacheSprite("unit_panel_frame_DBB", idx);
            if (s) s->setVisible(true);
        }
        ArenaUnit* arena = &static_cast<ArenaUnit&>(*unit);
        GameSprite* bgRed = (GameSprite*)arena->getBgRed();
        bgRed->setPosition(layout->getX(), layout->getY() + offY);
        LayoutCache* l = (LayoutCache*)LAYOUT("unit_hp");
        float x = layout->getX() + (l->getX() - base->getX());
        float y = layout->getY() + (l->getY() - base->getY()) + offY;
        BitmapLabelEx* hp = arena->getHpLabel();
        if (!hp) hp = (BitmapLabelEx*)m_160->getCacheBitmapLabelEx(idx, "hp_num_pos");
        hp->setUIPosition(x, y);
        hp->setVisible(true);
        l = (LayoutCache*)LAYOUT("unit_hp_gage");
        x = layout->getX() + (l->getX() - base->getX());
        y = layout->getY() + (l->getY() - base->getY()) + offY;
        arena->getHpGage()->setPosition(x, y);
        arena->getHpGageRed()->setPosition(x, y);
        arena->getHpGageYellow()->setPosition(x, y);
        l = (LayoutCache*)LAYOUT("unit_shield_gage");
        x = layout->getX() + (l->getX() - base->getX());
        y = layout->getY() + (l->getY() - base->getY()) + offY;
        arena->getHpGaugeShield()->setPosition(x, y);
        l = (LayoutCache*)LAYOUT("unit_screen_gage");
        x = layout->getX() + (l->getX() - base->getX());
        y = layout->getY() + (l->getY() - base->getY()) + offY;
        arena->getHpGaugeScreen()->setPosition(x, y);
        l = (LayoutCache*)LAYOUT("unit_bb_gage");
        x = layout->getX() + (l->getX() - base->getX());
        y = layout->getY() + (l->getY() - base->getY()) + offY;
        arena->getSkillGage()->setPosition(x, y);
        l = (LayoutCache*)LAYOUT("unit_bb_gage");
        x = layout->getX() + (l->getX() - base->getX());
        y = layout->getY() + (l->getY() - base->getY()) + offY;
        ProgressBar* extra = (ProgressBar*)arena->getExtraSkillGage();
        extra->setPosition(x, y);
        extra->setIsVisible(false);
        l = (LayoutCache*)LAYOUT("unit_bb_gage");
        x = layout->getX() + (l->getX() - base->getX());
        y = layout->getY() + (l->getY() - base->getY()) ;
        arena->getUltimateSkillGage()->setPosition(x, y);
        l = (LayoutCache*)LAYOUT("unit_bb_gage");
        x = layout->getX() + (l->getX() - base->getX()) - 2.0f;
        y = layout->getY() + (l->getY() - base->getY()) - 7.0f + offY;
        arena->getSkillLabelSprite()->setPosition(x, y);
        l = (LayoutCache*)LAYOUT("unit_bb_gage");
        x = layout->getX() + (l->getX() - base->getX()) - 2.0f;
        y = layout->getY() + (l->getY() - base->getY()) - 7.0f + offY;
        arena->getExtraSkillLabelSprite()->setPosition(x, y);
        l = (LayoutCache*)LAYOUT("unit_bb_gage");
        x = layout->getX() + (l->getX() - base->getX()) - 2.0f;
        y = layout->getY() + (l->getY() - base->getY()) - 7.0f + offY;
        arena->getUltimateSkillLabelSprite()->setPosition(x, y);
        l = (LayoutCache*)LAYOUT("unit_bb_gage");
        x = layout->getX() + (l->getX() - base->getX()) + l->getWidth() * 0.5f;
        y = layout->getY() + (l->getY() - base->getY()) + l->getHeight() * 0.5f + offY;
        arena->getCurseIcon()->setPosition(x, y);
        GameSprite* dead = (GameSprite*)unit->getDeadSprite();
        dead->setPosition(layout->getX() + layout->getWidth() * 0.5f, layout->getY() + layout->getHeight() * 0.5f + offY);
        GameSprite* mask = (GameSprite*)unit->getDeadMaskSprite();
        mask->setPosition(layout->getX(), layout->getY() + offY);
        l = (LayoutCache*)LAYOUT("unit_face");
        x = layout->getX() + (l->getX() - base->getX());
        y = layout->getY() + (l->getY() - base->getY()) - 2.0f + offY;
        GameSprite* thum = arena->getThum();
        thum->setPosition(x, y);
        thum->setVisible(true);

        GameSprite* icon = NULL;
        if (unit->getIsLeader()) {
            icon = (GameSprite*)m_160->getCacheSprite("leaderUnit", "LFicon");
        } else if (unit->isFriend() || unit->isGuestFriend()) {
            icon = (GameSprite*)m_160->getCacheSprite("friendUnit", "LFicon");
            if (!icon) {
                icon = GameSprite::init((cocos2d::CCTexture2D*)CommonUtils::getTextureForResource("battle_friend_icon.png"));
                if (icon) {
                    GameLayer::shared()->addChild(9, 15, icon);
                    m_160->setCacheSprite("friendUnit", "LFicon", icon);
                }
            }
        }
        if (icon) {
            icon->setOpacity(255);
            icon->setPosition(x + 45.0f, y + 39.0f + offY);
        }

        l = (LayoutCache*)LAYOUT("status_base");
        float px = layout->getX();
        float dx = l->getX() - base->getX();
        float py = layout->getY() + (l->getY() - base->getY());
        s = (GameSprite*)m_160->getCacheSprite(key, "st_base");
        x = px + dx;
        y = py + offY;
        if (!s)  s = (GameSprite*)m_160->getCacheSprite(idx, "st_base_pos");
        s->setPosition(x, y);

        l = (LayoutCache*)LAYOUT("skill_base");
        px = layout->getX();
        dx = l->getX() - base->getX();
        py = layout->getY();
        float dy = l->getY() - base->getY() + offY;
        s = (GameSprite*)m_160->getCacheSprite(key, "skill_base");
        x = px + dx;
        y = py + dy;
        if (!s)  s = (GameSprite*)m_160->getCacheSprite(idx, "skill_base_pos");
        s->setPosition(x, y);
        s->setVisible(true);

        l = (LayoutCache*)LAYOUT("unit_name");
        px = layout->getX();
        dx = l->getX() - base->getX();
        py = layout->getY();
        dy = l->getY() - base->getY() + offY;
        StringLabel* name = (StringLabel*)m_160->getCacheStringLabel(key, "unit_name");
        x = px + dx;
        y = py + dy;
        if (!name)  name = (StringLabel*)m_160->getCacheStringLabel(idx, "unit_name_pos");
        name->setPosition(x, y);
        name->changeString(unit->getUnitName().c_str());

        l = (LayoutCache*)LAYOUT("unit_elem");
        x = layout->getX() + (l->getX() - base->getX()) + 7.0f;
        y = layout->getY() + (l->getY() - base->getY()) + 7.0f + offY;
        GameSprite* elem = (GameSprite*)unit->getElemIcon();
        GameSprite* elemOff = (GameSprite*)unit->getElemOffIcon();
        elem->setPosition(x, y);
        elemOff->setPosition(x, y);

        SuperAnimEx* navi = (SuperAnimEx*)unit->getTouchNaviAnime();
        navi->setPosition(layout->getX() + 32.0f, layout->getY() + 16.0f + offY);

        GameSprite* off = (GameSprite*)unit->getUnitOffFrame();
        if (off) off->setPosition(layout->getX(), layout->getY() + offY);
        GameSprite* turnOff = (GameSprite*)unit->getTurnOffFrame();
        if (turnOff) turnOff->setPosition(layout->getX(), layout->getY() + offY);

        ((GameSprite*)arena->getSummonNotImage())->setVisible(false);
        arena->getSummonLimitLabel()->setIsVisible(false);

        GameSprite* face = arena->getThum();
        GameSprite* doom = (GameSprite*)arena->getDoomIcon();
        if (doom) doom->setPosition(face->getPositionX() + 7.0f, face->getPositionY() + 12.0f);
        StringLabelList* doomLabel = (StringLabelList*)arena->getImminentDoomLabel();
        if (doomLabel) doomLabel->setPosition(face->getPositionX() + 15.0f, face->getPositionY() + 3.0f);

        px = arena->getThum()->getPositionX();
        dx = arena->getThum()->getWidth() / 2;
        py = arena->getThum()->getPositionY();
        dy = arena->getThum()->getHeight() / 2;
        StringLabel* shard = (StringLabel*)m_160->getCacheStringLabel(key, "dbb_shard_turn_label");
        x = px + dx;
        y = py + dy;
        if (!shard)  shard = (StringLabel*)m_160->getCacheStringLabel(idx, "dbb_shard_turn_label_pos");
        shard->setPosition(x, y);

        unit->updateStateIcon();
        unit->updateHp();
        unit->updateSkillGage();
    }
    ((PlayerParty*)m_168)->updateUnitFrame();
}
void MissionBattleManager::updateUnitPanelPosition(PlayerUnit* a0) {  }
void MissionBattleManager::updateSubUnitPanelPosition()
{
    MissionMst* mission = (MissionMst*)MissionMstList::shared()->getObjectWithMissionID(UserState::shared()->getLastMissionID());
    if (mission) {
        TrialMissionMst* trial = (TrialMissionMst*)TrialMissionMstList::shared()->getObject(mission->getMissionID());
        if (trial) {
            int count = trial->getMaxReserveNum() + trial->getMaxFriendNum();
            {
                for (int i = 5; i < count + 5; i++) {
                    BattleUnit* unit = m_168->getReserveBattleUnitWithPosition(i);
                    if (unit) {
                        updateSubUnitPanelPosition((PlayerUnit*)unit, i % 6);
                    }
                }
            }
            ((PlayerParty*)m_168)->updateSubUnitFrame();
            return;
        }
    }
    ((PlayerParty*)m_168)->updateSubUnitFrame();
}
#define LAYOUT_a316(n) static_cast<LayoutCache*>(static_cast<LayoutCacheList*>(m_160->getLayoutCacheList())->getObject(n))
void MissionBattleManager::updateSubUnitPanelPosition(PlayerUnit* unit, int index) {
    if (!unit) return;
    cacheSubUnitPanelSetting(unit, index);
    LayoutCache* frame = LAYOUT_a316("frame1");
    std::string frameName = "sub_frame";
    frameName.append(CommonUtils::IntToString(index + 1));
    LayoutCache* sub = LAYOUT_a316(frameName);
    float offY = 0.0f;
    unit->setStatusPanelRect(cocos2d::CCRect(sub->getX(), sub->getY(), sub->getWidth(), sub->getHeight()));
    std::string unitKey = getUnitCacheKey(unit);
    std::string idx = CommonUtils::IntToString(index);
    ArenaUnit* arena = &static_cast<ArenaUnit&>(*unit);

    static_cast<GameSprite*>(arena->getBgRed())->setPosition(sub->getX(), sub->getY() + offY);

    LayoutCache* layout = LAYOUT_a316("unit_hp");
    float x = sub->getX() + (layout->getX() - frame->getX());
    float y = sub->getY() + (layout->getY() - frame->getY()) + offY;
    BitmapLabelEx* hpLabel = arena->getHpLabel();
    if (hpLabel) hpLabel->setUIPosition(x, y);

    layout = LAYOUT_a316("unit_hp_gage");
    x = sub->getX() + (layout->getX() - frame->getX());
    y = sub->getY() + (layout->getY() - frame->getY()) + offY;
    arena->getHpGage()->setPosition(x, y);
    arena->getHpGageRed()->setPosition(x, y);
    arena->getHpGageYellow()->setPosition(x, y);
    unit->updateHp();

    layout = LAYOUT_a316("unit_bb_gage");
    x = sub->getX() + (layout->getX() - frame->getX());
    y = sub->getY() + (layout->getY() - frame->getY()) + offY;
    arena->getSkillGage()->setPosition(x, y);

    layout = LAYOUT_a316("unit_bb_gage");
    x = sub->getX() + (layout->getX() - frame->getX());
    y = sub->getY() + (layout->getY() - frame->getY()) + offY;
    ProgressBar* extra = static_cast<ProgressBar*>(arena->getExtraSkillGage());
    extra->setPosition(x, y);
    extra->setIsVisible(false);

    layout = LAYOUT_a316("unit_bb_gage");
    x = sub->getX() + (layout->getX() - frame->getX());
    y = sub->getY() + (layout->getY() - frame->getY()) + offY;
    static_cast<ProgressBar*>(arena->getUltimateSkillGage())->setPosition(x, y);

    layout = LAYOUT_a316("unit_bb_gage");
    x = sub->getX() + (layout->getX() - frame->getX()) - 2.0f;
    y = sub->getY() + (layout->getY() - frame->getY()) - 7.0f + offY;
    arena->getSkillLabelSprite()->setPosition(x, y);

    layout = LAYOUT_a316("unit_bb_gage");
    x = sub->getX() + (layout->getX() - frame->getX()) - 2.0f;
    y = sub->getY() + (layout->getY() - frame->getY()) - 7.0f + offY;
    arena->getExtraSkillLabelSprite()->setPosition(x, y);

    layout = LAYOUT_a316("unit_bb_gage");
    x = sub->getX() + (layout->getX() - frame->getX()) - 2.0f;
    y = sub->getY() + (layout->getY() - frame->getY()) - 7.0f + offY;
    arena->getUltimateSkillLabelSprite()->setPosition(x, y);

    layout = LAYOUT_a316("unit_bb_gage");
    x = sub->getX() + (layout->getX() - frame->getX()) + layout->getWidth() * 0.5f;
    y = sub->getY() + (layout->getY() - frame->getY()) + layout->getHeight() * 0.5f + offY;
    arena->getCurseIcon()->setPosition(x, y);

    GameSprite* dead = static_cast<GameSprite*>(unit->getDeadSprite());
    dead->setPosition(sub->getX() + sub->getWidth() * 0.5f, sub->getY() + (sub->getHeight() * 0.5f + offY));
    GameSprite* deadMask = static_cast<GameSprite*>(unit->getDeadMaskSprite());
    deadMask->setPosition(sub->getX(), sub->getY() + offY);

    layout = LAYOUT_a316("unit_face");
    x = sub->getX() + (layout->getX() - frame->getX());
    y = sub->getY() + (layout->getY() - frame->getY()) - 2.0f + offY;
    arena->getThum()->setPosition(x, y);

    GameSprite* icon = NULL;
    if (unit->getIsLeader()) {
        icon = static_cast<GameSprite*>(m_160->getCacheSprite("leaderUnit", "LFicon"));
    } else if (unit->isFriend() || unit->isGuestFriend()) {
        icon = static_cast<GameSprite*>(m_160->getCacheSprite("friendUnit", "LFicon"));
        if (!icon) {
            icon = GameSprite::init(CommonUtils::getTextureForResource("battle_friend_icon.png"));
            if (icon) {
                GameLayer::shared()->addChild(9, 15, icon);
                m_160->setCacheSprite("friendUnit", "LFicon", icon);
            }
        }
    }
    if (icon) {
        icon->setOpacity(255);
        icon->setPosition(x + 45.0f, y + 39.0f);
    }

    layout = LAYOUT_a316("status_base");
    x = sub->getX() + (layout->getX() - frame->getX());
    y = sub->getY() + (layout->getY() - frame->getY()) + offY;
    GameSprite* base = static_cast<GameSprite*>(m_160->getCacheSprite(unitKey, "st_base"));
    base->setPosition(x, y);

    layout = LAYOUT_a316("skill_base");
    x = sub->getX() + (layout->getX() - frame->getX());
    y = sub->getY() + (layout->getY() - frame->getY()) + offY;
    arena->getSkillGageBase()->setPosition(x, y);

    layout = LAYOUT_a316("unit_name");
    x = sub->getX() + (layout->getX() - frame->getX());
    y = sub->getY() + (layout->getY() - frame->getY()) + offY;
    StringLabel* name = static_cast<StringLabel*>(m_160->getCacheStringLabel(unitKey, "unit_name"));
    name->setPosition(x, y);
    name->changeString(unit->getUnitName().c_str());

    layout = LAYOUT_a316("unit_elem");
    x = sub->getX() + (layout->getX() - frame->getX()) + 7.0f;
    y = sub->getY() + (layout->getY() - frame->getY()) + 7.0f + offY;
    GameSprite* elem = static_cast<GameSprite*>(unit->getElemIcon());
    if (elem) elem->setPosition(x, y);
    GameSprite* elemOff = static_cast<GameSprite*>(unit->getElemOffIcon());
    if (elemOff) elemOff->setPosition(x, y);

    SuperAnimEx* navi = static_cast<SuperAnimEx*>(unit->getTouchNaviAnime());
    navi->setPosition(sub->getX() + 32.0f, sub->getY() + 16.0f + offY);
    GameSprite* unitOff = static_cast<GameSprite*>(unit->getUnitOffFrame());
    unitOff->setPosition(sub->getX(), sub->getY() + offY);
    GameSprite* turnOff = static_cast<GameSprite*>(unit->getTurnOffFrame());
    turnOff->setPosition(sub->getX(), sub->getY() + offY);

    float tx = arena->getThum()->getPositionX();
    float ty = arena->getThum()->getPositionY();
    GameSprite* notImage = static_cast<GameSprite*>(arena->getSummonNotImage());
    notImage->setPosition(tx - 4.0f, ty);
    notImage->setVisible(false);
    arena->getSummonLimitLabel()->setVisible(false);
    if (unit->getRestChangeLimit() > 0) {
        notImage->setVisible(true);
        int rest = unit->getRestChangeLimit();
        StringLabelList* label = arena->getSummonLimitLabel();
        if (label) {
            label->setPosition(tx + 5.0f, ty + 20.0f);
            label->setVisible(true);
            std::string text = CommonUtils::IntToString(rest) + TextManager::shared()->getText("TURN");
            label->changeString(text.c_str(), false);
            label->setShadowFlg(true);
        }
    }

    float sx = arena->getThum()->getPositionX() + arena->getThum()->getWidth() / 2;
    float sy = arena->getThum()->getPositionY() + arena->getThum()->getHeight() / 2;
    StringLabel* dbb = static_cast<StringLabel*>(m_160->getCacheStringLabel(unitKey, "dbb_shard_turn_label"));
    dbb->setPosition(sx, sy);
}
void MissionBattleManager::cacheSubUnitPanelSetting(PlayerUnit* unit, int idx) {
    m_160->setCacheString(std::string("sub_unit_panel_party_pos"), CommonUtils::IntToString(idx), CommonUtils::IntToString(unit->getPartyPosition()));
    m_160->setCacheString(std::string("sub_unit_panel_disp_idx"), CommonUtils::IntToString(unit->getPartyPosition()), CommonUtils::IntToString(idx));
}
bool MissionBattleManager::judgeAppearMimic() {
    if ((m_484.get()) < (m_478.get())) {
        if (GameUtils::judgeBattlePercent(m_490.get())) {
            float rnd = GameUtils::getBattleRandomForFloat(1.0f, 100.0f);
            unsigned int count = m_4a8->count();
            if (count != 0) {
                float sum = 0.0f;
                for (unsigned int i = 0; i < m_4a8->count(); i++) {
                    BattleMimicInfo* mimic = m_4a8->getObjectAtIndex(i);
                    int appear = mimic->getAppearPer();
                    if (rnd > sum && rnd <= sum + appear) {
                        m_4a0 = mimic;
                        int t = (m_484.get()) + 1;
                        m_484.set(t);
                        return true;
                    }
                    sum += mimic->getAppearPer();
                }
            }
        }
    }
    return false;
}
void* MissionBattleManager::getActiveMimicInfo() { return m_4a0; }
void MissionBattleManager::setMonsterParty()
{
    MonsterParty* party = new MonsterParty();
    m_170 = party;
    party->entry();
    updateEnemyStatus();
    if (BattleState::shared()->isPlayGuildRaidMission()) {
        if (BattleState::shared()->isGuildRaidBossBattle()) {
            setCurrentBossRespawnId();
        }
    }
}
extern template class cocos2d::CCMutableArray<GuildRaidBattleGuardianPart*>;
void MissionBattleManager::setCurrentBossRespawnId() {
    if (BattleState::shared()->isPlayGuildRaidMission() && BattleState::shared()->isGuildRaidBossBattle()) {
        BattleParty* enemies = getEnemyParty();
        for (int i = 0; i < enemies->getCount(); i++) {
            std::string monsterId = static_cast<MonsterUnit*>(enemies->getBattleUnit(i))->getMonsterID();
            std::string sub = monsterId.substr(monsterId.find("G") + 1);
            std::string bossEncId = GuildRaidInfo::shared()->getBossEncID();
            cocos2d::CCMutableArray<GuildRaidBattleGuardianPart*>* parts =
                GuildRaidBattleGuardianPartList::shared()->getGuildRaidBattleGuardianPartsByGuardianId(CommonUtils::StrToInt(bossEncId));
            GuildRaidBattleGuardianPart* part = nullptr;
            for (unsigned int j = 0; j < parts->count(); j++) {
                GuildRaidBattleGuardianPart* p = parts->getObjectAtIndex(j);
                if (p->getRoomGuardPartID() == CommonUtils::StrToInt(sub)) {
                    part = parts->getObjectAtIndex(j);
                    break;
                }
            }
            if (part) {
                m_850 = part->getIncrementRespawnId();
                break;
            }
        }
    }
}
void MissionBattleManager::setMimicParty(BattleTreasure* t)
{
    MonsterParty* p = new MonsterParty();
    m_170 = p;
    p->entryMimic(t);
    updateEnemyStatus();
}
void MissionBattleManager::entryFieldAI() {
    if (FieldAIMstList::shared()->getCount()) {
        if (!m_178) {
            m_178 = new FieldParty();
            m_178->entry();
        }
        if (m_178) {
            m_178->effectiveFlgSet();
        }
    }
}
void MissionBattleManager::updateChild()
{
    if (m_168->isMyTurn()) {
        if (m_848 <= 0)
            m_848 = CommonUtils::getNowUnitxTime();
    } else {
        m_848 = 0;
    }
    if (BattleState::shared()->isPlayRaidMission()) {
        if (m_744 % 30 == 0)
            dispNewestStamp();
        m_744 = m_744 + 1;
    }
    if (m_838->getIsVisible()) {
        BattleUnit* focus = m_168->getFocusTarget();
        if (focus && !focus->isDead()) {
            double hp = (double)focus->getHp();
            long long mx = focus->getTotalMaxHp();
            long long den = mx > 1 ? mx : 1;
            int pct = (int)(hp / (double)den * 100.0);
            m_838->changeString(std::string(cocos2d::CCString::createWithFormat("%s: %d%%", TextManager::shared()->getText("HP").c_str(), pct)->getCString()), false);
        } else {
            m_838->changeString(std::string(), false);
        }
    }
    if (m_2f0) {
        useItem();
        m_2f0 = false;
        return;
    }
    if (m_34a)
        m_34a = false;
    m_608->update();
    updateMenuBtn();
    updateUnitChangeBtn();
    if (FUNC_AUTOBATTLE) {
        if (!isTutoPlaying())
            m_580->setIsEnable(FUNC_AUTOBATTLE);
        if (m_168->isMyTurn() && m_588)
            updateAutoBattle();
    }
    if (m_6c8[6]) {
        bool repeat = MissionRepeatConfigInfo::shared()->getAutoRepeatFlg();
        static_cast<SpriteButton*>(m_6c8[6])->setIsVisible(repeat);
    }
    if (m_644 > 0) {
        m_644--;
        if (m_644 == 0) {
            if (m_648) {
                GameLayer::shared()->clear(13);
                bool haveUlt = false;
                bool haveExtra = false;
                bool haveSkill = false;
                haveSkill = m_648->isHaveSkill();
                haveExtra = m_648->isHaveExtraSkill();
                haveUlt = m_648->isHaveUltimateSkill();
                if (m_648->isStartOverDrive()) {
                    if (m_648->getDbbBondedUserUnitId().empty()) {
                        haveSkill = false;
                        haveExtra = false;
                    } else {
                        haveSkill = true;
                        haveExtra = m_648->getBattleUnitDbbBondLevel() > 3;
                    }
                    haveUlt = true;
                }
                if (m_450) {
                    size_t n = m_648->getDbbBondedUserUnitId().length();
                    if (n > 0)
                        setSkillDbbInfo(13, 12.0f, m_648);
                } else do {
                    int y = 12;
                    if (haveSkill) {
                        bool bonded = m_648->isStartOverDrive() && m_648->getDbbBondedUserUnitId().length() > 0;
                        if (bonded)
                            setSkillInfo(13, y, m_648->getBattleUnitSkill(), m_648->getBattleUnitDbbBondedSkill());
                        else
                            setSkillInfo(13, y, m_648->getBattleUnitSkill(), NULL);
                        y += 60;
                    }
                    if (haveExtra) {
                        bool bonded = m_648->isStartOverDrive() && m_648->getDbbBondedUserUnitId().length() > 0;
                        if (bonded)
                            setSkillInfo(13, y, m_648->getBattleUnitExtraSkill(), m_648->getBattleUnitDbbBondedExtraSkill());
                        else
                            setSkillInfo(13, y, m_648->getBattleUnitExtraSkill(), NULL);
                        if (!haveUlt)
                            break;
                        y += 60;
                    }
                    if (haveUlt)
                        setSkillInfo(13, y, m_648->getBattleUnitUltimateSkill(), NULL);
                } while (0);
            }
        }
    }
    updateSparkDraw();
    if (m_828) {
        m_828 = false;
        m_600 = (m_600 == 3) ? 1 : m_600 + 1;
        refreshBattleSpeedBtn();
    }
    if (BattleState::shared()->isAutoBattle()) {
        for (int i = 0; i < 10; i++) {
            m_858.m_70[i]->setOpacity(80);
            m_858.m_c8[i]->setOpacity(80);
        }
        m_858.m_c0->setOpacity(80);
        m_858.m_68->setOpacity(80);
    } else {
        int v = 0x50;
        if (isWaitActionCheck()) {
            if (m_170->isActionEnable())
                v = -1;
            else
                v = 0x50;
        }
        for (int i = 0; i < 10; i++) {
            m_858.m_70[i]->setOpacity(v);
            m_858.m_c8[i]->setOpacity(v);
        }
        m_858.m_c0->setOpacity(v);
        m_858.m_68->setOpacity(v);
    }
}
void MissionBattleManager::DbbInterfaceController::update() {  }
void MissionBattleManager::dispNewestStamp()
{
    int lastId = UserChatLogInfoList::shared()->getLastLogId();
    if (m_740 < lastId) {
        UserChatLogInfo* info = UserChatLogInfoList::shared()->getObjectWithKey(lastId);
        bool skip;
        {
            std::string type = info->getChatType();
            skip = type != "2";
        }
        if (!skip) {
            bool same;
            {
                std::string uid = info->getUserId();
                std::string myId = UserInfo::shared()->getUserID();
                same = uid == myId;
            }
            if (!same) {
                removeStampSprites();
                cocos2d::CCPoint a(-48.0f, 180.0f);
                cocos2d::CCPoint b(-48.0f, 178.0f);
                cocos2d::CCPoint c(0.5f, 0.5f);
                m_6c8[0] = static_cast<cocos2d::CCNode*>(RaidUtils::setDrawBalloon(0x22, a, c, 1010, 1.0f, false, true));
                m_6c8[1] = static_cast<cocos2d::CCNode*>(RaidUtils::setDrawStamp(info->getContent(), 0x22, b, c, 1010, 0.4f, false));
                dispStampUnitMark(info);
                m_740 = lastId;
            }
        }
    }
}
int MissionBattleManager::useItem()
{
    UserEquipItemInfo* equip = GameUtils::getBattleEquipItemInfo(UserState::shared()->getItemOrder());
    if (equip == nullptr) {
        return 0;
    }
    if (equip->getItemNum() == 0) {
        return 0;
    }
    ItemMst* item = ItemMstList::shared()->getObject(equip->getItemID());
    if (item == nullptr) {
        return 0;
    }
    if (item->getTargetType() == 4) {
        BattleUnit* u = m_168->getBattleUnit(0);
        if (u == nullptr) {
            return 0;
        }
        u->procItem(item, u, false);
    } else {
        BattleParty* party;
        if (item->getTargetType() == 2) {
            party = getEnemyParty();
        } else {
            party = getPlayerParty();
        }
        if (item->getTargetArea() == 2) {
            for (int i = 0; i < party->getCount(); i++) {
                BattleUnit* u = party->getBattleUnit(i);
                if (u->isUseItem(item)) {
                    u->procItem(item, u);
                }
            }
        }
        if (item->getTargetArea() == 1) {
            PlayerUnit* u = static_cast<PlayerUnit*>(party->getBattleUnitWithPosition(UserState::shared()->getUnitOrder()));
            if (u != nullptr && u->isUseItem(item)) {
                u->procItem(item, u);
            }
        }
    }
    equip->useItem();
    if (equip->getUseNum() <= equip->getItemNumOrig()) {
        BattleUseItemLogList::shared()->add(item->getItemID());
    }
    updateItemIconList();
    updatePlayerPartyStatus();
    return equip->getItemNum();
}
void MissionBattleManager::updateMenuBtn()
{
    if (GameLayer::getOffsetY() != 0.0f) {
        if (isTutoPlaying())
            return;
        m_560->isRunningAction();
        if (BattleState::shared()->isPlayRaidMission()) {
            if (!m_570->isRunningAction())
                m_570->setIsEnable(isTurnInterval());
        }
        BattleState::shared()->isPlayGuildRaidMission();
        return;
    }
    BattleParty* party = BattleState::shared()->getEnemyParty();
    if (party != nullptr && party->getAliveCnt() == 0)
        return;
    if (m_560->getButtonY() == m_620) {
        if (isTurnInterval())
            return;
        slideOutEscapeBtn();
        slideOutTalkTab();
        return;
    }
    if (!BattleState::shared()->isAutoBattle() && isTurnInterval() && !m_168->isEscape()) {
        slideInEscapeBtn();
        slideInTalkTab();
    }
}
class BattleIface {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual bool s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual bool s20();
};
void MissionBattleManager::updateUnitChangeBtn() {
    if (!m_568) return;
    BattleParty* enemy = BattleState::shared()->getEnemyParty();
    if (enemy) {
        if (enemy->getAliveCnt() == 0) return;
    }
    if (reinterpret_cast<SpriteButton*>(m_568)->getButtonX() == m_62c) {
        if (reinterpret_cast<BattleManager*>(this)->isTurnInterval()) {
            if (!m_641) return;
        }
        slideOutUnitChnageBtn();
        return;
    }
    if (BattleState::shared()->isAutoBattle()) return;
    if (!reinterpret_cast<BattleManager*>(this)->isTurnInterval()) return;
    if (!reinterpret_cast<BattleIface*>(m_168)->s9()) return;
    if (reinterpret_cast<BattleIface*>(m_168)->s20()) return;
    if (!m_641) {
        slideInUnitChnageBtn();
    }
}
void MissionBattleManager::setSkillInfo(int a0, float a1, BattleUnitSkill* a2, BattleUnitSkill* a3) {
    if (UserConfigInfo::shared()->getDispSkillInfo() != 1) return;
    GameSprite* frame = GameSprite::init(CommonUtils::getTextureForResource(std::string("list_frame1.png")));
    GameLayer::shared()->addChild(a0, reinterpret_cast<cocos2d::CCNode*>(frame));
    int w = frame->getWidth();
    int x = (320 - w) / 2;
    float fx = (float)x;
    float y = a1 + 0.0f;
    frame->setPosition(fx, y);
    GraphicUtils::fillRect(a0, fx + 24.0f, y + 34.0f, 272.0f, 0.5f, GameScene::getSystemColor(std::string("GOLD_LABEL")));

    float bx = fx + 20.0f;
    cocos2d::CCTexture2D* tex = CommonUtils::getTextureForResource(std::string("battle_ui.png"));
    GameSprite* bar;
    float by;
    if (a2->isUltimate()) {
        by = y + 8.0f;
        bar = GameSprite::init(tex, cocos2d::CCRect(149.0f, 472.0f, 93.0f, 8.0f));
    } else if (a2->isExtra()) {
        by = y + 6.0f;
        if (a3) {
            bar = GameSprite::init(CommonUtils::getTextureForResource(std::string("battle_ui_bonded_super_brave_burst_skill_label.png")));
        } else {
            bar = GameSprite::init(tex, cocos2d::CCRect(149.0f, 455.0f, 85.0f, 7.0f));
        }
    } else {
        by = y + 8.0f;
        if (a3) {
            bar = GameSprite::init(CommonUtils::getTextureForResource(std::string("battle_ui_bonded_brave_burst_skill_label.png")));
        } else {
            bar = GameSprite::init(tex, cocos2d::CCRect(149.0f, 447.0f, 57.0f, 7.0f));
        }
    }
    bar->setPosition(bx, by);
    reinterpret_cast<cocos2d::CCSprite*>(bar)->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
    GameLayer::shared()->addChild(a0, reinterpret_cast<cocos2d::CCNode*>(bar));

    float tx = fx + 26.0f;
    float ty = y + 16.0f;
    {
        std::string n1 = a2->getSkillName();
        if (a3) n1 = a3->getSkillName();
        GraphicUtils::drawStringSingleLineFixLineSpace(a0, n1.c_str(), tx, ty, cocos2d::ccWHITE, 1, 14);
    }

    bool ult = a2->isUltimate();
    if (!a3 && !ult) {
        fx += 292.0f;
        const std::string& cap = reinterpret_cast<GameScene*>(m_160)->getText("LV_CAP");
        std::string lv = cap + CommonUtils::IntToString(a2->getSkillLevel());
        GraphicUtils::drawStringSingleLineFixLineSpace(a0, lv.c_str(), fx, ty, GameScene::getSystemColor(std::string("INFO_LABEL")), 3, 14);
    }

    std::string d1 = a2->getDescription();
    if (a3) d1 = a3->getDescription();
    int size = 10;
    if (d1.size() > 0xa1) size = 8;
    if (d1.size() > 0x134) size = 7;
    UserFontSetting::shared()->setActiveFont(std::string("Arial Bold.ttf"));
    y += 36.0f;
    GraphicUtils::drawString(a0, d1.c_str(), tx, y, 274.0f, 23.0f, cocos2d::ccWHITE, 4, size);
}
void MissionBattleManager::refreshBattleSpeedBtn()
{
    m_5e8->setIsVisible(m_600 == 1);
    m_5f0->setIsVisible(m_600 == 2);
    m_5f8->setIsVisible(m_600 == 3);
    m_5e8->setIsEnable(m_600 == 1);
    m_5f0->setIsEnable(m_600 == 2);
    m_5f8->setIsEnable(m_600 == 3);
    gameDirector()->setSpeedFactor((float)(unsigned int)m_600);
    UserConfigInfo::shared()->setBattleSpeed(m_600);
}
void MissionBattleManager::DbbInterfaceController::enableDbbBarMask(bool enable)
{
    GLubyte opacity = enable ? 0xff : 0x50;
    for (unsigned int i = 0; i < 10; i++) {
        m_70[i]->setOpacity(opacity);
        m_c8[i]->setOpacity(opacity);
    }
    m_c0->setOpacity(opacity);
    m_68->setOpacity(opacity);
}
void MissionBattleManager::pickTarget()
{
    if (m_458 != nullptr) {
        if (!m_458->isDead()) {
            return;
        }
    }
    int priority = UserConfigInfo::shared()->getTargetPriority();
    if (m_170->getCount() >= 1) {
        int i = 0;
        long long best = 0;
        do {
            BattleUnit* unit = m_170->getBattleUnit(i);
            if (!unit->isDead()) {
                long long atk = unit->getAtk();
                long long value = unit->getExtAtk() + atk;
                if (priority == 1) {
                    if (best > value) {
                        m_458 = unit;
                        best = unit->getAtk() + unit->getExtAtk();
                    }
                }
                if (priority == 2) {
                    if (best < value) {
                        m_458 = unit;
                        best = unit->getAtk() + unit->getExtAtk();
                    }
                }
            }
            i++;
        } while (i < m_170->getCount());
    }
    m_168->touchMonster(m_458);
}
struct ActionCallData {
    long long _p0;
    long long _p1;
    long long _p2;
    BattleUnit* unit;
    int type;
};
void MissionBattleManager::actionCallBack(cocos2d::CCNode* sender, void* data)
{
    BattleState::shared()->getBattleManager()->actualAutoBattlePlayerUnitQueuedFired();
    if (data == nullptr) {
        return;
    }
    ActionCallData* d = (ActionCallData*)data;
    if (d->type == 5 && m_168->getCount() >= 1) {
        int i = 0;
        do {
            if (static_cast<PlayerParty*>(m_168)->getBattlPlayer(i)->getActionType() == 5) {
                return;
            }
            i++;
        } while (i < m_168->getCount());
    }
    m_168->touchPlayer(d->unit, d->type);
    return;
}
bool MissionBattleManager::isAutoBattleOn() { return m_588; }
void MissionBattleManager::slideOutRaidPartyInfoLayer(float t)
{
    ScrlLayer* layer = GameLayer::shared()->getLayer(5);
    if (!m_6c0->isRunningAction() && layer->numberOfRunningActions() == 0) {
        cocos2d::CCMoveBy* by = cocos2d::CCMoveBy::create(t, cocos2d::CCPoint(-128.0f, 0.0f));
        cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(by, NULL);
        layer->runAction(seq);
        if (t != 0.0f) {
            cocos2d::CCDelayTime* delay = cocos2d::CCDelayTime::create(t);
            cocos2d::CCPoint p = CommonUtils::convertPosition(cocos2d::CCPoint(4.0f, 4.0f));
            cocos2d::CCMoveTo* mv = cocos2d::CCMoveTo::create(t * 0.5f, p);
            seq = cocos2d::CCSequence::create(delay, mv, NULL);
            m_6c0->runButtonAction(seq);
        }
        BattleState::shared()->setRaidPartyInfoDispFlg(false);
    }
}
void MissionBattleManager::slideInRaidPartyInfoLayer(float dt)
{
    ScrlLayer* layer = GameLayer::shared()->getLayer(5);
    if (!m_6c0->isRunningAction()) {
        if (layer->numberOfRunningActions() == 0) {
            float half = dt * 0.5f;
            cocos2d::CCMoveBy* move = cocos2d::CCMoveBy::create(half, cocos2d::CCPoint(-32.0f, 0.0f));
            cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(move, NULL);
            m_6c0->runButtonAction(seq);
            if (dt != 0.0f) {
                if (layer->getPositionX() < 0.0f) {
                    cocos2d::CCDelayTime* delay = cocos2d::CCDelayTime::create(half);
                    cocos2d::CCMoveBy* move2 = cocos2d::CCMoveBy::create(dt, cocos2d::CCPoint(128.0f, 0.0f));
                    cocos2d::CCFiniteTimeAction* seq2 = cocos2d::CCSequence::create(delay, move2, NULL);
                    layer->runAction(seq2);
                }
            }
            BattleState::shared()->setRaidPartyInfoDispFlg(true);
        }
    }
}
void MissionBattleManager::slideOutRaidPartyInfoLayer()
{
    slideOutRaidPartyInfoLayer(0.3f);
}
void MissionBattleManager::slideInRaidPartyInfoLayer()
{
    slideInRaidPartyInfoLayer(0.3f);
}
void MissionBattleManager::updateRaidInfo() {
    int oldRest = m_6b8;
    if (oldRest != RaidRoomMissionInfo::shared()->getRestTime()) {
        m_6b8 = RaidRoomMissionInfo::shared()->getRestTime();
        m_688 = CommonUtils::getNowUnitxTime();
    }
    int elapsed = (int)CommonUtils::getNowUnitxTime() - (int)m_688;
    int rest = m_6b8 - elapsed;
    if (rest < 0) rest = 0;
    if (m_690 != rest) {
        RaidUtils::questTimeCount(m_160, rest);
        m_690 = rest;
    }
    if (elapsed % 10 == 0) {
        RaidUtils::roomInfoUpDate();
        RaidUtils::userInfoDraw(m_160, 5, 0, 0);
    }
}
class GuildRaidRoundInfo {
public:
    static GuildRaidRoundInfo* shared();
    int getCurrentPhaseEndTime();
};
class GuildRaidUserInfo {
public:
    static GuildRaidUserInfo* shared();
    bool getHasAppSuspended();
    void setHasAppSuspended(bool a);
};
class GuildRaidBattleGuardianPartGroup : public cocos2d::CCMutableArray<GuildRaidBattleGuardianPart*> {};
class GuildPusherCheckerScene {
public:
    explicit GuildPusherCheckerScene(bool a);
    char _p[0x340];
};
class GameSceneIface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95(GuildPusherCheckerScene* a, bool b);
};
class MBMIface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
};
void MissionBattleManager::updateGuildRaidInfo() {
    int t = GuildRaidRoundInfo::shared()->getCurrentPhaseEndTime();
    int n = t < 0 ? 0 : t;
    if (m_690 != n) {
        GuildUtils::questTimeCount(reinterpret_cast<GameScene*>(m_160), n);
        m_690 = n;
    }
    if (!BattleState::shared()->isPlayGuildRaidMission()) return;
    if (!BattleState::shared()->isGuildRaidBossBattle()) return;
    if (!reinterpret_cast<BattleIface*>(reinterpret_cast<BattleManager*>(this)->getPlayerParty())->s9()) return;
    if (!reinterpret_cast<BattleManager*>(this)->isTurnInterval()) return;
    if (GuildRaidUserInfo::shared()->getHasAppSuspended()) {
        BattleState::shared()->setWasBattleDisconnect(true);
        GuildPusherCheckerScene* s = new GuildPusherCheckerScene(true);
        reinterpret_cast<GameSceneIface*>(m_160)->v95(s, false);
        GuildRaidUserInfo::shared()->setHasAppSuspended(false);
        return;
    }
    long long now = CommonUtils::getNowUnitxTime();
    long long d = now - m_848;
    if (d > 0) {
    if (d < 3) return;
    reinterpret_cast<BattleManager*>(this)->getPlayerParty()->updateGuildPusherData();
    if (reinterpret_cast<BattleManager*>(this)->getPlayerParty()->checkGuildRaidPartyDamage()) {
        m_840 = true;
    }
    m_848 = now;
    BattleParty* enemy = reinterpret_cast<BattleManager*>(this)->getEnemyParty();
    for (int i = 0; i < enemy->getCount(); ++i) {
        BattleUnit* unit = enemy->getBattleUnit(i);
        std::string id = reinterpret_cast<MonsterUnit*>(unit)->getMonsterID();
        std::string sub = id.substr(id.find("G") + 1);
        std::string bossId = GuildRaidInfo::shared()->getBossEncID();
        GuildRaidBattleGuardianPartList* list = GuildRaidBattleGuardianPartList::shared();
        int gid = CommonUtils::StrToInt(bossId);
        GuildRaidBattleGuardianPartGroup* g = (GuildRaidBattleGuardianPartGroup*)list->getGuildRaidBattleGuardianPartsByGuardianId(gid);
        for (unsigned int j = 0; j < g->count(); ++j) {
            GuildRaidBattleGuardianPart* part = g->getObjectAtIndex(j);
            if (part->getRoomGuardPartID() == CommonUtils::StrToInt(sub)) {
                    GuildRaidBattleGuardianPart* p2 = g->getObjectAtIndex(j);
                    if (p2) {
                        if (p2->getIncrementRespawnId() > m_850) {
                            unit->setHp(0);
                            reinterpret_cast<MBMIface*>(this)->v83();
                        }
                    }
                break;
            }
        }
    }
    } else {
        m_848 = CommonUtils::getNowUnitxTime();
    }
}
class BattleDebugUnitStatusScene {
public:
    BattleDebugUnitStatusScene();
    char _p[0x338];
};
class BIface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(BattleUnit* u);
    virtual bool v9();
};
class MBMIface_9fd4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual bool v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
};
class GSIface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95(void* s, bool b);
};
class DirIface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22(float f);
};
class UIface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual bool v107();
};
#define PT(off) (*reinterpret_cast<cocos2d::CCPoint*>(reinterpret_cast<char*>(this) + (off)))
#define SC (reinterpret_cast<BaseScene*>(m_160))
#define GS (reinterpret_cast<GameScene*>(m_160))
#define BM (reinterpret_cast<BattleManager*>(this))
#define BP (reinterpret_cast<BattleParty*>(m_168))
#define BPL (reinterpret_cast<BattleParty*>(m_170))
#define PPY (reinterpret_cast<PlayerParty*>(m_168))
#define MBMV (reinterpret_cast<MBMIface_9fd4*>(this))
bool MissionBattleManager::touchBeganChild(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    if (m_840) {
        m_840 = BM->getPlayerParty()->checkGuildRaidPartyDamage();
        return true;
    }
    if (!BM->isStartBattle()) return true;
    if (m_34a) return true;
    if (m_35c) return true;
    m_340 = clock();
    m_618 = true;
    m_348 = false;
    {
        cocos2d::CCPoint tmp = t->getLocationInView();
        PT(0x300) = tmp;
    }
    PT(0x320) = PT(0x300);
    if (SC->isTouchObject(0x3f9, t)) {
        slideOutRaidPartyInfoLayer(0.3f);
    } else if (SC->isTouchObject(0x3fa, t)) {
        slideInRaidPartyInfoLayer(0.3f);
    }
    m_61c = reinterpret_cast<ScrlObjectList*>(m_608)->getScrlX();
    if (BM->isTurnInterval()) {
        if ((SC->isTouchObject(0x3e8, t) && !BM->isSelectDbbMode()) || (SC->isTouchObject(0x850, t) && !MBMV->v90())) {
            GS->playOkSe();
            GS->pushSceneWithSceneID(0x41);
            return true;
        }
        if (SC->isTouchObject(0x3f7, t)) {
            PPY->setEscapeFlg(true);
            return true;
        }
        if (SC->isTouchObject(0x3f8, t)) {
            GS->pushSceneWithSceneID(0x4f3);
            return true;
        }
    }
    if (SC->isTouchObject(0x84e, t) && BPL->isActionEnable()) {
        if (!BM->isWaitActionCheck()) return true;
        if (BP->isEndTurn()) return true;
        if (getAutoBattleEnableState()) return true;
        if (m_858.m_64) return true;
        if (!reinterpret_cast<BattleParty*>(BM->getPlayerParty())->isUseDbb()) return true;
        GS->pushSceneWithSceneID(0x15f9a);
        return true;
    }
    if (SC->isTouchObject(m_600 + 0x849, t) && !m_450) {
        m_828 = true;
        return true;
    }
    if (m_588) return true;
    for (int i = 0; i < 6; ++i) {
        BattleUnit* u = BP->getBattleUnitWithPosition(i);
        if (!u) continue;
        if (!reinterpret_cast<UIface*>(u)->v107()) continue;
        if (u->isStartAction()) continue;
        if (!u->isActionEnable()) continue;
        if (!SC->isTouchObject(i + 0x64, t)) continue;
        if (m_808) continue;
        if (BattleState::shared()->isAutoBattle()) continue;
        onFlickNavi(reinterpret_cast<PlayerUnit*>(u));
        if (u->isHaveSkill()) {
            m_644 = 10;
            m_648 = (PlayerUnit*)u;
        }
        if (!m_450) {
            if (u->isUseUltimateSkill()) {
                m_644 = 10;
                m_648 = (PlayerUnit*)u;
                u->reserveSkill();
            } else if (!u->isUseSkill()) {
            bool sod = false;
            {
                std::string s = reinterpret_cast<PlayerUnit*>(u)->getDbbBondedUserUnitId();
                if (!s.empty()) sod = u->isStartOverDrive();
            }
            if (sod || u->isUseExtraSkill()) u->reserveSkill();
            else u->reserveAttack();
            } else if (!u->isDead()) {
                u->reserveSkill();
            }
        } else if (u->isUseDbbSkill() && u->isUseDbbSkillEnabled()) {
                m_644 = 10;
                m_648 = (PlayerUnit*)u;
                u->reserveSkill();
        }
    }
    for (int i = BPL->getCount() - 1; i >= 0; --i) {
        BattleUnit* u = BPL->getBattleUnit(i);
        if (!reinterpret_cast<BIface*>(m_168)->v9()) continue;
        if (u->isDead()) continue;
        if (!SC->isTouchObject(i + 0x28a, t)) continue;
        reinterpret_cast<BIface*>(m_168)->v8(u);
        break;
    }
    if (!m_808) {
        if (BM->isTurnInterval()) {
            if (SC->isTouchObject(0x3e8, t)) {
                GS->playOkSe();
                GS->pushSceneWithSceneID(0x41);
                return true;
            }
            if (SC->isTouchObject(0x3f7, t)) {
                PPY->setEscapeFlg(true);
                return true;
            }
            if (SC->isTouchObject(0x3f8, t) && !BattleState::shared()->isAutoBattle()) {
                GS->pushSceneWithSceneID(0x4f3);
                return true;
            }
        }
        if (BM->isTurnInterval() && !m_641 && BM->isActionEnable() && !BattleState::shared()->isAutoBattle() && SC->isTouchObject(0x40c, t)) {
            GS->playOkSe();
            GS->pushSceneWithSceneID(0x4b);
            return true;
        }
    }
    if (SC->isTouchObject(0x845, t)) {
        int v = m_2f4;
        DirIface* d = reinterpret_cast<DirIface*>(cocos2d::CCDirector::sharedDirector());
        bool nv = (v == 0);
        d->v22(nv ? 0.2f : 1.0f);
        m_2f4 = nv;
    }
    if (SC->isTouchObject(0x847, t)) {
        for (int i = 0; i < BP->getCount(); ++i) PPY->getBattlPlayer(i)->incSkillGage(0x2710);
        BP->fullOverDriveGage();
        BP->incDbbGauge(0x64);
        MBMV->v100();
    }
    if (SC->isTouchObject(0x846, t)) {
        reinterpret_cast<GSIface*>(m_160)->v95(new BattleDebugUnitStatusScene(), false);
        if (UserDebugInfo::shared()->getAgeingFlg()) UserDebugInfo::shared()->setAgeingFlg(false);
    }
    return true;
}
bool MissionBattleManager::DbbInterfaceController::isSelectItem() { return m_64; }
void MissionBattleManager::onFlickNavi(PlayerUnit* unit)
{
    int pos = unit->getPartyPosition();
    std::string name = "frame";
    name += CommonUtils::IntToString(pos + 1);
    LayoutCacheList* list = m_160->getLayoutCacheList();
    LayoutCache* cache = list->getObject(name);
    float px = cache->getX();
    float hw = cache->getWidth() * 0.5f;
    float py = cache->getY();
    BattleParty* party = unit->getMyParty();
    bool ult = false, skill = false, extra = false;
    if (unit->isStartOverDrive()) {
        ult = unit->isUseUltimateSkill();
    } else {
        skill = unit->isUseSkill();
        extra = unit->isUseExtraSkill();
    }
    px += hw;
    SuperAnimEx* target = nullptr;
    if (isSelectDbbMode()) {
        if (unit->isUseDbbSkill() && unit->isUseDbbSkillEnabled()) {
            if (pos < 3) px += 26.0f;
            target = m_7e0;
            py += -40.0f;
        }
    } else if (unit->isStartOverDrive()) {
        if (ult) {
            if (pos < 3) px += 26.0f;
            target = m_7b8;
            py += -40.0f;
            if (unit->getDbbBondedUserUnitId().length() > 0) {
                if (pos > 2) px -= 60.0f;
                if (unit->getBattleUnitDbbBondLevel() <= 3) target = m_7d0;
                else target = m_7d8;
            }
        } else {
            target = m_798;
            px += 8.0f;
            py += 32.0f;
            if (unit->getBattleUnitDbbBondLevel() >= 1) {
                float dy = -72.0f;
                px += (pos < 3) ? 16.0f : -60.0f;
                py += dy;
                int lv = unit->getBattleUnitDbbBondLevel();
                if (lv <= 3) target = m_7e8;
                else if (lv >= 4) target = m_7f0;
            }
        }
    } else {
        if (unit->isHaveUltimateSkill() && party->isFullOverDriveGage()) {
            if (skill && extra) target = m_7b0;
            else if (skill) target = m_7a8;
            else if (extra) target = m_800;
            else target = m_7a0;
        } else {
            if (skill && extra) target = m_790;
            else if (skill) target = m_788;
            else if (extra) target = m_7f8;
            else target = m_798;
        }
    }
    if (target) {
        if (target == m_798) {
            if (pos < 3) px += 8.0f;
            py += 32.0f;
        } else if (target == m_788 || target == m_790) {
            if (pos < 3) px += 8.0f;
            py += -40.0f;
        } else if (target == m_7a0 || target == m_7a8) {
            px += (pos < 3) ? 36.0f : 8.0f;
            py += -40.0f;
        } else if (target == m_7b0) {
            if (pos < 3) px += 36.0f;
            py += -40.0f;
        } else if (target == m_800) {
            px += (pos < 3) ? 15.0f : -30.0f;
            py += -20.0f;
        } else if (target == m_7f8) {
            px += (pos < 3) ? 0.0f : -30.0f;
            py += -20.0f;
        }
        if (m_858.m_64) py += m_858.m_60;
        target->setPosition(px, py);
        target->setWaitFrame(10);
        target->restart();
        m_808 = true;
    }
}
bool MissionBattleManager::getChangeUnitFlg() { return m_641; }
void MissionBattleManager::touchMovedChild(cocos2d::CCTouch* t, cocos2d::CCEvent* e)
{
    cocos2d::CCPoint p = t->getLocationInView();
    if (isTouchItemArea(t)) {
        m_608->setAccel(m_320.x - p.x);
        m_320 = p;
    }
    m_349 = true;
}
bool MissionBattleManager::isTouchItemArea(cocos2d::CCTouch* touch) {
    LayoutCache* cache = static_cast<LayoutCache*>(static_cast<LayoutCacheList*>(m_160->getLayoutCacheList())->getObject("item_area"));
    float x = cache->getX();
    float y = cache->getY();
    float w = cache->getWidth();
    float h = cache->getHeight();
    float off = GameLayer::getOffsetY();
    cocos2d::CCRect rect(x, y, w, h - off);
    cocos2d::CCPoint pt = touch->getLocationInView();
    return CommonUtils::containsPoint(rect, pt);
}
extern int FUNC_BB_TIMER;
static inline size_t lenOf(const std::string& s) { return s.length(); }
void MissionBattleManager::touchEndedChild(cocos2d::CCTouch* touch, cocos2d::CCEvent* ev) {
    if (!m_618) return;
    m_618 = false;
    cocos2d::CCPoint pt = touch->getLocationInView();
    bool acted = false;
    if (m_349) {
        float dx = pt.x - m_300.x;
        float dy = pt.y - m_300.y;
        int flick = (dx < -30.0f) & (dy < 60.0f) & (dy >= -120.0f);
        for (int i = 0; i != 6; i++) {
            BattleUnit* u = m_168->getBattleUnitWithPosition(i);
            if (!u) continue;
            if (u->isReserveAttack() || u->isReserveSkill()) {
                if (m_168->isEnableOverDrive() && m_168->isFullOverDriveGage() && !reinterpret_cast<PlayerParty*>(m_168)->isOverDriveReady() && !isSelectDbbMode() && ((flick & u->isHaveUltimateSkill()) == 1)) {
                    m_168->touchPlayer(u, 5);
                    acted = true;
                }
            }
            if (u->isReserveSkill()) {
                if (isSelectDbbMode()) {
                    bool ud = u->isUseDbbSkill();
                    if (ud && dy <= -30.0f) {
                        u->setSelectSkill(u->getBattleUnitDbbSkills());
                        acted = true;
                    }
                } else if (u->isStartOverDrive()) {
                    int bond = u->getBattleUnitDbbBondLevel();
                    if (bond >= 1 && dx < -30.0f && dy < 60.0f && dy >= -120.0f) {
                        u->setSelectSkill(reinterpret_cast<BattleUnitSkill*>(u->getBattleUnitDbbBondedSkill()));
                        acted = true;
                    } else {
                        int bond2 = u->getBattleUnitDbbBondLevel();
                        if (bond2 >= 4 && dx >= 30.0f && dy < 20.0f && dy >= -120.0f) {
                            u->setSelectSkill(reinterpret_cast<BattleUnitSkill*>(u->getBattleUnitDbbBondedExtraSkill()));
                            acted = true;
                        } else {
                            bool ult = u->isUseUltimateSkill();
                            if (dy <= -30.0f && ult) {
                                u->setSelectSkill(reinterpret_cast<BattleUnitSkill*>(u->getBattleUnitUltimateSkill()));
                                acted = true;
                            }
                        }
                    }
                } else {
                    bool ult = u->isUseUltimateSkill();
                    if (dy <= -30.0f && ult) {
                        u->setSelectSkill(reinterpret_cast<BattleUnitSkill*>(u->getBattleUnitUltimateSkill()));
                        acted = true;
                    } else {
                        bool ex = u->isUseExtraSkill();
                        if (ex && dx >= 30.0f && dy < 20.0f && dy >= -120.0f) {
                            u->setSelectSkill(reinterpret_cast<BattleUnitSkill*>(u->getBattleUnitExtraSkill()));
                            acted = true;
                        } else {
                            bool us = u->isUseSkill();
                            if (dy <= -30.0f && us) {
                                u->setSelectSkill(u->getBattleUnitSkill());
                                acted = true;
                            }
                        }
                    }
                }
                int elapsed = (clock() - m_340) / 1000;
                if (!(FUNC_BB_TIMER > elapsed)) acted = false;
                if (acted) {
                    if (isSelectDbbMode()) {
                        m_168->touchPlayer(u, 1001);
                        m_34a = true;
                        reinterpret_cast<PlayerUnit*>(u)->activateUnitDbb();
                        UserUnitDbbInfo* info = UserUnitDbbInfoList::shared()->objectForKey(u->getUserUnitID());
                        UserUnitInfo* bonded = UserUnitInfoList::sharedOriginal()->getObjectWithUserUnitID(info->getDbbBondedUserUnitId());
                        {
                        std::string partner = bonded ? bonded->getUnitID() : std::string();
                        DbbMst* dbb = reinterpret_cast<DbbMst*>(DbbMstList::shared()->getDbbMstByUnitIdsCombo(u->getUnitID(), partner));
                        if (dbb) {
                            size_t n = lenOf(dbb->getSkillId());
                            if (n != 0) {
                                UnitSkillLevelMst* lvl = reinterpret_cast<UnitSkillLevelMst*>(UnitSkillLevelMstList::shared()->getObject(dbb->getSkillId(), info->getBondLevel()));
                                if (lvl) {
                                    int cost = lvl->getBraveBurstCost() / 100;
                                    int rest = BattleState::shared()->getPlayerParty()->getDbbGauge() - cost;
                                    if (rest >= 0) {
                                        BattleState::shared()->getPlayerParty()->setDbbGauge(rest);
                                        static_cast<PlayerParty*>(BattleState::shared()->getPlayerParty())->setActivatedDbbId(dbb->getId());
                                        static_cast<PlayerParty*>(BattleState::shared()->getPlayerParty())->clearSelectDbbUnit();
                                        static_cast<PlayerParty*>(BattleState::shared()->getPlayerParty())->selectDbbUnit(u);
                                    }
                                }
                            }
                        }
                        }
                        m_168->battleFadeOutForDbb();
                        SoundPlayer::shared()->playLocalSe(std::string("DBB_activate.mp3"));
                    } else {
                        m_168->touchPlayer(u, 1);
                        m_34a = true;
                    }
                }
            }
            if (u->isReserveAttack() || u->isReserveSkill()) {
                bool ge = isGuardEnable();
                if (dy >= 60.0f && ge && !isSelectDbbMode()) {
                    m_168->touchPlayer(u, 3);
                    BattleLog::shared()->incGuardCnt(1);
                    acted = true;
                }
            }
            if (acted) {
                u->cancelReserveAttack();
                u->cancelReserveSkill();
                break;
            }
        }
        if (dy > -60.0f && dx < 0.0f && dy < 60.0f && m_654) {
            BattleState::shared()->setPouseFlg(true);
            m_160->playOkSe();
            m_160->pushSceneWithSceneID(0x48);
        }
    } else {
        if (m_160->isTouchObject(0x849, touch) && !m_450) {
            sgToggleAutoBattle();
        }
        acted = false;
    }
    for (int i = 0; i != 6; i++) {
        BattleUnit* u = m_168->getBattleUnitWithPosition(i);
        if (!u) continue;
        if (isSelectDbbMode()) continue;
        if (u->isReserveAttack()) {
            if (!m_348) {
                m_168->touchPlayer(u, 0);
                acted = true;
            }
        } else if (u->isReserveSkill()) {
            if (m_348) {
                u->cancelReserveSkill();
            } else if (m_160->isTouchObject(100 + i, touch)) {
                m_168->touchPlayer(u, 0);
                acted = true;
            }
        }
        u->cancelReserveAttack();
    }
    if (!m_654 && !BattleState::shared()->isAutoBattle()) {
        bool ok = true;
        if (!isTurnInterval()) ok = false;
        if (m_61c != m_608->getScrlX()) ok = false;
        if (acted) ok = false;
        if (!m_640) ok = false;
        if (!m_168->isActionEnable()) ok = false;
        if (ok) {
            for (int k = 0; k != 5; k++) {
                UserEquipItemInfo* info = reinterpret_cast<UserEquipItemInfo*>(GameUtils::getBattleEquipItemInfo(k));
                if (!info) continue;
                if (info->getItemNum() == 0) continue;
                if (!isEnableItem(info->getItemID())) continue;
                if (!m_160->isTouchObject(k + 0x1f4, touch)) continue;
                m_858.showItemBarFooter(false);
                m_160->playOkSe();
                UserState::shared()->setItemOrder(info->getDispOrder());
                m_160->pushSceneWithSceneID(0xea);
            }
            if (m_160->isTouchObject(0x84f, touch) && !isSelectDbbMode() && !isTutoPlaying()) {
                m_858.showItemBarFooter(true);
            }
        }
    }
    if (!m_349 && !m_348 && m_160->isTouchObject(0x851, touch) && !isTutoPlaying()) {
        m_858.showItemBarFooter(false);
    }
    m_608->touchEnded();
    m_644 = 0;
    m_648 = nullptr;
    GameLayer::shared()->clear(13);
    clearAutoInfo();
    offFlickNavi();
    m_348 = false;
    m_349 = false;
}
bool MissionBattleManager::isEnableItem(std::string id)
{
    ItemMst* item = ItemMstList::shared()->getObject(id);
    if (!item) {
        return 0;
    }
    if (item->getRaidFlg()) {
        if (!BattleState::shared()->isPlayRaidMission()) {
            return 0;
        }
        if (item->getRaidUsageType() == 1) {
            return 0;
        }
        if (item->getRaidUsageType() == 3) {
            if (!BattleState::shared()->isRaidBossBattle()) {
                return 0;
            }
        }
        return 1;
    }
    if (item->getMultiFlg()) {
        return 0;
    }
    if (CommonUtils::StrToInt(item->getProcessID()) == 0x2b) {
        if (!m_168->isUseOverDriveGageIncItem()) {
            return 0;
        }
    }
    return 1;
}
void MissionBattleManager::DbbInterfaceController::showItemBarFooter(bool visible)
{
    m_64 = visible;
    if (visible) {
        m_28->setVisible(false);
        m_38->setIsVisible(false);
        m_38->setIsEnable(false);
        m_30->setIsVisible(false);
        m_30->setIsEnable(false);
        m_40->setIsVisible(true);
        m_40->setIsEnable(true);
        if (m_11d) {
            for (int k = 0; k < 10; k++) {
                m_70[k]->setVisible(false);
                m_c8[k]->setVisible(false);
            }
            m_c0->setVisible(false);
            m_68->setVisible(false);
        }
        ScrlLayer* layer = GameLayer::shared()->getLayer(10);
        layer->stopAllActions();
                layer->runAction(cocos2d::CCMoveTo::create(0.0f, cocos2d::CCPoint(layer->getLayerOffsetX(), layer->getLayerOffsetY() + m_60)));
    } else {
        m_28->setVisible(true);
        m_38->setIsVisible(true);
        m_38->setIsEnable(true);
        m_30->setIsVisible(true);
        m_30->setIsEnable(true);
        m_40->setIsVisible(false);
        m_40->setIsEnable(false);
        if (m_11d) {
            updateDbbProgressBar(m_118, m_11c);
            m_c0->setVisible(true);
            for (int k = 0; k < 10; k++) {
                m_c8[k]->setVisible(true);
            }
        }
        ScrlLayer* layer = GameLayer::shared()->getLayer(10);
        layer->stopAllActions();
                layer->runAction(cocos2d::CCMoveTo::create(0.0f, cocos2d::CCPoint(layer->getLayerOffsetX(), layer->getLayerOffsetY())));
    }
}
void MissionBattleManager::clearAutoInfo() {
    m_650 = 0;
    m_654 = false;
    cocos2d::CCNode* s = reinterpret_cast<GameScene*>(m_160)->getCacheSprite(std::string("pauseButton"), std::string("pause"));
    if (s) {
        s->setVisible(false);
    }
}
extern "C" bool _ZN7cocos2d11CCFileUtils11isFileExistEPKc(cocos2d::CCFileUtils*, const char*);
class BattleBuffListScene {
public:
    BattleBuffListScene();
    void setParam(int a, BattleUnit* u);
    char _p[0x398];
};
class GameSceneIface_e988 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95(void* s, bool b);
};
class MBMIface_e988 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual bool v90();
};
static std::string kPaths[12];
#define OPEN_BUFF(U) do { m_348 = false; BattleBuffListScene* s = new BattleBuffListScene(); s->setParam(13, (U)); reinterpret_cast<GameSceneIface_e988*>(m_160)->v95(s, false); return; } while (0)
void MissionBattleManager::touchLongChild(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    bool touched = reinterpret_cast<BaseScene*>(m_160)->isTouchObject(0x849, t);
    if (touched && !m_450) {
        m_618 = false;
        if (getAutoBattleEnableState()) return;
        if (reinterpret_cast<MBMIface_e988*>(this)->v90()) return;
        if (!reinterpret_cast<BattleManager*>(this)->isTurnInterval()) return;
        if (reinterpret_cast<BattleIface*>(m_168)->s20()) return;
        AutobattleSettingsScene* s = new AutobattleSettingsScene();
        reinterpret_cast<GameSceneIface_e988*>(m_160)->v95(s, false);
        return;
    }
    if (!FUNC_DISP_BATTLE_BUFF) return;
    if (reinterpret_cast<MBMIface_e988*>(this)->v90()) return;
    if (!reinterpret_cast<BattleManager*>(this)->isTurnInterval()) {
        if (m_170) {
            if (reinterpret_cast<BattleParty*>(m_170)->getAliveCnt() == 0) return;
            if (reinterpret_cast<BattleParty*>(m_170)->isErase()) return;
        }
        if (!reinterpret_cast<BattleManager*>(this)->isWaitActionCheck()) return;
    }
    if (reinterpret_cast<BattleIface*>(m_168)->s20()) return;
    if (!reinterpret_cast<MissionScene*>(m_160)->isBattleLooping()) return;
    if (BattleState::shared()->isAutoBattle()) return;
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(0);
        if (u) {
            if (!u->isDead()) {
                if (!u->isUnitStateWait()) return;
            }
        }
    }
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(1);
        if (u) {
            if (!u->isDead()) {
                if (!u->isUnitStateWait()) return;
            }
        }
    }
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(2);
        if (u) {
            if (!u->isDead()) {
                if (!u->isUnitStateWait()) return;
            }
        }
    }
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(3);
        if (u) {
            if (!u->isDead()) {
                if (!u->isUnitStateWait()) return;
            }
        }
    }
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(4);
        if (u) {
            if (!u->isDead()) {
                if (!u->isUnitStateWait()) return;
            }
        }
    }
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(5);
        if (u) {
            if (!u->isDead()) {
                if (!u->isUnitStateWait()) return;
            }
        }
    }
    int n = reinterpret_cast<BattleParty*>(m_170)->getCount();
    if (n >= 1) {
        for (int i = n; i > 0;) {
            --i;
            BattleUnit* u = reinterpret_cast<BattleParty*>(m_170)->getBattleUnit(i);
            if (!u->isDead()) {
                if (!u->isUnitStateWait()) return;
            }
        }
    }
    for (int k = 0; k < 12; ++k) {
        if (!_ZN7cocos2d11CCFileUtils11isFileExistEPKc(cocos2d::CCFileUtils::sharedFileUtils(), CommonUtils::getLocalPath(kPaths[k]).c_str())) return;
    }
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(0);
        if (u) {
            if (!u->isDead()) {
                if (reinterpret_cast<BaseScene*>(m_160)->isTouchObject(2, 600, t)) OPEN_BUFF(u);
            }
        }
    }
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(1);
        if (u) {
            if (!u->isDead()) {
                if (reinterpret_cast<BaseScene*>(m_160)->isTouchObject(2, 601, t)) OPEN_BUFF(u);
            }
        }
    }
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(2);
        if (u) {
            if (!u->isDead()) {
                if (reinterpret_cast<BaseScene*>(m_160)->isTouchObject(2, 602, t)) OPEN_BUFF(u);
            }
        }
    }
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(3);
        if (u) {
            if (!u->isDead()) {
                if (reinterpret_cast<BaseScene*>(m_160)->isTouchObject(2, 603, t)) OPEN_BUFF(u);
            }
        }
    }
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(4);
        if (u) {
            if (!u->isDead()) {
                if (reinterpret_cast<BaseScene*>(m_160)->isTouchObject(2, 604, t)) OPEN_BUFF(u);
            }
        }
    }
    {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_168)->getBattleUnitWithPosition(5);
        if (u) {
            if (!u->isDead()) {
                if (reinterpret_cast<BaseScene*>(m_160)->isTouchObject(2, 605, t)) OPEN_BUFF(u);
            }
        }
    }
    int m = reinterpret_cast<BattleParty*>(m_170)->getCount();
    if (m < 1) return;
    for (int i = m - 1; i >= 0; --i) {
        BattleUnit* u = reinterpret_cast<BattleParty*>(m_170)->getBattleUnit(i);
        if (!u->isDead()) {
            if (reinterpret_cast<BaseScene*>(m_160)->isTouchObject(2, i + 0x28a, t)) OPEN_BUFF(u);
        }
    }
}
bool MissionBattleManager::isDropBattleCrystal() { return 1; }
bool MissionBattleManager::isDropHeartCrystal() { return 1; }
bool MissionBattleManager::isDropMaterial()
{
    if (BattleState::shared()->isPlayRaidMission())
        return false;
    if (BattleState::shared()->isPlayCampaignMission())
        return false;
    return !BattleState::shared()->isPlayGuildRaidMission();
}
bool MissionBattleManager::isDropZel()
{
    if (BattleState::shared()->isPlayRaidMission()) return false;
    if (BattleState::shared()->isPlayCampaignMission()) return false;
    return !BattleState::shared()->isPlayGuildRaidMission();
}
bool MissionBattleManager::isDropKarma()
{
    if (BattleState::shared()->isPlayRaidMission())
        return false;
    if (BattleState::shared()->isPlayCampaignMission())
        return false;
    return !BattleState::shared()->isPlayGuildRaidMission();
}
int MissionBattleManager::getType() { return 1; }
void MissionBattleManager::setGiveupFlg(bool a0) { m_4b0 = a0; }
bool MissionBattleManager::getGiveupFlg() { return m_4b0; }
void MissionBattleManager::setCampaignRetryFlg(bool a0) { m_6a1 = a0; }
bool MissionBattleManager::getCampaignRetryFlg() { return m_6a1; }
std::string MissionBattleManager::getAreaName()
{
    MissionMst* mission = (MissionMst*)MissionMstList::shared()->getObjectWithMissionID(m_460);
    AreaMst* area = (AreaMst*)AreaMstList::shared()->getAreaMstWithAreaID(mission->getAreaID());
    return area->getAreaName();
}
class DungeonMst { public: std::string getDungeonName(); };
class DungeonMstList { public: static DungeonMstList* shared(); void* getObjectWithDungeonID(std::string); };
std::string MissionBattleManager::getDungeonName()
{
    MissionMst* mission = (MissionMst*)MissionMstList::shared()->getObjectWithMissionID(m_460);
    DungeonMst* dungeon = (DungeonMst*)DungeonMstList::shared()->getObjectWithDungeonID(mission->getDungeonID());
    return dungeon->getDungeonName();
}
std::string MissionBattleManager::getDungeonID()
{
    MissionMstList* list = MissionMstList::shared();
    MissionMst* mst = static_cast<MissionMst*>(list->getObjectWithMissionID(m_460));
    return mst->getDungeonID();
}
std::string MissionBattleManager::getMissionName() {
    MissionMstList* list = MissionMstList::shared();
    MissionMst* mst = static_cast<MissionMst*>(list->getObjectWithMissionID(m_460));
    return mst->getMissionName();
}
std::string MissionBattleManager::getMissioID() { return m_460; }
bool MissionBattleManager::isDropPlayer() { return 1; }
bool MissionBattleManager::isDropEnemy() { return 0; }
void MissionBattleManager::deadPlayerStatusVisible(PlayerUnit* a0) { setUnitPanelUIVisible(a0, 1); }
void MissionBattleManager::setPlayerStatusVisible(PlayerUnit* unit, bool visible)
{
    std::string cacheKey = getUnitCacheKey(unit);
    std::string posKey = CommonUtils::IntToString(unit->getPartyPosition());
    unit->setElemIconVisible(visible);
    unit->setGlowElemIconVisible(visible);
    if (visible) {
        unit->setElemOffIconVisible(false);
    }
    cocos2d::CCNode* label = m_160->getCacheStringLabel(cacheKey, "unit_name");
    if (label == nullptr) {
        label = m_160->getCacheStringLabel(posKey, "unit_name_pos");
    }
    label->setVisible(visible);
    cocos2d::CCNode* sprite = m_160->getCacheSprite(cacheKey, "st_base");
    if (sprite == nullptr) {
        sprite = m_160->getCacheSprite(posKey, "st_base_pos");
    }
    sprite->setVisible(visible);
    ArenaUnit& arena = *unit;
    arena.getHpLabel()->setVisible(visible);
    arena.getHpGage()->setIsVisible(visible);
    arena.getHpGageYellow()->setIsVisible(visible);
    arena.getHpGageRed()->setIsVisible(visible);
    arena.getSkillGage()->setIsVisible(visible);
    arena.getSkillGageBase()->setVisible(visible);
    arena.getHpGaugeShield()->setIsVisible(visible);
}
void* MissionBattleManager::getItemIcon(int a0) { return m_608->getObject(a0); }
void MissionBattleManager::setMenuIconMask(int idx) {
    int cur = 0;
    for (int i = 0; i < m_608->getCount(); i++) {
        ScrlObject* o = (ScrlObject*)m_608->getObject(i);
        BattleItemMenuIcon* icon = dynamic_cast<BattleItemMenuIcon*>(o);
        if (icon) {
            if (cur == idx) continue;
            cur++;
        }
        cocos2d::CCRect r = o->getObjRect();
        GameScene::setMask(10, r);
    }
}
void MissionBattleManager::refreshItems(int n) {
    for (int i = 0; i < 5; i++) {
        UserEquipItemInfo* info = static_cast<UserEquipItemInfo*>(GameUtils::getBattleEquipItemInfo(i));
        if (!info) {
            return;
        }
        ItemMst* mst = ItemMstList::shared()->getObject(info->getItemID());
        if (!mst) {
            return;
        }
        int room = mst->getMaxEquipNum() - info->getItemNum();
        info->incItemNum(room < n ? room : n);
    }
    updateItemIconList();
    updatePlayerPartyStatus();
}
void MissionBattleManager::undoItemRefresh()
{
    for (int i = 0; i < 5; i++) {
        UserEquipItemInfo* info = GameUtils::getBattleEquipItemInfo(i);
        if (info == nullptr)
            break;
        ItemMst* m = ItemMstList::shared()->getObject(info->getItemID());
        if (m == nullptr)
            break;
        int orig = info->getItemNumOrig();
        int use = info->getUseNum();
        info->setItemNum(orig - use);
    }
}
void MissionBattleManager::resetEnemyStatus()
{
    m_4d0->setString("");
    updateEnemyStatus();
}
static inline void setEnemyName(MissionBattleManager* m, std::string name)
{
    m->m_4d0->changeString(name.c_str());
    m->m_4d8->changeString(name.c_str());
}
void MissionBattleManager::updateEnemyStatus()
{
    BattleUnit* enemy = ((PlayerParty*)m_168)->getHpDispEnemyUnit();
    if (m_170->isDead() || !m_170->isReady()) {
        setEnemyName(this, "");
        setEnemyStatusVisible(false);
    } else {
        if (enemy) {
            if (strcmp(m_4d0->getString(), enemy->getUnitName().c_str()) == 0) {
            } else {
                std::string name = enemy->getUnitName();
                setEnemyName(this, name.c_str());
                m_4d0->setVisible(true);
                m_4d8->setVisible(true);
            }
            if (m_610) {
                GameLayer::shared()->removeChild(m_610);
            }
            LayoutCache* lc = m_160->getLayoutCacheList()->getObject("enemy_hp_gage");
            GameSprite* icon = (GameSprite*)GameUtils::getElementIcon(enemy->getElement(), 13.0f, 13.0f);
            m_610 = (cocos2d::CCSprite*)icon;
            float px = lc->getX() + 6.0f;
            float py = lc->getY() - 16.0f;
            icon->setPosition(px, py + 0.0f);
            GameLayer::shared()->addChild(3, 3700, m_610);
            if (enemy->isShielded()) {
                float mx = (float)enemy->getShieldMaxHp();
                float p = CommonUtils::getPercent(mx, (float)enemy->getShieldHP());
                m_818->setPercent(p);
                m_818->setIsVisible(true);
                m_4c8->setIsVisible(false);
            } else if (enemy->isScreened()) {
                m_820->setPercent(CommonUtils::getPercent((float)enemy->getScreenMaxHP(), (float)enemy->getScreenHP()));
                m_820->setIsVisible(true);
                m_4c8->setIsVisible(false);
            } else if (enemy->isStealth()) {
                setEnemyName(this, "");
                setEnemyStatusVisible(false);
            } else {
                float p = CommonUtils::getPercent((float)enemy->getTotalMaxHp(), (float)enemy->getHp());
                m_4c8->setPercent(p);
                m_4c8->setIsVisible(true);
                m_818->setIsVisible(false);
                m_820->setIsVisible(false);
            }
        }
    }
}
void MissionBattleManager::setEnemyNameVisible(bool v)
{
    m_4d0->setVisible(v);
    m_4d8->setVisible(v);
}
void MissionBattleManager::updateOverDriveBar() {
    if (!m_758[0]) {
        return;
    }
    float pct = CommonUtils::getPercent((float)m_168->getOverDriveGageLimit(), (float)m_168->getOverDriveGage());
    m_758[0]->setPercent(pct);
    m_758[1]->setPercent(pct);
    if (!m_780) {
        return;
    }
    bool enable;
    bool startOD = m_168->isStartOverDrive();
    enable = m_168->isEnableOverDrive();
    m_7c8->setIsVisible(false);
    bool show = false;
    if (enable) show = !startOD;
    if (show) {
        m_758[0]->setIsVisible(true);
        m_758[1]->setIsVisible(false);
        m_768->setVisible(true);
        m_770->setVisible(false);
        if (m_168->isFullOverDriveGage()) {
            m_7c8->setIsVisible(true);
        }
    } else {
        m_758[0]->setIsVisible(false);
        m_758[1]->setIsVisible(true);
        m_768->setVisible(false);
        m_770->setVisible(true);
    }
    m_7c0->setIsVisible(false);
    EdgeAnime* e = m_7c0;
    if (e) {
        e->setIsVisible(false);
        e->setScale(e->getScale());
        if (m_168->isFullOverDriveGage()) {
            e->setIsVisible(true);
        }
    }
}
void MissionBattleManager::requestUseItem() { m_2f0 = 1; }
void MissionBattleManager::DbbInterfaceController::enableMenuBtn(bool enable)
{
    m_30->setOpacity(enable ? 0xff : 0x50);
}
void MissionBattleManager::DbbInterfaceController::enableItemBtn(bool enable)
{
    m_38->setOpacity(enable ? 0xff : 0x50);
}
void MissionBattleManager::changeTurn()
{
    actualAutoBattlePlayerUnitQueuedFired();
    m_5a0 = false;
    static_cast<MissionScene*>(m_160)->changeTurn();
    updateItemArea();
    if (!m_168->isMyTurn()) {
        if (BattleState::shared()->isPlayChallengeMission()) {
            ChallengeBattleResultList* list = ChallengeBattleResultList::shared();
            list->incTurnCnt(BattleState::shared()->getBattleOrder(), 1);
        }
        sparkDrawFlag(false);
    }
    updateOverDriveBar();
    updateItemIconList();
    BattleState::shared()->isPlayNewTrial();
    updateCurrentTurnLabel();
}
void MissionBattleManager::updateCurrentTurnLabel()
{
    if (m_830 && m_830->getIsVisible()) {
        std::string text = TextManager::shared()->getText("TURN") + ": " + CommonUtils::IntToString(getCurrentTurnSG());
        m_830->changeString(text, false);
    }
}
void MissionBattleManager::startAction() { updateItemArea(); }
class InformationMst {
public:
    std::string getText();
};
class InformationMstList {
public:
    static InformationMstList* shared();
    InformationMst* getObject(std::string);
};
void MissionBattleManager::setTickerMessage(std::string key) {
    if (!m_2e8) {
        return;
    }
    std::string msg = "";
    InformationMst* mst = InformationMstList::shared()->getObject(key);
    if (mst) {
        msg = mst->getText();
    }
    BaseScene* scene = m_2e8->changeString(msg.c_str());
    StringLabel* label = (StringLabel*)m_2e8;
    float x = (float)scene->getScreenWidth();
    float y = m_2e8->getY();
    label->setPosition(x, y);
}
void MissionBattleManager::moveTickerMessage()
{
    float x = m_2e8->getPositionX();
    if (!(x <= -m_2e8->getContentSize().width)) {
        x = x - 1.0f;
    } else {
        float sw = (float)BaseScene::getScreenWidth();
        x = m_2e8->getContentSize().width + sw;
    }
    m_2e8->setPositionX(x);
}
long long MissionBattleManager::getChallengeHighScore()
{
    if (BattleState::shared()->isFrontierGate()) {
        return FrontierGateComInfo::shared()->getHighScore();
    }
    if (BattleState::shared()->isFGPlus()) {
        return FGPlusComInfo::shared()->getHighScore();
    }
    if (BattleState::shared()->isPlaySPChallengeMission()) {
        return SPChallengeInfo::shared()->getStartScore();
    }
    ChallengeMisUserInfoList* list = ChallengeMisUserInfoList::shared();
    ChallengeMisUserInfoObj* obj = list->getChallengeMisUserInfoObj(m_460);
    if (obj) {
        return obj->getScore();
    }
    return 0;
}
void MissionBattleManager::updateChallengeScoreLabel()
{
    if (m_518) {
        std::string s = "";
        s.append(CommonUtils::stringFormatLong(m_678, 7));

        if (getChallengeHighScore() < m_678) {
            setChallengeHighScore(m_678);
            updateChallengeHighScore();
        }
        m_518->updateString(s.c_str());
    }
}
void MissionBattleManager::setChallengeHighScore(long long score)
{
    if (BattleState::shared()->isFrontierGate()) {
        long long s = score < 0x7fffffff ? score : 0x7fffffff;
        FrontierGateComInfo::shared()->setHighScore(static_cast<int>(s));
    } else if (BattleState::shared()->isFGPlus()) {
        FGPlusComInfo::shared()->setHighScore(score);
    } else if (BattleState::shared()->isPlaySPChallengeMission()) {
        long long s = score < 0x7fffffff ? score : 0x7fffffff;
        SPChallengeInfo::shared()->setStartScore(static_cast<int>(s));
    } else {
        ChallengeMisUserInfoList* list = ChallengeMisUserInfoList::shared();
        ChallengeMisUserInfoObj* obj = list->getChallengeMisUserInfoObj(m_460);
        if (obj != nullptr && obj->getScore() < score)
            obj->setScore(score);
    }
}
void MissionBattleManager::setDispChallengeScore(long long a0) { m_678 = a0; }
long long MissionBattleManager::getDispChallengeScore() { return m_678; }
cocos2d::CCPoint MissionBattleManager::getRewardZelPoint()
{
    LayoutCache* c = m_160->getLayoutCacheList()->getObject(std::string("reward_zel"));
    float x = c->getX();
    x += c->getWidth() * 0.5f;
    return cocos2d::CCPoint(x, c->getY());
}
cocos2d::CCPoint MissionBattleManager::getRewarKarmaPoint()
{
    LayoutCache* c = m_160->getLayoutCacheList()->getObject(std::string("reward_karma"));
    float x = c->getX();
    x = x + c->getWidth() * 0.5f;
    return cocos2d::CCPoint(x, c->getY());
}
cocos2d::CCPoint MissionBattleManager::getRewarUnitPoint()
{
    LayoutCacheList* list = m_160->getLayoutCacheList();
    LayoutCache* c = list->getObject(std::string("reward_unit"));
    float x = c->getX();
    x += c->getWidth() * 0.5f;
    float y = c->getY();
    return cocos2d::CCPoint(x, y);
}
bool MissionBattleManager::isMission() { return 1; }
bool MissionBattleManager::isArena() { return 0; }
bool MissionBattleManager::isRaid() { return 0; }
void MissionBattleManager::setUIVisible(bool b)
{
    BattleUnit* u = static_cast<BattleUnit*>(static_cast<PlayerParty*>(m_168)->getHpDispEnemyUnit());
    if (u != nullptr && u->isShielded()) {
        m_818->setIsVisible(b);
        m_4c8->setIsVisible(false);
    }
    if (u != nullptr && u->isScreened()) {
        m_820->setIsVisible(b);
        m_4c8->setIsVisible(false);
    } else {
        m_4c8->setIsVisible(b);
        m_818->setIsVisible(false);
        m_820->setIsVisible(false);
    }
    m_4e8->setVisible(b);
    m_4f0->setVisible(b);
    m_4f8->setVisible(b);
    m_500->setVisible(b);
    m_508->setVisible(b);
    m_510->setVisible(b);
    if (m_568 != nullptr)
        m_568->setVisible(b);
    if (FUNC_AUTOBATTLE)
        m_580->setIsVisible(b);
    m_578->setVisible(b);
    m_4d0->setVisible(b);
    m_4d8->setVisible(b);
}
bool MissionBattleManager::isTutoPlaying()
{
    return UserInfo::shared()->isTutoPlaying();
}
float MissionBattleManager::getTutoDropHeartCrystalPer() { return static_cast<MissionScene*>(m_160)->getTutoDropHeartCrystalPer(); }
float MissionBattleManager::getTutoDropBattleCrystalPer() { return static_cast<MissionScene*>(m_160)->getTutoDropBattleCrystalPer(); }
void* MissionBattleManager::getTutoTarget() { return static_cast<MissionScene*>(m_160)->getTutoTarget(); }
void MissionBattleManager::playZelGetAnime()
{
    cocos2d::CCNode* k = m_4e8;
    if (k) {
        cocos2d::CCNode* n = m_4f0;
        cocos2d::CCFiniteTimeAction* a = cocos2d::CCScaleTo::create(0.1f, 1.2f);
        cocos2d::CCFiniteTimeAction* b = cocos2d::CCScaleTo::create(0.1f, 1.0f);
        n->runAction(cocos2d::CCSequence::create(a, b, NULL));
        cocos2d::CCFiniteTimeAction* c = cocos2d::CCScaleTo::create(0.1f, 1.0f);
        cocos2d::CCFiniteTimeAction* d = cocos2d::CCScaleTo::create(0.1f, 0.8f);
        k->runAction(cocos2d::CCSequence::create(c, d, NULL));
    }
}
void MissionBattleManager::playRewardGetAnime(GameSprite* sprite, BitmapLabelEx* label) {
    CCFiniteTimeAction* a = CCScaleTo::create(0.1f, 1.2f);
    CCFiniteTimeAction* b = CCScaleTo::create(0.1f, 1.0f);
    sprite->runAction(CCSequence::create(a, b, NULL));
    CCFiniteTimeAction* c = CCScaleTo::create(0.1f, 1.0f);
    CCFiniteTimeAction* d = CCScaleTo::create(0.1f, 0.8f);
    label->runAction(CCSequence::create(c, d, NULL));
}
void MissionBattleManager::playKarmaGetAnime()
{
    cocos2d::CCNode* k = m_4f8;
    if (k) {
        cocos2d::CCNode* n = m_500;
        cocos2d::CCFiniteTimeAction* a = cocos2d::CCScaleTo::create(0.1f, 1.2f);
        cocos2d::CCFiniteTimeAction* b = cocos2d::CCScaleTo::create(0.1f, 1.0f);
        n->runAction(cocos2d::CCSequence::create(a, b, NULL));
        cocos2d::CCFiniteTimeAction* c = cocos2d::CCScaleTo::create(0.1f, 1.0f);
        cocos2d::CCFiniteTimeAction* d = cocos2d::CCScaleTo::create(0.1f, 0.8f);
        k->runAction(cocos2d::CCSequence::create(c, d, NULL));
    }
}
void MissionBattleManager::playUnitGetAnime()
{
    cocos2d::CCNode* k = m_508;
    if (k) {
        cocos2d::CCNode* n = m_510;
        cocos2d::CCFiniteTimeAction* a = cocos2d::CCScaleTo::create(0.1f, 1.2f);
        cocos2d::CCFiniteTimeAction* b = cocos2d::CCScaleTo::create(0.1f, 1.0f);
        n->runAction(cocos2d::CCSequence::create(a, b, NULL));
        cocos2d::CCFiniteTimeAction* c = cocos2d::CCScaleTo::create(0.1f, 1.0f);
        cocos2d::CCFiniteTimeAction* d = cocos2d::CCScaleTo::create(0.1f, 0.8f);
        k->runAction(cocos2d::CCSequence::create(c, d, NULL));
    }
}
void MissionBattleManager::sparkLog(BattleUnit* a0) {  }
void MissionBattleManager::fadeOutBattleBgm(float a0) { static_cast<MissionScene*>(m_160)->fadeOutBattleBgm(a0); }
void MissionBattleManager::exitMission() {  }
void MissionBattleManager::slideOutEscapeBtn()
{
    if (BattleState::shared()->isPlayRaidMission() && BattleState::shared()->isPlayGuildRaidMission()
        && !m_570->isRunningAction() && m_624 == m_570->getButtonX()) {
        float w = m_570->getContentSize().width;
        cocos2d::CCMoveBy* move = cocos2d::CCMoveBy::create(0.3f, cocos2d::CCPoint(w, 0.0f));
        cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(move, NULL);
        m_570->runButtonAction(seq);
    }
}
void MissionBattleManager::slideOutTalkTab() {
    if (!m_698) {
        return;
    }
    if (m_698->numberOfRunningActions() != 0) {
        return;
    }
    if (m_628 != m_698->getPositionX()) {
        return;
    }
    cocos2d::CCMoveBy* mv;
    {
        cocos2d::CCPoint pt(48.0f, 0.0f);
        mv = cocos2d::CCMoveBy::create(0.3f, pt);
    }
    cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create((cocos2d::CCFiniteTimeAction*)mv, (cocos2d::CCFiniteTimeAction*)0);
    m_698->runAction((cocos2d::CCAction*)seq);
    if (m_6a8) {
        cocos2d::CCMoveBy* mv2;
        {
            cocos2d::CCPoint pt(48.0f, 0.0f);
            mv2 = cocos2d::CCMoveBy::create(0.3f, pt);
        }
        cocos2d::CCFiniteTimeAction* seq2 = cocos2d::CCSequence::create((cocos2d::CCFiniteTimeAction*)mv2, (cocos2d::CCFiniteTimeAction*)0);
        m_6a8->runAction((cocos2d::CCAction*)seq2);
    }
    if (m_6b0) {
        cocos2d::CCMoveBy* mv3;
        {
            cocos2d::CCPoint pt(48.0f, 0.0f);
            mv3 = cocos2d::CCMoveBy::create(0.3f, pt);
        }
        cocos2d::CCFiniteTimeAction* seq3 = cocos2d::CCSequence::create((cocos2d::CCFiniteTimeAction*)mv3, (cocos2d::CCFiniteTimeAction*)0);
        m_6b0->runAction((cocos2d::CCAction*)seq3);
    }
}
void MissionBattleManager::slideInEscapeBtn()
{
    if (BattleState::shared()->isPlayRaidMission() && BattleState::shared()->isPlayGuildRaidMission()
        && !m_570->isRunningAction() && m_624 != m_570->getButtonX()) {
        cocos2d::CCDirector* director = cocos2d::CCDirector::sharedDirector();
        cocos2d::CCPoint q = director->convertToGL(cocos2d::CCPoint(m_624, m_570->getButtonY()));
        cocos2d::CCMoveTo* move = cocos2d::CCMoveTo::create(0.3f, q);
        cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(move, NULL);
        m_570->runButtonAction(seq);
    }
}
void MissionBattleManager::slideInTalkTab() {
    if (m_698 && m_698->numberOfRunningActions() == 0) {
        if (m_628 != m_698->getPositionX()) {
            cocos2d::CCDirector* dir = cocos2d::CCDirector::sharedDirector();
            cocos2d::CCPoint gl = dir->convertToGL(cocos2d::CCPoint(m_628, m_698->getPositionY()));
            cocos2d::CCFiniteTimeAction* mt = cocos2d::CCMoveTo::create(0.3f, gl);
            cocos2d::CCFiniteTimeAction* seq0 = cocos2d::CCSequence::create(mt, NULL);
            m_698->runAction(seq0);
            if (m_6a8) {
                cocos2d::CCFiniteTimeAction* mv = cocos2d::CCMoveBy::create(0.3f, cocos2d::CCPoint(-48.0f, 0.0f));
                cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(mv, NULL);
                static_cast<cocos2d::CCNode*>(m_6a8)->runAction(seq);
            }
            if (m_6b0) {
                cocos2d::CCFiniteTimeAction* mv = cocos2d::CCMoveBy::create(0.3f, cocos2d::CCPoint(-48.0f, 0.0f));
                cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(mv, NULL);
                static_cast<cocos2d::CCNode*>(m_6b0)->runAction(seq);
            }
        }
    }
}
void MissionBattleManager::slideOutUnitChnageBtn()
{
    if (!m_568->isRunningAction() && m_62c == m_568->getButtonX()) {
        cocos2d::CCMoveBy* move = cocos2d::CCMoveBy::create(0.3f, cocos2d::CCPoint(-80.0f, 0.0f));
        cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(move, NULL);
        m_568->runButtonAction(seq);
    }
}
void MissionBattleManager::slideInUnitChnageBtn()
{
    if (m_568->isRunningAction()) {
        return;
    }
    float cur = m_62c;
    if (cur == m_568->getButtonX()) {
        return;
    }
    cocos2d::CCDirector* director = cocos2d::CCDirector::sharedDirector();
    float bx = m_62c;
    cocos2d::CCPoint glPos = director->convertToGL(cocos2d::CCPoint(bx, m_568->getButtonY()));
    cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(cocos2d::CCMoveTo::create(0.3f, glPos), NULL);
    m_568->runButtonAction(seq);
}
void MissionBattleManager::setMenuBtnIsEnable(bool b) {
    if (GameLayer::getOffsetY() != 0.0f) {
        if (BattleState::shared()->isPlayRaidMission())
            m_570->setIsEnable(b);
        if (BattleState::shared()->isPlayGuildRaidMission())
            m_570->setIsEnable(false);
    }
}
void MissionBattleManager::slideOutMenuBtn()
{
    if (isTutoPlaying())
        return;
    if (m_560->isRunningAction())
        return;
    if (m_620 != m_560->getButtonY())
        return;

    cocos2d::CCMoveBy* move = cocos2d::CCMoveBy::create(0.3f, cocos2d::CCPoint(0.0f, 32.0f));
    cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(move, NULL);
    m_560->runButtonAction(seq);
}
void MissionBattleManager::slideInMenuBtn()
{
    if (!isTutoPlaying() && !m_560->isRunningAction() && m_620 != m_560->getButtonY()) {
        cocos2d::CCDirector* director = cocos2d::CCDirector::sharedDirector();
        cocos2d::CCPoint q = director->convertToGL(cocos2d::CCPoint(m_560->getButtonX(), m_620));
        cocos2d::CCMoveTo* move = cocos2d::CCMoveTo::create(0.3f, q);
        cocos2d::CCFiniteTimeAction* seq = cocos2d::CCSequence::create(move, NULL);
        m_560->runButtonAction(seq);
    }
}
void* MissionBattleManager::getBattleMimicInfo(std::string id)
{
    for (unsigned int i = 0; i < m_4a8->count(); i++) {
        BattleMimicInfo* u = m_4a8->getObjectAtIndex(i);
        if (u->getMonsterGroupID() == id)
            return u;
    }
    return nullptr;
}
void* MissionBattleManager::getMonsterParty() { return m_170; }
void MissionBattleManager::setItemUseEnable(bool a0) { m_640 = a0; }
void MissionBattleManager::setChangeUnitFlg(bool a0) { m_641 = a0; }
bool MissionBattleManager::isDispSkillnfo()
{
    return UserConfigInfo::shared()->getDispSkillInfo() == 1;
}
void MissionBattleManager::requesSkillNameDisp(BattleUnit* u) {
    if (u->getBattleUnitSkill()->getSkillNameDispFlg()) {
        static_cast<MissionScene*>(m_160)->setMonsterSkillName(u);
    }
}
bool MissionBattleManager::isTargetEnable() { return static_cast<MissionScene*>(m_160)->isTutoTargetEnanble(); }
void MissionBattleManager::setBattleInfoLayer(int a, int b)
{
    cocos2d::CCNode* node = m_160->getCacheBatchNode(std::string("info_batch"), std::string());
    GameLayer::shared()->removeChild(node);
    GameLayer::shared()->addChild(a, b, node);
    cocos2d::CCNode* node2 = m_160->getCacheBatchNode(std::string("font_info_batch"), std::string());
    GameLayer::shared()->removeChild(node2);
    GameLayer::shared()->addChild(a, b, node2);
}
void MissionBattleManager::resetBattleInfoLayer()
{
    CCNode* infoBatch = (CCNode*)m_160->getCacheBatchNode(std::string("info_batch"), std::string(""));
    GameLayer::shared()->removeChild(infoBatch);
    GameLayer::shared()->addChild(3, 0x1004, infoBatch);
    CCNode* fontBatch = (CCNode*)m_160->getCacheBatchNode(std::string("font_info_batch"), std::string(""));
    GameLayer::shared()->removeChild(fontBatch);
    GameLayer::shared()->addChild(3, 0x1068, fontBatch);
}
void MissionBattleManager::refreshUnitPanel() {
    PlayerUnit* u0 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(0));
    if (u0) refreshUnitPanel(u0);
    PlayerUnit* u1 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(1));
    if (u1) refreshUnitPanel(u1);
    PlayerUnit* u2 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(2));
    if (u2) refreshUnitPanel(u2);
    PlayerUnit* u3 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(3));
    if (u3) refreshUnitPanel(u3);
    PlayerUnit* u4 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(4));
    if (u4) refreshUnitPanel(u4);
    PlayerUnit* u5 = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(5));
    if (u5) refreshUnitPanel(u5);
}
void MissionBattleManager::refreshUnitPanel(PlayerUnit* unit) {
    int pos = unit->getPartyPosition();
    std::string idx = CommonUtils::IntToString(pos);
    std::string key = getUnitCacheKey(unit);
    GameSprite* frame;
    {
        std::string sidx = CommonUtils::IntToString(pos);
        frame = (GameSprite*)m_160->getCacheSprite(std::string("unit_panel_frame"), sidx);
    }
    if (frame) {
        GameSprite* thum = unit->ArenaUnit::getThum();
        cocos2d::CCTexture2D* tex = BaseScene::getTextureForLocal(unit->getUnitBattleThumName());
        thum->setTexture(tex);
        m_160->setCacheSprite(unit->getUserUnitID(), std::string("thum"), thum);
        StringLabel* nameLabel = m_160->getCacheStringLabel(key, std::string("unit_name"));
        if (nameLabel) {
            nameLabel->changeString(unit->getUnitName().c_str());
        }
        unit->getElemIcon()->setVisible(false);
        unit->getElemOffIcon()->setVisible(false);
        cocos2d::CCDirector* dir = cocos2d::CCDirector::sharedDirector();
        {
            cocos2d::CCPoint uiPos = dir->convertToUI(unit->getElemIcon()->getPosition());
            cocos2d::CCSpriteBatchNode* batch = m_160->getCacheBatchNode(std::string("frame_batch"), std::string(""));
            int elem = unit->getElement();
            float fx = (elem * 27 + 10) * 0.5f;
            GameSprite* elemSprite = m_160->setSprite(batch, uiPos.x + 7.0f, uiPos.y + 7.0f, 20, cocos2d::CCRect(fx, 459.0f, 14.0f, 14.0f));
            static_cast<cocos2d::CCNode*>(elemSprite)->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            unit->setElemIcon(elemSprite);
            GameSprite* offSprite = m_160->setSprite(batch, uiPos.x + 7.0f, uiPos.y + 7.0f, 20, cocos2d::CCRect(fx, 474.0f, 14.0f, 14.0f));
            static_cast<cocos2d::CCNode*>(offSprite)->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            offSprite->setVisible(false);
            unit->setElemOffIcon(offSprite);
        }
        size_t dbbLen = unit->getDbbBondedUserUnitId().size();
        GameSprite* dbbFrame = (GameSprite*)m_160->getCacheSprite(std::string("unit_panel_frame_DBB"), idx);
        if (dbbFrame) {
            dbbFrame->setVisible(dbbLen != 0);
        }
        GameSprite* plainFrame = (GameSprite*)m_160->getCacheSprite(std::string("unit_panel_frame"), idx);
        if (plainFrame) {
            plainFrame->setVisible(dbbLen == 0);
        }
        StringLabel* shardLabel = m_160->getCacheStringLabel(key, std::string("dbb_shard_turn_label"));
        if (shardLabel) {
            int turn = BattleState::shared()->getBattleManager()->getTurnCnt();
            int a = (turn + 1) / 2;
            int act = unit->getMyParty()->getShardBoostCoolDownActivationTurn();
            int b = (act + 1) / 2;
            int left = unit->getMyParty()->getShardBoostCoolDownTurns() + (b - a);
            if (left < 0) {
                left = 0;
            }
            shardLabel->changeString((const char*)CommonUtils::IntToCString(left));
            shardLabel->setVisible(false);
        }
    } else {
        setUnitPanel(unit);
    }
}
void MissionBattleManager::refreshUnitPanel(std::string a, std::string b) {
    UserUnitInfo* info = UserUnitInfoList::shared()->getObjectWithUserUnitID(b);
    if (info) {
        std::string unitID = info->getUnitID();
        UnitMst* mst = UnitMstList::shared()->getObject(unitID);
        if (mst) {
            GameSprite* spr = m_160->getCacheSprite(a, std::string("thum"));
            cocos2d::CCTexture2D* tex = BaseScene::getTextureForLocal(GameUtils::getUnitIllsImage(unitID, std::string("battle"), info->getUnitImgType()));
            spr->setTexture(tex);
            m_160->setCacheSprite(b, std::string("thum"), spr);
            StringLabel* lbl = m_160->getCacheStringLabel(a, std::string("unit_name"));
            lbl->changeString(mst->getUnitName().c_str());
            m_160->setCacheStringLabel(b, std::string("unit_name"), lbl);
            PlayerUnit* pu = getPlayerParty()->getBattleUnitWithUserUnitID(b);
            pu->getElemIcon()->setVisible(false);
            pu->getElemOffIcon()->setVisible(false);
            cocos2d::CCDirector* dir = cocos2d::CCDirector::sharedDirector();
            cocos2d::CCPoint pos = dir->convertToUI(pu->getElemIcon()->getPosition());
            cocos2d::CCSpriteBatchNode* batch = m_160->getCacheBatchNode(std::string("frame_batch"), std::string());
            float half = (float)(pu->getElement() * 27 + 10) * 0.5f;
            GameSprite* elem = GameScene::setSprite(batch, pos.x + 7.0f, pos.y + 7.0f, 20, cocos2d::CCRect(half, 459.0f, 14.0f, 14.0f));
            static_cast<cocos2d::CCNode*>(elem)->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            pu->setElemIcon(elem);
            GameSprite* off = GameScene::setSprite(batch, pos.x + 7.0f, pos.y + 7.0f, 20, cocos2d::CCRect(half, 474.0f, 14.0f, 14.0f));
            static_cast<cocos2d::CCNode*>(off)->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
            off->setVisible(false);
            pu->setElemOffIcon(off);
        }
    }
}
void MissionBattleManager::setBgEffectOnTimer(int a0) { static_cast<MissionScene*>(m_160)->setBgEffectOnTimer(a0); }
void MissionBattleManager::setBgEffectOffTimer(int a0) { static_cast<MissionScene*>(m_160)->setBgEffectOffTimer(a0); }
bool MissionBattleManager::isRaidTimeup()
{
    return m_690 < 1;
}
void MissionBattleManager::setEscapeBtn(bool v)
{
    if (m_570)
        m_570->setIsVisible(v);
}
void MissionBattleManager::setTalkCntVisible(bool v)
{
    m_6b0->setVisible(v);
    m_6a8->setVisible(v);
}
void MissionBattleManager::setTalkVisible(bool v) {
    ((CCNode*)RaidInfo::shared()->getTalkTabOpenSprite())->setVisible(v);
    m_6b0->setVisible(v);
    m_6a8->setVisible(v);
    if (m_6c8[0]) m_6c8[0]->setVisible(v);
    if (m_6c8[1]) m_6c8[1]->setVisible(v);
    if (m_6c8[2]) m_6c8[2]->setVisible(v);
}
void MissionBattleManager::setStampVisible(bool b) {
    if (m_6c8[0]) m_6c8[0]->setVisible(b);
    if (m_6c8[1]) m_6c8[1]->setVisible(b);
    if (m_6c8[2]) m_6c8[2]->setVisible(b);
}
void MissionBattleManager::removeStampSprites() {
    if (m_6c8[0]) {
        GameLayer::shared()->removeChild(m_6c8[0]);
    }
    if (m_6c8[1]) {
        GameLayer::shared()->removeChild(m_6c8[1]);
    }
    if (m_6c8[2]) {
        GameLayer::shared()->removeChild(m_6c8[2]);
    }
    m_6c8[0] = nullptr;
    m_6c8[1] = nullptr;
    m_6c8[2] = nullptr;
}
void MissionBattleManager::dispStampUnitMark(UserChatLogInfo* info) {
    int mark = 0;
    for (int i = 0; i < RaidRoomUserInfoList::shared()->getCount(); i++) {
        RaidRoomUserInfo* user = RaidRoomUserInfoList::shared()->getObject(i);
        if (user && user->getUserID() == info->getUserId()) {
            mark = user->getUserDrawID();
            break;
        }
    }
    int n = mark - 1;
    if (n >= 0) {
        std::string res;
        switch (n) {
        case 0: res = "raid_unit_mark_a.png"; break;
        case 1: res = "raid_unit_mark_b.png"; break;
        case 2: res = "raid_unit_mark_c.png"; break;
        case 3: res = "raid_unit_mark_d.png"; break;
        }
        GameSprite* sprite = GameSprite::init(CommonUtils::getTextureForResource(res));
        m_6c8[2] = sprite;
        sprite->setPosition(-12.0f, 152.0f);
        m_6c8[2]->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        GameLayer::shared()->addChild(0x22, 0x3f2, m_6c8[2]);
        static_cast<GameSprite*>(m_6c8[2])->setScale(0.0f);
        cocos2d::CCScaleTo* show = cocos2d::CCScaleTo::create(0.1f, 1.0f);
        cocos2d::CCDelayTime* wait = cocos2d::CCDelayTime::create(2.0f);
        cocos2d::CCScaleTo* hide = cocos2d::CCScaleTo::create(0.1f, 0.0f);
        m_6c8[2]->runAction(cocos2d::CCSequence::create(show, wait, hide, NULL));
    }
}
bool MissionBattleManager::isEnableAutoBattle() { return 0; }
void MissionBattleManager::deleteRecStatus() {  }
float MissionBattleManager::DbbInterfaceController::getBattleMenuHeightOffset() { return m_60; }
void MissionBattleManager::offFlickNavi()
{
    for (int i = 0; i < 6; i++) {
        PlayerUnit* unit = static_cast<PlayerUnit*>(m_168->getBattleUnitWithPosition(i));
        if (unit) {
            unit->cancelReserveSkill();
        }
    }
    if (m_7a0) static_cast<SuperAnimEx*>(m_7a0)->stop();
    if (m_7a8) static_cast<SuperAnimEx*>(m_7a8)->stop();
    if (m_7b0) static_cast<SuperAnimEx*>(m_7b0)->stop();
    if (m_7b8) static_cast<SuperAnimEx*>(m_7b8)->stop();
    if (m_788) static_cast<SuperAnimEx*>(m_788)->stop();
    if (m_790) static_cast<SuperAnimEx*>(m_790)->stop();
    if (m_798) static_cast<SuperAnimEx*>(m_798)->stop();
    if (m_7e0) static_cast<SuperAnimEx*>(m_7e0)->stop();
    if (m_7d0) static_cast<SuperAnimEx*>(m_7d0)->stop();
    if (m_7d8) static_cast<SuperAnimEx*>(m_7d8)->stop();
    if (m_7e8) static_cast<SuperAnimEx*>(m_7e8)->stop();
    if (m_7f0) static_cast<SuperAnimEx*>(m_7f0)->stop();
    if (m_7f8) static_cast<SuperAnimEx*>(m_7f8)->stop();
    if (m_800) static_cast<SuperAnimEx*>(m_800)->stop();
    m_808 = false;
}
void MissionBattleManager::changeFlickNaviLayer(int a0) { m_788->setLayerID(a0); }
void MissionBattleManager::checkBattleScript(BattleUnit* a0) { static_cast<MissionScene*>(m_160)->checkBattleScript(a0); }
extern bool FUNC_PRODUCTION_ANIME_OFF;
void MissionBattleManager::sparkDrawFlag(bool a1) {
    if (!m_710) return;
    if (m_711 == a1) return;
    m_711 = a1;
    int v;
    if (a1) {
        v = 15;
    } else if (FUNC_PRODUCTION_ANIME_OFF && MissionRepeatConfigInfo::shared()->getAutoRepeatFlg() && !MissionRepeatConfigInfo::shared()->getAnimeDispFlg()) {
        v = 30;
    } else {
        v = 100;
    }
    m_728 = v;
    m_72c = v;
}
bool MissionBattleManager::skipPlayAnime()
{
    if (FUNC_PRODUCTION_ANIME_OFF) {
        if (MissionRepeatConfigInfo::shared()->getAutoRepeatFlg()) {
            if (!MissionRepeatConfigInfo::shared()->getAnimeDispFlg()) {
                return true;
            }
        }
    }
    return false;
}
void MissionBattleManager::showAllSkillsInfo(int type, PlayerUnit* unit, int pos)
{
    GameLayer::shared()->clear(type);
    bool haveSkill = unit->isHaveSkill();
    bool haveExtra = unit->isHaveExtraSkill();
    bool haveUlt = unit->isHaveUltimateSkill();
    if (unit->isStartOverDrive()) {
        haveSkill = false;
        haveExtra = false;
        haveUlt = true;
    }
    if (haveSkill) {
        setSkillInfo(type, (float)pos, unit->getBattleUnitSkill(), nullptr);
        pos += 60;
    }
    if (haveExtra) {
        setSkillInfo(type, (float)pos, unit->getBattleUnitExtraSkill(), nullptr);
        pos += 60;
    }
    if (haveUlt) {
        setSkillInfo(type, (float)pos, unit->getBattleUnitUltimateSkill(), nullptr);
    }
}
void MissionBattleManager::updateSparkDraw() {
    if (!m_710 || m_728 == 0) {
        return;
    }
    if (m_168->isMyTurn()) {
        updateSparkCount();
    }
    m_728 = m_728 - 1;
    if (UserConfigInfo::shared()->getTurnInfoDisp() == 0) {
        return;
    }
    int op;
    if (m_711) {
        op = (m_72c - m_728) * 255 / m_72c;
    } else {
        op = m_728 * 255 / m_72c;
    }
    if (m_718) {
        m_718->setOpacity(op);
    }
    if (m_730) {
        m_730->setOpacity(op);
    }
    if (m_720) {
        m_720->setOpacity(op);
        m_720->updateStatus();
        if (op != 0) {
            m_720->setVisible(true);
        }
    }
    if (m_738) {
        m_738->setOpacity(op);
        m_738->updateStatus();
        if (op != 0) {
            m_738->setVisible(true);
        }
    }
}
void MissionBattleManager::setTouchDebug() {
    ScrlLayer* layer = GameLayer::shared()->getLayer(0x23);
    layer->setVisible(!layer->isVisible());
}
void MissionBattleManager::setNewTrialUIVisible(bool b) {
    m_560->setIsVisible(b);
    m_568->setIsVisible(b);
    m_510->setVisible(b);
    m_508->setVisible(b);
}
bool MissionBattleManager::isLeaderChange() {
    TrialMissionMst* m = static_cast<TrialMissionMst*>(TrialMissionMstList::shared()->getObject(m_460));
    if (m) m->isLsChangeWave(BattleState::shared()->getBattleOrder());
    return true;
}
bool MissionBattleManager::isDispGetZel() { return 1; }
bool MissionBattleManager::isDispGetKarma() { return 1; }
bool MissionBattleManager::isDispGetUnit() { return 1; }
bool MissionBattleManager::isDispMenuBtn() { return 1; }
bool MissionBattleManager::isDispSparkAndCritical() { return 1; }
bool MissionBattleManager::isGuardEnable() { return 1; }
SpriteButton* MissionBattleManager::initBattleSpeedBtn(unsigned int speed)
{
    auto list = static_cast<LayoutCacheList*>(m_160->getLayoutCacheList());
    auto cache = static_cast<LayoutCache*>(list->getObject(std::string("speedbattle_btn")));
    char name1[64];
    sprintf(name1, "battle_speed_btn1_%d.png", speed);
    char name2[64];
    sprintf(name2, "battle_speed_btn2_%d.png", speed);
    float shift = BattleState::shared()->isPlayRaidMission() ? 20.0f : 0.0f;
    float px = cache->getX();
    float py = cache->getY();
    int tag = speed + 0x849;
    float x = px - shift;
    std::string s1(name1);
    auto t1 = BaseScene::getTextureForLocal(s1);
    std::string s2(name2);
    auto t2 = BaseScene::getTextureForLocal(s2);
    return SpriteButton::initForChangeSprite(3, x, py, tag, t1, t2, 0x1004);
}
void MissionBattleManager::hideBattleSpeedBtn()
{
    m_5e8->setIsVisible(false);
    m_5f0->setIsVisible(false);
    m_5f8->setIsVisible(false);
}
void MissionBattleManager::offFlickScheduler(float) {
    cocos2d::CCDirector::sharedDirector()->getScheduler()->unscheduleSelector(
        (cocos2d::SEL_SCHEDULE)&MissionBattleManager::offFlickScheduler, this);
    offFlickNavi();
}
void MissionBattleManager::allowToCalculateAutoBattleQueue() { m_5a0 = false; }
void MissionBattleManager::clearAutoBattlePlayerUnitQueued()
{
    if (m_5d8) {
        static_cast<cocos2d::CCObject*>(m_5d8)->release();
        m_5d8 = nullptr;
    }
}
void MissionBattleManager::actualAutoBattlePlayerUnitQueuedFired() { m_5e0 = 1; }
void MissionBattleManager::clearCurrentTurnLabel()
{
    if (m_830 && m_830->getIsVisible()) {
        m_830->changeString(std::string(), false);
    }
}
void MissionBattleManager::showTurnLabel(bool v)
{
    if (m_830)
        m_830->setIsVisible(v);
}
void MissionBattleManager::showHPLabel(bool v)
{
    if (m_838)
        m_838->setIsVisible(v);
}
void MissionBattleManager::disableEscapeButton()
{
    if (BattleState::shared()->isPlayGuildRaidMission()) {
        if (m_570) {
            m_570->setIsEnable(false);
            if (!m_570->isRunningAction()) {
                float bx = m_624;
                if (bx == m_570->getButtonX()) {
                    cocos2d::CCFiniteTimeAction* mv = cocos2d::CCMoveBy::create(0.3f, cocos2d::CCPoint(m_570->getContentSize().width, 0.0f));
                    cocos2d::CCFiniteTimeAction* sq = cocos2d::CCSequence::create(mv, NULL);
                    m_570->runButtonAction(sq);
                }
            }
        }
    }
}
void MissionBattleManager::updateDbbGauge() {
    MissionBattleManager::DbbInterfaceController* ctl = &m_858;
    int gauge = getPlayerParty()->getDbbGauge();
    bool use = getPlayerParty()->isUseDbb();
    ctl->updateDbbProgressBar(gauge, use);
}
void MissionBattleManager::DbbInterfaceController::updateDbbProgressBar(int n, bool flag)
{
    bool was = m_11c;
    m_118 = n;
    m_11c = flag;
    for (int i = 0; i < 10; i++) {
        m_70[i]->setVisible(n > i);
    }
    if (flag) {
        m_68->setVisible(true);
        if (was != true) {
            SoundPlayer::shared()->playLocalSe("DBB_gauge_filled.mp3");
        }
    } else {
        m_68->setVisible(false);
    }
}
void MissionBattleManager::disableHideEntireDbbBar(bool b)
{
    m_858.m_c0->setVisible(b);
    m_858.m_68->setVisible(b);
    for (int i = 0; i < 10; i++) {
        m_858.m_70[i]->setVisible(b);
        m_858.m_c8[i]->setVisible(b);
    }
    m_858.m_11d = b;
    if (b)
        m_858.m_0->updateDbbGauge();
}
MissionBattleManager::DbbInterfaceController::DbbInterfaceController(MissionBattleManager* mgr) {
    m_0 = mgr;
    m_60 = 0.0f;
    m_64 = false;
    m_30 = nullptr;
    m_38 = nullptr;
    m_40 = nullptr;
    m_48 = nullptr;
    m_68 = nullptr;
    for (int i = 0; i < 10; i++) m_70[i] = nullptr;
    m_c0 = nullptr;
    for (int i = 0; i < 10; i++) m_c8[i] = nullptr;
    m_118 = 0;
    m_11c = false;
    m_11d = true;
}
MissionBattleManager::DbbInterfaceController::~DbbInterfaceController()
{
    if (m_c0) {
        m_c0->release();
        m_c0 = nullptr;
    }
    if (m_c8[0]) {
        static_cast<cocos2d::CCObject*>(m_c8[0])->release();
        m_c8[0] = nullptr;
    }
    if (m_c8[1]) {
        static_cast<cocos2d::CCObject*>(m_c8[1])->release();
        m_c8[1] = nullptr;
    }
    if (m_c8[2]) {
        static_cast<cocos2d::CCObject*>(m_c8[2])->release();
        m_c8[2] = nullptr;
    }
    if (m_c8[3]) {
        static_cast<cocos2d::CCObject*>(m_c8[3])->release();
        m_c8[3] = nullptr;
    }
    if (m_c8[4]) {
        static_cast<cocos2d::CCObject*>(m_c8[4])->release();
        m_c8[4] = nullptr;
    }
    if (m_c8[5]) {
        static_cast<cocos2d::CCObject*>(m_c8[5])->release();
        m_c8[5] = nullptr;
    }
    if (m_c8[6]) {
        static_cast<cocos2d::CCObject*>(m_c8[6])->release();
        m_c8[6] = nullptr;
    }
    if (m_c8[7]) {
        static_cast<cocos2d::CCObject*>(m_c8[7])->release();
        m_c8[7] = nullptr;
    }
    if (m_c8[8]) {
        static_cast<cocos2d::CCObject*>(m_c8[8])->release();
        m_c8[8] = nullptr;
    }
    if (m_c8[9]) {
        static_cast<cocos2d::CCObject*>(m_c8[9])->release();
        m_c8[9] = nullptr;
    }
}
void MissionBattleManager::DbbInterfaceController::offsetItemBarY(float y)
{
    m_8->setListPosition(m_8->getListX(), m_8->getListY() + y);
    m_10->setPositionY(m_10->getPositionY() + y);
    m_18->setPositionY(m_18->getPositionY() + y);
    m_20->setPositionY(m_20->getPositionY() + y);
}
void MissionBattleManager::DbbInterfaceController::initDbbBar()
{
    m_c0 = GameSprite::init(CommonUtils::getTextureForResource("DBB_GaugeBar.png"));
    float hw = (float)(m_0->getBattleScene()->getScreenWidth() / 2);
    float y = m_c0->getContentSize().height * 0.5f + 425.0f;
    y = y - GameLayer::getOffsetY() * 0.5f;
    float gw = m_c0->getContentSize().width;
    m_c0->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
    m_c0->setPosition(hw, y);
    m_c0->retain();
    GameLayer::shared()->addChild(9, 1000, m_c0);
    m_68 = (SuperAnimEx*)SuperAnimList::shared()->addAnime(9, CommonUtils::getResourcePath("DBB_GaugeBar.sam"), 0.0f, 0.0f, 0, 1000);
    m_68->setScale(m_68->getScale());
    m_68->setPosition(hw, y);
    m_68->setTag(0x84e);
    m_68->setVisible(false);
    float cx = (float)((double)hw + (double)gw / -2.75);
    for (int i = 0; i < 10; i++) {
        m_c8[i] = GameSprite::init(CommonUtils::getTextureForResource("DBB_Crystal.png"));
        double fi = (double)i;
        double step = 0.0;
        if (i != 0) {
            step = (double)m_c8[i]->getContentSize().width / 1.3;
        }
        float px = (float)(step * fi + (double)cx);
        m_c8[i]->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        m_c8[i]->setPosition(px, y);
        m_c8[i]->retain();
        GameLayer::shared()->addChild(9, 1001, m_c8[i]);
        m_70[i] = (SuperAnimEx*)SuperAnimList::shared()->addAnime(9, CommonUtils::getResourcePath("DBB_Crystal.sam"), 0.0f, 0.0f, 0, 1001);
        m_70[i]->setPosition(px, y);
        m_70[i]->setVisible(false);
    }
}
long long MissionBattleManager::getLastUpdateDamageFromTeamMemberTime() { return m_848; }
void MissionBattleManager::guildRaidMissionSceneIgnoreTriggerForDbbActivation(bool b)
{
    if (BattleState::shared()->isPlayGuildRaidMission() && BattleState::shared()->isGuildRaidBossBattle()) {
        if (m_160) {
            MissionScene* scene = dynamic_cast<MissionScene*>(m_160);
            if (scene) {
                scene->setIgnoreTrigger(b);
            }
        }
    }
}
void* MissionBattleManager::getOverDriveBar() const { return m_758[0]; }
void MissionBattleManager::setOverDriveBar(ProgressBar* a0) { m_758[0] = a0; }
void* MissionBattleManager::getOverDriveGrayBar() const { return m_758[1]; }
void MissionBattleManager::setOverDriveGrayBar(ProgressBar* a0) { m_758[1] = a0; }
void* MissionBattleManager::getOverDriveLabel() const { return m_768; }
void MissionBattleManager::setOverDriveLabel(GameSprite* a0) { m_768 = a0; }
void* MissionBattleManager::getOverDriveGrayLabel() const { return m_770; }
void MissionBattleManager::setOverDriveGrayLabel(GameSprite* a0) { m_770 = a0; }
void* MissionBattleManager::getOverDriveBarFrame() const { return m_778; }
void MissionBattleManager::setOverDriveBarFrame(GameSprite* a0) { m_778 = a0; }
bool MissionBattleManager::getOverDriveBarDispFlg() const { return m_780; }
void MissionBattleManager::setOverDriveBarDispFlg(bool a0) { m_780 = a0; }
void* MissionBattleManager::getFlickNaviAnime() const { return m_788; }
void MissionBattleManager::setFlickNaviAnime(SuperAnimEx* a0) { m_788 = a0; }
void* MissionBattleManager::getExtraFlickNaviAnime() const { return m_790; }
void MissionBattleManager::setExtraFlickNaviAnime(SuperAnimEx* a0) { m_790 = a0; }
void* MissionBattleManager::getguardFlickNaviAnime() const { return m_798; }
void MissionBattleManager::setguardFlickNaviAnime(SuperAnimEx* a0) { m_798 = a0; }
void* MissionBattleManager::getOverDriveFlickNaviAnime2way() const { return m_7a0; }
void MissionBattleManager::setOverDriveFlickNaviAnime2way(SuperAnimEx* a0) { m_7a0 = a0; }
void* MissionBattleManager::getOverDriveFlickNaviAnime3way() const { return m_7a8; }
void MissionBattleManager::setOverDriveFlickNaviAnime3way(SuperAnimEx* a0) { m_7a8 = a0; }
void* MissionBattleManager::getOverDriveFlickNaviAnime4way() const { return m_7b0; }
void MissionBattleManager::setOverDriveFlickNaviAnime4way(SuperAnimEx* a0) { m_7b0 = a0; }
void* MissionBattleManager::getUltimateFlickNaviAnime() const { return m_7b8; }
void MissionBattleManager::setUltimateFlickNaviAnime(SuperAnimEx* a0) { m_7b8 = a0; }
void* MissionBattleManager::getOverDriveBarAnime() const { return m_7c0; }
void MissionBattleManager::setOverDriveBarAnime(EdgeAnime* a0) { m_7c0 = a0; }
void* MissionBattleManager::getOverDriveLabelAnime() const { return m_7c8; }
void MissionBattleManager::setOverDriveLabelAnime(EdgeAnime* a0) { m_7c8 = a0; }
void* MissionBattleManager::getDbbSkillAltBBFlickNaviAnime() const { return m_7d0; }
void MissionBattleManager::setDbbSkillAltBBFlickNaviAnime(SuperAnimEx* a0) { m_7d0 = a0; }
void* MissionBattleManager::getDbbSkillAltSBBFlickNaviAnime() const { return m_7d8; }
void MissionBattleManager::setDbbSkillAltSBBFlickNaviAnime(SuperAnimEx* a0) { m_7d8 = a0; }
void* MissionBattleManager::getDbbSkillFlickNaviAnime() const { return m_7e0; }
void MissionBattleManager::setDbbSkillFlickNaviAnime(SuperAnimEx* a0) { m_7e0 = a0; }
void* MissionBattleManager::getDbbSkillAltBBNonUBBFlickNaviAnime() const { return m_7e8; }
void MissionBattleManager::setDbbSkillAltBBNonUBBFlickNaviAnime(SuperAnimEx* a0) { m_7e8 = a0; }
void* MissionBattleManager::getDbbSkillAltSBBNonUBBFlickNaviAnime() const { return m_7f0; }
void MissionBattleManager::setDbbSkillAltSBBNonUBBFlickNaviAnime(SuperAnimEx* a0) { m_7f0 = a0; }
void* MissionBattleManager::getExtraFlickNaviAnimeNoBB() const { return m_7f8; }
void MissionBattleManager::setExtraFlickNaviAnimeNoBB(SuperAnimEx* a0) { m_7f8 = a0; }
void* MissionBattleManager::getOverDriveFlickNaviAnime3wayNoBB() const { return m_800; }
void MissionBattleManager::setOverDriveFlickNaviAnime3wayNoBB(SuperAnimEx* a0) { m_800 = a0; }
