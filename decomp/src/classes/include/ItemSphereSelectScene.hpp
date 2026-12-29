#pragma once
// ItemSphereSelectScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class EqpSphere;
class LayoutCache;
class LayoutControl;
class UserUnitInfo;
class ItemSphereSelectScene : public GameScene {
public:
    virtual void initialize(); // 0x228
    virtual void onSceneVisible(); // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void initConnect(); // 0x260
    virtual void downloadFiles(); // 0x268
    virtual void loadFiles(); // 0x270
    virtual bool touchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x278
    virtual void touchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x280
    virtual void touchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x288
    virtual void touchLong(cocos2d::CCTouch*, cocos2d::CCEvent*); // 0x2c8
    virtual void confirmAnswerYes(int); // 0x350
    virtual void confirmAnswerNo(int); // 0x358
    virtual void updateEvent(); // 0x3a8
    virtual void setLayoutControl(LayoutControl*); // 0x3b8
    virtual void initSubHeader(); // 0x3d0
    ItemSphereSelectScene();
    ~ItemSphereSelectScene();
    void setSphereList(bool);
    void setSphereList(int, bool);
    void updateSphereVisible(bool);
    void setParams(UserUnitInfo*, int, int, bool);
    void setParamsRaid(int);
    void setParamFrohan();
    void removeSphereText(EqpSphere*);
    void setFilterBtn();
    void changeSortLabel();
    void clearCountBadge();
    void createSphereText(EqpSphere*);
    void* getCountBadgeBaseSprite(int);
    void* getCountBadgeLabelSprite(int);
    void pushSortScene(int, int, int);
    bool isEquipmentSphere(UserUnitInfo*, EqpSphere*);
    void unEqpSphere(std::string, std::string, std::string);
    void requestConnect();
    int checkEqpSphere(UserUnitInfo*, std::string, std::string, std::string);
    void eqpSphere(std::string, std::string, std::string, std::string);
    void pushRemoveFilter(GameScene*, int);
    bool checkProcessIDSphereTypeIgnore(UserUnitInfo*);
    void swapEqpSphere(UserUnitInfo*, std::string, std::string, std::string);
    void userStateUpdate(UserUnitInfo*);
    void takeoffSphere(UserUnitInfo*, int);
    int isSphreVisble(EqpSphere*);
    // members
    int m_338;
    int m_33c;
    int m_340;
    char _p344[0x4];
    void* m_348;
    void* m_350;
    char _p358[0x8];
    UserUnitInfo* m_360;
    int m_368;
    int m_36c;
    bool m_370;
    bool m_371;
    char _p372[0x2];
    int m_374;
    bool m_378;
    char _p379[0x3];
    int m_37c;
    bool m_380;
    bool m_381;
    bool m_382;
    bool m_383;
    bool m_384;
    char _p385[0x3];
    EqpSphere* m_388;
    LayoutCache* m_390;
    void* m_398;
    void* m_3a0;
    int m_3a8;
    char _p3ac[0x4];
    LayoutCache* m_3b0;
    bool m_3b8;
};
