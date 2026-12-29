#pragma once
// StringLabelList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ChallengeResultScene;
class GameSprite;
class StringLabel;
class StringLabelList : public cocos2d::CCNode {
public:
    // overrides a cocos2d method (use its return type): virtual ? draw(); // 0x1f8
    ~StringLabelList();
    void addObject(StringLabel*);
    float getBaseX();
    void setBaseX(float);
    float getBaseY();
    void setBaseY(float);
    void setLayerID(int);
    int getLayerID();
    void* getLabelList();
    void removeLayer();
    void setBasePosition(float, float);
    void updatePosition();
    float setOpacity(int);
    void setIsVisible(bool);
    void changeFontSize(int);
    void setBaseFontSize(int);
    bool getIsVisible();
    void* getBaseColor();
    void setBaseColor(cocos2d::_ccColor3B);
    int getBaseAlign();
    void setBaseAlign(int);
    int getBaseFontSize();
    float getWidth();
    void setWidth(float);
    float getHeight();
    void setHeight(float);
    float getLineSpace();
    void setLineSpace(float);
    void setZorder(int);
    void runAllLabelAction(cocos2d::CCAction*);
    bool isRunningAction();
    void stopAllActions();
    void setShadowFlg(bool);
    bool empty();
    std::string getString();
    void setAutoKaigyouFlg(bool);
    void setUseTagFlg(bool);
    cocos2d::CCRect getRect();
    int getLineCnt();
    void setAnimAddPositionX(int);
    int getAnimAddPositionX();
    void setAnimAddPositionY(int);
    int getAnimAddPositionY();
    void setAnimCompulsionScale(float);
    float getAnimCompulsionScale();
    void setCentering();
    StringLabelList();
    void changeString(std::string, bool);
    void setPosition(float, float);
    int getStringHeight();
    int getStringWidth();
    int getStringWidth(bool);
    void runStringAction(cocos2d::CCAction*);
    void setAutoScaleFlg(bool);
    void changeLayer(int);
    void changeZOrder(int);
    void stopStringActions();
    void removeAllLayers();
    void setAllOpacity(float);
    void fadeTo(float, float);
    // members
    bool m_15c;
    char _p15d[0x3];
    float m_160;
    float m_164;
    float m_168;
    float m_16c;
    float m_170;
    int m_174;
    void* m_178;
    short m_180;
    short m_182;
    bool m_184;
    char _p185[0x3];
    int m_188;
    int m_18c;
    float m_190;
    float m_194;
    float m_198;
    int m_19c;
    GameSprite* m_1a0;
    int m_1a8;
    bool m_1ac;
    char _p1ad[0x3];
    void* m_1b0;
    bool m_1b8;
    char _p1b9[0x7];
    void* m_1c0;
    void* m_1c8;
    std::string m_1d0;
    bool m_1e8;
    bool m_1e9;
    char _p1ea[0x2];
    int m_1ec;
    int m_1f0;
    int m_1f4;
    float m_1f8;
};
