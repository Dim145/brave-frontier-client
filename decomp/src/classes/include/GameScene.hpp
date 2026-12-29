#pragma once
// GameScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
#include <string>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include "cocos2d.h"
#include "CCMutableArray.h"
#include "CCMutableDictionary.h"
#include <SafeInt.hpp>
#include <BaseScene.hpp>
class BaseScene;
class AreaMst;
class BitmapLabel;
class BitmapLabelEx;
class CampaignMissionMst;
class CampaignTopScene;
class DungeonMst;
class EdgeAnime;
class EffectGroupMst;
class EffectMst;
class FrontierGateMst;
class GameLayer;
class GameSprite;
class GeneralEventMst;
class LayoutCacheList;
class LayoutControl;
class MissionMst;
class ParticleAnime;
class ProgressBar;
class RaidWorldMst;
class RequestData;
class ScrollBar;
class SpriteButton;
class StringLabel;
class StringLabelList;
class SummonerImageMst;
class SummonerUnitStatusInfo;
class SuperAnimEx;
class TouchObject;
class UICacheList;
class UnitStatusInfo;
class UserUnitInfo;
namespace Json { class Value; }
class NetworkErrorListener {
public:
    virtual void onNetworkError(Json::Value, int, void (*)(void*)) = 0;
};
class GameScene : public BaseScene, public NetworkErrorListener {
public:
    virtual void onEnter(); // 0x188
    virtual void onExit(); // 0x198
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneChange(); // 0x238
    virtual void onSceneInitialize(); // 0x240
    virtual void onSceneInvisible(); // 0x248
    virtual void onScenePush(); // 0x250
    virtual void onResumeFromMultiInvateScheme(); // 0x258
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x280
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void touchCancelled(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x298
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual void isTouchEnable(); // 0x2f0
    virtual void pushScene(BaseScene*, bool); // 0x2f8
    virtual bool checkConnectResult(); // 0x310
    virtual void changeScene(BaseScene*); // 0x318
    virtual void changeScene(BaseScene*, bool); // 0x320
    virtual void changeScene(BaseScene*, bool, int); // 0x328
    virtual bool isChangeSnene(); // 0x330
    virtual void updateSlideOut(); // 0x338
    virtual void update(); // 0x348
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void confirmMultiJoinAnswer(int, bool); // 0x360
    virtual void confirmAnswerDedicate(int); // 0x368
    virtual void confirmAnswerVideo(int); // 0x370
    virtual void noticeOK(int); // 0x378
    virtual void* getSceneFont(); // 0x380
    virtual void selectedPullDown(int); // 0x388
    virtual void messageEvent(std::string const&); // 0x390
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent() = 0; // 0x3a8
    virtual void resumeEvent(); // 0x3b0
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSceneConnect(); // 0x3c0
    virtual void exitSceneConnect(); // 0x3c8
    virtual void initSubHeader(); // 0x3d0
    virtual void onNetworkError(Json::Value, int, void (*)(void*)); // 0x3d8
    virtual void completeViewVideoAds(int, int); // 0x3e0
    virtual void completeOfferWallAds(int, int); // 0x3e8
    void changeForPreviousUnit(); // 0x3f0
    void changeForPreviousUnitReserveParty(); // 0x3f8
    void changeForNextUnit(); // 0x400
    GameScene(char const*);
    bool existFooter();
    void setTickerVisible(bool);
    ~GameScene();
    void slideOutWorkLayer();
    void slideOutSubHeader();
    void setTickerLabelVisible(bool);
    bool isSlideOutLayer();
    CampaignTopScene* slideInWorkLayer();
    void slideInSubHeader(float);
    GameLayer* updateFooter();
    void resetTickerLabelPosition();
    void deleteFadeOutBlack();
    void initAllContensFlg();
    bool isSomeThingContensPlaing();
    void showJoinMultiRoomConfirmDialog(bool);
    void changeConfirmScene(int, std::string const&, std::string const&, bool, std::string const&, std::string const&, std::string const&, std::string const&, bool);
    std::string const& getText(char const*);
    void updateActionRestTime();
    void updateGuildAPRestTime();
    float challengeLight();
    void updateVortexArenaLight();
    void updateRaidLight();
    void updateArenaLight();
    bool existHeader();
    void onEarlyBirdTimerUpdate(float);
    void changeMaintenanceCountdownPopup(GameScene*);
    void showMaintenanceCountdownLabel(GameScene*);
    void updateHeader();
    void requestServerTime();
    void updateSGChatScene();
    long long getLayoutList(char const*);
    void setLayoutParam(LayoutControl*, char*);
    void loadLayout(char const*);
    static GameSprite* setSprite(cocos2d::CCSpriteBatchNode*, float, float, cocos2d::CCRect);
    static GameSprite* setSprite(cocos2d::CCSpriteBatchNode*, float, float, int, cocos2d::CCRect);
    void setSpriteWithOutBatch(int, GameSprite*, float, float, int);
    std::string getBitmapFontFiletName();
    static void setBitmapLabel(int, std::string, std::string, float, float, cocos2d::CCPoint);
    static void setBitmapLabel(int, std::string, std::string, float, float, cocos2d::CCPoint, float);
    static void* setBitmapLabel(std::string, cocos2d::CCSpriteBatchNode*, std::string, float, float, cocos2d::CCPoint, float);
    void checkTouchHeader(cocos2d::CCTouch*);
    void setBaseControl(LayoutControl*);
    void* setBaseControl(int, LayoutControl*);
    void setBaseControl(float, float, float, float);
    void setBaseControl(int, float, float, float, float);
    void setBaseControl(int, float, float, float, float, cocos2d::_ccColor3B);
    void setBaseControl(int, LayoutControl*, int);
    void* setBaseControl(int, float, float, float, float, int, cocos2d::_ccColor3B);
    void setBaseControl(int, LayoutControl*, cocos2d::_ccColor3B);
    void setBaseControl(int, float, float, float, float, int);
    void accessPurchasePhp(RequestData*);
    void accessPhp(std::string const&, RequestData*);
    void accessPhp(RequestData*);
    void accessPhp(RequestData*, long);
    void accessPhp(std::string const&, std::string const&, RequestData*, long);
    void accessPhpRaid(RequestData*, RaidWorldMst*);
    void accessPhpGuild(RequestData*);
    void accessPhpChallengeArena(RequestData*);
    void accessPhp(std::string const&, std::string const&, RequestData*);
    void changeNoticeScene(std::string const&);
    void changeNoticeScene(int, std::string const&, bool, int);
    void changeNoticeSceneWithCCString(cocos2d::CCObject*);
    void changeOverlappingNoticeScene(int, std::string const&, bool, std::vector<std::pair<int, std::string >, std::allocator<std::pair<int, std::string > > >&);
    void changeConfirmScene(int, std::string const&);
    void changeConfirmScene(int, std::string const&, int, int);
    double changeConfirmScene(int, std::string const&, std::string const&);
    void changeConfirmScene(int, std::string const&, std::string const&, bool);
    void changeConfirmScene(int, std::string const&, std::string const&, bool, std::string const&, std::string const&, std::string const&, std::string const&);
    void changeConfirmScene(int, std::string const&, std::string const&, bool, std::string const&, std::string const&, std::string const&, std::string const&, bool, bool);
    void changeConfirmScene(int, std::string const&, std::string const&, bool, std::string const&, std::string const&, std::string const&, std::string const&, bool, bool, char const*);
    void changeConfirmScene(int, std::string const&, std::string const&, bool, std::string const&, std::string const&, std::string const&, std::string const&, bool, bool, char const*, bool);
    void changeConfirmScene(int, std::string const&, std::string const&, bool, std::string const&, std::string const&, std::string const&, std::string const&, bool, bool, char const*, bool, bool);
    void setBackGroundImage();
    void backFrontierGateImg();
    std::string getBaseLayerName();
    void setBaseLayerName(std::string const&);
    void confirmAnswerYesEnergy(int);
    void connectRetry(float);
    void changeSceneWithSceneID(int);
    void loginToGumiLiveWithDelay(float);
    void changeSceneWithSceneID(int, bool);
    void callNetworkCallbackWithDelay(float);
    void onGumiLiveLoginSuccess(cocos2d::CCObject*);
    void onEarlyBirdPopupClosed(cocos2d::CCObject*);
    void gotoSceneIfTriggerableTutorialComplete(int, bool);
    void gotoSceneIfTriggerableTutorialCompleteWithBack(int, int, bool);
    bool isSlideLayer();
    void requestPartyUnitFiles(bool);
    void requestPartyUnitFiles(bool, bool);
    void requestSummonerUnitFiles(int, int, std::string const&, std::string const&, bool, bool);
    void requestUnitFiles(std::string const&, bool, bool, bool, bool);
    void isExitsUnitIllsFile(std::string const&);
    void requestUnitFiles(std::string const&, bool, bool, bool);
    void requestSAMFiles(std::string const&);
    void requestSkillFiles(std::string const&, std::string const&, std::string const&, std::string const&);
    void requestSAMFilesFromResourceMst(std::string const&);
    void requestSummonerUnitFiles(bool, bool);
    void requestSummonerUnitFiles(SummonerImageMst*, bool, bool);
    void requestSummonerUnitFiles(std::string const&, bool, bool);
    void requestGuildGuardianThumFiles(std::string const&);
    void requestMissionFiles(std::string const&);
    void requestMonsterFiles(std::string const&);
    void multiRequestMissionFiles(std::string const&);
    void requestRaidMissionFiles();
    void requestRaidMissionFiles(std::string const&);
    void requestMonsterMstFiles();
    void requestRaidBossPartsMstFiles();
    void requestMissionPartsMstFiles();
    void requestMultiBreakFiles(std::string const&);
    void requestMstFiles();
    void* getLeaderUnitInfo();
    void* getUnitMst(std::string const&);
    void* setScrollBar(int, int, float, float, float, float, float);
    void* setScrollBar(int, int, float, float, float, float, float, bool, bool);
    ScrollBar* setScrollBar(int, int, float, float, float, float, float, bool);
    bool removeScrollBar(int);
    void setScrollBarCalling(int, int, float, float, float, float, float, bool, bool);
    bool removeScrollBarCalling(int);
    void lockScroll();
    void unlockScroll();
    void setDragFlg(bool);
    void updateScrollBar(int, ScrollBar*);
    void getUnitThumbnail(std::string const&, int);
    void getUnitThumbnail(std::string const&, int, float, float);
    void* getItemThumbnail(std::string const&);
    std::string getSkillName(std::string const&);
    std::string getSkillDescription(std::string const&);
    std::string getSkillName(UserUnitInfo*);
    std::string getSkillDescription(UserUnitInfo*);
    std::string getUnitSortName(int);
    void pushUnitDetailScene(UnitStatusInfo*, int);
    void pushUnitDetailScene(UnitStatusInfo*, int, bool, bool, int);
    void pushUnitDetailScene(UnitStatusInfo*, int, int);
    void pushUnitDetailScene(UnitStatusInfo*, int, bool, bool, bool, int);
    void pushUnitDetailScene(UnitStatusInfo*, int, bool, bool, bool, bool, int);
    void pushUnitDetailScene(UnitStatusInfo*, int, bool, bool, bool, bool, bool, bool, int);
    void* pushSummonerUnitDetailScene(int, bool, int);
    void* pushSummonerUnitDetailScene(SummonerUnitStatusInfo*, int, bool, int);
    void pushUnitConfirmScene(UnitStatusInfo*, int);
    bool pushFirstDescScene(std::string const&, std::string const&);
    void* getGameScene(int);
    void changeSceneWithSceneID(int, bool, int);
    void pushSceneWithSceneID(int);
    void changeSceneFadeOutBlackSceneID(int);
    void changeRaidScene();
    void changeStepScene(int);
    bool checkResponseMessage();
    void checkTouchFooter(cocos2d::CCTouch*);
    void changeConfirmSceneEnergyRecover(int, std::string const&);
    void playOkSe();
    void showSGChatScene();
    bool isSlideOutHeader();
    bool fadeToExpWindowAnimCheck();
    void createExpWindow(int);
    int getHeaderType();
    void setFadeToExpWindow(bool);
    void setExpWindowPos(cocos2d::CCTouch*);
    bool isScrl();
    std::string getUserUnitNumString();
    std::string getItemNumString();
    std::string getSphereNumString();
    void setBackBtn(int, float, float, float, float, int, int);
    void setBtn(int, std::string const&, float, float, float, float, int, int);
    std::string getSortItemLabelStr(int);
    std::string getSortUnitLabelStr(int);
    int getSortUnitNextKey(int);
    std::string getSortFriendLabelStr(int);
    std::string getSortUnitDictLabelStr(int);
    std::string getSortSummonerExSkillLabelStr(int);
    void setUnitSortPullDown(GameScene*, int, float, float, float, float, int);
    void setElementPullDown(GameScene*, int, float, float, float, float, int);
    int getElementForPullDown(int);
    int getUnitSortIDForPullDown(int);
    void requestEquipItemFiles();
    void requestItemFiles(std::string const&);
    void requestWarehouseItemFiles();
    void requestSummonerWeaponFiles();
    void requestSummonerWeaponFiles(std::string const&);
    void requestSummonerSkillFiles();
    void requestAreaFiles(std::string const&);
    void requestSytemResourceFile(std::string const&, bool);
    void requestEffectMst(EffectMst*);
    void requestEffectGroupMst(EffectGroupMst*);
    void setMask(float, float, float, float);
    void setMask(std::string const&, float, float, float, float);
    static void* setMask(std::string const&, int, float, float, float, float, cocos2d::_ccColor3B, int);
    static cocos2d::CCSprite* setMask(int, float, float, float, float);
    static void setMask(int, float, float, float, float, int);
    static void* setMask(std::string const&, int, float, float, float, float);
    GameLayer* setMask(int, float, float, float, float, cocos2d::_ccColor3B);
    void setMask(cocos2d::CCRect);
    void setMask(std::string const&, cocos2d::CCRect);
    void setMask();
    static GameSprite* setMask(int, cocos2d::CCRect);
    static void setMask(int, cocos2d::CCRect, int);
    void* setMask(int, cocos2d::CCRect, cocos2d::_ccColor3B);
    void setMask(std::string const&, int, cocos2d::CCRect, cocos2d::_ccColor3B);
    static void* setMask(std::string const&, int, float, float, float, float, cocos2d::_ccColor3B, int, int);
    void* setFooterMask();
    void removeMask();
    void removeMask(std::string const&);
    void removeMask(int);
    void removeFooterMask();
    void dispUnitRarity(int, float, float, int);
    void pushWebViewScene(std::string const&, float, float, std::string const&);
    void pushWebViewScene(std::string const&, float, float, std::string const&, std::string const&, std::string const&, bool);
    void pushWebViewScene(std::string const&, float, float, std::string const&, std::string const&, std::string const&, bool, bool);
    void pushWebViewScene(std::string const&, float, float, std::string const&, std::string const&, std::string const&, std::string const&, bool, bool, bool, bool);
    void pushWebViewScene(std::string const&, float, float, std::string const&, std::string const&, std::string const&, std::string const&, bool, bool, bool, bool, bool);
    void requestEffectFiles();
    std::string const& getText(std::string const&);
    std::string getNpcText(std::string const&);
    StringLabel* getCacheStringLabel(std::string const&, std::string const&);
    void* getCacheStringLabel(int, std::string const&, std::string const&, std::string const&, cocos2d::_ccColor3B, int, int);
    void setCacheBitmapLabel(std::string const&, std::string const&, BitmapLabel*);
    BitmapLabel* getCacheBitmapLabel(std::string const&, std::string const&);
    void* getCacheBitmapLabel(int, std::string const&, std::string const&, std::string const&, cocos2d::_ccColor3B, cocos2d::CCPoint);
    void* getCacheBitmapLabel(int, std::string const&, std::string const&, std::string const&, cocos2d::_ccColor3B, cocos2d::CCPoint, float);
    void* getCacheBitmapLabel(int, std::string const&, std::string const&, std::string const&, cocos2d::_ccColor3B, cocos2d::CCPoint, float, std::string const&);
    BitmapLabelEx* getCacheBitmapLabelEx(std::string const&, std::string const&);
    float setCacheBitmapLabelEx(std::string const&, std::string const&, BitmapLabelEx*);
    cocos2d::CCSpriteBatchNode* getCacheBatchNode(std::string const&, std::string const&);
    void setCacheBatchNode(std::string const&, std::string const&, cocos2d::CCSpriteBatchNode*);
    float setCacheTouchObject(std::string const&, std::string const&, TouchObject*);
    void* getCacheTouchObject(std::string const&, std::string const&);
    void delCacheKey(std::string const&);
    void* getSpriteCache(std::string const&, std::string const&);
    GameSprite* getCacheSprite(std::string const&, std::string const&);
    GameSprite* getCacheSpriteForLocal(int, std::string const&, std::string const&, std::string const&);
    void* getCacheSpriteForLocal(int, std::string const&, std::string const&, std::string const&, int);
    void* getCacheSpriteForResource(int, std::string const&, std::string const&, std::string const&);
    void removeCache(std::string const&);
    void setCacheSprite(std::string const&, std::string const&, GameSprite*);
    SpriteButton* getCacheSpriteButton(std::string const&, std::string const&);
    void setCacheSpriteButton(std::string const&, std::string const&, SpriteButton*);
    void setCacheStringLabel(std::string const&, std::string const&, StringLabel*);
    void* getCacheBase(std::string const&, std::string const&);
    GameSprite* getCacheBase(int, std::string const&, std::string const&, float, float);
    void setCacheString(std::string const&, std::string const&, std::string const&);
    std::string getCacheString(std::string const&, std::string const&);
    bool existCache(std::string const&);
    void setCacheStringLabelList(std::string const&, std::string const&, StringLabelList*);
    StringLabelList* getCacheStringLabelList(std::string const&, std::string const&);
    StringLabelList* getCacheStringLabelList(int, std::string const&, std::string const&, std::string const&, cocos2d::_ccColor3B, int, int);
    StringLabelList* getCacheStringLabelList(int, std::string const&, std::string const&, std::string const&, float, float, cocos2d::_ccColor3B, int, int);
    void removeCacheStringLabelList(std::string const&, std::string const&);
    void* getCacheMask(int, std::string const&, std::string const&, float, float);
    void* getCacheMask(int, std::string const&, std::string const&, float, float, cocos2d::_ccColor3B, int, int);
    GameSprite* getCacheMask(int, std::string const&, std::string const&, float, float, int);
    EdgeAnime* getCacheAnime(std::string const&, std::string const&);
    void setCacheAnime(std::string const&, std::string const&, EdgeAnime*);
    void* getCacheSwfAnime(std::string const&, std::string const&);
    void setCacheSwfAnime(std::string const&, std::string const&, SuperAnimEx*);
    void* getCacheParticleAnime(std::string const&, std::string const&);
    void setCacheParticleAnime(std::string const&, std::string const&, ParticleAnime*);
    void* getCacheProgressBar(std::string const&, std::string const&);
    void setCacheProgressBar(std::string const&, std::string const&, ProgressBar*);
    void* getCacheSystemWindow(int, std::string const&, std::string const&, float, float, float, float);
    std::string getColorTag(std::string const&, int, int, int);
    static StringLabel* setStringLabel(int, std::string const&, float, float, cocos2d::_ccColor3B, int, int);
    static StringLabel* setStringLabel(int, std::string const&, float, float, cocos2d::_ccColor3B, int, int, int);
    void setTicker(std::string const&, int, float);
    void setTickerMessage(std::string const&);
    std::string getTickerMessage(std::string const&);
    StringLabelList* getTickerLabel();
    void clearTickerMessage();
    float getSlideTime(cocos2d::CCPoint, cocos2d::CCPoint);
    void setTickerLabelMove();
    void setLongTouchEnable(bool);
    void setHeaderMenu(bool);
    bool getHeaderMenu();
    GameScene* setHeader();
    int getLastHomeSceneID();
    void setHeader(int);
    void setHeaderControl(cocos2d::CCSpriteBatchNode*, LayoutControl*);
    int getDispDiaNum();
    void* setArenaLight(float, float);
    void* setArenaFlushLight(float, float);
    long long setRaidLight(float, float);
    long long setRaidFlushLight(float, float);
    long long setChaLight(float, float);
    long long setChaFlushLight(float, float);
    long long setVortexArenaLight(float, float);
    long long setVortexArenaFlushLight(float, float);
    static cocos2d::_ccColor3B getSystemColor(std::string const&);
    std::string getRecoverRestTime(int);
    std::string getGuildAPRecoverRestTime(int);
    void getArenaLight(int);
    void getArenaFlushLight(int);
    void* getRaidLight(int);
    void* getRaidFlushLight(int);
    void updateheaderKarma();
    void updateChallengeArenaHeaderRemainingTime();
    void createMultiHeaderClose(cocos2d::CCSpriteBatchNode*, LayoutControl*);
    void rankAndDiaSet(std::string const&, int);
    void setFooter();
    void setFooter(int);
    void setFooterControl(LayoutControl*);
    void resetFooter();
    void setFooterType(int);
    void changeStepSceneWithFadeBlack(int);
    void changeConfirmSceneWithNavi(int, std::string const&, int, int);
    BaseScene* setBaseLayer();
    void slideInHeader();
    GameLayer* slideInFooter();
    void setBaseLayer(GameSprite*);
    void setBaseLayer(int);
    void setBaseLayerForLocalPath(char const*);
    void setBaseLayerForResourcePath(char const*);
    void setBaseLayerClear();
    void setBaseLayerTown();
    void setBaseLayerArena();
    void setBaseLayerArenaSelect();
    void setBaseLayerColosseum();
    void setBaseLayerDungeon(std::string const&);
    void setBaseLaboratory();
    void setBaseSpDungeon();
    void setBaseChallenge();
    BaseScene* setBaseTrial();
    void setBaseCampaign();
    void setBaseLayerVortexArena();
    void setChallengeArenaBackground(int);
    std::string _getChallengeArenaBackgroundImage(int);
    void* getChallengeArenaFooterEnterButton();
    void baseMask();
    void changeStepScene(int, bool);
    void changeStepScene(int, bool, int);
    void changeStepScene(GameScene*);
    bool isOverCheck(int, int, int, int);
    bool isOverItemBox(int, int);
    bool isOverCost(int, int);
    bool isOverUnitBox(int, int);
    int isReleasedDedicate();
    int isOverUnitBox(int, int, std::string const&);
    int isOverUnitBox(int, int, std::string const&, bool);
    bool checkOverItemBox();
    bool isOverItemBox(int, int, bool);
    bool isOverCostDeckNum(int, int, int);
    bool isOverSummonLimit(int, int);
    void setSubHeader(std::string const&);
    void setSubHeader(int, std::string const&);
    void setSubHeader(int, std::string const&, int);
    void setSubHeader(std::string const&, int);
    void setSubHeader(float, float, int, std::string const&, int);
    void setSubHeader(float, float, std::string const&);
    void setSubHeader(float, float, int, std::string const&);
    void setSubHeader(float, float, int, std::string const&, int, bool);
    void setSubHeader(float, float, int, std::string const&, int, bool, float);
    GameScene* setSubHeaderBase(int, float, float, bool);
    GameScene* setSubHeaderTitle(int, std::string const&, float, float, float, bool);
    void setSubHeaderBackBtn(int, float, float, int);
    void setBackMaskOn();
    void setBackMaskOff();
    void setSubHeaderWithoutBtn(int, std::string const&);
    void setSubHeaderWithoutBtn(float, float, std::string const&);
    void setSubHeaderWithoutBtn(float, float, int, std::string const&);
    void setSubHeaderLowMask(int);
    void setSubHeaderInfoBtn(int, float, float);
    LayoutCacheList* getLayoutCacheList();
    static std::string getSystemColorStr(std::string const&);
    void playCancelSe();
    void playReelSe();
    void playMagicSe();
    double slideInLayerFromLeft(int, float, float);
    void slideLayer(int, cocos2d::CCPoint, cocos2d::CCPoint, float, float, float, float);
    void slideInLayerFromRight(int, float, float);
    double slideOutLayerToLeft(int, float, float);
    void slideOutLayerToRight(int, float, float);
    bool isSlideLayer(int);
    void* playParticle(int, float, float, int, std::string const&);
    cocos2d::CCMutableArray<GameSprite*>* getStopAnimeList();
    cocos2d::CCMutableArray<GameSprite*>* getFlashAnimeList();
    void resetHeaderPosition();
    void resetFooterPosition();
    void footerOutPosition();
    void slideInHeader(float);
    void slideInHeaderWithMenu(float, bool);
    void slideInHeaderWithMenu();
    void slideOutHeader();
    void slideOutHeader(float);
    void isSlideOutHeaderFlg(bool);
    void slideInFooter(float);
    BaseScene* slideOutFooter();
    void slideOutFooter(float);
    void isSlideOutFooterFlg(bool);
    bool isSlideOutFooter();
    void slideOutTicker();
    void slideOutTicker(float);
    void slideInTicker();
    void slideInTicker(float);
    void slideOutSubTimeInit();
    void slideOutSubTimeSet(int);
    bool isSlideOutTickerFlg();
    void setSlideOutTickerFlg(bool);
    bool existSubHeader();
    bool isSlideOutSubHeaderFlg();
    void resetLayerPosition();
    void resetSubHeaderPosition();
    void changeSceneFadeOutBlack(BaseScene*);
    void changeSceneSlideFlgTrue(BaseScene*);
    void changeChallengeScene(DungeonMst*, int);
    void changeChallengeScene(DungeonMst*, MissionMst*, int);
    void changeSPChallengeScene(DungeonMst*, int);
    void changeSPChallengeScene(DungeonMst*, MissionMst*, int);
    void changeFrontierGateScene(DungeonMst*, MissionMst*, FrontierGateMst*, int);
    void changeFrontierGatePlusScene(DungeonMst*, MissionMst*, FrontierGateMst*, int);
    void changeCampaignMissionDetailScene(CampaignMissionMst*, int);
    void changeCampaignMissionDetailScene(DungeonMst*, CampaignMissionMst*, int);
    void changeChallengeResultScene(DungeonMst*, MissionMst*, int);
    void changeSPChallengeResultScene(DungeonMst*, MissionMst*, int);
    void changeFrontierGateEndScene(DungeonMst*, MissionMst*, int);
    void destroySGChatUI();
    void pushSceneFadeInBlackOff(BaseScene*, bool);
    void changeDungeonEventScene(std::string const&, std::string const&, std::string const&, int, bool);
    void changeMissionEventScene(std::string const&, std::string const&, std::string const&, int);
    bool isCurrentDungeonClear();
    void updateLoadingAnime(std::string const&);
    void stopLoadingAnime();
    void fadeInBgm(float);
    void scheduleFadeInBgm(float);
    void scheduleFadeOutBgm(float);
    void fadeOutBgm(float);
    void fadeOutBgm(float, float);
    void stopFadeBgm();
    bool checkAppVersionup();
    bool isTouchHeader(cocos2d::CCTouch*);
    bool exitExpWindow();
    void createMultiExpWindow();
    void createExpWindowBg(int, float, float, float, float);
    void setExpWindowOff();
    void beginLoadingAnimation();
    void endLoadingAnimation();
    void downloadDungeonResource();
    void playEventBGM(int, int, char const*);
    bool playAreaBGM(int, DungeonMst*, AreaMst*);
    void isExistEventBanner(int, std::string const&);
    bool isExistEventBanner(GeneralEventMst*, int, std::string const&);
    std::string getEventBanner(int, std::string const&);
    std::string getEventBanner(int, int, std::string const&);
    void skipAnimFrame();
    void setSlideOutWait(float);
    void setMultiHeader();
    void changeConfirmSceneWithUnitThum(int, std::string const&, std::string const&);
    void requestMonsterSummonFiles(std::string const&, int);
    void requestBGEffectFiles(std::string const&);
    void changeNoticeSceneCallback(cocos2d::CCObject*);
    void changeConfirmSceneVideoAd(int, std::string const&, std::string const&, bool, std::string const&, std::string const&, std::string const&, std::string const&, bool, bool, char const*, bool, bool);
    void initSGChatUI(int);
    void updateSGChatUI();
    void showSGChatMemberScene();
    void showPusherDisconnect();
    void demandDLCUnitResources();
    void setBgDLCAnimeVisible(bool);
    void* getSceneName();
    // members
    void* m_1f8;
    bool m_200;
    char _p201[0x7];
    LayoutCacheList* m_208;
    UICacheList* m_210;
    void* m_218;
    void* m_220;
    int m_228;
    int m_22c;
    unsigned char m_230;
    char _p231[0x3];
    float m_234;
    float m_238;
    bool m_23c : 1;
    bool m_23d;
    bool m_23e;
    char _p23f[0x1];
    int m_240;
    char _p244[0x4];
    bool m_248;
    char _p249[0x3];
    float m_24c;
    float m_250;
    bool m_254;
    char _p255[0x3];
    int m_258;
    bool m_25c;
    char _p25d[0x3];
    void* m_260;
    char _p268[0x20];
    SuperAnimEx* m_288;
    void* m_290;
    char _p298[0x8];
    float m_2a0;
    char _p2a4[0x4];
    void* m_2a8;
    void* m_2b0;
    bool m_2b8;
    char _p2b9[0x3];
    float m_2bc;
    void* m_2c0;
    bool m_2c8;
    bool m_2c9;
    char _p2ca[0x6];
    void* m_2d0;
    char _p2d8[0x8];
    void* m_2e0;
    void* m_2e8;
    void* m_2f0;
    void* m_2f8;
    void* m_300;
    void* m_308;
    void* m_310;
    void* m_318;
    void* m_320;
    int m_328;
    char _p32c[0x4];
    void* m_330;
};
