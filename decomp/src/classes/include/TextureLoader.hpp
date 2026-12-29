#pragma once
// TextureLoader: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class TextureLoader : public cocos2d::CCNode {
public:
    static TextureLoader* shared();
    TextureLoader();
    void timerEvent(float);
    ~TextureLoader();
    void loadStart(std::string, bool);
    bool isLoadTexture(char const*);
    void loadStart(cocos2d::CCImage*, std::string);
    void loadStartForResource(std::string, bool);
    void loadStartForLocal(std::string, bool);
    void reset();
    bool isFinished();
    void* getTexture(std::string);
    void* getLoadCount();
    void* getTextureForLocal(std::string);
    void* getTextureForResource(std::string);
    void removeAllTextures();
    void removeTexture(cocos2d::CCTexture2D*);
    void removeTextureForKey(std::string);
    void removeUnusedTextures();
    void setBackGroundMode(bool);
    // members
    char _p15c[0x4];
    void* m_160;
    bool m_168;
    bool m_169;
    char _p16a[0x6];
    void* m_170;
    char _p178[0x8];
    void* m_180;
};
