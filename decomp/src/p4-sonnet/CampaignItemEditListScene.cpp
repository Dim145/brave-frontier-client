#include "GameScene.hpp"

class CampaignItemEditListScene : public GameScene
{
public:
    virtual ~CampaignItemEditListScene();
    virtual void initialize();
    virtual void onSceneVisible();
    virtual void onSceneInvisible();
    virtual void initConnect();
    virtual void downloadFiles();
    virtual void loadFiles();
    virtual bool touchBegan(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    virtual void touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    virtual void updateEvent();
    virtual void setLayoutControl(LayoutControl *control);
    virtual void initSubHeader();

private:
    char m_pad[0x350 - sizeof(GameScene)];
    cocos2d::CCObject *m_obj;                         // 0x350
    cocos2d::CCMutableArray<cocos2d::CCObject *> *m_list; // 0x358
};

CampaignItemEditListScene::~CampaignItemEditListScene()
{
    m_list->removeAllObjects();
    m_list->release();
    m_obj->release();
}
