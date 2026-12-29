#pragma once
// SuperAnimList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BaseScene;
class GameLayer;
class SuperAnimEx;
class SuperAnimList : public cocos2d::CCObject {
public:
    static SuperAnimList* shared();
    SuperAnimList();
    SuperAnimEx* addAnime(int, std::string);
    SuperAnimEx* addAnime(int, std::string, float, float);
    SuperAnimEx* addAnime(int, std::string, float, float, int, int, std::string);
    SuperAnimEx* addAnime(int, std::string, float, float, std::string);
    SuperAnimEx* addAnime(int, std::string, float, float, int, int);
    SuperAnimEx* addAnime(int, std::string, float, float, int, int, std::string, int);
    long long addCharAnime(int, std::string, float, float, int, int);
    void removeAllNonCharAnime();
    void process();
    GameLayer* removeAllAnime();
    BaseScene* removeAnime(SuperAnimEx*);
    bool exist(SuperAnimEx*);
    void removeTouchAnimeByTag(int, bool);
    void* getObjectAtIndex(int);
    int getCount();
    void updateSuper();
    BaseScene* pause();
    void resume();
    void visible();
    void setVisible(bool);
    int exist(std::string, float, float, int);
    void addAnime2(int, std::string);
    void* addAnime2(int, std::string, float, float);
    void* addAnime2(int, std::string, float, float, int, int, std::string);
    void* addAnime2(int, std::string, float, float, std::string);
    void addAnime2(int, std::string, float, float, int, int);
    void* addAnime2(int, std::string, float, float, int, int, std::string, int);
    // members
    char _p15[0x3];
    void* m_18;
};
