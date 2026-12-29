#pragma once
// TextureCacheList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class TextureCacheList : public cocos2d::CCObject {
public:
    static TextureCacheList* shared();
    TextureCacheList();
    ~TextureCacheList();
    void add(std::string, cocos2d::CCTexture2D*);
    void removeObject(std::string);
    void removeAllObjects();
    // members
    char _p15[0x3];
    void* m_18;
};
