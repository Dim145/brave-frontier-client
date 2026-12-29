#pragma once
// UnitCacheList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitInfo;
class UnitCacheList : public cocos2d::CCObject {
public:
    static UnitCacheList* shared();
    UnitCacheList();
    ~UnitCacheList();
    void removeAllObjects();
    void remove(std::string);
    void removeUnitInfo(UserUnitInfo*);
    bool loadThumbnailSprite();
    void unloadThumbnailSprite();
    void* createThumbnailSprite(UserUnitInfo*);
    void setThumbnailSprite(std::string const&, GameSprite*);
    void unloadThumbnailSpriteSummoner();
    bool isThumbnailSpriteEmpty();
    void* getThumbnailSprite(std::string const&);
    void* getThumbnailSprite(UserUnitInfo*, bool);
    void defaultSpriteSettings(GameSprite*);
    // members
    char _p15[0x3];
    void* m_18;
};
