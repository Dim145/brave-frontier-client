#pragma once
// UnitMixMainScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LayoutControl;
class UserUnitInfo;
class UserUnitInfoBase;
class UnitMixMainScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual void onBackPressedTutorial(); // 0x308
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void scriptEvent(std::string const&, std::string const&); // 0x398
    virtual bool isFinishedScriptEvent(std::string const&, std::string const&); // 0x3a0
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    UnitMixMainScene();
    ~UnitMixMainScene();
    void setBaseUnit();
    void setElemUnit();
    int getMixPrice();
    int getMixExp();
    void checkReachLevel(int*, int*, bool*);
    void setInitMask();
    void delInitMask();
    void setBbStop();
    bool mixUnitRareCheck();
    static bool mixUnitStatusUpCheck();
    static bool mixUnitDoubleSphereCheck();
    void setMixUnitConfirm();
    bool mixBBUpCheck();
    static bool mixUnitAddExSkill();
    bool mixOverRideExSkill();
    bool mixAbsorbExSkill();
    static bool sellUnitNaviCheck();
    bool removeSphereCheck();
    void removeEqpSphere();
    void clearElemUnitMaxMix();
    void changeStatusLayer();
    bool isMix();
    bool mixStatusUpCheck();
    void* getElemUnit(int);
    std::string getUnitKey(int);
    void setMagicCircle(cocos2d::CCSpriteBatchNode*, std::string, int);
    void setUnitStatus(int, std::string, UserUnitInfo*);
    int fontHalfLen(std::string, int);
    GameSprite* setUnitStatusLabel(cocos2d::CCSpriteBatchNode*, cocos2d::CCRect);
    cocos2d::CCPoint imgSize(std::string, bool);
    void setBbUp(std::string, UserUnitInfo*);
    void setBbUpVisible(bool);
    bool doubleSphereCheck();
    bool mixUnitTypeChangeCheck();
    static std::string getUnitTypeChangeConfirmTextID();
    static bool mixUnitDbbFusedCheck();
    bool mixStatusLimitOverCheck(UserUnitInfo*, int, int, int, int);
    bool mixElemUnitDoubleSPhereCheck();
    bool mixElemUnitStatusUpCheck();
    bool checkForUnitTypeChangeMat(int*, int*, bool*);
    // members
    int m_338;
    bool m_33c;
    char _p33d[0x3];
    UserUnitInfo* m_340;
    int m_348;
    bool m_34c;
    char _p34d[0x3];
    cocos2d::CCSpriteBatchNode* m_350;
    int m_358;
    bool m_35c;
};
