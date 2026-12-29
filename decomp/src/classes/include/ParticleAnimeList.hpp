#pragma once
// ParticleAnimeList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ParticleAnime;
class ParticleAnimeList : public cocos2d::CCObject {
public:
    virtual ~ParticleAnimeList();
    static ParticleAnimeList* shared();
    ParticleAnimeList();
    void addAnime(ParticleAnime*);
    void removeAllAnime();
    void removeAnime(ParticleAnime*);
    int getCount();
    void* getObject(int);
    void process();
    void pause();
    void resume();
    int exist(std::string, float, float, int);
    // members
    char _p15[0x3];
    void* m_18;
};
