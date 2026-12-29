// CampaignResultBonusScene: functions in the order of the library
#include "CampaignResultBonusScene.hpp"
#include "BaseScene.hpp"
#include "CampaignResultSceneBase.hpp"
#include "CampaignRewardBonusInfo.hpp"
#include "CampaignRewardBonusInfoList.hpp"
#include "CampaignRewardBonusMst.hpp"
#include "CampaignRewardBonusMstList.hpp"
#include "CampaignSceneBase.hpp"
#include "CommonUtils.hpp"
#include "DungeonKeyMst.hpp"
#include "DungeonKeyMstList.hpp"
#include "FeatureGatingHandler.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "GraphicUtils.hpp"
#include "ItemMst.hpp"
#include "ItemMstList.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "MedalMst.hpp"
#include "MedalMstList.hpp"
#include "PresentCommon.hpp"
#include "SuperAnimEx.hpp"
#include "SuperAnimList.hpp"
#include "UnitMst.hpp"
#include "UnitMstList.hpp"
#include "UserTeamInfo.hpp"
using namespace cocos2d;

CampaignResultBonusScene::CampaignResultBonusScene() : CampaignResultSceneBase() {
    m_360 = 0;
    m_364 = 0;
    m_368 = nullptr;
    m_344 = 1;
}
CampaignResultBonusScene::~CampaignResultBonusScene() {}
void CampaignResultBonusScene::initConnect() { m_170 &= 4294963199; }
void CampaignResultBonusScene::downloadFiles()
{
    m_170 |= 0x2000;
    int count = CampaignRewardBonusInfoList::shared()->getCount();
    for (int i = 0; i < count; i++) {
        CampaignRewardBonusInfo* info = static_cast<CampaignRewardBonusInfo*>(CampaignRewardBonusInfoList::shared()->getObject(i));
        switch (info->getPresentType()) {
        case 4:
        case 5:
        case 7: {
            std::string id = info->getRewardID();
            requestItemFiles(id);
            break;
        }
        case 6: {
            std::string id = info->getRewardID();
            requestUnitFiles(id, true, true, false);
            break;
        }
        case 9: {
            DungeonKeyMst* key = static_cast<DungeonKeyMst*>(DungeonKeyMstList::shared()->getObject(info->getRewardID()));
            if (key) {
                std::string path = "/dungeon_key/";
                std::string img = key->getThuImg();
                requestFile(path, img);
            }
            break;
        }
        case 12: {
            MedalMst* medal = static_cast<MedalMst*>(MedalMstList::shared()->getObject(info->getTargetID()));
            if (medal) {
                std::string path = "/medal/";
                std::string img = medal->getThumImg();
                requestFile(path, img);
            }
            break;
        }
        default:
            break;
        }
    }
}
void CampaignResultBonusScene::loadFiles() { m_170 &= 4294950911; }
void CampaignResultBonusScene::initialize()
{
    {
        std::string ticker = "";
        setTickerMessage(ticker);
    }
    loadLayout("layout_campaignResultBonus.csv");
    setHeaderMenu(false);
}
void CampaignResultBonusScene::onSceneVisible()
{
    slideLayerOn();
    GameScene::onSceneVisible();
    if (m_170 & 1) {
        return;
    }
    GameLayer::shared()->clearWork();
}
void CampaignResultBonusScene::onSceneInvisible() { GameScene::onSceneInvisible(); }
void CampaignResultBonusScene::setLayoutControl(LayoutControl* a0) { m_208->addObject(a0); }
void CampaignResultBonusScene::initSubHeader()
{
    setSubHeaderWithoutBtn(10, getText("CAMPAIGN_RESULT_BONUS"));
}
extern bool FUNC_FEATURE_GATING;
void CampaignResultBonusScene::updateEvent()
{
    switch (m_344) {
    case 1:
        updateStateQuestEff();
        break;
    case 2:
        updateStateQuestEffWait();
        break;
    case 3:
        updateStateQuestInit();
        break;
    case 4:
        updateStateQuestMove();
        break;
    default:
        break;
    }
    if (m_344 == 6) {
        if (!isSlideLayer(5)) {
            int lv = FeatureGatingHandler::shared()->getCurLvUpUnlocking();
            if (lv != -1 && FUNC_FEATURE_GATING) {
                changeSceneWithSceneID(0x15f97);
            } else {
                resultEndNextScene();
            }
        }
    }
}
void CampaignResultBonusScene::updateStateQuestEff()
{
    LayoutCache* lc = m_208->getObject("reward_bonusGet");
    m_364 = 0;
    if (lc) {
        std::string bg = CommonUtils::getLocalPath("BonusGet.sam");
        std::string bgAdd = CommonUtils::getLocalPath("BonusGetAdd.sam");
        m_368 = SuperAnimList::shared()->addAnime(4, bg, BaseScene::getScreenWidth() / 2, lc->getY(), 10, 0, bgAdd);
    }
    m_344 = 2;
}
void CampaignResultBonusScene::updateStateQuestEffWait()
{
    if (m_368) {
        m_364++;
        if (!m_368->isFinished() && m_364 < 61) {
            return;
        }
    }
    m_344 = 3;
}
void CampaignResultBonusScene::updateStateQuestInit() {
    bool r = checkActionLabel(std::string("raid_result_bonus_reward"), std::string("reward_point_label"));
    if (r) return;
    delCacheKey(std::string("raid_result_bonus_reward"));
    int st = 6;
    int i = m_360;
    bool found = false;
    while (i < CampaignRewardBonusInfoList::shared()->getCount()) {
        CampaignRewardBonusInfo* info = (CampaignRewardBonusInfo*)CampaignRewardBonusInfoList::shared()->getObject(m_360);
        if (info) {
            setReward(info, 1);
            bonusUpdateHeader(info);
            found = true;
            break;
        }
        i = m_360 + 1;
        m_360 = i;
    }
    if (!found) {
        GameLayer::shared()->clear(5);
        slideOutLayer(5);
        slideOutTitleLayer();
    } else {
        st = 4;
    }
    m_344 = st;
}
void CampaignResultBonusScene::updateStateQuestMove() {
    bool r = checkActionLabel(std::string("raid_result_bonus_reward"), std::string("reward_point_label"));
    if (!r) m_344 = 5;
}
void CampaignResultBonusScene::noticeOK(int a0) { GameScene::noticeOK(a0); }
void CampaignResultBonusScene::confirmAnswerYes(int a0) {  }
bool CampaignResultBonusScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchBegan(t, e);
    if (m_344 == 5) {
        CampaignRewardBonusInfo* info = (CampaignRewardBonusInfo*)CampaignRewardBonusInfoList::shared()->getObject(m_360);
        if (info) {
            setReward(info, 4);
            m_344 = 3;
            m_360++;
        }
    }
    return true;
}
void CampaignResultBonusScene::setReward(CampaignRewardBonusInfo* info, int idx)
{
    std::string name;
    std::string key;
    std::string thum;
    switch (info->getPresentType()) {
    case 2:
        name = CommonUtils::IntToString(info->getTargetCnt()) + GameScene::getText("FRIEND_POINT_CAP") + GameScene::getText("PT");
        thum = "friend_p_thum.png";
        break;
    case 3:
        name = CommonUtils::IntToString(info->getTargetCnt()) + GameScene::getText("ZEL");
        thum = "zell_thum.png";
        break;
    case 6: {
        UnitMst* u = UnitMstList::shared()->getObject(info->getTargetID());
        if (u) {
            name = u->getUnitName();
            if (info->getTargetCnt() >= 2) {
                name += "x";
                name += CommonUtils::IntToString(info->getTargetCnt());
            }
            thum = GameUtils::getUnitListThumDef(info->getTargetID());
            break;
        }
    }
    /* fall through */
    case 9: {
        DungeonKeyMst* k = DungeonKeyMstList::shared()->getObject(info->getTargetID());
        name = k->getDungeonKeyName();
        if (info->getTargetCnt() >= 2) {
            name += "x";
            name += CommonUtils::IntToString(info->getTargetCnt());
        }
        break;
    }
    case 4:
    case 5:
    case 7: {
        ItemMst* item = ItemMstList::shared()->getObject(info->getTargetID());
        name = item->getItemName();
        if (info->getTargetCnt() >= 2) {
            name += "x";
            name += CommonUtils::IntToString(info->getTargetCnt());
        }
        break;
    }
    case 8:
        name = GameScene::getText("BRAVE_COIN");
        if (info->getTargetCnt() >= 2) {
            name += "x";
            name += CommonUtils::IntToString(info->getTargetCnt());
        }
        thum = "crystal_thum.png";
        break;
    case 11:
        name = CommonUtils::IntToString(info->getTargetCnt()) + GameScene::getText("KARMA");
        thum = "karma_thum.png";
        break;
    case 12: {
        int n = info->getTargetCnt();
        std::string s = n >= 2 ? "×" + CommonUtils::IntToString(n) + " " : "";
        name = GameScene::getText("BRAVE_MEDAL") + s;
        break;
    }
    default:
        break;
    }
    key = "raid_result_bonus_reward";
    rewardLabel(key, idx, info);
    frameBG(key, idx);
    thumSet(key, info, idx, thum);
    rewardFrameSet(key, info, idx);
    rewardFrameSet(key, idx, name);
}
void CampaignResultBonusScene::touchMoved(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchMoved(a0, a1); }
void CampaignResultBonusScene::touchEnded(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchEnded(a0, a1); }
void CampaignResultBonusScene::touchLong(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchLong(a0, a1); }
void CampaignResultBonusScene::bonusUpdateHeader(CampaignRewardBonusInfo* info) {
    if (!info) return;
    switch (info->getPresentType()) {
    case 0x8:
        if (info->getTargetCnt() < 1) return;
        {
            int coin = UserTeamInfo::shared()->getBraveCoin();
            UserTeamInfo::shared()->setBraveCoin(info->getTargetCnt() + coin);
        }
        break;
    case 0x3:
        if (info->getTargetCnt() < 1) return;
        UserTeamInfo::shared()->incZel(info->getTargetCnt());
        break;
    case 0xb:
        if (info->getTargetCnt() < 1) return;
        UserTeamInfo::shared()->incKarma(info->getTargetCnt());
        break;
    default:
        return;
    }
    GameScene::updateHeader();
}
void CampaignResultBonusScene::rewardLabel(std::string text, int n, CampaignRewardBonusInfo* info) {
    std::string label = "reward_point_label";
    std::string msg = "";
    if (info) {
        std::string rid = info->getRewardID();
        if (rid.length() > 0) {
            CampaignRewardBonusMst* mst = (CampaignRewardBonusMst*)CampaignRewardBonusMstList::shared()->getObjectRewardID(info->getRewardID());
            if (mst) msg = mst->getMessage();
        }
    }
    LayoutCache* lc = m_208->getObject(label);
    if (!lc) return;
    StringLabelList* list = GameScene::getCacheStringLabelList(text, label);
    if (!list) {
        list = GraphicUtils::drawString(5, msg.c_str(), lc->getX(), lc->getY(), lc->getWidth(), lc->getHeight(), cocos2d::ccc3(255, 255, 255), 5, lc->getFontSize());
        GameScene::setCacheStringLabelList(text, label, list);
    }
    setMoveLabel(list, lc->getX(), lc->getY(), n);
}
void CampaignResultBonusScene::frameBG(std::string name, int moveIdx)
{
    LayoutCache* lc = m_208->getObject("reward_thum");
    if (lc) {
        std::string key = "reward_frameBg";
        GameSprite* sprite = getCacheSprite(name, key);
        if (!sprite) {
            sprite = GameSprite::init(CommonUtils::getTextureForResource("item_frame_bg.png"));
            sprite->setSize(lc->getWidth(), lc->getHeight());
            sprite->setPosition(lc->getX() + 5.0f, lc->getY());
            sprite->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            GameLayer::shared()->addChild(5, sprite);
            setCacheSprite(name, key, sprite);
        }
        float px = lc->getX() + 5.0f;
        float py = lc->getY();
        setMoveSprite(sprite, px, py, moveIdx);
    }
}
void CampaignResultBonusScene::thumSet(std::string name, CampaignRewardBonusInfo* info, int moveIdx, std::string frame)
{
    std::string key = "reward_thum";
    LayoutCache* lc = m_208->getObject(key);
    if (lc) {
        GameSprite* sprite = getCacheSprite(name, key);
        if (!sprite) {
            if (info->getPresentType() == 4 || info->getPresentType() == 5 || info->getPresentType() == 7) {
                sprite = GameUtils::getItemThumbnail(info->getTargetID());
            } else if (info->getPresentType() == 6) {
                sprite = GameSprite::init(CommonUtils::getTextureForLocal(frame));
            } else if (info->getPresentType() == 9) {
                sprite = GameUtils::getDungeonKeyThumbnail(info->getTargetID());
            } else if (info->getPresentType() == 12) {
                sprite = GameUtils::getMedalThumbnail(info->getTargetID());
            } else {
                sprite = GameSprite::init(BaseScene::getTextureForResource(frame));
            }
            sprite->setPosition(lc->getX() + 5.0f, lc->getY());
            sprite->setSize(lc->getWidth(), lc->getHeight());
            sprite->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
            GameLayer::shared()->addChild(5, sprite);
            setCacheSprite(name, key, sprite);
        }
        float px = lc->getX() + 5.0f;
        float py = lc->getY();
        setMoveSprite(sprite, px, py, moveIdx);
    }
}
void CampaignResultBonusScene::rewardFrameSet(std::string name, CampaignRewardBonusInfo* info, int moveIdx)
{
    std::string frame = "";
    std::string key = "reward_frame";
    LayoutCache* lc = m_208->getObject("reward_thum");
    if (lc) {
        frame = PresentCommon::getThumbnailFrameName(info->getPresentType(), info->getTargetID().c_str());
        if (!frame.empty()) {
            GameSprite* sprite = getCacheSprite(name, key);
            if (!sprite) {
                sprite = GameSprite::init(BaseScene::getTextureForResource(frame));
                sprite->setPosition(lc->getX() + 5.0f, lc->getY());
                sprite->setSize(lc->getWidth(), lc->getHeight());
                sprite->setAnchorPoint(cocos2d::CCPoint(0.0f, 1.0f));
                GameLayer::shared()->addChild(5, sprite);
                setCacheSprite(name, key, sprite);
            }
            float px = lc->getX() + 5.0f;
            float py = lc->getY();
            setMoveSprite(sprite, px, py, moveIdx);
        }
    }
}
void CampaignResultBonusScene::rewardFrameSet(std::string name, int idx, std::string text) {
    std::string key = "reward_name_label";
    LayoutCache* lc = m_208->getObject(key);
    text += getText("CHALLENGE_GET_REWARD");
    if (lc) {
        StringLabelList* list = getCacheStringLabelList(name, key);
        if (!list) {
            list = GraphicUtils::drawString(5, text.c_str(), lc->getX() + 6.0f, lc->getY(), lc->getWidth(), lc->getHeight(), cocos2d::ccc3(255, 255, 255), 5, lc->getFontSize());
            setCacheStringLabelList(name, key, list);
        }
        float px = lc->getX() + 6.0f;
        setMoveLabel(list, px, lc->getY(), idx);
    }
}
