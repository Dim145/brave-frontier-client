#pragma once
// PresentCommon: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameScene;
class PresentCommon {
public:
    PresentCommon();
    ~PresentCommon();
    void downloadPresentFile(GameScene&, int, std::string const&, bool);
    std::string createPresentName(int, char const*, int, std::string const&);
    static void* createThumbnailBack();
    static void* createThumbnailBack(int);
    static void* createThumbnailBack(int, char const*);
    static void* createThumbnail(int, char const*);
    static void* createThumbnailFrame(int, char const*);
    static std::string getThumbnailFrameName(int, char const*);
    // members
};
