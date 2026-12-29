#pragma once
// UnitMixPlayScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <GameScene.hpp>
class BitmapLabelEx;
class StringLabelList;
class SuperAnimEx;
class GameSprite;
class MixResultStatus;
class DailyTaskMst;
class LayoutCache;
class LayoutControl;
class ProgressBarEx;
class UserUnitInfo;
class UnitMixPlayScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void onBackPressedTutorial(); // 0x308
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void noticeOK(int); // 0x378
    virtual void messageEvent(std::string const&); // 0x390
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    UnitMixPlayScene();
    ~UnitMixPlayScene();
    void clearDummy();
    void parseMixResult();
    bool feReleaseCheck();
    void setBaseUnit();
    void setElemUnit();
    bool getExSkillFlg(int);
    GameSprite* setImg(std::string, int, int, int, int, int);
    void setRestExp();
    void setNowType(int);
    void setNowStatus(int, bool);
    std::string getUnitKey(int);
    void* getElemUnit(int);
    void convEndCircle();
    void ConvSuccessSet();
    void setUnitComment();
    void setAfterType(int, int);
    void setAfterStatus(int, int);
    void setParamUpStatus();
    void addExtraSkillText();
    void absExtraSkillText();
    void setBBUpStatus();
    void setFePointStatus();
    void ubbEffectShake();
    void ubbEffectGet();
    void ubbEffectEnd();
    void efReleaseEffectShake();
    void efReleaseEffectGet();
    void efReleaseEffectEnd();
    void dbbEffectShake();
    void dbbEffectGet();
    void dbbEffectEnd();
    void setArrow(int, std::string, std::string, float, float, float, float);
    SuperAnimEx* setMagicCircle(float, float, float, float);
    void* getResultStatus(int);
    BitmapLabelEx* setStatusNum(int, std::string, std::string, float, float, cocos2d::CCPoint, std::string, cocos2d::_ccColor3B, float);
    BitmapLabelEx* setStatusNum(int, std::string, std::string, LayoutCache*, std::string);
    BitmapLabelEx* setStatusNum(int, std::string, std::string, float, float, cocos2d::CCPoint, std::string, cocos2d::_ccColor3B);
    BitmapLabelEx* setStatusNum(int, std::string, std::string, LayoutCache*, std::string, cocos2d::_ccColor3B);
    void setStatusLabel(int, std::string, std::string, LayoutCache*, std::string, cocos2d::_ccColor3B);
    void changeNextScene();
    bool ubbNewGetCheck();
    bool mixStatusLimitCheck();
    void displayDailyTaskPopupTaskComplete(DailyTaskMst*);
    void sbbEffectStart();
    void ubbEffectStart();
    bool feReleaseNewCheck();
    void efReleaseEffectStart();
    bool dbbReleaseNewCheck();
    void dbbEffectStart();
    void setUnitShake();
    bool mixStatusLimitOverCheck();
    std::string getAddExtraSkill();
    void ubbTextEffectSet(int, std::string, cocos2d::_ccColor3B, float, float, int, int, bool);
    static std::string getAbsExtraSkill();
    std::string getUbbName();
    std::string getExtraPassive();
    // members
    UserUnitInfo* m_338;
    int m_340;
    int m_344;
    cocos2d::CCMutableArray<MixResultStatus*>* m_348;
    int m_350;
    int m_354;
    int m_358;
    int m_35c;
    int m_360;
    int m_364;
    int m_368;
    int m_36c;
    int m_370;
    int m_374;
    int m_378;
    int m_37c;
    int m_380;
    int m_384;
    int m_388;
    int m_38c;
    int m_390;
    int m_394;
    int m_398;
    int m_39c;
    int m_3a0;
    int m_3a4;
    int m_3a8;
    int m_3ac;
    int m_3b0;
    int m_3b4;
    int m_3b8;
    int m_3bc;
    int m_3c0;
    int m_3c4;
    int m_3c8;
    int m_3cc;
    int m_3d0;
    int m_3d4;
    int m_3d8;
    int m_3dc;
    int m_3e0;
    bool m_3e4;
    bool m_3e5;
    char _p3e6[0x2];
    std::string m_3e8;
    int m_400;
    bool m_404;
    char _p405[0x3];
    StringLabelList* m_408;
    ProgressBarEx* m_410;
    SuperAnimEx* m_418;
    SuperAnimEx* m_420;
    SuperAnimEx* m_428;
    SuperAnimEx* m_430;
    SuperAnimEx* m_438;
    SuperAnimEx* m_440;
    SuperAnimEx* m_448;
    SuperAnimEx* m_450;
    SuperAnimEx* m_458;
    SuperAnimEx* m_460;
    SuperAnimEx* m_468;
    SuperAnimEx* m_470;
    SuperAnimEx* m_478;
    bool m_480;
    char _p481[0x7];
    SuperAnimEx* m_488;
    int m_490;
    int m_494;
    SuperAnimEx* m_498;
    SuperAnimEx* m_4a0[5];
    int m_4c8;
    char _p4cc[0x4];
    cocos2d::CCSpriteBatchNode* m_4d0;
    cocos2d::CCSpriteBatchNode* m_4d8;
    StringLabelList* m_4e0;
    int m_4e8;
    char _p4ec[0x4];
    SuperAnimEx* m_4f0;
    int m_4f8;
    int m_4fc;
    int m_500;
    int m_504;
    int m_508;
    int m_50c;
    bool m_510;
};
