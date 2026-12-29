#pragma once
// The CCDirector of the game has two more virtual accessors than the public cocos2d-x source: slots 21 and 22.
// Use: gameDirector()->getSpeedFactor()
#include "cocos2d.h"
class GameDirector : public cocos2d::CCDirector {
public:
    virtual float getSpeedFactor(); // 0xa8
    virtual void setSpeedFactor(float); // 0xb0
};
static inline GameDirector* gameDirector() { return static_cast<GameDirector*>(cocos2d::CCDirector::sharedDirector()); }
