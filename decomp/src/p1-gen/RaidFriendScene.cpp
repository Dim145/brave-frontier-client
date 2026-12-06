#include "cocos2d.h"

class GameScene
{
public:
    virtual bool touchBegan(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
    void slideOutHeader();
};

class RaidSceneBase : public GameScene
{
public:
    bool touchOK();
    bool roomTagTouch(cocos2d::CCTouch *touch);
    bool touchBack(cocos2d::CCTouch *touch, int tag);
};

class RaidFriendScene : public RaidSceneBase
{
public:
    virtual bool touchBegan(cocos2d::CCTouch *touch, cocos2d::CCEvent *event);
};

bool RaidFriendScene::touchBegan(cocos2d::CCTouch *touch, cocos2d::CCEvent *event)
{
    GameScene::touchBegan(touch, event);
    if (touchOK()) {
        if (roomTagTouch(touch))
            return true;
        if (touchBack(touch, 1216))
            slideOutHeader();
    }
    return true;
}
