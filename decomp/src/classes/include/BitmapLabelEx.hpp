#pragma once
// BitmapLabelEx: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
#include <string>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include "cocos2d.h"
#include "CCMutableArray.h"
#include "CCMutableDictionary.h"
#include <SafeInt.hpp>
class BitmapLabelEx : public cocos2d::CCSprite {
public:
    // overrides a cocos2d method (use its return type): virtual ? setVisible(bool); // 0xc8
    // overrides a cocos2d method (use its return type): virtual ? draw(); // 0x1f8
    // overrides a cocos2d method (use its return type): virtual ? setColor(cocos2d::_ccColor3B const&); // 0x240
    // overrides a cocos2d method (use its return type): virtual ? setScale(float); // 0x278
    BitmapLabelEx();
    ~BitmapLabelEx();
    void removeSprites();
    static BitmapLabelEx* create(std::string, cocos2d::CCSpriteBatchNode*, float, std::string);
    static BitmapLabelEx* create(float, float, std::string, cocos2d::CCSpriteBatchNode*, float, std::string);
    static BitmapLabelEx* create(float, float, std::string, cocos2d::CCSpriteBatchNode*, float, std::string, cocos2d::CCPoint);
    void setUIPosition(float, float);
    void setString(std::string);
    void setSpriteBatchNode(cocos2d::CCSpriteBatchNode*);
    void updateString();
    void updateString(std::string);
    long long updateStatus();
    cocos2d::CCSize getLabelSize();
    float getWidth();
    void runUIAction();
    void getAppearAction();
    void setFlashingAnime(bool);
    void stopAllAnime();
    // members
    char _p2c6[0x2];
    void* m_2c8;
    void* m_2d0;
    void* m_2d8;
    bool m_2e0;
    char _p2e1[0x7];
    void* m_2e8;
    void* m_2f0;
    bool m_2f8;
    char _p2f9[0x7];
    void* m_300;
    void* m_308;
    char _p310[0x8];
    void* m_318;
    void* m_320;
    void* m_328;
    bool m_330;
};
