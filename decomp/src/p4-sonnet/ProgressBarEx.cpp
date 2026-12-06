#include "cocos2d.h"

class ProgressBarEx : public cocos2d::CCNode
{
public:
    void setSize(float width, float height);

private:
    char m_pad[0x1d0 - 0x15c];
    cocos2d::CCSize m_size;    // 0x1d0
    cocos2d::CCSize m_bgSize;  // 0x1f0
};

void ProgressBarEx::setSize(float width, float height)
{
    m_size = cocos2d::CCSize(width, height);
    m_bgSize = cocos2d::CCSize(width, height);
}
