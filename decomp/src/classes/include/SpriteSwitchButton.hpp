#pragma once
// SpriteSwitchButton: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameSprite;
class SpriteSwitchButton : public cocos2d::CCObject {
public:
    SpriteSwitchButton();
    ~SpriteSwitchButton();
    void init(int, int, float, float, int, std::string, std::string, std::string, std::string, float, float, int, std::string, std::string, std::string, std::string);
    void init(int, int, float, float, int, std::string, std::string, std::string, std::string, float, float, int, std::string, std::string, std::string, std::string, float);
    void stateValid();
    void stateAllValid();
    void stateInvalid();
    void init(int, int, float, float, int, std::string, std::string, std::string, std::string, std::string, std::string, std::string, std::string);
    void init(int, int, float, float, int, std::string, std::string, std::string, std::string, std::string, std::string, std::string, std::string, float);
    void touchValid(int);
    void* touchInvalid(int);
    void* touchInvalid();
    bool isActive();
    void* touchInvalidWithNotSpecified();
    void touchValid();
    void* touchValidWithNotSpecified();
    void visibleOn();
    void visibleOff();
    void blinkBtn(bool, float, int, cocos2d::CCCallFunc*);
    int getState();
    void setState(int);
    void setActive(bool);
    void updateBtnState();
    void setAddPositionX(float);
    void setAddPositionY(float);
    void setAddPosition(float, float);
    void setVisivleValid(bool);
    void setVisivleInvalid(bool);
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    GameSprite* m_20;
    GameSprite* m_28;
    GameSprite* m_30;
    GameSprite* m_38;
    GameSprite* m_40;
    GameSprite* m_48;
    GameSprite* m_50;
    GameSprite* m_58;
    bool m_60;
};
