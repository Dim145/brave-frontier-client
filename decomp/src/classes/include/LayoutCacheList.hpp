#pragma once
// LayoutCacheList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class LayoutControl;
class LayoutCache;
class LayoutCacheList : public cocos2d::CCObject {
public:
    LayoutCacheList();
    ~LayoutCacheList();
    void addObject(LayoutControl*);
    void removeAllObjects();
    int getCount();
    bool existsObject(std::string const&);
    LayoutCache* getObject(std::string);
    void clear();
    // members
    char _p15[0x3];
    void* m_18;
};
