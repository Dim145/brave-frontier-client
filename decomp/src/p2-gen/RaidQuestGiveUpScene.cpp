#include "cocos2d.h"

class GameScene
{
public:
    virtual void touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
};

class RaidSceneBase : public GameScene
{
public:
    bool touchOK();
};

class RaidQuestGiveUpScene : public RaidSceneBase
{
public:
    virtual void touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
};

void RaidQuestGiveUpScene::touchEnded(cocos2d::CCTouch *touch, cocos2d::CCEvent *event)
{
    GameScene::touchEnded(touch, event);
    touchOK();
}
