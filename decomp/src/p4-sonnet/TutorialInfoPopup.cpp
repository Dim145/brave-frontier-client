#include "GameScene.hpp"

class GameSprite : public cocos2d::CCSprite
{
public:
    void setPosition(float x, float y);
};

class TutorialInfoPopup : public GameScene
{
public:
    virtual void initialize();

    void initScrollList();
    void setPage();
    void positionMark();
    int getActivePageNum();
    cocos2d::CCPoint getMarkPoint(int page, int pageMax);
    void updateTitle();

private:
    char m_padA[0x23c - sizeof(GameScene)];
    bool m_flag : 1;       // 0x23c
    char m_padB[0x360 - 0x23d];
    int m_type;            // 0x360
    char m_padC[4];
    int m_pageMax;         // 0x368
    char m_padD[0x388 - 0x36c];
    GameSprite *m_mark;    // 0x388
    cocos2d::CCNode *m_prev; // 0x390
    cocos2d::CCNode *m_next; // 0x398
};

void TutorialInfoPopup::initialize()
{
    m_flag = false;
    GameScene::setMask("tuto_info_mask", 0x42, 0.0f, GameLayer::getOffsetY(), BaseScene::getScreenWidth(),
                       BaseScene::getScreenHeight(), cocos2d::ccc3(0, 0, 0), -2);

    switch (m_type) {
    case 0:
        m_pageMax = 4;
        break;
    case 1:
        m_pageMax = 3;
        break;
    case 2:
        m_pageMax = 2;
        break;
    case 3:
        m_pageMax = 3;
        break;
    case 4:
        m_pageMax = 2;
        break;
    case 5:
        m_pageMax = 2;
        break;
    case 6:
        m_pageMax = 1;
        break;
    case 7:
        m_pageMax = 2;
        break;
    default:
        m_pageMax = 1;
        break;
    }

    loadLayout("layout_tutorial_info_popup.csv");
    initScrollList();
    setPage();
    positionMark();

    if (m_mark) {
        cocos2d::CCPoint pos = getMarkPoint(getActivePageNum(), m_pageMax);
        m_mark->setPosition(pos.x, pos.y);
    }

    m_prev->setVisible(true);
    m_next->setVisible(true);
    if (getActivePageNum() == 0)
        m_prev->setVisible(false);
    if (getActivePageNum() == m_pageMax - 1)
        m_next->setVisible(false);
    updateTitle();
}
