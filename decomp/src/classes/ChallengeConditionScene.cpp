// ChallengeConditionScene: functions in the order of the library
#include "ChallengeConditionScene.hpp"
#include "BasePartyInfoList.hpp"
#include "BaseScene.hpp"
#include "ChallengeBase.hpp"
#include "ChallengeHeaderInfo.hpp"
#include "ChallengeInfo.hpp"
#include "ChallengeMisMst.hpp"
#include "ChallengeMisMstList.hpp"
#include "ChallengeMisUserInfoList.hpp"
#include "ChallengeUserInfoRequest.hpp"
#include "CommonUtils.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "GameSprite.hpp"
#include "GameUtils.hpp"
#include "HelpSubScene.hpp"
#include "LayoutCache.hpp"
#include "LayoutCacheList.hpp"
#include "LayoutControl.hpp"
#include "MissionMst.hpp"
#include "MissionSelectScene2.hpp"
#include "MomentData.hpp"
#include "ParamList.hpp"
#include "PartyEditTopScene2.hpp"
#include "ReinforcementSelectScene2.hpp"
#include "ScrlLayer.hpp"
#include "ShopBuyCoinScene.hpp"
#include "ShopItemBoxExtScene.hpp"
#include "ShopUnitBoxExtScene.hpp"
#include "ShopUseRequest.hpp"
#include "SpriteButton.hpp"
#include "StringLabelList.hpp"
#include "UserPartyInfoList.hpp"
#include "UserState.hpp"
#include "UserTeamInfo.hpp"
using namespace cocos2d;

ChallengeConditionScene::ChallengeConditionScene() : ChallengeBase("ChallengeConditionScene") {
    m_370 = false;
    m_371 = false;
    ChallengeInfo::shared()->responseClean();
    setTickerMessage(std::string());
}
ChallengeConditionScene::~ChallengeConditionScene() {
}
void ChallengeConditionScene::initConnect() {
    m_170 &= ~0x1000;
    MissionMst* mst = getMisMst();
    if (mst) {
        ChallengeMisUserInfoList* list = ChallengeMisUserInfoList::shared();
        ChallengeMisUserInfoObj* obj = list->getChallengeMisUserInfoObj(mst->getMissionID());
        if (!obj) {
            m_170 |= 0x1000;
            std::string frohun = ChallengeInfo::shared()->getFrohunID();
            ChallengeUserInfoRequest* req = new ChallengeUserInfoRequest();
            req->setFrohunID(frohun);
            req->setMissionID(mst->getMissionID());
            accessPhp(req);
        }
    }
}
void ChallengeConditionScene::downloadFiles() { m_170 &= 4294959103; }
void ChallengeConditionScene::loadFiles() { m_170 &= 4294950911; }
void ChallengeConditionScene::agein() { m_370 = 1; }
static inline std::string missionNameOf(ChallengeBase* cb)
{
    MissionMst* m = cb->getMisMst();
    if (m)
        return m->getMissionName();
    return "";
}
void ChallengeConditionScene::initialize()
{
    if (!m_370)
        m_230 |= 3;
    setTickerMessage("CHALLENGE_TOP");
    loadLayout("layout_challengeConditionScene.csv");
    windowFrameSet1();
    btnSetSt("challeng_entry_btn", "challeng_st_btn_label1.png", "challeng_st_btn_label2.png", 1);
    btnSet1("rank_info_btn", "challeng_rew_btn_label1.png", "challeng_rew_btn_label2.png", 5);
    btnSet1("ranking_btn", "arena_btn_ranking1.png", "arena_btn_ranking2.png", 3);
    btnSet2("btn_help", "challeng_help_btn_label1.png", "challeng_help_btn_label2.png", 6);
    SpriteButton* btn = btnSet1("unit_edit_btn", "arena_btn_unit_organize1.png", "arena_btn_unit_organize2.png", 4);
    if (btn && isChallengeFixPt())
        btn->setIsEnable(false);
    labelSet("mission_name", m_358, missionNameOf(this), 2, false);
    labelSet("challeng_msg", m_358, strExplain(), 1, true);
    maxptSet();
    naviTextM(strTermt(), m_364);
    footerMask();
}
void ChallengeConditionScene::btnSetSt(std::string a, std::string b, std::string c, int d)
{
    LayoutCache* lc = m_208->getObject(a.c_str());
    float x = lc->getX();
    float y = lc->getY();
    cocos2d::CCTexture2D* tb = BaseScene::getTextureForResource(b.c_str());
    cocos2d::CCTexture2D* tc = BaseScene::getTextureForResource(c.c_str());
    cocos2d::CCTexture2D* t1 = BaseScene::getTextureForResource("challeng_red_btn1.png");
    cocos2d::CCTexture2D* t2 = BaseScene::getTextureForResource("challeng_red_btn2.png");
    SpriteButton::initForChangeSprite(m_358, x, y, d, t1, tb, t2, tc);
}
bool ChallengeConditionScene::isChallengeFixPt()
{
    std::string s = "";
    bool r = false;
    MissionMst* mm = getMisMst();
    if (mm) {
        ChallengeInfo* ci = ChallengeInfo::shared();
        s = ci->getChallengeFixPt(mm->getMissionID());
        r = s.size() != 0;
    }
    return r;
}
std::string ChallengeConditionScene::strMission()
{
    MissionMst* m = getMisMst();
    if (m)
        return m->getMissionName();
    return "";
}
std::string ChallengeConditionScene::strExplain()
{
    MissionMst* m = getMisMst();
    ChallengeMisMst* cm = nullptr;
    if (m)
        cm = (ChallengeMisMst*)ChallengeMisMstList::shared()->getObjectWithMissionID(m->getMissionID());
    if (cm)
        return cm->getComment();
    return "";
}
void ChallengeConditionScene::maxptSet()
{
    LayoutCache* lc = m_208->getObject("challeng_maxpt");
    float x = lc->getX();
    float y = lc->getY();
    float w = lc->getWidth();
    float hw = w * 0.5f;
    StringLabelList* lbl = (StringLabelList*)labelSet(lc, m_358, strMaxPt(), 1, false, 0);
    int len = strMaxPtLen(lc);
    GameSprite* g1 = (GameSprite*)GameUtils::setImage(lc, m_358, "challeng_assess_markG_m", 0, 0, 5);
    x += hw;
    GameSprite* g2 = (GameSprite*)GameUtils::setImage(lc, m_358, "challeng_rank_point_max", 0, 0, 5);
    int ox = (int)((float)g1->getWidth() - 3.0f);
    int w2 = g2->getWidth();
    int p = x - (ox + len + w2 + 3) / 2;
    g1->setPosition((float)p, y);
    g2->setPosition((float)(p + ox), y - 2.0f);
    lbl->setPosition((float)(p + ox + w2 + 3), y);
}
std::string ChallengeConditionScene::strTermt()
{
    MissionMst* m = getMisMst();
    ChallengeMisMst* cm = nullptr;
    if (m)
        cm = (ChallengeMisMst*)ChallengeMisMstList::shared()->getObjectWithMissionID(m->getMissionID());
    if (cm)
        return cm->getDescription();
    return "";
}
void ChallengeConditionScene::onSceneVisible() {
    GameScene::onSceneVisible();
    setFooter();
    setHeader(1);
    slideOutFooter();
    slideInHeader();
    if (isSlideOutTickerFlg())
        slideInTicker();
    backImg();
    removeMask();
    if (!(m_170 & 1))
        GameLayer::shared()->clearWork();
}
void ChallengeConditionScene::onSceneInvisible() {
    GameScene::onSceneInvisible();
    GameLayer::shared()->getLayer(0x41)->setActive(true);
}
void ChallengeConditionScene::setLayoutControl(LayoutControl* lc) {
    std::string id = lc->getCustomID();
    if (id.compare("challeng_period") == 0)
        lc->setFontSize((int)((float)lc->getFontSize() + 2.0f));
    m_208->addObject(lc);
}
void ChallengeConditionScene::initSubHeader() {
    MissionMst* mst = getMisMst();
    std::string name = mst ? mst->getMissionName() : std::string();
    GameLayer::shared()->clear(m_368);
    GameLayer::shared()->clear(0x3a);
    GameLayer::shared()->setVisible(0x3a, true);
    setSubHeader(-1.0f, 44.0f, 0x3a, name, -2000);
}
void ChallengeConditionScene::updateEvent() {
    if (m_370) {
        m_370 = false;
        m_230 |= 3;
    }
    if (m_371) {
        reinforcementScene();
        m_371 = false;
    }
}
bool ChallengeConditionScene::reinforcementScene() {
    if (startCheck())
        return false;
    if (isChallengeFixPt()) {
        MomentData::shared()->setRein(nullptr);
        changeSceneWithSceneID(0x452);
    } else {
        ReinforcementSelectScene2* scene = new ReinforcementSelectScene2();
        scene->setParams(getDunMst(), getMisMst(), getAreaType());
        changeScene(scene);
    }
    return true;
}
void ChallengeConditionScene::confirmAnswerYes(int n) {
    BaseScene* next = nullptr;
    switch (n) {
    case 9: {
        ShopUnitBoxExtScene* s = new ShopUnitBoxExtScene();
        s->setBackScene(0x44d);
        next = s;
        break;
    }
    case 10: {
        ShopItemBoxExtScene* s = new ShopItemBoxExtScene();
        s->setBackScene(0x44d);
        next = s;
        break;
    }
    case 11: {
        slideOutHeader();
        ShopBuyCoinScene* s = new ShopBuyCoinScene();
        s->setChallengFlg(0x44d);
        changeScene(s);
        return;
    }
    case 12:
        if (UserTeamInfo::shared()->getBraveCoin() >= 1) {
            UserState::shared()->setShopUseType(5);
            UserState::shared()->setBravecoin(1);
            UserState::shared()->setExtCnt(0);
            m_170 |= 0x1000;
            ShopUseRequest* req = new ShopUseRequest();
            accessPhp(req);
            req->sendAnalytics();
            m_371 = true;
        }
        return;
    default:
        ageinChange();
        return;
    }
    changeScene(next, false);
}
void ChallengeConditionScene::ageinChange() {
    m_230 &= 0xfc;
    ChallengeConditionScene* next = new ChallengeConditionScene();
    next->m_370 = true;
    changeScene(next, false);
}
void ChallengeConditionScene::confirmAnswerNo(int n) {
    switch (n) {
    case 9:
        changeSceneWithSceneID(0x136, false);
        break;
    case 10:
        changeSceneWithSceneID(0x14a);
        break;
    default:
        ageinChange();
        return;
    }
    UserState::shared()->setBackSceneFromBoxMax(0x44d);
}
void ChallengeConditionScene::confirmAnswerDedicate(int n) {
    switch (n) {
    case 9:
        changeSceneWithSceneID(0x54a, false);
        break;
    case 10:
        changeSceneWithSceneID(0x54a);
        break;
    default:
        ageinChange();
        return;
    }
    UserState::shared()->setBackSceneFromBoxMax(0x44d);
}
void ChallengeConditionScene::noticeOK(int n) {
    GameScene::noticeOK(n);
    switch (n) {
    case -4000:
        ChallengeInfo::shared()->setInitFlg(true);
        changeSceneWithSceneID(0x44c);
        break;
    case 8:
        ageinChange();
        break;
    }
}
bool ChallengeConditionScene::touchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) {
    GameScene::touchBegan(t, e);
    if (isTouchObject(-2000, t)) {
        playCancelSe();
        MissionSelectScene2* s = new MissionSelectScene2();
        s->setParams(getDunMst(), getAreaType());
        changeScene(s, false);
    } else if (getDunMst() && isTouchObject(1, t)) {
        playOkSe();
        reinforcementScene();
    } else if (getDunMst() && isTouchObject(3, t)) {
        playOkSe();
        changeSceneWithSceneID(0x450);
    } else if (!nextSceneSet(t, 4)) {
        if (getDunMst() && isTouchObject(5, t)) {
            playOkSe();
            changeSceneWithSceneID(0x44e);
        } else {
            nextSceneSet(t, 6);
        }
    }
    return true;
}
void ChallengeConditionScene::backSceneSet() {
    MissionSelectScene2* s = new MissionSelectScene2();
    s->setParams(getDunMst(), getAreaType());
    changeScene(s, false);
}
bool ChallengeConditionScene::nextSceneSet(cocos2d::CCTouch* t, int n) {
    if (getDunMst() == nullptr) return false;
    if (!isTouchObject(n, t)) return false;
    playOkSe();
    switch (n) {
    case 1:
        reinforcementScene();
        break;
    case 2:
        break;
    case 3:
        changeSceneWithSceneID(0x450);
        break;
    case 4: {
        slideOutHeader();
        PartyEditTopScene2* p = new PartyEditTopScene2();
        p->setParamsChallenge();
        changeScene(p);
        break;
    }
    case 5:
        changeSceneWithSceneID(0x44e);
        break;
    case 6: {
        slideOutHeader();
        HelpSubScene* h = new HelpSubScene();
        h->setParam(m_344);
        h->setChallengFlg(0x44d);
        changeScene(h);
        break;
    }
    }
    return true;
}
void ChallengeConditionScene::touchMoved(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchMoved(a0, a1); }
void ChallengeConditionScene::touchEnded(cocos2d::CCTouch* a0, cocos2d::CCEvent* a1) { GameScene::touchEnded(a0, a1); }
bool ChallengeConditionScene::startCheck()
{
    MissionMst* mis = getMisMst();
    UserTeamInfo* team = UserTeamInfo::shared();
    int aube = ChallengeHeaderInfo::shared()->getAube();
    int coin = team->getBraveCoin();
    if (ChallengeInfo::shared()->getFrohunStat() == 1) {
        if (isOverUnitBox(m_36c, 9) || isOverItemBox(m_36c, 10) || isOverCost(m_36c, 8)) {
            dummySubHeaderTop();
            return true;
        }
    } else {
        return notice("CHALLENG_CHECK_TIME");
    }
    if (aube <= 0) {
        ParamList::shared()->setValue("coin", 1);
        if (coin <= 0)
            textWindowDia();
        else
            textWindowAube();
        return true;
    }
    if (mis) {
        ChallengeMisMst* cm = (ChallengeMisMst*)ChallengeMisMstList::shared()->getObjectWithMissionID(mis->getMissionID());
        if (cm) {
            std::vector<std::string> entries = cm->getEntryTermtList();
        for (size_t i = 0; entries.size() > i; i++) {
            std::vector<std::string> parts = CommonUtils::split(entries[i], ",");
            switch (CommonUtils::StrToInt(parts[0])) {
            case 1:
                if (startCheckCost(parts)) return true;
                break;
            case 2:
                if (startCheckRare(parts)) return true;
                break;
            case 3:
                if (startCheckElement(parts)) return true;
                break;
            case 4:
                if (startCheckSex(parts)) return true;
                break;
            case 5:
                if (startCheckTribe(parts)) return true;
                break;
            }
        }
        }
    }
    return false;
}
std::string ChallengeConditionScene::strMaxPt()
{
    std::string s = "";
    std::string pt = CommonUtils::LongLongToString(maxPoint(getMisMst()));
    s += pt + "<color=" + getSystemColorStr("INFO_LABEL") + ">" + " " + getText("PT") + "</color>";
    return s;
}
int ChallengeConditionScene::strMaxPtLen(LayoutCache* lc) {
    int fs = lc->getFontSize();
    std::string s = CommonUtils::LongLongToString(maxPoint(getMisMst())) + getText("PT");
    int len = s.length();
    int half = fs / 2;
    return half * len;
}
void ChallengeConditionScene::textWindow(std::string s) {
    dummySubHeaderTop();
    changeNoticeScene(8, getText(s), true, -1);
}
void ChallengeConditionScene::textWindowDia() {
    dummySubHeaderTop();
    std::string title = getText("CHALLENGE_SHORTAGE_AUBE_TITLE");
    std::string text = getText("CHALLENGE_SHORTAGE_COIN_TEXT");
    std::string btn1 = "buy_coin_action_btn_label1.png";
    std::string btn2 = "buy_coin_action_btn_label2.png";
    std::string back1 = "back_btn_label1.png";
    std::string back2 = "back_btn_label2.png";
    changeConfirmScene(11, title, text, true, btn1, btn2, back1, back2);
}
void ChallengeConditionScene::textWindowAube() {
    dummySubHeaderTop();
    std::string title = getText("CHALLENGE_SHORTAGE_AUBE_TITLE");
    std::string text = getText("CHALLENGE_SHORTAGE_AUBE_TEXT");
    std::string btn1 = "hel_action_label1.png";
    std::string btn2 = "hel_action_label2.png";
    std::string back1 = "back_btn_label1.png";
    std::string back2 = "back_btn_label2.png";
    changeConfirmScene(12, title, text, true, btn1, btn2, back1, back2);
}
bool ChallengeConditionScene::startCheckCost(std::vector<std::string> v) {
    int mode = CommonUtils::StrToInt(v[1]);
    int cost = CommonUtils::StrToInt(v[2]);
    int total = UserPartyInfoList::shared()->getCost();
    if (mode == 0 && total > cost) notice("CHALLENG_CHECK_COST_DOWN");
    else if (mode == 1 && total < cost) notice("CHALLENG_CHECK_COST_UP");
    return false;
}
bool ChallengeConditionScene::startCheckRare(std::vector<std::string> v) {
    int mode = CommonUtils::StrToInt(v[1]);
    int cost = CommonUtils::StrToInt(v[2]);
    int count = UserPartyInfoList::shared()->getCount();
    for (int i = 0; i < count; i++) {
        int rare = getUnitRare(i);
        if (mode == 0 && rare > cost) return notice("CHALLENG_CHECK_COST_DOWN");
        if (mode == 1 && rare < cost) return notice("CHALLENG_CHECK_COST_UP");
    }
    return false;
}
bool ChallengeConditionScene::startCheckElement(std::vector<std::string> v) {
    bool bad = false;
    int count = UserPartyInfoList::shared()->getCount();
    for (int i = 0; i < count; i++) {
        int elem = getUnitElement(i);
        if (v.size() < 2) { bad = true; break; }
        bool found = false;
        size_t k = 1;
        do {
            found |= CommonUtils::StrToInt(v[k]) == elem;
            k++;
        } while (v.size() > k);
        if (!found) { bad = true; break; }
    }
    if (bad) return notice("CHALLENG_CHECK_ELEMENT");
    return false;
}
bool ChallengeConditionScene::startCheckSex(std::vector<std::string> v) {
    bool bad = false;
    int count = UserPartyInfoList::shared()->getCount();
    for (int i = 0; i < count; i++) {
        int elem = getUnitSex(i);
        if (v.size() < 2) { bad = true; break; }
        bool found = false;
        size_t k = 1;
        do {
            found |= CommonUtils::StrToInt(v[k]) == elem;
            k++;
        } while (v.size() > k);
        if (!found) { bad = true; break; }
    }
    if (bad) return notice("CHALLENG_CHECK_SEX");
    return false;
}
bool ChallengeConditionScene::startCheckTribe(std::vector<std::string> v) {
    bool bad = false;
    int count = UserPartyInfoList::shared()->getCount();
    for (int i = 0; i < count; i++) {
        int elem = getUnitTribe(i);
        if (v.size() < 2) { bad = true; break; }
        bool found = false;
        size_t k = 1;
        do {
            found |= CommonUtils::StrToInt(v[k]) == elem;
            k++;
        } while (v.size() > k);
        if (!found) { bad = true; break; }
    }
    if (bad) return notice("CHALLENG_CHECK_TRIBE");
    return false;
}
