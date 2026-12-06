#include <string>
#include <vector>

#include "cocos2d.h"
#include "CCMutableArray.h"

class GameSprite;
class UserUnitInfo;

class UserUnitInfoList
{
public:
    static UserUnitInfoList *shared();
    UserUnitInfo *getObjectWithUserUnitID(std::string userUnitID);
};

class UICacheList
{
public:
    void setIsVisible(std::string name, bool visible);
};

class GameLayer
{
public:
    static GameLayer *shared();
    void clearWork();
};

class GameScene;

// Three pointers on the stack (not an array: the stack protector would place it against the guard).
struct SphereSprites
{
    GameSprite *base;
    GameSprite *sphere1;
    GameSprite *sphere2;
};

class GameUtils
{
public:
    static void setEquipSphereIcon(GameScene *scene, std::string name, int type, UserUnitInfo *info,
                                   float x, float y, float w, float h, int zOrder,
                                   GameSprite **icon, GameSprite **frame);
    static void resetAnimeFlashing(cocos2d::CCMutableArray<GameSprite *> *stopList,
                                   cocos2d::CCMutableArray<GameSprite *> *flashList);
};

class GameScene
{
public:
    virtual void onSceneVisible();
    void slideOutHeader();
    void setFooter();
    void slideOutFooter();
    void setLongTouchEnable(bool enable);
    void removeMask();
    void setBaseCampaign();
    cocos2d::CCMutableArray<GameSprite *> *getStopAnimeList();
    cocos2d::CCMutableArray<GameSprite *> *getFlashAnimeList();

protected:
    char m_pad8[0x170 - 8];
    bool m_isKeepLayer : 1;     // 0x170 bit 0
    char m_pad171[0x210 - 0x171];
    UICacheList *m_uiCacheList; // 0x210
    char m_pad218[0x230 - 0x218];
    bool m_isTouchEnable : 1;   // 0x230 bit 0
    bool m_isKeyEnable : 1;     // 0x230 bit 1
};

class CampaignPartyScene : public GameScene
{
public:
    struct visibleSphere
    {
        std::string name;       // 0x00
        int x;                  // 0x18
        int y;                  // 0x1c
        int w;                  // 0x20
        int h;                  // 0x24
        std::string userUnitID; // 0x28
    };

    virtual void onSceneVisible();

private:
    char m_pad231[0x3e8 - 0x231];
    std::vector<visibleSphere> m_visibleSpheres; // 0x3e8
};

void CampaignPartyScene::onSceneVisible()
{
    if (m_isKeepLayer) {
        std::vector<visibleSphere> spheres = m_visibleSpheres;
        m_visibleSpheres.clear();
        for (int i = 0; i < spheres.size(); i++) {
            UserUnitInfo *info = UserUnitInfoList::shared()->getObjectWithUserUnitID(spheres[i].userUnitID);
            m_uiCacheList->setIsVisible(spheres[i].name, false);
            SphereSprites sprites = {NULL, NULL, NULL};
            GameUtils::setEquipSphereIcon(this, spheres[i].name, 3, info,
                                          m_visibleSpheres[i].x, spheres[i].y, spheres[i].w, spheres[i].h,
                                          1, &sprites.sphere1, &sprites.sphere2);
            m_visibleSpheres.push_back(spheres[i]);
        }
    }

    GameScene::onSceneVisible();
    m_isTouchEnable = true;
    m_isKeyEnable = true;
    slideOutHeader();
    GameUtils::resetAnimeFlashing(getStopAnimeList(), getFlashAnimeList());
    setFooter();
    slideOutFooter();
    setLongTouchEnable(true);
    removeMask();
    setBaseCampaign();
    if (!m_isKeepLayer)
        GameLayer::shared()->clearWork();
}
