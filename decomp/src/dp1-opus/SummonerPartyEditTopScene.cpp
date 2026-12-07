#include "cocos2d.h"
#include "CCMutableArray.h"
#include <string>
#include <vector>

class ScrlLayer
{
public:
    void setActive(bool active);
};

class GameLayer
{
public:
    static GameLayer *shared();
    static float getOffsetY();
    ScrlLayer *getLayer(int id);
    void clearWork();
};

class BaseScene
{
public:
    static int getScreenWidth();
    static int getScreenHeight();
};

class SuperAnimList
{
public:
    static SuperAnimList *shared();
    void visible();
};

class FileLoader
{
public:
    static FileLoader *shared();
    bool getConnectStartFlag();
};

class UserSummonerInfo
{
public:
    static UserSummonerInfo *shared();
    int getElement();
};

class SummonerUnitStatusInfo
{
public:
    void setElement(int element);
};

class ScrlObjectList
{
public:
    int getCount();
    float getScrlX();
    void moveScrlX(float x);
    void setAccel(float a);
};

class UserPartyDeck : public cocos2d::CCObject
{
public:
    int getDeckNum();
};

class EdgeAnime;

class EdgeAnimeList
{
public:
    static EdgeAnimeList *shared();
    void removeAnime(EdgeAnime *anime);
};

class GameScene
{
public:
    void onSceneVisible();
    void slideInHeader();
    void slideInFooter();
    void removeMask();
    void setTickerMessage(const std::string &msg);
    void setBgDLCAnimeVisible(bool visible);
    static void setMask(int id, float x, float y, float w, float h);

    void *vtbl;
    char pad0[0x170 - 8];
    bool f170_0 : 1;
    char pad1[7];
    bool f178_0 : 1;
    bool f178_1 : 1;
    bool f178_2 : 1;
    bool f178_3 : 1;
    char pad2[0x230 - 0x179];
    bool f230_0 : 1;
    bool f230_1 : 1;
    char pad3[0x338 - 0x231];
};

class SummonerPartyEditTopScene : public GameScene
{
public:
    void onSceneVisible();
    void deckAnimDel(int n);
    void removeDeck(int n);
    void deckAgainSet();
    void changeCase(int n, bool b);
    void setLayerSlideEnable();
    void resetSlideText();

    int m_338;
    int m_33c;
    ScrlObjectList *m_scrl;
    char pad4[0x368 - 0x348];
    cocos2d::CCMutableArray<UserPartyDeck *> *m_decks;
    void *m_370;
    char pad5[0x3a0 - 0x378];
    int m_3a0;
    int m_3a4;
    char pad6[0x3a9 - 0x3a8];
    bool m_3a9;
    char pad7[0x3f0 - 0x3aa];
    EdgeAnime *m_edge;
    std::string m_str;
    char pad8[0x430 - 0x410];
    float ptAx, ptAy;
    char padA[0x450 - 0x438];
    float ptBx, ptBy;
    char padB[0x470 - 0x458];
    float ptCx, ptCy;
    char pad9[0x484 - 0x478];
    bool m_484;
    bool m_485;
    bool m_486;
    bool m_487;
    SummonerUnitStatusInfo *m_info;
    char pad10[0x4c1 - 0x490];
    bool m_4c1;
    bool m_4c2;
};

void SummonerPartyEditTopScene::onSceneVisible()
{
    m_3a4 = 20;
    GameScene::onSceneVisible();
    m_484 = true;
    m_485 = false;
    f230_0 = true;
    f230_1 = true;
    slideInHeader();
    slideInFooter();
    removeMask();
    setTickerMessage("PARTY_EDIT_TOP");
    if (m_370) {
        GameLayer::shared()->getLayer(0x41)->setActive(false);
        float y = 423.0f - GameLayer::getOffsetY();
        GameScene::setMask(0x41, 0.0f, y, (float)BaseScene::getScreenWidth(), (float)BaseScene::getScreenHeight());
    }
    SuperAnimList::shared()->visible();
    setBgDLCAnimeVisible(FileLoader::shared()->getConnectStartFlag());
    m_info->setElement(UserSummonerInfo::shared()->getElement());
    if (m_486) {
        m_486 = false;
    } else if (!f170_0) {
        GameLayer::shared()->clearWork();
    } else {
        f178_2 = false;
        f178_3 = false;
        int count = m_scrl->getCount();
        int mod;
        if (m_4c2 || m_4c1) {
            mod = 0;
        } else {
            mod = (int)(m_scrl->getScrlX() / 320.0f);
            mod = mod % m_scrl->getCount();
            if (mod < 0)
                mod += m_scrl->getCount();
        }
        for (int i = 0; i < count; i++) {
            if (i == mod)
                continue;
            for (unsigned int j = 0; j < m_decks->count(); j++) {
                if (m_decks->getObjectAtIndex(j)->getDeckNum() == i) {
                    deckAnimDel(i);
                    removeDeck(i);
                    break;
                }
            }
        }
        deckAnimDel(mod);
        if (m_edge) {
            EdgeAnimeList::shared()->removeAnime(m_edge);
            m_edge = 0;
        }
        ptAx = 0; ptAy = 0;
        ptBx = 0; ptBy = 0;
        ptCx = 0; ptCy = 0;
        // assign("", 0) is inlined as "*data() = 0; set size 0" (two is_long tests); clear() and
        // operator=("") give other code (merged short-string stores, or a call to assign).
        m_str.assign("", 0);
        deckAgainSet();
        m_3a0 = m_4c1 ? 0 : 2;
        m_scrl->moveScrlX(0.0f);
        m_scrl->setAccel(0.0f);
        m_338 = 2;
        if (m_487)
            changeCase(m_33c, false);
        else
            m_33c = 0;
        setLayerSlideEnable();
        resetSlideText();
        m_3a9 = false;
        m_487 = false;
    }
}
