#pragma once
// EdgeAnimeList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class EdgeAnime;
class GameLayer;
class UnitDescriptionScene;
class EdgeAnimeList : public cocos2d::CCObject {
public:
    static EdgeAnimeList* shared();
    EdgeAnimeList();
    void addAnime(EdgeAnime*);
    void removeAllAnime();
    UnitDescriptionScene* removeAnime(EdgeAnime*);
    void action();
    void* getCount();
    void pauseAnime();
    void resumeAnime();
    int exist(std::string, float, float, int);
    // members
    char _p15[0x3];
    void* m_18;
};
