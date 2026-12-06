#include "cocos2d.h"

using namespace cocos2d;

class BitmapLabel : public CCNode
{
public:
    void setPosition(float x, float y);
};

void BitmapLabel::setPosition(float x, float y)
{
    CCPoint pos = CCDirector::sharedDirector()->convertToGL(CCPoint(x, y));
    CCNode::setPosition(pos);
}
