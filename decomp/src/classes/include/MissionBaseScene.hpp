#pragma once
// MissionBaseScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <GameScene.hpp>
class SuperAnimEx;
class MissionBaseScene : public GameScene {
public:
    virtual void getBgEffect(); // 0x3f0
    virtual void getFieldRect() = 0; // 0x3f8
    MissionBaseScene(char const*);
    ~MissionBaseScene();
    void setBgEffect();
    void setBgEffect(std::string);
    void setBgEffect(std::string, std::string, std::string);
    void setBgEffect(std::string, std::string, std::string, bool, int);
    long long getBgEffectList();
    void delBgEffectList(cocos2d::CCMutableArray<SuperAnimEx*>*);
    void addBgEffectPosY(int);
    void setBgEffectVisible();
    void setBgEffectVisible(bool, int);
    // members
    void* m_338;
};
