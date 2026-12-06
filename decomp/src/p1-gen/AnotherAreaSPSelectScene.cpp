#include <string>

#include "cocos2d.h"
#include "CCMutableArray.h"

extern bool FUNC_SPECIAL_QUEST;
extern bool FUNC_SUMMONER_TRIAL;

class AreaMst
{
public:
    std::string getAreaID();
};

class DungeonMst
{
public:
    std::string getDungeonID();
    int getDungeonType();
};

class PermitPlaceInfo
{
public:
    bool isEnterable();
};

class PermitPlaceInfoList
{
public:
    static PermitPlaceInfoList *shared();
    PermitPlaceInfo *getObjectDungeon(std::string dungeonID);
};

class UserScenarioInfoList
{
public:
    static UserScenarioInfoList *shared();
    bool isFinishAreaEvent(std::string areaID);
    bool isFinishDungeonEvent(std::string dungeonID, std::string flg);
};

class UserState
{
public:
    static UserState *shared();
    void setLastDungeonID(std::string dungeonID);
    void setScrollPositionSave(int sceneID, cocos2d::CCPoint pos);
};

class ScrlLayer : public cocos2d::CCLayer
{
public:
    cocos2d::CCPoint getScrollPosition();
};

class GameLayer
{
public:
    static GameLayer *shared();
    float getScrlY(int layerId);
    ScrlLayer *getLayer(int layerId);
};

// Scene vtable: CCNode, then the virtuals of BaseScene and GameScene (vtable.sh).
class BaseScene : public cocos2d::CCNode
{
public:
    virtual void initialize();                                                    // 0x228
    virtual void onSceneVisible();                                                // 0x230
    virtual void onSceneChange();                                                 // 0x238
    virtual void onSceneInitialize();                                             // 0x240
    virtual void onSceneInvisible();                                              // 0x248
    virtual void onScenePush();                                                   // 0x250
    virtual void onResumeFromMultiInvateScheme();                                 // 0x258
    virtual void initConnect();                                                   // 0x260
    virtual void downloadFiles();                                                 // 0x268
    virtual void loadFiles();                                                     // 0x270
    virtual bool touchBegan(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);    // 0x278
    virtual void touchMoved(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);    // 0x280
    virtual void touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);    // 0x288
    virtual void touchEnded2(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);   // 0x290
    virtual void touchCancelled(cocos2d::CCTouch *touch, cocos2d::CCEvent *event); // 0x298
    virtual void touchesBegan(cocos2d::CCSet *touches, cocos2d::CCEvent *event);  // 0x2a0
    virtual void touchesMoved(cocos2d::CCSet *touches, cocos2d::CCEvent *event);  // 0x2a8
    virtual void touchesEnded(cocos2d::CCSet *touches, cocos2d::CCEvent *event);  // 0x2b0
    virtual void touchesEnded2(cocos2d::CCSet *touches, cocos2d::CCEvent *event); // 0x2b8
    virtual void touchesCancelled(cocos2d::CCSet *touches, cocos2d::CCEvent *event); // 0x2c0
    virtual void touchLong(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);     // 0x2c8
    virtual void touchBackPressed();                                              // 0x2d0
    virtual void startTouchEffect(int layerId, cocos2d::CCPoint pos);             // 0x2d8
    virtual cocos2d::CCNode *getNode(int tag);                                    // 0x2e0
    virtual cocos2d::CCNode *getNode(int layerId, int tag);                       // 0x2e8
    virtual bool isTouchEnable();                                                 // 0x2f0
    virtual void pushScene(BaseScene *scene, bool flg);                           // 0x2f8
    virtual void onConnectError();                                                // 0x300
    virtual void onBackPressedTutorial();                                         // 0x308
    virtual bool checkConnectResult();                                            // 0x310
    virtual void changeScene(BaseScene *scene);                                   // 0x318
    virtual void changeScene(BaseScene *scene, bool flg);                         // 0x320

    bool isTouchObject(int tag, cocos2d::CCTouch *touch, int offsetX, int offsetY);
};

class GameScene : public BaseScene
{
public:
    virtual void touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);

    void playOkSe();
    bool isOverUnitBox(int a, int b);
    bool isOverItemBox(int a, int b);
    bool isOverCost(int a, int b);
    bool isOverSummonLimit(int a, int b);
    int getLastHomeSceneID();
    void changeSceneWithSceneID(int sceneID, bool flg);
    void changeDungeonEventScene(const std::string &areaID, const std::string &dungeonID, const std::string &flg,
                                 int backScene, bool isMulti);

protected:
    // + 4: the members start in the tail padding of CCNode (dsize < sizeof).
    char m_padGameScene[0x238 - sizeof(BaseScene)];
    float m_touchWait; // 0x234
};

class AnotherAreaEventScene : public GameScene
{
public:
    AnotherAreaEventScene();
    void setParams(std::string eventID, std::string areaID);
    void setIsEp3Trial(bool isEp3Trial);
    void setAreaMst(AreaMst *areaMst);

private:
    char m_pad[0x398 - sizeof(GameScene)];
};

class AnotherDungeonSPSelectScene : public GameScene
{
public:
    AnotherDungeonSPSelectScene();
    void setParam(AreaMst *areaMst, bool flg);

private:
    char m_pad[0x3d0 - sizeof(GameScene)];
};

class MissionFlgConfirmScene : public GameScene
{
public:
    MissionFlgConfirmScene();
    void setBackScene(int sceneID);

private:
    char m_pad[0x368 - sizeof(GameScene)];
};

class AnotherAreaSPSelectScene : public GameScene
{
public:
    virtual void touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    DungeonMst *getDungeonMst(AreaMst *areaMst);
    bool isLockDungeon(DungeonMst *dungeonMst);
    void changeDungeonSelectScene(AreaMst *areaMst);

private:
    char m_pad238[0x338 - sizeof(GameScene)];
    cocos2d::CCMutableArray<AreaMst *> *m_areaList;       // 0x338
    cocos2d::CCMutableArray<DungeonMst *> *m_dungeonList; // 0x340
    AreaMst *m_selectArea;                                // 0x348
};

void AnotherAreaSPSelectScene::touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event)
{
    GameScene::touchEnded(touch, event);

    int scrlY = GameLayer::shared()->getScrlY(3);
    int count = m_areaList->count();
    for (int i = 0; i < count; i++) {
        if (isTouchObject(i + 1000, touch, 0, scrlY) || isTouchObject(i + 2000, touch, 0, scrlY)) {
            m_selectArea = m_areaList->getObjectAtIndex(i);
            playOkSe();
            DungeonMst *dungeonMst = getDungeonMst(m_selectArea);
            if (dungeonMst == NULL)
                return;
            m_touchWait = 0.15f;

            if (isLockDungeon(dungeonMst)) {
                MissionFlgConfirmScene *scene = new MissionFlgConfirmScene();
                UserState::shared()->setLastDungeonID(dungeonMst->getDungeonID());
                scene->setBackScene(116);
                changeScene(scene);
                return;
            }

            if (isOverUnitBox(6, 2))
                return;
            if (isOverItemBox(6, 3))
                return;
            if (isOverCost(6, 4))
                return;
            if (isOverSummonLimit(6, 5))
                return;

            if (!UserScenarioInfoList::shared()->isFinishAreaEvent(m_selectArea->getAreaID())) {
                AnotherAreaEventScene *scene = new AnotherAreaEventScene();
                scene->setParams("", m_selectArea->getAreaID());
                if (FUNC_SUMMONER_TRIAL && dungeonMst->getDungeonType() == 9) {
                    scene->setIsEp3Trial(true);
                    scene->setAreaMst(m_selectArea);
                }
                changeScene(scene);
                return;
            }

            if (!UserScenarioInfoList::shared()->isFinishDungeonEvent(dungeonMst->getDungeonID(), "0")) {
                changeDungeonEventScene("", dungeonMst->getDungeonID(), "0", 116, false);
                return;
            }

            cocos2d::CCPoint pos = GameLayer::shared()->getLayer(3)->getScrollPosition();
            UserState::shared()->setScrollPositionSave(5, pos);
            changeDungeonSelectScene(m_selectArea);
        }
    }
}

bool AnotherAreaSPSelectScene::isLockDungeon(DungeonMst *dungeonMst)
{
    if (dungeonMst != NULL && FUNC_SPECIAL_QUEST) {
        PermitPlaceInfo *permit = PermitPlaceInfoList::shared()->getObjectDungeon(dungeonMst->getDungeonID());
        if (permit != NULL)
            return !permit->isEnterable();
    }
    return false;
}

void AnotherAreaSPSelectScene::changeDungeonSelectScene(AreaMst *areaMst)
{
    int count = m_dungeonList->count();
    if (count > 0) {
        AnotherDungeonSPSelectScene *scene = new AnotherDungeonSPSelectScene();
        scene->setParam(areaMst, false);
        changeScene(scene, true);
    } else {
        changeSceneWithSceneID(getLastHomeSceneID(), true);
    }
}
