#pragma once
// EdgeAnimeCache: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class EdgeAnimeCache : public cocos2d::CCObject {
public:
    static EdgeAnimeCache* shared();
    EdgeAnimeCache();
    ~EdgeAnimeCache();
    void add(std::string, EdgeAnime*);
    EdgeAnime* get(std::string);
    void removeObject(std::string);
    void removeAllObjects();
    // members
    char _p15[0x3];
    void* m_18;
};
