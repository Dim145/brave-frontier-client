#include "cocos2d.h"

class GameScene
{
public:
    virtual void touchMoved(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
};

class RaidSceneBase : public GameScene
{
public:
    bool touchOK();
};

class RaidFriendSelectScene : public RaidSceneBase
{
public:
    virtual void touchMoved(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
};

void RaidFriendSelectScene::touchMoved(cocos2d::CCTouch *touch, cocos2d::CCEvent *event)
{
    GameScene::touchMoved(touch, event);
    touchOK();
}
